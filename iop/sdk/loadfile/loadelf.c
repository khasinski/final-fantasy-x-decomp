#include "loadfile.h"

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
} Elf32_Ehdr;

typedef struct {
    u32 p_type;
    u32 p_offset;
    u32 p_vaddr;
    u32 p_paddr;
    u32 p_filesz;
    u32 p_memsz;
    u32 p_flags;
    u32 p_align;
} Elf32_Phdr;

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
} Elf32_Shdr;

/* one of the two alternating read buffers (the other one is being sent to the EE) */
typedef struct {
    u8 *buf;    /* 0x00 */
    u32 offset; /* 0x04 file offset of the buffer */
    u32 size;   /* 0x08 bytes read */
    int dma_id; /* 0x0c */
} ReadBuf;

typedef struct {
    u32 bufsize;  /* 0x00 */
    u32 pos;      /* 0x04 file offset read so far */
    ReadBuf b[2]; /* 0x08 */
    int cur;      /* 0x28 */
} ReadCtl;

typedef struct {
    int fd;           /* 0x00 */
    char *filename;   /* 0x04 */
    char *shstrtab;   /* 0x08 */
    int unused_c;     /* 0x0c */
    Elf32_Ehdr ehdr;  /* 0x10 */
    Elf32_Phdr *phdr; /* 0x44 */
    Elf32_Shdr *shdr; /* 0x48 */
    int unused_4c;    /* 0x4c */
} ElfFile;

typedef struct {
    int index;
    u32 offset;
} Segment;

typedef int (*ReadFunc)(int fd, ReadCtl *rc, int arg);

/* helpers handed to the KELF loader registered in MODLOAD, and its two entry points */
typedef struct {
    int (*load_segments)(ReadCtl *rc, ElfFile *ef, int arg, ReadFunc readfunc);
    int (*check_header)(ReadCtl *rc, ElfFile *ef);
    int (*read_phdrs)(ReadCtl *rc, ElfFile *ef);
    void *(*alloc)(u32 size);
    void (*free)(void *ptr);
    int (*load_kelf)(ReadCtl *rc, ElfFile *ef, int a, int b, int *epc, int *gp);
    int (*load_elf)(ReadCtl *rc, ElfFile *ef, int *epc, int *gp);
} KelfCallbacks;

char loadelf_version[] = "loadelf version 3.30\n";

static int loadelf_check_magic(ReadBuf *rb)
{
    u8 *p = rb->buf;

    if (p[0] == 0x7f && p[1] == 'E' && p[2] == 'L' && p[3] == 'F')
        return 0;
    return -1;
}

static int loadelf_check_arch(ElfFile *ef)
{
    if (ef->ehdr.e_ident[4] != 1)
        return -1;
    if (ef->ehdr.e_ident[5] != 1)
        return -2;
    if (ef->ehdr.e_type != 2)
        return -3;
    if (ef->ehdr.e_machine != 8)
        return -4;
    if (ef->ehdr.e_ehsize != 52)
        return -5;
    if (ef->ehdr.e_phentsize != 32)
        return -6;
    if (ef->ehdr.e_shnum != 0 && ef->ehdr.e_shentsize != 40)
        return -7;
    return 1;
}

static int loadelf_check_header(ReadCtl *rc, ElfFile *ef)
{
    ReadBuf *rb;
    int ret;

    rb = &rc->b[rc->cur];
    ret = loadelf_check_magic(rb);
    if (ret < 0) {
        printf("File is not ELF format(%d)\n", ret);
        return -201;
    }
    memcpy(&ef->ehdr, rb->buf, sizeof(Elf32_Ehdr));
    ret = loadelf_check_arch(ef);
    if (ret < 0) {
        printf("File is not for target architecture(%d)\n", ret);
        return -201;
    }
    return 0;
}

static int loadelf_read_phdrs(ReadCtl *rc, ElfFile *ef)
{
    int size;

    size = ef->ehdr.e_phentsize * ef->ehdr.e_phnum;
    ef->phdr = heap_alloc(size);
    if (ef->phdr == NULL)
        return -400;
    memcpy(ef->phdr, rc->b[rc->cur].buf + ef->ehdr.e_phoff, size);
    return 0;
}

static int loadelf_read_shdrs(ElfFile *ef)
{
    int size;

    lseek(ef->fd, ef->ehdr.e_shoff, 0);
    size = ef->ehdr.e_shentsize * ef->ehdr.e_shnum;
    ef->shdr = heap_alloc(size);
    if (ef->shdr == NULL)
        return -400;
    if (read(ef->fd, ef->shdr, size) != size) {
        heap_free(ef->shdr);
        ef->shdr = NULL;
        return -204;
    }
    return 0;
}

