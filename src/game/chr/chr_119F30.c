/* tu_027 0x119f30-0x11a428: medium; unk_119F30 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

void *Sg_PcReadL(char *filename, void *buf, int offset, int len);

int Sg_SymCompare(R0Sort *a, R0Sort *b)
{
    int kb = 1;
    int ka = 1;

    if (a->b0C == 2 || a->b0C == 0x12) {
        ka = 0;
    }
    if (b->b0C == 2 || b->b0C == 0x12) {
        kb = 0;
    }
    if (ka != kb) {
        return ka - kb;
    }
    return b->w04 - a->w04;
}

typedef struct {
    s32 w0;
    u32 w4;
    s32 w8;
    s32 wC;
} Rec16_119F30;

typedef struct {
    u8 e_ident[16];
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
} Elf32Ehdr_119F30;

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
} Elf32Shdr_119F30;

extern char g_SgAnalyzeElfFmt[];
extern char g_SgSymStringsAddrFmt[];
extern char g_SgSymTableAddrFmt[];
extern char g_SgDebugLastFmt[];
extern char g_SgSymTopCountFmt[];
extern char g_SgEmptyFuncName[];
extern s32 g_SgSymFuncStart;
extern s32 g_SgSymCount;
extern Rec16_119F30 *g_SgSymTable;
extern char *g_SgSymStrings;

void *func_0011D598(s32);
void func_0011D5E8(void *h);
void func_002EF340(void *, s32, s32, int (*)(R0Sort *, R0Sort *));

void Sg_LoadElfSymbols(char *filename)
{
    Elf32Ehdr_119F30 ehdr;
    Elf32Ehdr_119F30 *eh;
    void *phdr;
    Elf32Shdr_119F30 *shdr;
    u8 *addr = (u8 *)0x05F01000;
    Elf32Shdr_119F30 *str_shdr = 0;
    Elf32Shdr_119F30 *sym_shdr = 0;
    s32 num_syms;
    s32 i;

    g_SgSymLoaded = 0;
    eh = &ehdr;
    func_002EF240(g_SgAnalyzeElfFmt, filename);
    Sg_PcReadL(filename, eh, 0, sizeof(Elf32Ehdr_119F30));
    phdr = func_0011D598(eh->e_phentsize * eh->e_phnum);
    shdr = func_0011D598(eh->e_shentsize * eh->e_shnum);
    Sg_PcReadL(filename, phdr, eh->e_phoff, eh->e_phentsize * eh->e_phnum);
    Sg_PcReadL(filename, shdr, eh->e_shoff, eh->e_shentsize * eh->e_shnum);

    g_SgSymTable = 0;
    g_SgSymStrings = 0;

    for (i = 0; i < eh->e_shnum; i++) {
        if (shdr[i].sh_type == 3) {
            str_shdr = &shdr[i];
        }
    }

    if (str_shdr != 0) {
        g_SgSymStrings = (char *)addr;
        Sg_PcReadL(filename, (void *)0x05F01000, str_shdr->sh_offset, str_shdr->sh_size);
        addr += str_shdr->sh_size;
        while ((u32)addr & 0xF) {
            addr++;
        }
    }

    if (g_SgSymStrings == 0) {
        return;
    }

    num_syms = 0;
    for (i = 0; i < eh->e_shnum; i++) {
        if (shdr[i].sh_type == 2) {
            sym_shdr = &shdr[i];
            num_syms = sym_shdr->sh_size / sym_shdr->sh_entsize;
            g_SgSymTable = (Rec16_119F30 *)addr;
            Sg_PcReadL(filename, addr, sym_shdr->sh_offset, sym_shdr->sh_size);
            addr += sym_shdr->sh_size;
            while ((u32)addr & 0xF) {
                addr++;
            }
            break;
        }
    }

    func_002EF240(g_SgSymStringsAddrFmt, g_SgSymStrings);
    func_002EF240(g_SgSymTableAddrFmt, g_SgSymTable);
    func_002EF240(g_SgDebugLastFmt, addr);

    if (g_SgSymTable != 0 && g_SgSymStrings != 0) {
        func_002EF340(g_SgSymTable, num_syms, 0x10, Sg_SymCompare);
        g_SgSymCount = 0;
        g_SgSymFuncStart = 0;
        for (i = 0; i < num_syms; i++) {
            if (((R0Sort *)g_SgSymTable)[i].b0C == 2 || ((R0Sort *)g_SgSymTable)[i].b0C == 0x12) {
                g_SgSymFuncStart = i;
                break;
            }
        }
        i = g_SgSymFuncStart;
        if (i < num_syms) {
            do {
                u8 info = ((R0Sort *)g_SgSymTable)[i].b0C;
                if (info == 2 || info == 0x12) {
                    g_SgSymCount++;
                } else {
                    break;
                }
                i++;
            } while (i < num_syms);
        }
        func_002EF240(g_SgSymTopCountFmt, g_SgSymFuncStart, g_SgSymCount);
        {
            s32 cnt = g_SgSymCount;
            if (cnt != 0) {
                g_SgSymLoaded = 1;
            }
        }
    }

    func_0011D5E8(shdr);
    func_0011D5E8(phdr);
}

char *Sg_GetFuncName(u32 a)
{
    Rec16_119F30 *p;
    s32 n;

    g_SgSymFound = 0;
    if (g_SgSymLoaded == 0) {
        return g_SgEmptyFuncName;
    }
    p = &g_SgSymTable[g_SgSymFuncStart];
    n = g_SgSymCount;
    for (n--; n != -1; n--, p++) {
        if (a >= p->w4) {
            g_SgSymFound = (Triple *)p;
            return g_SgSymStrings + p->w0;
        }
    }
    return g_SgEmptyFuncName;
}

s32 Sg_SymGetAddr(void)
{
    if (g_SgSymFound == 0) {
        return 0;
    }
    if (g_SgSymLoaded == 0) {
        return 0;
    }
    return g_SgSymFound->w4;
}

s32 Sg_SymGetSize(void)
{
    if (g_SgSymFound == 0) {
        return 0;
    }
    if (g_SgSymLoaded == 0) {
        return 0;
    }
    return g_SgSymFound->w8;
}
