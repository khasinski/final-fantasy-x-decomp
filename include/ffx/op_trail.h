#ifndef FFX_Q7_H
#define FFX_Q7_H

#include "common.h"
#include "ffx/oef2.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

extern u8 D_007649A1;
extern int D_00566278;
extern int D_00568630;
extern u32 D_00578988[];
extern SifCmdState D_00792398;
extern int D_007924C0[];

/* ---- animation bytecode interpreter (0x2AE200) ---- */
extern s16 D_00373720[];

/* Each sample records the two bone positions at the edges of the trail.
 * The history ring follows this header, then the interpolated pairs. */
typedef struct OpTrailPair {
    float first[4];
    float second[4];
} OpTrailPair;

typedef struct OpWeaponTrail {
    u16 sampleCount;
    u16 historyCapacity;
    u16 subdivisions;
    u16 segmentCapacity;
    s16 visiblePairs;
    s16 firstPair;
    u8 pad0C[0xC];
    OpTrailPair *history;
    OpTrailPair *pairs;
} OpWeaponTrail;

u8 *func_002A88F8(OpWeaponTrail *trail, s32 progress, u8 *packet, u32 startColor, u32 endColor, s16 alphaMode);

/* Scratchpad allocations grow from both ends of 0x70000000..0x70004000.
 * Entry zero holds the initial cursor. Each allocation pushes one address. */
enum { OP_SCRATCH_DEPTH = 32 };
typedef union OpScratchStack {
    u32 address[OP_SCRATCH_DEPTH];
    u8 *cursor[OP_SCRATCH_DEPTH];
    float *samples[OP_SCRATCH_DEPTH];
} OpScratchStack;

extern OpScratchStack D_00703F20;
extern OpScratchStack D_00764130;
extern s8 D_004F3F80;
extern s8 D_004F4110;
#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */

int op_mdc_size_get_main(int a, int b, int c, int d);
void func_002B1E30(void);
void func_002B37C0(void);

float func_00110288(Chr *chr);
void func_00173720(float *v);
void Ch_OptposGet(Chr *chr, int index, void *dst);
void func_00107428(Chr *chr, int bone, Vec4 *in, Vec4 *out); /* in may be 0 */
void op_m_copy(void *dst, void *src);

void func_2067600(void);

typedef struct SlotTbl18 { /* DEBT(NAME): object with a table at +0x18, either absolute pointer or offset from the object */
    u8 pad00[0x18];
    u32 tab;
} SlotTbl18;

typedef struct SlotTbl14 { /* DEBT(NAME): same with 0x20-byte records, table at +0x14 */
    u8 pad00[0x14];
    u32 tab;
} SlotTbl14;

typedef struct SndReq { /* DEBT(NAME): request block built on the stack, 0x70 bytes */
    int w00;
    int w04;
    s16 h08;
    u8 pad0A[2];
    int w0C;
    u64 d10;
    int w18;
    int w1C;
    int w20;
    u8 pad24[0x10];
    int w34;
    u64 d38;
    int w40;
    int w44;
    u8 pad48[0x28];
} SndReq;

extern int D_0078BC08; /* DEBT(NAME): copy of D_0078BC04/D_0078BC00 made before each sound command */
int sceMcFormat(int a, int b);
int func_002D9050(int port, u32 *type, u32 *free, u32 *format);

float func_002D46B0(float a, float b, float c);
void func_002D7430(u32 a, int *b, int *c);
void func_002D7480(u32 a, int b, int c);
int sceMcInit(void);
void func_002D9118(void);
int func_002EF240(char *fmt, ...);
extern char D_00576350[];

extern char D_00576368[];

typedef struct PadOutput {
    int sequence;
    int command;
    int length;
    u8 data[6];
    u8 pad12[14];
} PadOutput;

typedef struct PadSlot {
    PadBuffer *input;
    PadOutput *output;
    PadOutput *iopBuffer;
    int dmaId;
    int open;
    int w14;
    int w18;
} PadSlot;

extern PadSlot D_0078BC90[2][4];
void func_002F8C30(void *start, void *end);
int scePadGetButtonMask(int a, int b);
int scePadSetButtonInfo(int a, int b, int c);
int func_002DC2D0(void);
int func_002DC320(void);
void func_002DC310(int a);
int func_002DC780(void);
int func_002DC7D8(void);
void func_002DC7C8(int a);
int func_002DCBD8(void);
void func_002DD1C8(void *dst, void *src, float angle);
void func_002DD318(void *dst, void *src, float a);
void func_002DD270(void *dst, void *src, float a);
extern void (*D_0078D604)(int);
extern int D_0078D608;
extern int D_005663E4;
extern void (**D_00567EB4)(void);

