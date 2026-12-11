/* LOADCORE - module image formats: reading the headers, copying the sections, relocating */
#include "loadcore.h"

/* ECOFF */
typedef struct {
    u16 f_magic;
    u16 f_nscns;
    u32 f_timdat;
    u32 f_symptr;
    u32 f_nsyms;
    u32 f_opthdr_flags; /* u16 f_opthdr, u16 f_flags */
} CoffFileHdr;

typedef struct {
    short magic;
    short vstamp;
    u32 tsize;
    u32 dsize;
    u32 bsize;
    u32 entry;
    u32 text_start;
    u32 data_start;
    u32 bss_start;
    u32 gprmask;
    u32 cprmask[4];
    u32 gp_value;
} CoffAoutHdr;

typedef struct {
    char s_name[8];
    u32 s_paddr;
    u32 s_vaddr;
    u32 s_size;
    u32 s_scnptr;
    u32 s_relptr;
    u32 s_lnnoptr;
    u16 s_nreloc;
    u16 s_nlnno;
    u32 s_flags;
} CoffScnHdr;

typedef struct {
    CoffFileHdr file;
    CoffAoutHdr aout;
    CoffScnHdr scn[1];
} CoffHdr;

/* ELF */
typedef struct {
    u8 e_ident[4];
    u16 e_class_data;
    u8 e_pad[10];
    u16 e_type;
    u16 e_machine;
    u32 e_version;
    u32 e_entry;
    u32 e_phoff;
    u32 e_shoff;
    u32 e_flags;
    u16 e_ehsize;
    u16 e_phentsize;
    u16 e_phnum;
    u16 e_shentsize;
    u16 e_shnum;
    u16 e_shstrndx;
} ElfHdr;

typedef struct {
    u32 p_type;
    u32 p_offset;
    u32 p_vaddr;
    u32 p_paddr;
    u32 p_filesz;
    u32 p_memsz;
    u32 p_flags;
    u32 p_align;
} ElfPhdr;

typedef struct {
    u32 sh_name;
    u32 sh_type;
    u32 sh_flags;
    u32 sh_addr;
    u32 sh_offset;
    u32 sh_size;
    u32 sh_link;
    u32 sh_info;
    u32 sh_addralign;
    u32 sh_entsize;
} ElfShdr;

typedef struct {
    u32 r_offset;
    u32 r_info;
} ElfRel;

/* the contents of the ".iopmod" section, pointed to by the first program header */
typedef struct {
    ModuleId *mod_id;
    u32 entry;
    u32 gp;
    u32 text_size;
    u32 data_size;
    u32 bss_size;
} IopMod;

#define PT_SCE_IOPMOD 0x70000080
#define ET_EXEC 2
#define ET_SCE_IOPRELEXEC 0xff80
#define SHT_REL 9

static void load_coff(CoffHdr *image);
static void load_elf(ElfHdr *image);
static void load_irx(ElfHdr *image, FileInfo *fi);
static void copy_words(u32 *src, u32 *dst, u32 size);
static void zero_words(u32 *dst, int count);

int ReadModuleHeader(void *image, FileInfo *fi)
{
#define coff ((CoffHdr *)image)
#define elf ((ElfHdr *)image)
    CoffAoutHdr *aout = &coff->aout;
    CoffScnHdr *scn = coff->scn;
    ElfPhdr *phdr;
    IopMod *iopmod;

    if (coff->file.f_magic == 0x162 && aout->magic == 0x107 && coff->file.f_nscns < 32
        && (coff->file.f_opthdr_flags & 0x2ffff) == 0x20038 && scn->s_paddr == aout->text_start) {
        if (aout->vstamp == 0x7001)
            return -1;
        fi->type = MODULE_COFF;
        fi->entry = aout->entry;
        fi->gp = aout->gp_value;
        fi->text_start = aout->text_start;
        fi->text_size = aout->tsize;
        fi->data_size = aout->dsize;
        fi->bss_size = aout->bsize;
        fi->mem_size = aout->bss_start + aout->bsize - aout->text_start;
        fi->mod_id = (ModuleId *)aout->cprmask[3];
        return fi->type;
    }
    phdr = (ElfPhdr *)((char *)elf + elf->e_phoff);
    if (elf->e_class_data == 0x101 && elf->e_machine == 8 && elf->e_phentsize == sizeof(ElfPhdr)
        && elf->e_phnum == 2 && phdr[0].p_type == PT_SCE_IOPMOD
        && (elf->e_type == ET_SCE_IOPRELEXEC || elf->e_type == ET_EXEC)) {
        if (elf->e_type == ET_SCE_IOPRELEXEC)
            fi->type = MODULE_IRX;
        else
            fi->type = MODULE_ELF;
        iopmod = (IopMod *)((char *)elf + phdr[0].p_offset);
        fi->entry = iopmod->entry;
        fi->gp = iopmod->gp;
        fi->text_start = phdr[1].p_vaddr;
        fi->text_size = iopmod->text_size;
        fi->data_size = iopmod->data_size;
        fi->bss_size = iopmod->bss_size;
        fi->mem_size = phdr[1].p_memsz;
        fi->mod_id = iopmod->mod_id;
        return fi->type;
    }
    return fi->type = -1;
}

#undef coff
#undef elf
int LoadModuleImage(void *image, FileInfo *fi)
{
    switch (fi->type) {
    case MODULE_COFF:
        load_coff(image);
        break;
    case MODULE_ELF:
        load_elf(image);
        break;
    case MODULE_IRX:
        load_irx(image, fi);
        break;
    default:
        return -1;
    }
    CopyModInfo(fi, (Module *)(fi->text_start - 48));
    return 0;
}

