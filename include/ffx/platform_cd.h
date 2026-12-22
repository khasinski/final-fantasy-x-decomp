#ifndef FFX_R7_H
#define FFX_R7_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/platform_sound_ext.h"

/* VIF0 registers (0x10003800 block) */
#define VIF0_FBRST (*(u32 *)0x10003810)
#define VIF0_ERR (*(u32 *)0x10003820)

void SqsStraightStreamingDataSend(int a0, int a1, int a2, int a3);
void func_00253628(int a, int b);
void SqsShoutStreamingDataSend(int a, int b);
extern s32 D_00791600;
void func_002E9B68(void);

extern char D_00578D68[];
extern W11Ring D_00791E80;
typedef struct R7Pair { int w0; int w4; } R7Pair;
extern SifCmdSlot *D_007923A4;
extern SifCmdSlot *D_007923AC;

int _puts_r(W11Reent *r, const char *s);
char *strtok_r(char *s, const char *delim, char **lasts); /* strtok_r */
u32 *_localeconv_r(W11Reent *r);
u32 sceSifGetReg(u32 reg);
void supplement_crt0(void);
void InitAlarm(void);
int func_002F9240(void);
int _open_r(W11Reent *ptr, const char *path, int flags, int mode); /* _open_r */
W11File *_fopen_r(W11Reent *r, const char *file, const char *mode); /* _fopen_r */
void func_002E9B10(void);
void func_001000B8(int a);

extern u8 D_005780C9[]; /* ctype table (bit0 upper, bit1 lower) */
void op_oef2_tex_clut_cue_trans(int a);

double _strtod_r(W11Reent *r, const char *s, char **end);
char *_setlocale_r(W11Reent *r, int category, const char *locale);
long _strtol_r(W11Reent *r, const char *s, char **end, int base);
unsigned long _strtoul_r(W11Reent *rptr, const char *nptr, char **endptr, int base);

/* variadic argument pointer of the EE gcc: first anonymous argument = register save area just below next_arg;
   nreg = number of argument registers (8) minus named parameters */
#define R7_VA_START(ap, last, nreg) ((ap) = (void *)((char *)__builtin_next_arg(last) - (nreg) * 8))

typedef struct R7Blk20 { int w[5]; } R7Blk20;
extern R7Blk20 D_005662E8;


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
extern int D_005663D0;
extern char D_00576DA0[];
extern char D_00576DB0[];
extern char D_00576DD0[];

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
extern int D_005663F4;
extern volatile int D_00566414; /* volatile: set by the cdvd RPC end callback _sceCd_cd_callback (SIF interrupt context) */
extern int g_SceCdBusyFlag;
extern int g_SceCdNCmdSema;
extern int D_00567580;
extern int D_005674C0[];
extern SifClientData g_SceCdNCmdClient;
extern char D_00576D78[];
extern char D_00576D90[];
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
void op_rt_m_yxz(void *a, void *b, void *c, void *d);
void op_rt_m_yzx(void *a, void *b, void *c, void *d);
void op_rt_m_zxy(void *a, void *b, void *c, void *d);


void func_002E06A8(void);
long _read_r(W11Reent *ptr, int fd, void *buf, int n);
extern SifClientData g_PadRpcClients[2];


float func_002E6888(float x, float y); /* fdlibm __kernel_cosf (kf_cos.c) */
float func_002E7330(float x, float y, int iy); /* fdlibm __kernel_sinf (kf_sin.c) */
int func_002E53E0(float x, float *y); /* fdlibm __ieee754_rem_pio2f (ef_rem_pio2.c) */

int func_002E69E0(float *x, float *y, int e0, int nx, int prec, const int *ipio2); /* fdlibm __kernel_rem_pio2f (kf_rem_pio2.c) */
extern int D_005777F8[]; /* npio2_hw */
extern int D_005774E0[]; /* two_over_pi */

extern double D_005778E0; /* __kernel_cos C6 */
extern double D_005778E8; /* C5 */
extern double D_005778F0; /* C4 */
extern double D_005778F8; /* C3 */
extern double D_00577900; /* C2 */
extern double D_00577908; /* C1 */

float floorf(float x); /* newlib libm floorf (sf_floor.c) */
float scalbnf(float x, int n); /* newlib libm scalbnf (sf_scalbn.c) */
extern int D_00577A10[]; /* init_jk */
extern float D_00577A20[]; /* PIo2 */

extern float D_00577A88[]; /* __kernel_tanf T[13] */

extern float D_00577BD0[]; /* atanf: atanhi[4] */
extern float D_00577BE0[]; /* atanlo[4] */
extern float D_00577BF0[]; /* aT[11] */

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_EIntr_INT ((int (*)(void))EIntr)

/* DEBT(TYPE): soft-double libcall takes raw double bits in general-purpose argument registers. */
#define CALL_func_002EC198_BITS ((int (*)(s64, s64))func_002EC198)

#endif
