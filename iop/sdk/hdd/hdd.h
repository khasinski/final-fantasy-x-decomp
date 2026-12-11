/* HDD.IRX - Sony SDK "hdd" 1.4: the APA partition manager on top of atad. */
#ifndef HDD_H
#define HDD_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

#define NULL ((void *)0)

#define ENOENT 2
#define EIO 5
#define ENXIO 6
#define ENOMEM 12
#define EACCES 13
#define EBUSY 16
#define ENODEV 19
#define ENOTDIR 20
#define EINVAL 22
#define EMFILE 24
#define EFBIG 27
#define ENOSPC 28

#define O_WRONLY 0x0002
#define O_DIROPEN 0x0008
#define O_CREAT 0x0200

#define APA_MAGIC 0x00415041 /* "APA\0" */
#define APA_MODVER 0x0104
#define APA_IDMAX 32
#define APA_PASSMAX 8
#define APA_MAXSUB 64
#define APA_FLAG_SUB 0x0001
#define APA_TYPE_MBR 0x0001
#define APA_TYPE_PFS 0x0100
#define APA_SECTOR_PART_ERROR 6
#define APA_SECTOR_SECTOR_ERROR 7
#define APA_SECTOR_LOG 8
#define APA_CACHE_DIRTY 0x0001

/* The original copies ids and passwords as word aligned blocks, so they are word aligned objects. */
typedef union {
    char str[APA_IDMAX];
    u32 w[APA_IDMAX / 4];
} apa_id_t;

typedef union {
    u8 str[APA_PASSMAX];
    u32 w[APA_PASSMAX / 4];
} apa_pass_t;

typedef struct {
    u8 unused;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} ps2time_t;

/* Timestamps are copied as two words as well. */
typedef union {
    ps2time_t t;
    u32 w[2];
} apa_time_t;

typedef struct {
    u32 start;
    u32 length;
} apa_sub_t;

typedef struct {
    u32 checksum;
    u32 magic;
    u32 next;
    u32 prev;
    apa_id_t id;
    apa_pass_t rpwd;
    apa_pass_t fpwd;
    u32 start;
    u32 length;
    u16 type;
    u16 flags;
    u32 nsub;
    apa_time_t created;
    u32 main;
    u32 number;
    u32 modver;
    u32 pad1[7];
    char pad2[128];
    struct {
        char magic[32];
        u32 version;
        u32 nsector;
        apa_time_t created;
        u32 osdStart;
        u32 osdSize;
        char pad3[200];
    } mbr;
    apa_sub_t subs[APA_MAXSUB];
} apa_header_t;

typedef struct apa_cache {
    struct apa_cache *next;
    struct apa_cache *tail;
    u16 flags;
    u16 nused;
    int device;
    u32 sector;
    apa_header_t *header;
} apa_cache_t;

typedef struct {
    apa_id_t id;
    apa_pass_t fpwd;
    apa_pass_t rpwd;
    u32 size;
    u16 type;
    u16 flags;
    u32 main;
    u32 number;
    u8 reserved[120];
} apa_params_t;

typedef struct {
    u32 totalLBA;
    u32 partitionMaxSize;
    int format;
    int status;
} hdd_device_t;

typedef struct {
    int mode;
    int unit;
    struct iop_device *device;
    void *privdata;
} iop_file_t;

typedef struct iop_device {
    const char *name;
    u32 type;
    u32 version;
    const char *desc;
    void *ops;
} iop_device_t;

typedef struct {
    u32 mode;
    u32 attr;
    u32 size;
    apa_time_t ctime;
    apa_time_t atime;
    apa_time_t mtime;
    u32 hisize;
    u32 private_0;
    u32 private_1;
    u32 private_2;
    u32 private_3;
    u32 private_4;
    u32 private_5;
} iox_stat_t;

typedef struct {
    iox_stat_t stat;
    char name[256];
    u32 unknown;
} iox_dirent_t;

typedef struct {
    u32 attr;
    u32 option;
    int initial;
    int max;
} iop_sema_t;

typedef struct {
    int exists;
    int has_packet;
    u32 total_sectors;
    u32 security_status;
} ata_devinfo_t;

typedef struct {
    apa_cache_t *next;
    apa_cache_t *tail;
} apa_list_t;

