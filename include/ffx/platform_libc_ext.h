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

/* ---- newlib libc ---- */
struct V7Uio;
struct W11Glue;
void *_malloc_r(W11Reent *ptr, int size); /* _malloc_r */
int func_002F0108(void *cookie, char *buf, int n); /* __sread */
int func_002F0170(void *cookie, const char *buf, int n); /* __swrite */
long func_002F01F0(void *cookie, long off, int whence); /* __sseek */
int func_002F5E90(W11File *fp, struct V7Uio *uio); /* __sfvwrite */
int _vfprintf_r(W11Reent *ptr, W11File *fp, const char *fmt, void *ap); /* _vfprintf_r */
int func_002F3A70(W11File *fp, const char *fmt, void *ap); /* __svfscanf */
int func_002F0078(void *cookie, char *buf, int n); /* eofread */
extern char g_LibcPutsNewlineStr[]; /* "\n" */
extern double g_LibcPow10Tens[]; /* mprec tens[] */
int _lseek_r(W11Reent *ptr, int fd, long off, int whence); /* _lseek_r */
long _write_r(W11Reent *ptr, int fd, const void *buf, int n); /* _write_r */
/* libgcc soft-double helpers (__muldf3, __subdf3 = func_002EBC08, __cmpdf2 = func_002EC198, ...)
   are called by address: the link has no libgcc symbol names, so a double operation that the
   original compiled to a libcall is written as that call */
unsigned long func_003003B0(double a); /* __fixunsdfdi */
double func_002EBC70(double a, double b); /* __muldf3 (also in u4.h) */

void func_002ED500(W11Reent *ptr); /* __sinit */
extern char g_LibcLocaleNameC[]; /* "C" */
extern char g_LibcLocaleNameEmpty[]; /* "" */
int sceTtyInit(void);
int sceTtyRead(void *buf, int n);
int sceTtyWrite(const void *buf, int n);

/* What the interrupt versions of WakeupThread, RotateThreadReadyQueue and SuspendThread leave to the request thread. */
typedef struct KernelThreadRequestQueue {
    int read, write; /* indices of the next request */
    struct {
        u8 kind;     /* 0 wakeup, 1 rotate, 2 suspend */
        u8 arg;      /* thread id, for rotate the priority */
    } requests[512];
} KernelThreadRequestQueue;
extern int g_KernelThreadRequestThreadId;
extern KernelThreadRequestQueue g_KernelThreadRequestQueue;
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

void *_calloc_r(W11Reent *ptr, int n, int size); /* _calloc_r */
/* ctype tolower() as inlined by newlib (bit 0 of the ctype table = upper case) */
static inline int v7_tolower(int c)
{
    return (g_LibcCtypeByChar[c] & 1) ? c - 'A' + 'a' : c;
}

void func_002ED338(W11File *ptr, int flags, int file, W11Reent *data); /* std() */

double _b2d(W11Bigint *a, int *e); /* b2d */
W11File *func_002ED400(W11Reent *ptr); /* __sfp */
struct W11Glue *func_002ED390(W11Reent *d, int n); /* __sfmoreglue */
int fseek(W11File *fp, long off, int whence); /* fseek */

W11Bigint *func_002F64D0(W11Reent *ptr, W11Bigint *b, int m, int a); /* __multadd */
W11Bigint *func_002F68B0(W11Reent *ptr, W11Bigint *a, W11Bigint *b); /* __multiply */
void _Bfree(W11Reent *ptr, W11Bigint *v); /* _Bfree */
extern const int g_LibcPow5Small[3]; /* pow5mult p05[] */
void *func_002F7A50(W11Reent *ptr, void *p, int n); /* _realloc_r */

void _free_r(W11Reent *ptr, void *p); /* _free_r */

/* newlib CHECK_INIT(): give the stream a reent and make sure stdio is set up */
#define V7_CHECK_INIT(fp) \
    do { \
        if ((fp)->_data == 0) { \
            (fp)->_data = g_LibcImpurePtr; \
        } \
        if (!(fp)->_data->__sdidinit) { \
            func_002ED500((fp)->_data); \
        } \
    } while (0)

void func_002EE288(W11File *fp); /* __smakebuf */
int func_002EFDC8(W11File *fp); /* __srefill */
int func_002F0A58(const char *a, const char *b, unsigned n); /* strncmp (also in t2.h) */
extern char **g_LibcEnviron; /* environ */

int isatty(int fd); /* isatty */
struct V7Stat;
int _fstat_r(W11Reent *ptr, int fd, struct V7Stat *st); /* _fstat_r */

/* newlib struct stat, see sys/stat.h */
typedef struct V7Stat {
    s16 st_dev;
    u16 st_ino;
    u32 st_mode;
    u16 st_nlink;
    u16 st_uid;
    u16 st_gid;
    s16 st_rdev;
    s64 st_size;
    s64 st_atime, st_spare1;
    s64 st_mtime, st_spare2;
    s64 st_ctime, st_spare3;
    s64 st_blksize;
    s64 st_blocks;
    s64 st_spare4[2];
} V7Stat;

int func_002F6730(u32 x); /* __hi0bits */
int func_002F67B8(u32 *y); /* __lo0bits */

int func_002F6D58(W11Bigint *a, W11Bigint *b); /* __mcmp */
int func_002F7718(W11File *fp); /* __submore */

char *_dtoa_r(W11Reent *ptr, double d, int mode, int ndigits, int *decpt, int *sign, char **rve); /* _dtoa_r */

void *func_002EEFCC(void *dst, const void *src, int n); /* memmove */
void *func_002EEDA8(const void *s, int c, int n); /* memchr */
int func_002F4768(W11File *fp); /* __swsetup */

/* newlib dlmalloc (2.6) chunk and bin macros */
typedef struct V7MChunk {
    u32 prev_size;
    u32 size;
    struct V7MChunk *fd;
    struct V7MChunk *bk;
} V7MChunk;
extern V7MChunk *g_MallocAv[]; /* av_ */
extern unsigned long g_MallocTrimThreshold; /* trim_threshold */
extern unsigned long g_MallocTopPad; /* top_pad */
int _malloc_trim_r(W11Reent *ptr, u32 pad); /* _malloc_trim_r */
#define V7_BIN_AT(i) ((V7MChunk *)((char *)&g_MallocAv[2 * (i) + 2] - 2 * sizeof(u32)))
#define V7_TOP (V7_BIN_AT(0)->fd)
#define V7_LAST_REMAINDER (V7_BIN_AT(1))
#define V7_BINBLOCKS (V7_BIN_AT(0)->size)
#define V7_MARK_BINBLOCK(ii) (V7_BINBLOCKS |= ((unsigned long)1 << ((ii) / 4)))
#define V7_UNLINK(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }

/* newlib struct __siov / __suio */
typedef struct V7Iov {
    const void *iov_base;
    int iov_len;
} V7Iov;

typedef struct V7Uio {
    V7Iov *uio_iov;
    int uio_iovcnt;
    int uio_resid;
} V7Uio;

#endif
