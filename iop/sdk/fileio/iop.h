/* Declarations shared by the FILEIO units: IOP kernel imports and their parameter blocks. */
#ifndef FILEIO_IOP_H
#define FILEIO_IOP_H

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
    u32 attr;
    u32 option;
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    int waitType;
    int waitId;
    int wakeupCount;
    long *regContext;
    u32 reserved[4];
} iop_thread_info_t;

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

typedef struct {
    u32 attr;
    u32 option;
} iop_mbx_t;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

typedef struct {
    u32 w[4];
} SifCmdHeader_t;

typedef struct {
    u32 w[8];
} SifRpcReceiveData_t;

typedef struct {
    u32 w[6];
} SifRpcDataQueue_t;

typedef struct {
    u32 w[18];
} SifRpcServerData_t;

extern void *AllocSysMemory(int, int, void *);                     /* sysmem 4 */
extern int FreeSysMemory(void *);                                  /* sysmem 5 */
extern int Kprintf(const char *, ...);                             /* sysmem 14 */
extern u16 *QueryBootMode(int);                                    /* loadcore 12 */
extern int CpuSuspendIntr(int *);                                  /* intrman 17 */
extern int CpuResumeIntr(int);                                     /* intrman 18 */
extern void sceSifInit(void);                                      /* sifman 5 */
extern int sceSifSetDma(SifDmaTransfer_t *, int);                  /* sifman 7 */
extern int sceSifDmaStat(int);                                     /* sifman 8 */
extern int sceSifCheckInit(void);                                  /* sifman 29 */
extern int CreateThread(iop_thread_t *);                           /* thbase 4 */
extern int DeleteThread(int);                                      /* thbase 5 */
extern int StartThread(int, void *);                               /* thbase 6 */
extern int ExitThread(void);                                       /* thbase 8 */
extern int GetThreadId(void);                                      /* thbase 20 */
extern int ReferThreadStatus(int, iop_thread_info_t *);            /* thbase 22 */
extern int DelayThread(int);                                       /* thbase 33 */
extern int CreateEventFlag(iop_event_t *);                         /* thevent 4 */
extern int SetEventFlag(int, u32);                                 /* thevent 6 */
extern int ClearEventFlag(int, u32);                               /* thevent 8 */
extern int WaitEventFlag(int, u32, int, u32 *);                    /* thevent 10 */
extern int CreateMbx(iop_mbx_t *);                                 /* thmsgbx 4 */
extern int DeleteMbx(int);                                         /* thmsgbx 5 */
extern int SendMbx(int, void *);                                   /* thmsgbx 6 */
extern int ReceiveMbx(void **, int);                               /* thmsgbx 8 */
extern int sceSifSendCmd(u32, void *, int, void *, void *, int);   /* sifcmd 12 */
extern void sceSifInitRpc(int);                                    /* sifcmd 14 */
extern void sceSifRegisterRpc(SifRpcServerData_t *, u32, void *(*)(u32, void *, int), void *,
                              void *(*)(u32, void *, int), void *, SifRpcDataQueue_t *); /* sifcmd 17 */
extern void sceSifSetRpcQueue(SifRpcDataQueue_t *, int);           /* sifcmd 19 */
extern void sceSifRpcLoop(SifRpcDataQueue_t *);                    /* sifcmd 22 */
extern int sceSifGetOtherData(SifRpcReceiveData_t *, void *, void *, int, int); /* sifcmd 23 */
extern int printf(const char *, ...);                              /* stdio 4 */
extern void *memcpy(void *, const void *, unsigned int);           /* sysclib 12 */

extern int open(const char *, int, ...);                           /* ioman 4 */
extern int close(int);                                             /* ioman 5 */
extern int read(int, void *, int);                                 /* ioman 6 */
extern int write(int, void *, int);                                /* ioman 7 */
extern int lseek(int, int, int);                                   /* ioman 8 */
extern int ioctl(int, int, void *);                                /* ioman 9 */
extern int remove(const char *);                                   /* ioman 10 */
extern int mkdir(const char *, int);                               /* ioman 11 */
extern int rmdir(const char *);                                    /* ioman 12 */
extern int dopen(const char *);                                    /* ioman 13 */
extern int dclose(int);                                            /* ioman 14 */
extern int dread(int, void *);                                     /* ioman 15 */
extern int getstat(const char *, void *);                          /* ioman 16 */
extern int chstat(const char *, void *, u32);                      /* ioman 17 */
extern int format(const char *, const char *, void *, int);        /* ioman 18 */
extern int AddDrv(void *);                                         /* ioman 20 */
extern int DelDrv(const char *);                                   /* ioman 21 */
extern int rename(const char *, const char *);                     /* ioman 25 */
extern int chdir(const char *);                                    /* ioman 26 */
extern int sync(const char *, int);                                /* ioman 27 */
extern int mount(const char *, const char *, int, void *, int);    /* ioman 28 */
extern int umount(const char *);                                   /* ioman 29 */
extern long long lseek64(int, long long, int);                     /* ioman 30 */
extern int devctl(const char *, int, void *, u32, void *, u32);    /* ioman 31 */
extern int symlink(const char *, const char *);                    /* ioman 32 */
extern int readlink(const char *, char *, u32);                    /* ioman 33 */
extern int ioctl2(int, int, void *, u32, void *, u32);             /* ioman 34 */

#endif