/* imports */
extern int printf(const char *, ...);                        /* stdio 4 */
extern int memcmp(const void *, const void *, long);         /* sysclib 11 */
extern void *memcpy(void *, const void *, long);             /* sysclib 12 */
extern void *memset(void *, int, long);                      /* sysclib 14 */
extern char *strchr(const char *, int);                      /* sysclib 21 */
extern int strcmp(const char *, const char *);               /* sysclib 22 */
extern char *strcpy(char *, const char *);                   /* sysclib 23 */
extern unsigned int strlen(const char *);                    /* sysclib 27 */
extern int strncmp(const char *, const char *, long);        /* sysclib 29 */
extern char *strncpy(char *, const char *, long);            /* sysclib 30 */
extern char *strrchr(const char *, int);                     /* sysclib 32 */
extern long strtol(const char *, char **, int);              /* sysclib 36 */
extern int CreateSema(iop_sema_t *);                         /* thsemap 4 */
extern int DeleteSema(int);                                  /* thsemap 5 */
extern int SignalSema(int);                                  /* thsemap 6 */
extern int WaitSema(int);                                    /* thsemap 8 */
extern int CpuDisableIntr(void);                             /* intrman 8 */
extern int CpuEnableIntr(void);                              /* intrman 9 */
extern void *AllocSysMemory(int, int, void *);               /* sysmem 4 */
extern int AddDrv(iop_device_t *);                           /* ioman 20 */
extern int DelDrv(const char *);                             /* ioman 21 */
extern int sceCdRI(u8 *, u32 *);                             /* cdvdman 22 */
extern int sceCdReadClock(u8 *);                             /* cdvdman 24 */
extern void dev9Shutdown(void);                              /* dev9 6 */
extern ata_devinfo_t *ata_get_devinfo(int);                  /* atad 4 */
extern int ata_io_start(void *, u32, u16, u16, u16, u16, u16, u16, u16); /* atad 6 */
extern int ata_io_finish(void);                              /* atad 7 */
extern int ata_device_sector_io(int, void *, u32, u32, int); /* atad 9 */
extern int ata_device_sce_sec_unlock(int, void *);           /* atad 11 */
extern int ata_device_idle(int, int);                        /* atad 13 */
extern int ata_device_smart_return_status(int);              /* atad 15 */

/* Every sector transfer of the module goes through this. */
static inline int fioSectorIo(int device, void *buf, u32 lba, u32 nsectors, int mode)
{
    return ata_device_sector_io(device, buf, lba, nsectors, mode) ? -EIO : 0;
}

/* list.c */
extern void apaLinkCache(apa_cache_t *, apa_cache_t *);
extern apa_cache_t *apaUnlinkCache(apa_cache_t *);

/* cache.c */
extern void apaCacheFlushDirty(apa_cache_t *);
extern void apaCacheFlushAllDirty(int);
extern apa_cache_t *apaCacheGetHeader(int, u32, int, int *);
extern void apaCacheFree(apa_cache_t *);
extern apa_cache_t *apaCacheAlloc(void);
extern int apaCacheInit(u32);

/* password.c */
extern void apaEncrypt(u64, u64 *, u64);

/* journal.c */
extern int apaJournalFlush(int);
extern int apaJournalReset(int);
extern int apaJournalWrite(apa_cache_t *);
extern int apaJournalRestore(int);

/* apa.c */
extern apa_cache_t *apaFillHeader(int, u32, u32, u32, u32);
extern void apaMakeEmpty(apa_cache_t *);
extern int apaDelete(apa_cache_t *);

/* misc.c */
extern int apaGetTime(ps2time_t *);
extern int apaPassUnlock(int);
extern int apaFlushCache(int);
extern int apaSmartSaveAttr(int);
extern void *apaAllocMem(int);
extern u32 apaCheckSum(apa_header_t *);
extern int apaReadHeader(int, apa_header_t *, u32);
extern int apaWriteHeader(int, apa_header_t *, u32);
extern int apaGetFormat(int, int *);
extern void apaSetPartErrorSector(int, void *, u32, u32);
extern u32 apaGetPartitionMax(u32);

/* free.c */
extern apa_cache_t *apaGetNextHeader(apa_cache_t *, int *);
extern int apaGetFreeSectors(int, u32 *, hdd_device_t *);

#endif
