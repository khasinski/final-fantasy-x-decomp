/* LOADFILE (IOPRP234.IMG) - Sony SDK "LoadModuleByEE" 2.1 */
#ifndef LOADFILE_H
#define LOADFILE_H

#define NULL ((void *)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 attr;
    u32 option;
    void *thread;
    u32 stacksize;
    u32 priority;
} iop_thread_t;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

/* opaque here; the sizes are those of the SIFCMD structures */
typedef struct {
    int data[6];
} SifRpcDataQueue_t;

typedef struct {
    int data[17];
} SifRpcServerData_t;

typedef void *(*SifRpcFunc_t)(int fno, void *buffer, int length);

/* loadelf.c */
int loadelf_load(char *path, int epc, char *secname, int *result_epc, int *result_gp);
int loadelf_load_kelf(char *path, int epc, char *secname, int *result_epc, int *result_gp);

/* heap.c */
void *heap_create(int unused, u32 size);
void *heap_alloc(u32 size);
void heap_free(void *ptr);

/* imports */
extern void *AllocSysMemory(int, int, void *);  /* sysmem 4 */
extern int FreeSysMemory(void *);               /* sysmem 5 */
extern void FlushDcache(void);                  /* loadcore 5 */
extern int *QueryBootMode(int);                 /* loadcore 12 */
extern int CpuDisableIntr(void);                /* intrman 8 */
extern int CpuEnableIntr(void);                 /* intrman 9 */
extern int CpuSuspendIntr(int *);               /* intrman 17 */
extern int CpuResumeIntr(int);                  /* intrman 18 */
extern void *memcpy(void *, const void *, u32); /* sysclib 12 */
extern int strcmp(const char *, const char *);  /* sysclib 22 */
extern int printf(const char *, ...);           /* stdio 4 */
extern int open(const char *, int, ...);        /* ioman 4 */
extern int close(int);                          /* ioman 5 */
extern int read(int, void *, int);              /* ioman 6 */
extern int lseek(int, int, int);                /* ioman 8 */
extern u32 sceSifSetDma(SifDmaTransfer_t *, int); /* sifman 7 */
extern int sceSifDmaStat(u32);                  /* sifman 8 */
extern void sceSifInitRpc(int);                 /* sifcmd 14 */
extern void sceSifRegisterRpc(SifRpcServerData_t *, int, SifRpcFunc_t, void *, SifRpcFunc_t, void *,
                              SifRpcDataQueue_t *); /* sifcmd 17 */
extern void sceSifSetRpcQueue(SifRpcDataQueue_t *, int); /* sifcmd 19 */
extern void sceSifRpcLoop(SifRpcDataQueue_t *); /* sifcmd 22 */
extern int LoadStartModule(const char *, int, const char *, int *);           /* modload 7 */
extern int StartModule(int, const char *, int, const char *, int *);         /* modload 8 */
extern int LoadModuleBuffer(void *);                                         /* modload 10 */
extern int LoadStartKelfModule(const char *, int, const char *, int *);      /* modload 11 */
extern void GetLoadfileCallbacks(void *, void *);                            /* modload 14 */
extern int IsIllegalBootDevice(const char *);                                /* modload 15 */
extern int StopModule(int, int, const char *, int *);                        /* modload 20 */
extern int UnloadModule(int);                                                /* modload 21 */
extern int SearchModuleByName(const char *);                                 /* modload 22 */
extern int SearchModuleByAddress(void *);                                    /* modload 23 */
extern int CreateThread(iop_thread_t *);        /* thbase 4 */
extern int StartThread(int, void *);            /* thbase 6 */
extern int GetThreadId(void);                   /* thbase 20 */

#endif
