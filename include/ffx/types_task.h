#ifndef FFX_TYPES_TASK_H
#define FFX_TYPES_TASK_H

/* ======== types from the 0x14xxxx-0x17xxxx (w2) ======== */

/* ======== types from the 0x19Bxxx-0x1A2xxx voice/pool/task code (w3) ======== */

/* Voice/pool/task code, owner reached through g_pMainWork (area 0x19Bxxx-0x19Dxxx).
   The types are named after the functions that work on them (rcdtChunk*, rcdtParse*, rcbgTrx*, rcbgLayer*, rcbgScene*).
   DEBT(NAME): the names W3Task, W3TaskFn, W3Frame and W3ObjBig, and the members that are named by offset or only by use. */
typedef struct RcdtChunk { /* memory buffer (8 bytes), allocated by rcdtChunkNew */
    u8 *ptr;
    int size;
} RcdtChunk;

/* Text/binary stream reader (tokenizer); 0x8C bytes, allocated by rcdtParseNew. */
typedef struct RcdtParse {
    RcdtChunk *buf;
    u8 *cur;
    int mode;   /* 0: binary, 1: text */
    s8 delim[0x80]; /* nonzero for separator characters */
} RcdtParse;

typedef struct RcBBox { float min[4], max[4]; } RcBBox; /* two (x, y, z, 1) vectors, see rcBBoxInit */

/* Opaque object living on the stack of rcDummyLinkRefs; only its size is known */
typedef struct W3ObjBig { u8 pad[0x240]; } W3ObjBig;

/* head of an object of a scene, see rcbgSceneAddObject */
typedef struct RcbgObject {
    u32 id;
    void (*dtor)(struct RcbgObject *o);
    void (*update)(struct RcbgObject *o);
    void (*draw)(struct RcbgObject *o);
} RcbgObject;

/* GS transfers can be queued as scene objects. */
typedef struct RcbgTrx {
    RcbgObject item;
    u32 flags;           /* 0x10, bit0: owns buf */
    u8 pad14[4];
    unsigned long long bitbltbuf;
    unsigned long long trxpos;
    unsigned long long trxreg;
    int frameCount;
    int stride;          /* 0x34 */
    u8 *buf;             /* 0x38 */
    int pendingFrame;
} RcbgTrx;

/* GS TEX0 register (sceGsTex0 layout) */
typedef struct V2Tex0 {
    u64 tbp0 : 14; u64 tbw : 6; u64 psm : 6; u64 tw : 4; u64 th : 4; u64 tcc : 1; u64 tfx : 2;
    u64 cbp : 14; u64 cpsm : 4; u64 csm : 1; u64 csa : 5; u64 cld : 3;
} V2Tex0;

#include "ffx/omd_type.h"

/* OMD offsets are relative to the model header. Each primitive group
   starts with a 16-byte header and carries pc records of the selected type. */
typedef struct OmdPrimH {
    s8 flag;
    s8 ptype;
    s16 pc;
    u8 tno, timposx;
    u8 res[2];
    union {
        u32 words[2];
        u16 halves[4];
    } tex0;
} OmdPrimH;

/* YI emits two extra doublewords. OP replaces the compact draw's CLAMP_1
 * value and follows it with a second TEX0_1 for OMD_EXTENDED_GT3. */
typedef struct {
    OmdPrimH header;
    u64 tex0;
    u64 clamp;
} OmdExtendedGroup;

/* A G3 record can leave the next header only word aligned. The textured
   groups used for animation and bump mapping carry a doubleword TEX0. */
typedef union OmdTexturedGroup {
    OmdPrimH header;
    struct {
        u32 prefix[2];
        union { V2Tex0 reg; u64 packed; } tex0;
    } texture;
} OmdTexturedGroup;

typedef struct OmdH {
    s32 flag;
    s32 pa;
    s32 va, na;                 /* position and normal offsets from the packet base */
    s16 pc, vc, nc;
    union {
        struct { u8 alpha, alphafix; } bytes;
        u16 alphaBlend;
    } blend;
    s16 res[2];
    s32 vna;                    /* packed vertex-to-normal index offset when flag bit 3 is set */
    OmdPrimH prim[1];
} OmdH;

