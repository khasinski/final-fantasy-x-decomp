#ifndef FFX_RCEF_OBJ_H
#define FFX_RCEF_OBJ_H

#include "ffx/types.h"

/* RCEF initializes both model and character requests with the same GS state. */
enum {
    RCEF_MODEL_FLAGS = MODEL_REQ_PATH3 | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_CULL_BACK,
    RCEF_ALPHA_SOURCE_OVER = 0x44 /* ALPHA_1 low byte, (Cs - Cd) * As + Cd */
};

/* W3Task.flags (rcefTaskProc, rcefTaskCtrlProc) */
enum {
    RCEF_TASK_ACTIVE = 1,       /* set by rcefTaskInit, never tested */
    RCEF_TASK_CONTINUE = 2,     /* run the new sequence function in the same frame */
    RCEF_TASK_END = 4           /* the scheduler frees the task after this frame */
};

/* RcefObj.flagsBC (rcefObjCalcLocalMatrix, rcefObjCalcParentMatrix). rcefObjSetMode replaces bits 4 to 11. */
enum {
    RCEF_OBJ_ON_CHR = 0x2,              /* the parent matrix is an element of a character */
    RCEF_OBJ_ON_DOBJ = 0x4,             /* the parent matrix comes from yiGetMatrixDObj */
    RCEF_OBJ_CHR_YAW = 0x10,            /* only the position of the parent, turned like the character */
    RCEF_OBJ_UPRIGHT = 0x20,            /* the axes of the parent with the y axis vertical */
    RCEF_OBJ_WORLD_AXES = 0x40,         /* only the position of the parent, not turned */
    RCEF_OBJ_KEEP_PARENT_SCALE = 0x80,  /* the axes of the parent are not normalized */
    RCEF_OBJ_FOLLOW = 0x100,            /* read the parent matrix in every frame, not only in the first */
    RCEF_OBJ_PARENT_READ = 0x1000,      /* the parent matrix has been read */
    RCEF_OBJ_FACE_VELOCITY = 0x2000,    /* the z axis points against the velocity */
    RCEF_OBJ_BILLBOARD = 0x4000         /* turned to the camera */
};

enum {
    RCEF_OBJ_ATTACH_MASK = RCEF_OBJ_ON_CHR | RCEF_OBJ_ON_DOBJ,
    RCEF_OBJ_MODE_MASK = 0xFF0
};

enum {
    RCEF_COMPONENT_ACTIVE = 1, /* particle, animation or model */
    RCEF_PARTICLE_STARTED = 2
};

enum {
    RCEF_COLOR_BUFFERED = 1,
    RCEF_COLOR_FLASH_OT = 2,
    RCEF_COLOR_IMMEDIATE = 3
};

typedef struct RcefPar {
    u32 flags;
    FpPdtTbl *tbl;
    s32 idx;
    FpPdtEntry *entry;
    Slot80 part;
    void *mtx;
    float *scale;
    float *rgba;
    u8 pad9C[4];
    float sx, sy, sz;
    int wAC;
} RcefPar;

/* Cleared by rcefModelInit, then submitted by rcefObjDrawModel. */
typedef struct RcefDrawObj {
    u32 flags;
    int *model;
    u8 pad08[8];
    OpMdDrawBlock draw;
    float *matrix;
    float *color;
    u8 pad88[8];
    Matrix4 transformed;
} RcefDrawObj;

/* rcefObjNew allocates one 0x490-byte scene node per scheduled effect. */
typedef struct RcefObj {
    W3Task task;
    u32 flagsBC;
    struct RcefObj *parent;
    struct RcefObj *firstChild;
    struct RcefObj *prevSibling;
    struct RcefObj *nextSibling;
    float pos[4];               /* 0x0D0 */
    float vel[4];
    float acc[4];
    float rot[4];               /* 0x100 */
    float rot_vel[4];
    float rot_acc[4];
    float scale[4];             /* 0x130 */
    float scale_vel[4];
    float scale_acc[4];
    float particleScale[4];     /* 0x160 */
    float rgba[4];
    float rgba_vel[4];
    float rgba_acc[4];
    u8 pad1A0[0x10];
    Matrix4 localMatrix;        /* 0x1B0 */
    Matrix4 worldMatrix;        /* 0x1F0 */
    Matrix4 parentMatrix;       /* 0x230 */
    int character;
    int optPos;
    u8 pad278[8];
    RcefPar particle;           /* 0x280 */
    RcefAnimation animation;    /* 0x330 */
    RcefDrawObj draw;           /* 0x3C0 */
} RcefObj;

typedef struct RcefColorTransition {
    s32 mode;
    u8 pad1C4[12];
    Vec4 start;
    Vec4 end;
    s32 duration;
    s32 elapsed;
    u8 blend, fixedAlpha;    /* ALPHA_1 selectors and FIX */
    u8 pad1FA[2];
    s32 active;
    s32 manual;
} RcefColorTransition;

typedef struct RcefShake {
    s32 mode;
    float phaseStep;
    s32 duration;
    s32 elapsed;
    s32 amplitude;
    s32 randomRange;
    float phase;
    s32 active;
} RcefShake;

typedef struct RcefBlur {
    s32 mode;
    s32 intensity;
    s32 duration;
    s32 elapsed;
    s32 active;
} RcefBlur;

/* Resident rcef effect-runtime context at 0x00313CB0 (0x240 bytes, see rcefMainInit). */
typedef struct RcefMainCtx {
    s32 state;              /* 0x000 */
    s32 eff_id;             /* 0x004 (g_RcefMainEffId) */
    struct Oef2Hdr *res;              /* 0x008 (g_RcefMainEffResource): embedded resource payload + 0x10 */
    u8 *drawBuffer;              /* 0x00C */
    HeapMgr *heap;          /* 0x010 */
    s32 par_count;          /* 0x014 */
    FpPdtTbl **par_tbl;         /* 0x018 */
    RcefTaskCtrl sched;          /* 0x01C (g_RcefTaskSched, 0x17C bytes) */
    s32 caster;             /* 0x198 (g_RcefMainCaster): MsGetEff2Chr(eff_id) */
    s32 target_count;       /* 0x19C (g_RcefMainTargetCount) */
    s32 targets[8];         /* 0x1A0 */
    RcefColorTransition color; /* 0x1C0 */
    RcefShake shake;        /* 0x204 */
    RcefBlur blur;          /* 0x224 */
    s32 frame;              /* 0x238 */
    s32 unk23C;
} RcefMainCtx;

extern RcefMainCtx g_RcefMainCtx;

void rcefWorkSetFromVf00(RcefMainCtx *ctx, const Vec4 *target, s32 duration);
void rcefWorkSet(RcefMainCtx *ctx, const Vec4 *from, const Vec4 *to, s32 duration);
void rcefWorkSwap(RcefMainCtx *ctx);
void rcefColorUpdate(RcefMainCtx *ctx);

#endif
