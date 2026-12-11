/* SIFCMD (IOPRP234.IMG) - Sony SDK "IOP_SIF_rpc_interface" 2.7 */
#ifndef SIFCMD_H
#define SIFCMD_H

#define NULL ((void *)0)

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    int cid;
    u32 opt;
} SifCmdHeader_t;

typedef void (*SifCmdHandler_t)(void *pkt, void *harg);

typedef struct {
    SifCmdHandler_t handler;
    void *harg;
} SifCmdHandlerData_t;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

#define SIF_CMD_ID_SYSTEM 0x80000000
#define SIF_CMD_CHANGE_SADDR (SIF_CMD_ID_SYSTEM | 0)
#define SIF_CMD_SET_SREG (SIF_CMD_ID_SYSTEM | 1)
#define SIF_CMD_INIT_CMD (SIF_CMD_ID_SYSTEM | 2)
#define SIF_CMD_RPC_END (SIF_CMD_ID_SYSTEM | 8)
#define SIF_CMD_RPC_BIND (SIF_CMD_ID_SYSTEM | 9)
#define SIF_CMD_RPC_CALL (SIF_CMD_ID_SYSTEM | 10)
#define SIF_CMD_RPC_RDATA (SIF_CMD_ID_SYSTEM | 12)

/* sifcmd.c */
int sceSifGetSreg(int index);
int sceSifSetSreg(int index, int value);
void sceSifInitCmd(void);
void sceSifExitCmd(void);
SifCmdHandlerData_t *sceSifSetCmdBuffer(SifCmdHandlerData_t *buf, int len);
SifCmdHandlerData_t *sceSifSetSysCmdBuffer(SifCmdHandlerData_t *buf, int len);
void sceSifAddCmdHandler(int cid, SifCmdHandler_t handler, void *harg);
void sceSifRemoveCmdHandler(int cid);
u32 sceSifSendCmd(int cid, void *pkt, int pktlen, void *src, void *dest, int size);
u32 sceSifSendCmdIntr(int cid, void *pkt, int pktlen, void *src, void *dest, int size, void (*cb)(void *), void *cbarg);
u32 isceSifSendCmd(int cid, void *pkt, int pktlen, void *src, void *dest, int size);
u32 isceSifSendCmdIntr(int cid, void *pkt, int pktlen, void *src, void *dest, int size, void (*cb)(void *), void *cbarg);
void sceSifSetSif1CB(void (*func)(void *), void *arg);
void sceSifClearSif1CB(void);

extern char _exp_sifcmd[];

/* imports */
extern int RegisterLibraryEntries(void *);                        /* loadcore 6 */
extern int *QueryBootMode(int);                                   /* loadcore 12 */
extern int RegisterIntrHandler(int, int, int (*)(void *), void *); /* intrman 4 */
extern int ReleaseIntrHandler(int);                               /* intrman 5 */
extern int EnableIntr(int);                                       /* intrman 6 */
extern int DisableIntr(int, int *);                               /* intrman 7 */
extern int CpuSuspendIntr(int *);                                 /* intrman 17 */
extern int CpuResumeIntr(int);                                    /* intrman 18 */
extern int printf(const char *, ...);                             /* stdio 4 */
extern void sceSifDeinit(void);                                   /* sifman 2 */
extern void sceSifInit(void);                                     /* sifman 5 */
extern void sceSifSetDChain(void);                                /* sifman 6 */
extern u32 sceSifSetDma(SifDmaTransfer_t *, int);                 /* sifman 7 */
extern void sceSifSetMSFlag(u32);                                 /* sifman 22 */
extern void sceSifSetSMFlag(u32);                                 /* sifman 24 */
extern void sceSifSetSubAddr(void *);                             /* sifman 27 */
extern int sceSifCheckInit(void);                                 /* sifman 29 */
extern u32 sceSifSetDmaIntr(SifDmaTransfer_t *, int, void (*)(void *), void *); /* sifman 32 */
extern int SleepThread(void);                                     /* thbase 24 */
extern int iWakeupThread(int);                                    /* thbase 26 */
extern int GetSystemStatusFlag(void);                             /* thbase 41 */
extern int CreateEventFlag(iop_event_t *);                        /* thevent 4 */
extern int iSetEventFlag(int, u32);                               /* thevent 7 */
extern int ClearEventFlag(int, u32);                              /* thevent 8 */
extern int WaitEventFlag(int, u32, int, u32 *);                   /* thevent 10 */

#endif
