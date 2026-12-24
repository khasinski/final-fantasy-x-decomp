#ifndef FFX_TYPES_TASK_H
#define FFX_TYPES_TASK_H

/* ======== types from the 0x14xxxx-0x17xxxx (w2) ======== */

/* Slot record with a monster name, item and ability ids and a gil cost; 0x1D8 bytes, g_KernelSlotRecords points at the array.
 * The *Ids members are passed to Kernel_GetItemName and Kernel_GetAbilityName.
 * DEBT(NAME): the members named by offset; their accessors (KernelGetSlotByte32 and so on) only read them. */
typedef struct KernelSlotRecord {
    u8  pad_00[0x14];
    s32 w14;
    u8  pad_18[8];
    u8  b20[0x28];      /* 0x20..0x47 */
    u8  pad_48[6];
    u16 h4E;
    u8  pad_50[0x30];
    u16 h80[3];         /* 0x80..0x85 */
    u8  pad_86[2];
    u8  b88[4];         /* 0x88..0x8B */
    u16 itemIds8C[4];   /* 0x8C..0x93 */
    u8  pad_94[4];
    u16 itemIds98[4];   /* 0x98..0x9F */
    u8  pad_A0[4];
    u16 itemIdsA4[2];   /* 0xA4..0xA7 */
    u8  bA8[2];         /* 0xA8..0xA9 */
    u16 abilityIdAA;
    u8  pad_AC;
    u8  bAD;
    u8  pad_AE[3];
    u8  bB1;
    u16 abilityIds[0x70]; /* 0xB2..0x191 */
    u8  pad_192[2];
    s32 gilCost;        /* 0x194 */
    u8  name[0x40];     /* 0x198 */
} KernelSlotRecord;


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

/* OMD offsets are relative to the model header. Each primitive group
   has a 16-byte header followed by pc records of the selected type. */
enum {
    OMD_G3 = 0, OMD_G3L, OMD_GT3, OMD_GT3L,
    OMD_G4, OMD_G4L, OMD_GT4, OMD_GT4L
};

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
        u16 drawId;
    } blend;
    s16 res[2];
    s32 vna;                    /* packed vertex-to-normal index offset when flag bit 3 is set */
    OmdPrimH prim[1];
} OmdH;

typedef struct OmdG3 { u32 col[3]; u16 v[3]; u16 pad; } OmdG3;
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

static inline u16 omdDrawId(const OmdH *model)
{
    return model->blend.drawId;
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

typedef struct YnSeaWork { /* returned by Yn_SeaGetWork; 0xE8+ bytes */
    int w00;
    u8 pad04[0x3C];
    float position[4];
    float angles[4];
    float f60;
    float f64;
    u8 pad68[0x7B];
    u8 flagsE3;
    u8 enableE4;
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
    int i04;
    int i08;
    int i0C;
    int i10;
    float f14;
    u8 pad18[0xC];
    int i24;
    int i28;
    int i2C;
    int i30;
    u16 tbp0;
    u16 cbp;
    u64 d38;
    u8 rgba[3];
    u8 b43;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    float f70;
    int i74;
    int i78;
    int i7C;
    int i80;
    u8 pad84[0xC];
    R2Anim sub90;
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
    int i5C;       /* 0x5C */
    int i60;       /* 0x60 */
    int i64;       /* 0x64, read by rcbgSceneLoad */
    u8 pad68[8];
    u8 blk70[0x10]; /* 0x70..0x9F: three 16-byte blocks read by rcbgSceneLoad */
    u8 blk80[0x10];
    u8 blk90[0x10];
    u8 padA0[0x10];
    int iB0;       /* 0xB0 */
    float fB4;
    float fB8;
    float fBC;
    float fC0;
    float fC4;
    int iC8;
    float fCC;
    int iD0;
    int iD4;
    int iD8;
    int iDC;
    int iE0;
    int iE4;
    float fE8;
    int iEC;
    float fF0;
    int iF4;
    int iF8;
    float fFC;
    int i100;
    int i104;
    float f108;
    int i10C;
    uptr w110;
    void *pktCur;  /* 0x114 */
    u8 pad118[8];  /* the object is 0x120 bytes (rcbgSceneInit) */
} RcbgScene;

typedef struct RcbgPre {
    int npool;
    RcbgScene *pools;
    RcbgScene *pool;
    void *buf0C; /* 64 KiB buffer allocated by rcbgPreInit */
    int w10;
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
