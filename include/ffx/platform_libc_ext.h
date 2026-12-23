#ifndef FFX_V7_H
#define FFX_V7_H

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "ffx/platform_cd.h"

/* ---- VU0 micro memory / VIF0 helpers (c_2DB640, c_2DC650) ---- */

/* VIF0 registers, accessed as volatile hardware registers (cf. sceDevVif0Continue) */
#define V7_VIF0_FBRST (*(volatile u32 *)0x10003810) /* volatile: VIF0_FBRST (HW MMIO) */
#define V7_VIF0_ERR (*(volatile u32 *)0x10003820) /* volatile: VIF0_ERR (HW MMIO) */

/* one VU0 data-memory qword as read back by sceVu0MemReadQ */
typedef union V7VuQword {
    u64 d[2];
    u16 h[8];
} V7VuQword;

V7VuQword sceVu0MemReadQ(u16 addr);

/* ---- libdma (c_2DB640) ---- */

/* DMAC control registers (hardware, volatile). The final D_STAT mask store of sceDmaReset
   is a plain store (it sits in a jal delay slot, which gcc never fills with a volatile access) */
#define V7_D_CTRL (*(volatile u32 *)0x1000E000) /* volatile: DMA D_CTRL (HW MMIO) */
#define V7_D_STAT (*(volatile u32 *)0x1000E010) /* volatile: DMA D_STAT (HW MMIO) */
#define V7_D_STAT_W (*(u32 *)0x1000E010) /* DEBT(FAKE): non-volatile alias of D_STAT */

extern DmaChannel *g_SceDmaChannelTable[10]; /* channel register blocks */
extern int g_SceDmaChannelEnableTable[10]; /* nonzero: channel present */
int sceDmaPutEnv(void *env);

/* libgcc soft-double helpers (dpmul = __muldf3, dpsub = __subdf3, dpcmp = __cmpdf2, ...) */
unsigned long func_003003B0(double a); /* __fixunsdfdi */
double dpmul(double a, double b);

int sceTtyInit(void);
int sceTtyRead(void *buf, int n);
int sceTtyWrite(const void *buf, int n);

/* DEBT(NAME): small character queue fed by iRotateThreadReadyQueue */
typedef struct V7CharQ {
    int w0;
    int count;
    struct {
        u8 flag;
        u8 c;
    } ent[512];
} V7CharQ;
extern int g_KernelThreadRequestThreadId;
extern V7CharQ g_KernelThreadRequestQueue;
extern int g_KernelThreadRequestSema; /* semaphore */

int DisableDmac(int irq);
int RemoveDmacHandler(int irq, int id);
extern int g_SifDmacHandlerId;
extern int g_SceSifCmdInitFlag;
int func_002F9EE0(const char *fmt, va_list ap);
extern void (*g_SceTtyPutcharFunc)(int c);
void deci2Putchar(int c);
extern int g_SceLoadFileBindState;
extern int D_795368;
int _sceSifSendCmd(u32 command, int flags, void *packet, int packetSize, void *source, u32 iopAddress, int dataSize);

int strncmp(const char *a, const char *b, unsigned n);

int isatty(int fd); /* isatty */
struct V7Stat;

/* newlib struct stat as filled by fstat */
typedef struct V7Stat {
    u16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u8 pad08[0x10 - 0x08];
    long st_size;
    u8 pad18[0x48 - 0x18];
    u64 field48; /* cleared by the console fstat stub */
    u8 pad50[0x70 - 0x50]; /* DEBT(PADDING): size from the frames of __smakebuf/fseek */
} V7Stat;

void *memmove(void *dst, const void *src, int n); /* memmove */

#endif