typedef struct OmdG3 { u32 col[3]; u16 v[3]; u16 pad; } OmdG3;
typedef struct {
    OmdG3 face;
    u16 st[3][2];
} OmdTriangle20;
typedef struct OmdGT3 {
    float normal[3]; /* bump mapping reuses the color words for a face normal */
    u16 v[3];
    u16 pad;
    u16 st[3][2];
} OmdGT3;
typedef struct OmdG4 { u32 col[4]; u16 v[4]; } OmdG4;
typedef struct OmdGT4 { u32 col[4]; u16 v[4]; u32 uv[4]; } OmdGT4;

/* Lit OMD records append four normal indices. Triangles use only three. */
typedef struct { OmdG3 face; u16 n[3], pad; } OmdG3L;
typedef struct {
    u8 col[12];
    u16 vi[3];
    u16 pad12;
    u16 uv[6];
    u16 ni[3];
    u16 pad26;
} OmdGT3L;
typedef struct { OmdG4 face; u16 n[4]; } OmdG4L;
typedef struct {
    u32 color[4];
    s16 vertex[4];
    struct { s16 u, v; } uv[4];
    s16 normal[4];
} OmdGT4L;

static inline u16 omdAlphaBlend(const OmdH *model)
{
    return model->blend.alphaBlend;
}

static inline OmdPrimH *omdPrimitives(OmdH *model)
{
    return (OmdPrimH *)((u8 *)model + model->pa);
}

static inline OmdTexturedGroup *omdTextureGroup(OmdH *model)
{
    return (OmdTexturedGroup *)((u8 *)model + model->pa);
}

static inline T6_LtPt *omdVertices(OmdH *model)
{
    return (T6_LtPt *)((u8 *)model + model->va);
}

/* Shared by resource types 0x20003 and 0x20006. */
typedef struct RcbgTrxTex {
    u32 id;
    void (*dtor)(struct RcbgTrxTex *);
    void (*update)(struct RcbgTrxTex *);
    void (*draw)(struct RcbgTrxTex *);
    s16 width, height;
    int w14;
    union {
        u64 raw;
        V2Tex0 fields;
    } tex0;
    RcbgTrx image;
    RcbgTrx palette;
} RcbgTrxTex;

/* The last transfer frame holds the animated 256-entry palette. */
typedef struct RcPaletteAnimation {
    u32 flags;
    u16 ticks;
    s16 colorOffset;
    s16 sourceFrame;
    u8 mode, delay;
    RcbgTrx *img;
} RcPaletteAnimation;

enum { SEA_NO_WAVES = 4 };

typedef struct YnSeaWork { /* returned by Yn_SeaGetWork; 0xE8+ bytes */
    int handle; /* first word, returned by Yn_PSimGetHandle */
    u8 pad04[0x3C];
    float position[4];
    float angles[4];
    float uvSpeed[2];
    u8 pad68[0x7B];
    u8 flags; /* SEA_NO_WAVES */
    u8 uvSpeedSet;
} YnSeaWork;

typedef struct R2AnimFrame {
    u8 cell;
    u8 time;
    s8 x, y;        /* offset of the layer, see rcbgLayerDraw */
} R2AnimFrame;

typedef struct R2Anim {
    u32 flags;      /* bit0: stopped, bit1: backwards, 0xF00: end mode (0 loop, 0x100 hold) */
    s16 time;       /* 4: ticks spent in the current frame */
    s16 cur;        /* 6: current frame */
    s32 n;          /* 8: frame count */
    R2AnimFrame *frames; /* C */
    RcbgTrx *img;     /* 10 */
    s32 speed;      /* 14: 0x100 = one tick per update */
    s32 frac;       /* 18 */
    u8 pad1C[4];
} R2Anim; /* 0x20 */

typedef struct RcbgLayer {
    u32 flags;
    int width;
    int height;
    int x;
    int y;
    float depth[4];     /* 0x14, grid corners TL/TR/BL/BR. Flat layers use depth[0]. */
    int u;
    int v;
    int parallaxX;  /* 0x100: moves with the scroll position */
    int parallaxY;
    u16 tbp0;
    u16 cbp;
    u64 gsAlpha;
    u8 rgba[3];
    u8 alpha;
    float scaleX;
    float scaleY;
    float centerX;
    float centerY;
    float scaleFromX;
    float scaleToX;
    float scaleFromY;
    float scaleToY;
    float moveFromX;
    float moveToX;
    float moveFromY;
    float moveToY;
    int scaleFrames;
    int scaleFrame;
    int moveFrames;
    int moveFrame;
    u8 pad84[0xC];
    R2Anim anim;
    RcPaletteAnimation palette;
} RcbgLayer; /* 0xC0 */