extern int D_0057CBC0; /* DEBT(NAME): errno set by the syscall stubs, copied into reent->_errno by the *_r wrappers */
u32 func_002F8A38(int a);
int func_002F8900(int fd, const void *buf, int n);
int func_002F8980(int fd, void *buf, int n);
int func_002F8A20(int a);
int func_002F8A30(int fd, long off, int whence);
struct V7Stat;
int func_002F8AF0(int fd, struct V7Stat *st);
void mcHearAlarm(void);
void _DisableDmac(int a, void (*fn)(void), int b);
void iReferThreadStatus(void);
extern u32 *D_0078C028;
extern u32 *D_0078C02C;
extern u32 *D_0078C030;
extern CdCallback D_0078D600;
int sceCdSync(int a);
int func_00300280(void); /* DEBT(TYPE): DI wrapper, returns the old status */
void func_003002C8(void);

void AtelSetEffectFlag(int a);
void func_002DD610(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);
float func_002E8750(float x);
float func_002D4690(float a, float b);
void op_md_tex0_reset(void *p, u64 v);
/* Points have a four-float stride. The following table has four contiguous
 * arrays of count floats: normalized distances and X/Y/Z coefficients. */
typedef struct OpuSplinePoint {
    float x, y, z;
    float pad;
} OpuSplinePoint;

typedef struct OpuSplBuf {
    s16 count;
    u8 pad02[5];
    s8 local;
    union {
        OpuSplinePoint *points;
        float *values; /* Flat view for the shared spline routines. */
    } path;
    float *table;
} OpuSplBuf;

void op_spline_xyz_table(float *tbl, float *pts, int n);
void op_spline_xyz(float *dst, float t, float *pts, float *tbl, int n);

void op_spline_draw_path3(float *spl, float *table, int n, void *mtx, u8 *pkt);
void opp_dbg_draw_spl(ScriptThread *o, OpusPool *b);
void func_002AF368(ScriptThread *o, OpusPool *b);
void func_002AF648(ScriptThread *o, OpusPool *b);
void func_002AF828(ScriptThread *o, OpusPool *b);
void opp_dbg_draw_line_circle(ScriptThread *o, int poolAddress);
extern u8 D_004F4050[];

/* Seven halfword operands following the transfer opcode and address. */
typedef struct OpImageTransfer {
    s16 base, bufferWidth, format;
    s16 x, y, width, height;
} OpImageTransfer;

void func_002CF040(const OpImageTransfer *image, u8 *src);
void func_002CF1D0(const OpImageTransfer *image, u_long128 *dst);

enum { OEF2_QUEUE_CAPACITY = 64, OEF2_TEXTURE = 0, OEF2_CLUT = 1 };

/* Each pending upload is either a texture or a palette, selected by the
 * non-null pointer. The two counters address the circular queue. */
typedef struct Oef2UploadQueue {
    Oef2Texture *textures[OEF2_QUEUE_CAPACITY];
    Oef2Clut *palettes[OEF2_QUEUE_CAPACITY];
    u32 masks[OEF2_QUEUE_CAPACITY];
    u16 head;
    u16 count;
} Oef2UploadQueue;
extern Oef2UploadQueue D_00764430;

/* os_texcuev retains resources for reloading after a VRAM overlap.
 * Clearing a mask may leave holes below the last live slot. */
typedef struct Oef2ResidentSet {
    u16 limit;
    u8 pad02[0xE];
    u32 masks[OEF2_QUEUE_CAPACITY];
    u8 kinds[OEF2_QUEUE_CAPACITY];
    void *resources[OEF2_QUEUE_CAPACITY];
} Oef2ResidentSet;
extern Oef2ResidentSet D_00764740;

/* Each trail contains a ring, optional ground-clamped points and a packet table.
 * The VU writes cumulative distance from the newest point as raw float bits. */
typedef union {
    u_long128 quad;
    struct {
        float x, y, z;
        union {
            float value;
            u32 bits;
        } distance;
    } point;
} OpFifoPoint;

typedef struct OpPointFifo {
    u16 type, flags, capacity, head, count, parameter;
    u32 reserved;
    OpFifoPoint points[0];
} OpPointFifo;

void op_mfifo_set(OpPointFifo *fifo, const float *position, int prepend, u16 parameter);
void func_002B3EA8(OpPointFifo *fifo, u16 type, u16 flags, s32 capacity);
int func_002B3ED0(OpPointFifo *fifo, const float *point, u16 parameter);

/* String tables selected by scePadStateIntToStr / scePadReqIntToStr. */
extern char *D_00566348[8];
extern char *D_00566368[4];
extern char D_00576B28;

/* GS environment packet constructed by func_002CF1D0. */

/* DEBT(NAME): four-float per-entry multipliers, accessed through the +0x390 table. */
typedef struct W10MultiplierCount { u8 pad0[0x14]; s16 count; } W10MultiplierCount;
typedef struct W10MultiplierTable { u8 pad0[0x390]; Vec4 *values; } W10MultiplierTable;

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_func_002D3FF0_INT ((int (*)(s32))func_002D3FF0)

#endif
