/* EESYNC.IRX (IOPRP234.IMG) - Sony SDK "SyncEE" 2.1 */
typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

ModuleInfo Module = { "SyncEE", 0x0201 };

extern int *QueryBootMode(int);                    /* loadcore 12 */
extern int RegisterLibraryEntries(void *);         /* loadcore 6 */
extern int RegisterPostBootCallback(void *, int, int *); /* loadcore 20 */
extern int sceSifSetSMFlag(unsigned int);          /* sifman 24 */
extern int open(const char *, int);                /* ioman 4 */
extern int close(int);                             /* ioman 5 */
extern int lseek(int, int, int);                   /* ioman 8 */
extern void *AllocSysMemory(int, int, void *);     /* sysmem 4 */

extern char _exp_eesync[];
static int PostBootCallback(void);
static void CheckRomVersion(void);

int _start(void)
{
    int *bm = QueryBootMode(3);

    if (bm != 0) {
        unsigned int mode = bm[1];
        if (mode & 1)
            return 1;
        if (mode & 2)
            return 1;
    }
    if (RegisterLibraryEntries(_exp_eesync) < 0)
        return 1;
    CheckRomVersion();
    RegisterPostBootCallback(PostBootCallback, 2, 0);
    return 0;
}

static int PostBootCallback(void)
{
    sceSifSetSMFlag(0x40000);
    return 0;
}

static void CheckRomVersion(void)
{
    int name[4];
    int i, size;

    for (i = 0; i < 12; i++)
        ((char *)name)[i] = 0x70 - (i + 1) * 4;
    name[3] = 0;
    name[0] ^= 0x5009071E;
    name[1] ^= 0x13110B66;
    name[2] ^= 0x0E05051E;
    i = open((char *)name, 1);
    if (i < 0)
        return;
    size = lseek(i, 0, 2);
    if (close(i) < 0)
        return;
    if (size < 0)
        return;
    if (size == 10033)
        size = 6400;
    else
        size = 256;
    AllocSysMemory(0, size, 0);
}