static int loadelf_read_shstrtab(ElfFile *ef)
{
    Elf32_Shdr *sh;

    sh = &ef->shdr[ef->ehdr.e_shstrndx];
    if (sh->sh_type != 3 || sh->sh_flags != 0 || sh->sh_link != 0 || sh->sh_info != 0) {
        ef->shstrtab = NULL;
        return -201;
    }
    ef->shstrtab = heap_alloc(sh->sh_size);
    if (ef->shstrtab == NULL)
        return -400;
    lseek(ef->fd, sh->sh_offset, 0);
    if (read(ef->fd, ef->shstrtab, sh->sh_size) != sh->sh_size) {
        heap_free(ef->shstrtab);
        ef->shstrtab = NULL;
        return -204;
    }
    return 0;
}

static void loadelf_sort_segments(int n, Segment *seg)
{
    Segment tmp;
    int i, j;

    for (i = 1; i < n; i++) {
        tmp = seg[i];
        for (j = i - 1; j >= 0 && seg[j].offset > tmp.offset; j--)
            seg[j + 1] = seg[j];
        seg[j + 1] = tmp;
    }
}

static int loadelf_read_block(int fd, ReadCtl *rc, int arg)
{
    ReadBuf *rb;

    rb = &rc->b[rc->cur];
    rb->offset = rc->pos;
    rb->size = read(fd, rb->buf, rc->bufsize);
    rc->pos += rb->size;
    return 0;
}

static int loadelf_load_segments(ReadCtl *rc, ElfFile *ef, int arg, ReadFunc readfunc)
{
    SifDmaTransfer_t dmat;
    Segment seg[32];
    int state;
    int nseg;
    int i;
    Elf32_Phdr *ph;
    ReadBuf *rb;
    u32 remain, done, pos, off, len;

    if (ef->phdr == NULL)
        return -201;
    nseg = 0;
    for (i = 0; i < ef->ehdr.e_phnum; i++) {
        if (ef->phdr[i].p_type == 1 && ef->phdr[i].p_filesz != 0) {
            seg[nseg].index = i;
            seg[nseg].offset = ef->phdr[i].p_offset;
            nseg++;
        }
    }
    loadelf_sort_segments(nseg, seg);
    printf("Input ELF format filename = %s\n", ef->filename);
    for (i = 0; i < nseg; i++) {
        ph = &ef->phdr[seg[i].index];
        done = 0;
        remain = ph->p_filesz;
        printf("%d %08x %08x ", seg[i].index, ph->p_vaddr, remain);
        while (remain != 0) {
            printf(".");
            rb = &rc->b[rc->cur];
            while (sceSifDmaStat(rb->dma_id) >= 0)
                ;
            pos = ph->p_offset + done;
            while (pos >= rc->pos) {
                if (readfunc(ef->fd, rc, arg) != 0)
                    return -204;
            }
            len = remain;
            off = pos - rb->offset;
            if (rb->size - off < len)
                len = rb->size - off;
            dmat.src = rb->buf + off;
            dmat.dest = (void *)(ph->p_vaddr + done);
            dmat.size = len;
            dmat.attr = 0;
            CpuSuspendIntr(&state);
            remain -= len;
            rb->dma_id = sceSifSetDma(&dmat, 1);
            done += len;
            CpuResumeIntr(state);
            if (remain != 0)
                rc->cur = (rc->cur + 1) & 1;
        }
        printf("\n");
    }
    printf("Loaded, %s\n", ef->filename);
    return 0;
}

static int loadelf_load_section(ReadCtl *rc, ElfFile *ef, int arg, char *secname)
{
    SifDmaTransfer_t dmat;
    int state;
    int ret;
    int i;
    Elf32_Shdr *sh = NULL;
    ReadBuf *rb;
    u32 remain, done, pos, off, len;

    if (read(ef->fd, &ef->ehdr, sizeof(Elf32_Ehdr)) != sizeof(Elf32_Ehdr))
        return -204;
    ret = loadelf_read_shdrs(ef);
    if (ret < 0)
        return ret;
    ret = loadelf_read_shstrtab(ef);
    if (ret < 0)
        return ret;
    for (i = 0; i < ef->ehdr.e_shnum; i++) {
        sh = &ef->shdr[i];
        if (strcmp(ef->shstrtab + sh->sh_name, secname) == 0 && sh->sh_size != 0)
            break;
        sh = NULL;
    }
    if (sh == NULL)
        return -201;
    if (sh->sh_addr < 0x80000)
        return -201;
    lseek(ef->fd, sh->sh_offset, 0);
    done = 0;
    rc->pos = sh->sh_offset;
    remain = sh->sh_size;
    printf("%s: %08x %08x ", secname, sh->sh_addr, remain);
    while (remain != 0) {
        printf(".");
        rb = &rc->b[rc->cur];
        while (sceSifDmaStat(rb->dma_id) >= 0)
            ;
        pos = sh->sh_offset + done;
        while (pos >= rc->pos)
            loadelf_read_block(ef->fd, rc, 0);
        len = remain;
        off = pos - rb->offset;
        if (rb->size - off < len)
            len = rb->size - off;
        dmat.src = rb->buf + off;
        dmat.dest = (void *)(sh->sh_addr + done);
        dmat.size = len;
        dmat.attr = 0;
        CpuSuspendIntr(&state);
        remain -= len;
        rb->dma_id = sceSifSetDma(&dmat, 1);
        done += len;
        CpuResumeIntr(state);
        if (remain != 0)
            rc->cur = (rc->cur + 1) & 1;
    }
    printf("\nLoaded, %s:%s\n", ef->filename, secname);
    return 0;
}

