#ifndef FFX_U5_H
#define FFX_U5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* ---- SIF RPC (EE side of Sony's sifrpc: c_2FA4A8, c_2FB4C8) ---- */

/* 0x40-byte SIF command packet as used by the RPC layer */
typedef struct SifRpcPkt {
    SifCmdHeader header;
    u32 rec_id;                 /* 0x10 bit 0: in use, bits 16..: table index */
    struct SifRpcPkt *pkt_addr; /* 0x14 */
    s32 rpc_id;                 /* 0x18 */
    SifClientData *client;      /* 0x1C */
    union {                     /* 0x20 */
        struct {
            u32 command;
            s32 send_size;
            void *recv;
            s32 recv_size;
            s32 rmode;
            struct SifServeData *server;
        } call;
        struct {
            u32 command;
            struct SifServeData *server;
            void *buff;
            void *cbuff;
        } bind;
        struct {
            void *src;
            void *dst;
            s32 size;
        } transfer;
    } data;
    u8 pad38[8];
} SifRpcPkt;

struct SifQueueData;
typedef void *(*SifRpcHandler)(u32 fno, void *buff, int size);

typedef struct SifServeData {
    u32 command;                /* 0x00 */
    SifRpcHandler func;         /* 0x04 */
    void *buff;                 /* 0x08 */
    s32 size;                   /* 0x0C */
    SifRpcHandler cfunc;        /* 0x10 */
    void *cbuff;                /* 0x14 */
    s32 csize;                  /* 0x18 */
    SifClientData *client;      /* 0x1C */
    SifRpcPkt *paddr;           /* 0x20 */
    u32 fno;                    /* 0x24 */
    void *recv;                 /* 0x28 */
    s32 rsize;                  /* 0x2C */
    s32 rmode;                  /* 0x30 */
    u32 rid;                    /* 0x34 */
    struct SifServeData *link;  /* 0x38 */
    struct SifServeData *next;  /* 0x3C */
    struct SifQueueData *base;  /* 0x40 */
} SifServeData;

typedef struct SifQueueData {
    s32 key;                    /* 0x00 thread id */
    s32 active;                 /* 0x04 */
    SifServeData *link;         /* 0x08 registered servers */
    SifServeData *start;        /* 0x0C pending requests */
    SifServeData *end;          /* 0x10 */
    struct SifQueueData *next;  /* 0x14 */
} SifQueueData;

typedef struct SifRpcState {
    s32 pid;                    /* 0x00 */
    SifRpcPkt *pkt_table;       /* 0x04 */
    s32 pkt_table_len;          /* 0x08 */
    s32 unused0C;
    s32 unused10;
    SifRpcPkt *rdata_table;     /* 0x14 */
    s32 rdata_table_len;        /* 0x18 */
    SifRpcPkt *client_table;    /* 0x1C */
    s32 client_table_len;       /* 0x20 */
    s32 rdata_table_idx;        /* 0x24 */
    SifQueueData *active_queue; /* 0x28 */
} SifRpcState;

extern SifRpcState g_SifRpcState;

SifRpcPkt *_sceRpcGetPacket(SifRpcState *rd);
void _sceRpcFreePacket(SifRpcPkt *pkt);
SifRpcPkt *_sceRpcGetFPacket(SifRpcState *rd);
SifRpcPkt *_sceRpcGetFPacket2(SifRpcState *rd, int idx);
int sceSifSendCmd(u32 command, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize);
int isceSifSendCmd(u32 command, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize);
void sceSifExitCmd(void);
void sceSifExecRequest(SifServeData *sd);
SifServeData *sceSifGetNextRequest(SifQueueData *qd);

/* file I/O client (c_2FB4C8/c_2FD578) */
enum { FIO_SLOT_COUNT = 32, FIO_SLOT_RESERVED = 0x10000000 };

typedef struct FioSlot {
    s32 fd;
    s32 flags;                  /* reservation bit plus the open flags, zero when free */
    u8 pad08[8];
} FioSlot;
extern FioSlot g_FioSlots[FIO_SLOT_COUNT];
extern int g_SceFsInitFlag;          /* fio RPC bound */
extern u8 g_SifRpcVersionString[4];
extern u8 g_FioVersion[4];
extern u8 *g_SceFsVersionString;
typedef void (*SifFileCallback)(void *arg);

typedef struct FioCallback {
    SifFileCallback func;
    void *arg;
} FioCallback;
extern FioCallback g_FioCallbacks;
int sceFsInit(void);
int func_002EEE88(const void *a, const void *b, int n); /* memcmp; also in t4.h, which needs r4.h */
void _sceFsIobSemaMK(void);

/* ---- memory card client (Sony libmc, c_2DE7C0) ---- */
typedef struct McDescParam {    /* 0x30-byte request for fd based calls */
    s32 fd;                     /* 0x00 */
    s32 port;                   /* 0x04 DEBT(NAME): only rpc 0x15 uses it */
    s32 slot;                   /* 0x08 */
    s32 size;                   /* 0x0C */
    s32 offset;                 /* 0x10 */
    s32 origin;                 /* 0x14 seek origin / unaligned head size */
    u8 *buffer;                 /* 0x18 */
    void *param;                /* 0x1C */
    u8 data[16];                /* 0x20 unaligned head of a write */
} McDescParam;

typedef struct McNameParam {    /* 0x414-byte request for path based calls */
    s32 port;                   /* 0x000 */
    s32 slot;                   /* 0x004 */
    s32 flags;                  /* 0x008 */
    s32 maxent;                 /* 0x00C */
    void *table;                /* 0x010 */
    char name[1024];            /* 0x014 */
} McNameParam;

