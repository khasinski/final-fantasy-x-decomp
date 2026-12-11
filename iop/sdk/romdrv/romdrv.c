/* ROMDRV (IOPRP234.IMG) - Sony SDK "ROM_file_driver" 2.1: the rom0: read-only file system */
typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct iop_device iop_device_t;

typedef struct {
    int mode;
    int unit;
    iop_device_t *device;
    void *privdata;
} iop_file_t;

struct iop_device {
    const char *name;
    unsigned int type;
    unsigned int version;
    const char *desc;
    void **ops;
};

/* a ROMDIR entry */
typedef struct {
    char name[10];
    short ext_size;
    unsigned int size;
} RomDirEntry;

typedef struct {
    const void *image;          /* 0 = unit not mounted */
    const RomDirEntry *romdir;
    const void *romdir_end;     /* the extended info follows the directory */
} RomImage;

typedef struct {
    const RomDirEntry *entry;
    const char *data;           /* 0 = slot is free */
    const void *extinfo;
} RomFileStat;

typedef struct {
    int slot;
    int offset;
} RomFile;

extern int RegisterLibraryEntries(void *);         /* loadcore 6 */
extern int CpuSuspendIntr(int *);                  /* intrman 17 */
extern int CpuResumeIntr(int);                     /* intrman 18 */
extern void *memcpy(void *, const void *, int);    /* sysclib 12 */
extern void *memset(void *, int, int);             /* sysclib 14 */
extern int AddDrv(iop_device_t *);                 /* ioman 20 */
extern int DelDrv(const char *);                   /* ioman 21 */

extern char _exp_romdrv[];

int romdrv_init(void);
static int rom_nulldev(void);
static int rom_init(void);
static int rom_open(iop_file_t *f, const char *name, int mode);
static int rom_close(iop_file_t *f);
static int rom_read(iop_file_t *f, void *buf, int size);
static int rom_write(void);
static int rom_lseek(iop_file_t *f, int pos, int whence);
RomImage *romGetImageStat(const void *start, const void *end, RomImage *img);
RomFileStat *romGetFileStat(RomImage *img, const char *name, RomFileStat *stat);

ModuleInfo Module = { "ROM_file_driver", 0x0201 };

/* SDK build tag */
char sdk_tag[16] = "PsIIromdrv  2340";

static void *rom_ops[17] = {
    rom_init, rom_nulldev, rom_nulldev, rom_open, rom_close, rom_read, rom_write, rom_lseek,
    rom_nulldev, rom_nulldev, rom_nulldev, rom_nulldev, rom_nulldev, rom_nulldev, rom_nulldev,
    rom_nulldev, rom_nulldev
};

int rom_unused[10] = { 0 };

static iop_device_t rom_dev = { "rom", 0x10, 1, "ROM/Flash", rom_ops };

static RomFile rom_files[8];
static RomImage rom_images[4];
static RomFileStat rom_stats[8];

int _start(void)
{
    if (RegisterLibraryEntries(_exp_romdrv) != 0)
        return 1;
    romdrv_init();
    DelDrv("rom");
    return AddDrv(&rom_dev) < 0;
}

static int rom_nulldev(void)
{
    return 0;
}

static int rom_init(void)
{
    return 0;
}

int romdrv_init(void)
{
    memset(rom_images, 0, sizeof(rom_images));
    memset(rom_stats, 0, sizeof(rom_stats));
    memset(rom_files, 0, sizeof(rom_files));
    romGetImageStat((void *)0xBFC00000, (void *)0xBFC40000, &rom_images[0]);
    return 0;
}

int romAddDevice(int unit, const void *image)
{
    int state;

    if (unit >= 4)
        return -160;
    CpuSuspendIntr(&state);
    if (rom_images[unit].image != 0) {
        CpuResumeIntr(state);
        return -160;
    }
    if (romGetImageStat(image, (const char *)image + 0x8000, &rom_images[unit]) == 0) {
        CpuResumeIntr(state);
        return -162;
    }
    CpuResumeIntr(state);
    return 0;
}

int romDelDevice(int unit)
{
    int state;

    if (unit < 4) {
        CpuSuspendIntr(&state);
        if (rom_images[unit].image != 0) {
            rom_images[unit].image = 0;
            CpuResumeIntr(state);
            return 0;
        }
        CpuResumeIntr(state);
    }
    return -161;
}