static int loadelf_load_all(ReadCtl *rc, ElfFile *ef, int *result_epc, int *result_gp)
{
    int ret;
    int i;

    loadelf_read_block(ef->fd, rc, 0);
    ret = loadelf_check_header(rc, ef);
    if (ret < 0)
        return ret;
    ret = loadelf_read_phdrs(rc, ef);
    if (ret < 0)
        return ret;
    for (i = 0; i < ef->ehdr.e_phnum; i++) {
        if (ef->phdr[i].p_type == 1 && ef->phdr[i].p_filesz != 0 && ef->phdr[i].p_vaddr < 0x80000)
            return -201;
    }
    ret = loadelf_load_segments(rc, ef, 0, loadelf_read_block);
    if (ret < 0)
        return ret;
    *result_epc = ef->ehdr.e_entry;
    *result_gp = 0;
    printf("start address %#08x\n", *result_epc);
    printf("gp address %#08x\n", *result_gp);
    return 0;
}

static void loadelf_init_file(ElfFile *ef)
{
    ef->fd = -1;
    ef->filename = NULL;
    ef->shstrtab = NULL;
    ef->unused_c = 0;
    ef->phdr = NULL;
    ef->shdr = NULL;
    ef->unused_4c = 0;
}

static int loadelf_do_load(char *path, int epc, char *secname, int *result_epc, int *result_gp, int kelf)
{
    ReadCtl rc;
    ElfFile ef;
    KelfCallbacks cb;
    int (*check_kelf)(char *path, int *a, int *b);
    void (*get_loader)(KelfCallbacks *cb);
    int kelf_a, kelf_b;
    void *heap;
    u8 *buf;
    int size;
    int ret;
    u32 i;

    printf("%s", loadelf_version);
    loadelf_init_file(&ef);
    ef.filename = path;
    ef.fd = open(path, 1);
    if (ef.fd < 0) {
        printf("Cannot openfile\n");
        return -203;
    }
    heap = heap_create(0, 0x10000);
    if (heap == NULL) {
        printf("Error Can't Get heap buffer\n");
    } else {
        size = 0x20000;
        for (i = 0; (int)i < 8; i++) {
            CpuDisableIntr();
            buf = AllocSysMemory(1, size, NULL);
            CpuEnableIntr();
            if (buf != NULL)
                goto allocated;
            size /= 2;
        }
        printf("Error Can't Get read buffer\n");
        FreeSysMemory(heap);
    }
    close(ef.fd);
    return -400;

allocated:
    rc.cur = 0;
    rc.bufsize = (u32)size >> 1;
    rc.pos = 0;
    for (i = 0; i < 2; i++) {
        rc.b[i].buf = buf + rc.bufsize * i;
        rc.b[i].offset = 0;
        rc.b[i].size = 0;
        rc.b[i].dma_id = 0;
    }
    ret = -201;
    if (kelf) {
        GetLoadfileCallbacks(&check_kelf, &get_loader);
        if (get_loader != NULL) {
            cb.load_segments = loadelf_load_segments;
            cb.check_header = loadelf_check_header;
            cb.read_phdrs = loadelf_read_phdrs;
            cb.alloc = heap_alloc;
            cb.free = heap_free;
            get_loader(&cb);
            if (check_kelf != NULL && check_kelf(path, &kelf_a, &kelf_b) != 0) {
                if (cb.load_kelf != NULL)
                    ret = cb.load_kelf(&rc, &ef, kelf_a, kelf_b, result_epc, result_gp);
            } else {
                if (cb.load_elf != NULL)
                    ret = cb.load_elf(&rc, &ef, result_epc, result_gp);
            }
        }
    } else {
        if (strcmp(secname, "all") == 0)
            ret = loadelf_load_all(&rc, &ef, result_epc, result_gp);
        else
            ret = loadelf_load_section(&rc, &ef, epc, secname);
    }
    FreeSysMemory(buf);
    FreeSysMemory(heap);
    close(ef.fd);
    return ret;
}

int loadelf_load(char *path, int epc, char *secname, int *result_epc, int *result_gp)
{
    if (IsIllegalBootDevice(path))
        return -201;
    return loadelf_do_load(path, epc, secname, result_epc, result_gp, 0);
}

int loadelf_load_kelf(char *path, int epc, char *secname, int *result_epc, int *result_gp)
{
    if (strcmp(secname, "all") != 0)
        return -405;
    return loadelf_do_load(path, epc, secname, result_epc, result_gp, 1);
}
