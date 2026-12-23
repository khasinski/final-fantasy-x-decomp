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
int __sread(void *cookie, char *buf, int n); /* __sread */
int __swrite(void *cookie, const char *buf, int n); /* __swrite */
long __sseek(void *cookie, long off, int whence); /* __sseek */
int __sfvwrite(W11File *fp, struct V7Uio *uio); /* __sfvwrite */
int _vfprintf_r(W11Reent *ptr, W11File *fp, const char *fmt, void *ap); /* _vfprintf_r */
int __svfscanf(W11File *fp, const char *fmt, void *ap); /* __svfscanf */
int eofread(void *cookie, char *buf, int n); /* eofread */
extern char g_LibcPutsNewlineStr[]; /* "\n" */
extern double __mprec_tens[]; /* mprec tens[] */
int _lseek_r(W11Reent *ptr, int fd, long off, int whence); /* _lseek_r */
long _write_r(W11Reent *ptr, int fd, const void *buf, int n); /* _write_r */
/* libgcc soft-double helpers (__muldf3, __subdf3 = dpsub, __cmpdf2 = dpcmp, ...)
   are called by address: the link has no libgcc symbol names, so a double operation that the
   original compiled to a libcall is written as that call */
unsigned long func_003003B0(double a); /* __fixunsdfdi */
double dpmul(double a, double b); /* __muldf3 (also in u4.h) */

void __sinit(W11Reent *ptr); /* __sinit */
extern char g_LibcLocaleNameC[]; /* "C" */
extern char g_LibcLocaleNameEmpty[]; /* "" */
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
int func_002F9EE0(const char *fmt, void *ap);
extern void *g_SceTtyPutcharFunc;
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

void std(W11File *ptr, int flags, int file, W11Reent *data); /* std() */

double _b2d(W11Bigint *a, int *e); /* b2d */
W11File *__sfp(W11Reent *ptr); /* __sfp */
struct W11Glue *__sfmoreglue(W11Reent *d, int n); /* __sfmoreglue */
int fseek(W11File *fp, long off, int whence); /* fseek */

W11Bigint *_multadd(W11Reent *ptr, W11Bigint *b, int m, int a); /* __multadd */
W11Bigint *_multiply(W11Reent *ptr, W11Bigint *a, W11Bigint *b); /* __multiply */
void _Bfree(W11Reent *ptr, W11Bigint *v); /* _Bfree */
extern const int g_LibcPow5Small[3]; /* pow5mult p05[] */
void *_realloc_r(W11Reent *ptr, void *p, int n); /* _realloc_r */

void _free_r(W11Reent *ptr, void *p); /* _free_r */

/* newlib CHECK_INIT(): give the stream a reent and make sure stdio is set up */
#define V7_CHECK_INIT(fp) \
    do { \
        if ((fp)->_data == 0) { \
            (fp)->_data = _impure_ptr; \
        } \
        if (!(fp)->_data->__sdidinit) { \
            __sinit((fp)->_data); \
        } \
    } while (0)

void __smakebuf(W11File *fp); /* __smakebuf */
int __srefill(W11File *fp); /* __srefill */
int strncmp(const char *a, const char *b, unsigned n); /* strncmp (also in t2.h) */
extern char **environ; /* environ */

int isatty(int fd); /* isatty */
struct V7Stat;
int _fstat_r(W11Reent *ptr, int fd, struct V7Stat *st); /* _fstat_r */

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

int _hi0bits(u32 x); /* __hi0bits */
int _lo0bits(u32 *y); /* __lo0bits */

int __mcmp(W11Bigint *a, W11Bigint *b); /* __mcmp */
int __submore(W11File *fp); /* __submore */

char *_dtoa_r(W11Reent *ptr, double d, int mode, int ndigits, int *decpt, int *sign, char **rve); /* _dtoa_r */

void *memmove(void *dst, const void *src, int n); /* memmove */
void *memchr(const void *s, int c, int n); /* memchr */
int __swsetup(W11File *fp); /* __swsetup */

/* newlib dlmalloc (2.6) chunk and bin macros */
typedef struct V7MChunk {
    u32 prev_size;
    u32 size;
    struct V7MChunk *fd;
    struct V7MChunk *bk;
} V7MChunk;
extern V7MChunk *__malloc_av_[]; /* av_ */
extern unsigned long __malloc_trim_threshold; /* trim_threshold */
extern unsigned long __malloc_top_pad; /* top_pad */
int _malloc_trim_r(W11Reent *ptr, u32 pad); /* _malloc_trim_r */
#define V7_BIN_AT(i) ((V7MChunk *)((char *)&__malloc_av_[2 * (i) + 2] - 2 * sizeof(u32)))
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