void CopyModInfo(FileInfo *fi, Module *mod)
{
    mod->next = NULL;
    mod->name = NULL;
    mod->version = 0;
    mod->flags = 0;
    mod->id = 0;
    if ((int)fi->mod_id + 1 != 0) {
        mod->name = fi->mod_id->name;
        mod->version = fi->mod_id->version;
    }
    mod->entry = fi->entry;
    mod->gp = fi->gp;
    mod->text_start = fi->text_start;
    mod->text_size = fi->text_size;
    mod->data_size = fi->data_size;
    mod->bss_size = fi->bss_size;
}

static void load_coff(CoffHdr *image)
{
    CoffAoutHdr *aout = &image->aout;
    u32 *src = (u32 *)((char *)image + image->scn[0].s_scnptr);

    copy_words(src, (u32 *)aout->text_start, aout->tsize);
    copy_words((u32 *)((char *)src + aout->tsize), (u32 *)aout->data_start, aout->dsize);
    if (aout->bss_start != 0 && aout->bsize != 0)
        zero_words((u32 *)aout->bss_start, (int)aout->bsize >> 2);
}

static void load_elf(ElfHdr *image)
{
    ElfPhdr *phdr = (ElfPhdr *)((char *)image + image->e_phoff);

    copy_words((u32 *)((char *)image + phdr[1].p_offset), (u32 *)phdr[1].p_vaddr, phdr[1].p_filesz);
    if (phdr[1].p_memsz > phdr[1].p_filesz)
        zero_words((u32 *)(phdr[1].p_vaddr + phdr[1].p_filesz), (phdr[1].p_memsz - phdr[1].p_filesz) >> 2);
}

static void load_irx(ElfHdr *image, FileInfo *fi)
{
    ElfHdr *elf = image;
    u32 base = fi->text_start;
    ElfPhdr *phdr = (ElfPhdr *)((char *)elf + elf->e_phoff);
    ElfShdr *shdr = (ElfShdr *)((char *)elf + elf->e_shoff);
    ElfShdr *sh;
    int i;

    fi->entry += base;
    fi->gp += base;
    if ((int)fi->mod_id + 1 != 0)
        fi->mod_id = (ModuleId *)((char *)fi->mod_id + base);
    copy_words((u32 *)((char *)elf + phdr[1].p_offset), (u32 *)fi->text_start, phdr[1].p_filesz);
    if (phdr[1].p_memsz > phdr[1].p_filesz)
        zero_words((u32 *)(fi->text_start + phdr[1].p_filesz), (phdr[1].p_memsz - phdr[1].p_filesz) >> 2);
    for (i = 1; i < elf->e_shnum; i++) {
        sh = &shdr[i];
        if (sh->sh_type == SHT_REL) {
            ApplyElfRelSection(base, (u32 *)(sh->sh_offset + (u32)image), sh->sh_size / sh->sh_entsize,
                               shdr[sh->sh_info].sh_addr, shdr[sh->sh_info].sh_size);
        }
    }
}

void ApplyElfRelSection(u32 base, u32 *rel, int count, u32 addr, u32 size)
{
    int i;
    u32 *p;
    u32 *lo;
    u32 value;
    u32 w;
    u32 off;
    u32 old;

    for (i = 0; i < count; i++, rel += 2) {
        p = (u32 *)(rel[0] + base);
        switch (rel[1] & 0xff) {
        case 1: /* R_MIPS_16 */
            value = *(short *)p;
            value += base;
            old = *p & 0xffff0000;
            /* DEBT(ORDER): the empty asm keeps the first scheduling pass from
               hoisting the low-half mask above the load of the old word. */
            asm("");
            w = value & 0xffff;
            *p = old | w;
            break;
        case 2: /* R_MIPS_32 */
            value = *p;
            value += base;
            *p = value;
            break;
        case 4: /* R_MIPS_26 */
            value = *p;
            value = (value & 0x3ffffff) << 2;
            value |= (u32)p & 0xf0000000;
            value += base;
            *p = (*p & 0xfc000000) | ((value << 4) >> 6);
            break;
        case 5: /* R_MIPS_HI16, followed by its R_MIPS_LO16 */
            /* DEBT(FAKE): both arms are the same.  The original leaves a dead
               `addiu t5,a2,1` (count + 1) in the loop preheader, which is what
               remains when a range check on the following entry with two
               identical arms is cross-jumped away after reload. */
            if (i + 1 < count + 1)
                off = rel[2];
            else
                off = rel[2];
            rel += 2;
            i++;
            value = *(short *)p;
            /* DEBT(ORDER): scheduling barrier, keeps the address of the low
               half from being computed before the high half is read. */
            asm("");
            lo = (u32 *)(off + base);
            value = (value << 16) + *(short *)lo;
            value += base;
            *p = (*p & 0xffff0000) | ((((value >> 15) + 1) >> 1) & 0xffff);
            w = *lo;
            w &= 0xffff0000;
            w |= value & 0xffff;
            *lo = w;
            break;
        case 0:
        case 6:
            break;
        }
    }
}

static void copy_words(u32 *src, u32 *dst, u32 size)
{
    u32 *end = src + (size >> 2);

    while (src < end)
        *dst++ = *src++;
}

static void zero_words(u32 *dst, int count)
{
    for (; count > 0; count--)
        *dst++ = 0;
}