static int rom_open(iop_file_t *f, const char *name, int mode)
{
    int state;
    int i;

    if (f->unit >= 4 || rom_images[f->unit].image == 0)
        return -6;
    if (mode != 1)
        return -13;
    CpuSuspendIntr(&state);
    for (i = 0; i < 8; i++) {
        if (rom_stats[i].data == 0)
            break;
    }
    if (i >= 8) {
        CpuResumeIntr(state);
        return -12;
    }
    if (romGetFileStat(&rom_images[f->unit], name, &rom_stats[i]) == 0) {
        CpuResumeIntr(state);
        return -2;
    }
    CpuResumeIntr(state);
    rom_files[i].slot = i;
    rom_files[i].offset = 0;
    f->privdata = &rom_files[i];
    return 0;
}

static int rom_close(iop_file_t *f)
{
    unsigned int slot = ((RomFile *)f->privdata)->slot;

    if (slot >= 8)
        return -9;
    if (rom_stats[slot].data == 0)
        return -9;
    rom_stats[slot].data = 0;
    return 0;
}

static int rom_read(iop_file_t *f, void *buf, int size)
{
    RomFile *file = f->privdata;
    unsigned int filesize = rom_stats[file->slot].entry->size;
    const char *data = rom_stats[file->slot].data;

    if (size < 0)
        return -22;
    if (filesize < size + file->offset)
        size = filesize - file->offset;
    if (size > 0) {
        memcpy(buf, data + file->offset, size);
        file->offset += size;
        return size;
    }
    return 0;
}

static int rom_write(void)
{
    return -5;
}

static int rom_lseek(iop_file_t *f, int pos, int whence)
{
    RomFile *file = f->privdata;
    unsigned int size = rom_stats[file->slot].entry->size;
    unsigned int base;
    unsigned int newpos;

    switch (whence) {
    case 0:
        base = 0;
        break;
    case 1:
        base = file->offset;
        break;
    case 2:
        base = size;
        break;
    default:
        return -22;
    }
    newpos = pos + base;
    if (size < newpos)
        file->offset = size;
    else
        file->offset = newpos;
    return file->offset;
}

/* Finds the ROMDIR ("RESET" entry whose size is its own offset) in [start, end). */
RomImage *romGetImageStat(const void *start, const void *end, RomImage *img)
{
    const RomDirEntry *e = start;
    unsigned int offset = 0;

    for (; (const void *)e < end; e++, offset += 16) {
        if (*(int *)&e->name[0] == 0x45534552 && *(int *)&e->name[4] == 0x54 && *(short *)&e->name[8] == 0
            && ((e->size + 15) & ~15) == offset) {
            img->image = start;
            img->romdir = e;
            img->romdir_end = (const char *)e + e[1].size;
            return img;
        }
    }
    img->image = 0;
    return 0;
}

RomFileStat *romGetFileStat(RomImage *img, const char *name, RomFileStat *stat)
{
    int key[3];
    const RomDirEntry *e;
    unsigned int data_off, ext_off;
    int i;

    data_off = 0;
    ext_off = 0;
    e = img->romdir;
    key[2] = 0;
    key[1] = 0;
    key[0] = 0;
    for (i = 0; i < 12 && *name > ' '; i++)
        ((char *)key)[i] = *name++;
    if (*(int *)&e->name[0] == 0)
        return 0;
    do {
        if (*(int *)&e->name[0] == key[0] && *(int *)&e->name[4] == key[1]
            && *(short *)&e->name[8] == *(short *)&key[2]) {
            stat->entry = e;
            stat->data = (const char *)img->image + data_off;
            stat->extinfo = 0;
            if (e->ext_size != 0)
                stat->extinfo = (const char *)img->romdir_end + ext_off;
            return stat;
        }
        data_off += (e->size + 15) & ~15;
        ext_off += e->ext_size;
        e++;
    } while (*(int *)&e->name[0] != 0);
    return 0;
}

/* Finds the extended info record of the given type. */
unsigned int *romGetFileExtInfo(RomFileStat *stat, unsigned int type)
{
    unsigned int *p = (unsigned int *)stat->extinfo;
    unsigned int *end = p + (unsigned int)stat->entry->ext_size / 4;

    while (p < end) {
        unsigned int v = *p;

        if ((v >> 24) == type)
            return p;
        p = (unsigned int *)((char *)p + (((v >> 16) & 0xFC) + 4));
    }
    return 0;
}
