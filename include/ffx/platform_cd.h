#ifndef FFX_R7_H
#define FFX_R7_H

#include "ffx/varargs.h"
#include "common.h"
#include "ffx/types.h"
#include "ffx/platform_sound_ext.h"

/* VIF0 registers (0x10003800 block) */
#define VIF0_FBRST (*(u32 *)0x10003810)
#define VIF0_ERR (*(u32 *)0x10003820)

void SqsStraightStreamingDataSend(sptr a0, sptr a1, sptr a2, int a3);
void SqsBattleStreamingDataSend(sptr a, sptr b);
void SqsShoutStreamingDataSend(sptr a, int b);
extern s32 g_GccMainInitialized;
void __do_global_ctors(void);

extern char g_SifLoadElfAllSectionName[];
extern W11Ring g_TtyQueue;
typedef struct R7Pair { int w0; int w4; } R7Pair;
extern SifCmdSlot *g_SifCmdStateSysTable;
extern SifCmdSlot *g_SifCmdStateUserTable;

u32 sceSifGetReg(u32 reg);
void supplement_crt0(void);
void InitAlarm(void);
int func_002F9240(void);
void __do_global_dtors(void);
void func_001000B8(int a);

/* variadic argument pointer of the EE gcc: first anonymous argument = register save area just below next_arg;
   nreg = number of argument registers (8) minus named parameters */
#define R7_VA_START(ap, last, nreg) VA_START_SLOTS(ap, last, nreg)

typedef struct R7Blk20 { int w[5]; } R7Blk20;
extern R7Blk20 g_SceDmaEnv;

/* DMAC registers: global enable (read) / write ports and SPR channels */
#define DMAC_ENABLER (*(volatile u32 *)0x1000F520) /* volatile: DMA D_ENABLER (HW MMIO) */
#define DMAC_ENABLEW (*(volatile u32 *)0x1000F590) /* volatile: DMA D_ENABLEW (HW MMIO) */
#define D8_CHCR (*(volatile u32 *)0x1000B000) /* volatile: DMA D3_CHCR (fromIPU) (HW MMIO) */
#define D9_CHCR (*(volatile u32 *)0x1000B400) /* volatile: DMA D4_CHCR (toIPU) (HW MMIO) */

#define UNCACHED(p) ((void *)((u32)(p) | 0x20000000))

/* IOP RPC client (libcdvd): sceSifCallRpc and helpers */
void sceSifWriteBackDCache(void *addr, int size);
int _sceCd_scmd_prechk(int cmd);
int DIntr(void); /* DEBT(TYPE): DI wrapper, returns the old status */
void EIntr(void);
extern int g_SceCdSCmdRecvBuf[];
extern SifClientData g_SceCdSCmdClient;
extern int g_SceCdMmodeSendBuf;
extern int g_SceCdSCmdSema;
extern int g_SceCdDebugLevel;
extern char g_SceCdStatusCalledMsg[];
extern char g_SceCdReadClockCall1Msg[];
extern char g_SceCdReadClockCall2Msg[];

int scePrintf(const char *fmt, ...);

/* libcdvd read request (sent with sceSifCallRpc, 0x18 bytes) */
typedef struct R7CdMode {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
} R7CdMode;

typedef struct R7CdRead {
    int lbn;
    int sectors;
    void *buf;
    R7CdMode mode;
    u8 pad0F;
    void *p10;
    void *p14;
} R7CdRead;

extern R7CdRead g_SceCdReadRequest;
extern int g_SceCdReadModeFlags;
extern volatile int g_SceCdFuncCode; /* volatile: set by the cdvd RPC end callback _sceCd_cd_callback (SIF interrupt context) */
extern int g_SceCdBusyFlag;
extern int g_SceCdNCmdSema;
extern int g_SceCdCurReadPos;
extern int g_SceCdReadCompletion[];
extern SifClientData g_SceCdNCmdClient;
extern char g_SceCdReadCallMsg[];
extern char g_SceCdReadEndMsg[];
int sceCdNcmdDiskReady(void);
int _sceCd_ncmd_prechk(int a);
void _sceCd_cd_read_intr(volatile void *data); /* volatile: SIF RPC end-callback argument */

extern int g_SceFsIobSema;
extern int g_SceFsSemaSlotsSema;

/* DEBT(NAME): thread argument of TkBGThreadEntry */
typedef struct R7Thr {
    u8 pad00[0x20];
    int idx;
} R7Thr;

void op_rt_m(void *a, void *b, void *c, void *d);
void op_rt_m_xyz(void *a, void *b, void *c, void *d);
void op_rt_m_xzy(void *a, void *b, void *c, void *d);
void op_rt_m_yzx(void *a, void *b, void *c, void *d);
void op_rt_m_zxy(void *a, void *b, void *c, void *d);

void func_002E06A8(void);
extern SifClientData g_PadRpcClients[2];

float floorf(float x); /* newlib libm floorf (sf_floor.c) */

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_EIntr_INT EE_PROTO(int (*)(void), EIntr)

#endif