typedef struct SifReadCompletion {      /* read completion data, filled by the IOP (accessed uncached) */
    s32 size1;                  /* 0x00 */
    s32 size2;                  /* 0x04 */
    u8 *dest1;                  /* 0x08 */
    u8 *dest2;                  /* 0x0C */
    u8 buf1[64];                /* 0x10 */
    u8 buf2[64];                /* 0x50 */
} SifReadCompletion;

extern SifClientData g_McRpcClient;
extern McDescParam g_McDescParam;
extern McNameParam g_McNameParam;
extern SifReadCompletion g_McReadCompletion;
extern s32 g_McRpcResult[];        /* rpc receive buffer */
extern s32 g_SceMcCurrentCmd;          /* last command */
extern s32 g_SceMcSema;          /* client semaphore */
s32 PollSema(s32 sema);    /* PollSema */
void mceIntrReadFixAlign(volatile void *p); /* volatile: SIF RPC end-callback argument */
int scePadSetReqState(int a, int b, int c);
typedef struct U5Blk12 {        /* 12 bytes, byte aligned */
    u8 b[12];
} U5Blk12;

extern McTblGetDir g_McRenameDirEntry;
void mceGetInfoApdx(volatile void *arg); /* volatile: SIF RPC end-callback argument */

/* ---- cdvd callback thread (c_2DF880) ---- */
extern volatile int g_SceCdCallbackFuncCode; /* volatile: copied from g_SceCdFuncCode in the RPC end callback */
extern int g_SceCdCallbackThreadId;
extern int g_SceCdCallbackSema;          /* callback thread semaphore */
extern int D_0078D60C;
extern char g_SceCdCbLoopFmt[];
void ExitDeleteThread(void);
extern char g_McPwdBuf[0x400];  /* dir/table name returned by the IOP (read uncached) */

/* ---- cdvd client (Sony libcdvd, c_2E08F0) ---- */
void _sceCd_cd_callback(volatile void *arg); /* volatile: SIF RPC end-callback argument */
void sceSifAddCmdHandler(u32 cid, SifCmdHandler func, void *data); /* sceSifAddCmdHandler */
void sceSifRemoveCmdHandler(u32 cid);                         /* sceSifRemoveCmdHandler */
void _sceCd_Poff_Intr(void *packet, void *context);
void _Cdvd_cbLoop(void *arg);  /* callback thread entry */
int PowerOffCB(void);
extern int g_SceCdPowerOffHandlerState;
extern int g_SceCdNcmdDiskReadyRecvBuf;
extern char g_SceCdNCmdWaitMsg[];
extern char g_SceCdSCmdWaitMsg[];
void sceCdDelayThread(u16 ms);
extern s32 g_CdCallerThreadId;
extern ThreadParam g_CdCallerThreadParam;
extern ThreadParam g_CdCallbackThreadParam;
extern char g_GpValue[];       /* _gp */
s32 CreateThread(ThreadParam *p);          /* CreateThread */
void StartThread(s32 tid, void *arg);     /* StartThread */
void ChangeThreadPriority(s32 tid, s32 prio);      /* ChangeThreadPriority, also in q0.h */

/* ---- event resource slots (c_298D80) ---- */
void DebugPrintf(char *fmt, ...); /* debug print, also in t6.h */
void opu_et_unit_free_by_id(int id);
int yiGetLoadedMapIndex(void);
int op_et_eff_send_common_signal(int id, int v);
extern int g_OpMapIndexCheckList[0x12];
extern char g_OpEtBindOffFmt[];
extern char g_OpEtBindOffSignalFmt[];
extern char g_OpEtBindSendSignalFmt[];
extern char g_OpEtBindSendCommonSignalFmt[];
extern char g_OpRippleOnMsg[];
extern char g_OpRippleOffMsg[];

/* ---- matrix helpers (c_2D3F30) ---- */
void Math_UnitMatrix(float (*m)[4]);  /* unit matrix */
void Math_TransposeMatrix(float (*m)[4]);
extern u16 g_MathSinQuarterTable[0x2000];      /* quarter sine table */

/* ---- IOP module loader client (c_2FF640) ---- */
extern SifClientData D_795340;  /* symbol name as generated by splat */
typedef struct U5LfBuf {         /* loadfile RPC buffer (0x200 bytes) */
    union {
        s32 i;
        u16 h;
        u8 b;
    } r;                         /* 0x000 result, or the IOP address of a peek/poke */
    s32 w4;                      /* 0x004 module id / access width */
    union {
        char path[0xFC];
        u32 w;
        u16 h;
        u8 b;
    } u;                         /* 0x008 */
    char arg[0xFC];              /* 0x104 */
} U5LfBuf;
extern U5LfBuf g_LoadFileBuf;
extern int D_00568E94;
extern int D_00568E98;
int _lf_bind(void);
int _lf_version(void);
void sceResetttyinit(void);

/* ---- memory card wrappers (c_2D8340) ---- */
extern int g_SndIopErrorMask;          /* card change mask seen last time */
int TkMcSync(int mode, int *command, int *result);
int MenuSave_McSync(int mode, int *command, int *result);
int sceMcGetInfo(int port, int slot, u32 *type, u32 *free, u32 *format);
int sceMcGetDir(int port, int slot, const char *name, int flags, int maxent, McTblGetDir *table);
int sceMcSetFileInfo(int port, int slot, const char *name, McTblGetDir *info, u32 flags);

void sceSifRegisterRpc(SifServeData *server, u32 command,
    SifRpcHandler func, void *buffer,
    SifRpcHandler cfunc, void *cbuffer, SifQueueData *queue);

#endif /* FFX_U5_H */