typedef struct RcbgScene {
    u32 flags;
    int count;
    RcbgLayer *layers;
    int nobj;        /* 0x0C */
    RcbgObject **objs;   /* 0x10 */
    void *buf14;     /* released by rcbgSceneFini */
    s16 numItems;  /* 0x18 */
    s16 curItem;   /* 0x1A */
    void *items[16]; /* 0x1C..0x5C, indexed by numItems */
    int scrollX;       /* 0x5C */
    int scrollY;       /* 0x60 */
    int baseOffsetY;       /* 0x64, read by rcbgSceneLoad */
    u8 pad68[8];
    float eye[4];  /* 0x70..0x9F: read by rcbgSceneLoad */
    float target[4];
    float up[4];
    u8 padA0[0x10];
    float fov;      /* 0xB0 */
    float roll;
    float projScaleX;
    float projScaleY;
    float offsetX;
    float offsetY;
    int shakeMode;  /* 0 off, odd: X, even: Y; from 3 on it fades out */
    float shakeSpeed;
    int shakeFrames;
    int shakeAmount;
    int shakeRandom;
    float shakePhase;
    int shakeFrame;
    int rollMode;   /* 0 off, 1 steady, 2 fades out */
    float rollSpeed;
    int rollFrames;
    float rollAmount;
    float rollPhase;
    int rollFrame;
    float worldScale;
    int highRes;    /* a layer is 448 lines or higher */
    int hasDepthLayers;
    float splitDepth; /* 0x108: layers in front of it are left out of the far pass */
    int farPassOn;
    uptr packetBase;
    void *packetCursor;  /* 0x114 */
    u8 pad118[8];  /* the object is 0x120 bytes (rcbgSceneInit) */
} RcbgScene;

typedef struct RcbgPre {
    int npool;
    RcbgScene *pools;
    RcbgScene *pool;
    void *packetBuffer; /* 64 KiB buffer allocated by rcbgPreInit */
    int packetPeak;
} RcbgPre;

typedef struct RcbgMainWork {
    RcbgPre *core;
    struct RcbgGuide *guide; /* rcbgGuideNew */
    int fpAdded; /* set by rcbgPreAddFpObjects, cleared for a new battle */
    int battleNum; /* MsBattleGetNum of the first battle, Yn_BattleCaptureNum */
    RcdtChunk *chunkFp; /* file of rcbgFpLoadSub */
    RcdtChunk *chunkGuide; /* file of rcReloadMapObjects. The assert there has the name m_chunkGuide. */
    RcdtChunk *extraChunk; /* Zeroed at startup. Only rcbgFini tests, deletes and clears it. */
} RcbgMainWork; /* 0x1C bytes, allocated by rcbgInit */

/* rcefTaskCallSeq pushes a handler, rcefTaskRetSeqCont pops it and
 * rcefTaskProc runs fn[sp] again while the handler requests continuation. */
struct W3Task;

typedef void (*W3TaskFn)();

typedef struct W3Frame {
    sptr count;  /* e.g. remaining wait ticks; some tasks keep their parent W3Task * here */
    int arg1;
    int arg2;
    int arg3;
} W3Frame;

typedef struct W3Task {
    u32 flags;               /* 1: alive, 2: re-run, 4: finished */
    struct W3Task *prev;
    struct W3Task *next;
    W3TaskFn fn[8];          /* 0x0C: handler stack */
    W3Frame frame[8];        /* 0x2C: per-handler data */
    int sp;                  /* 0xAC */
    W3TaskFn fnExit;         /* 0xB0 */
    W3TaskFn fnCleanup;      /* 0xB4 */
    int prio;                /* 0xB8 */
} W3Task; /* 0xBC */

typedef struct RcefTaskCtrl {
    W3Task head;
    W3Task tail;             /* sentinel, prio 0xFFFF */
    int i178; /* Cleared by rcefTaskCtrlInit, never read. */
} RcefTaskCtrl;

#endif /* FFX_TYPES_TASK_H */
