#ifndef FFX_V2_H
#define FFX_V2_H

#include "common.h"
#include "ffx/rcef_obj.h"
#include "ffx/types.h"

/* ======== 0x197xxx: helper object behind W3Owner.sub ======== */
struct W3Sub {
    struct S2Vt *borrowedModel;
    struct GuideSrc *src;
    struct S2Vt *model;  /* owned geometry generated from src */
    u8 pad0C[4];
    float matrix[16];
    float center[4];
    float extent, width, depth;
    float f6C;       /* saved/restored through g_GuideSavedLimit */
    u8 *walkBits; /* 64 by 64 map cells, one bit per cell */
    int frame;
    u8 pad78[8];
};

struct S2Vt *Guide_MeshObject(struct W3Sub *sub);
int rcbgGuideGetFlags(void);
int rcbgGuideGetTarget(void);

/* ======== 0x1785xx: VIF packet builders ======== */
typedef struct V2Blk40 { u64 d[8]; } V2Blk40; /* 64-byte block copied into a packet */

/* argument of yiTexSwap_copyClut (DEBT(NAME): guess from use) */
typedef struct V2Cmd {
    u8 pad00[0x10];
    sptr addr;  /* 0x10 */
    u8 pad14[2];
    u16 h16;
    u16 kind;   /* 0x18: 0x10 or 0x100 */
    u16 h1A;
} V2Cmd;

typedef struct V2Quad { int w0, w4, w8, wC; } V2Quad;

/* request block built on the stack by yiSendTexFlush and sent with yiSendGifDma. DEBT(NAME): guess */
typedef struct V2SndReq {
    int w00;
    int w04;
    int w08;
    int w0C;
    V2Quad sub;
    u8 pad20[0x20];
} V2SndReq;

/* ======== 0x19Axxx-0x19Bxxx ======== */
void rcbgFPmRestart(int id, Chr *chr, int bone);
typedef struct V2Obj7C { /* DEBT(NAME): scripted sequence object stepped by rcbgFPm173Proc */
    u8 pad00[0x10];
    Chr *chr;    /* 0x10: character handle */
    Chr *chr2;   /* 0x14 */
    int state;   /* 0x18: selects the step function */
    int time;    /* 0x1C: frames in the current state */
    int active;  /* 0x20 */
    int done;    /* 0x24: set by rcbgFPm173End */
} V2Obj7C;

/* ======== 0x1921xx ======== */
void func_001921C0(void);
void func_001921C8(void);
void func_001921D0(void);
void func_001921D8(void);
void rcbgSetUnitMatrix(float *m);

/* ======== 0x1AAxxx: camera/shake state (DEBT(NAME): guesses) ======== */
extern float g_MsEffectCameraDepth;
extern float g_MsEffectCameraRoll;
extern u_long128 g_MsEffectCameraEye;
extern u_long128 g_MsEffectCameraLookAt;
extern V2Vec4 g_MsEffectCameraUp;


struct R2Obj1A44;
void rcfxParticleSetTime(struct R2Obj1A44 *o, float f);
float rcbgModelGetScale(void *p);
struct R2ObjA8;
void rcbgPSimDraw(struct R2ObjA8 *o);
void rcbgPSimGetPos(struct R2ObjA8 *o, int which, void *dst);

/* ======== 0x19A8xx: matrices ======== */
extern float g_RcbgViewWorldMatrix[16];
#ifndef FFX_T2_H
extern float g_RcbgScreenWorldMatrix[16];
extern float g_RcbgClipWorldMatrix[16];
#endif

/* ======== 0x19D8xx ======== */
int rcdtParseIsEmpty(W3Reader *r);
void *yiMallocD(int size);

/* ======== 0x1807xx: host file access ======== */
extern char g_YiHostPathPrefix[] __attribute__((aligned(8))); /* "host0:" */

/* ======== 0x1989xx: palette animation, dispatched by mode ======== */
void rcbgPalProc(RcPaletteAnimation *n);
void rcbgPalCopyToLast(RcPaletteAnimation *n);
void rcbgPalWhite(RcPaletteAnimation *n);
void rcbgPalRotate(RcPaletteAnimation *n);
void rcbgPalShift(RcPaletteAnimation *n);

/* ======== W3 pool access ======== */
/* Pool of the global owner (g_pMainWork must be non-null). DEBT(FAKE): the duplicated test of core
   reproduces the original register use / branch layout of this access, whose real form is unknown. */
#define V2_POOL(c, p) \
    if (g_pMainWork->core) { \
        c = g_pMainWork->core; \
        p = c ? c->pool : (W3Pool *)c; \
    } else { \
        c = g_pMainWork->core; \
        p = c ? c->pool : (W3Pool *)c; \
    }

void rcbgSceneDraw(W3Pool *p);
void rcbgSceneDrawLayerChadist(W3Pool *p);

void rcbgSceneFini(W3Pool *p);
#ifndef FFX_V1_H
void MsSetCameraMatrix(float f, int a, void *b, void *c, void *d, void *e);
#endif

void rcbgSceneAddObject(W3Pool *p, W3Item *o);

void rcbgLayerFini(W3Voice *v);

#ifdef FFX_T2_H
R2AnimFrame *rcbgLayerAnimStep(R2Anim *a);
#endif
void rcbgLayerMoveProc(W3Voice *v);

void sceVu0ApplyMatrix(void *out, void *m, void *in);
void sceVu0FTOI4Vector(void *out, void *in);

void rcbgTrxSetRegsAlloc(void *o, short a, short b, short c, short d, short e, short f, short g, int x);
void rcbgPalAlloc(RcPaletteAnimation *b, int n);

u8 *rcbgLayerGetPalData(W3Voice *v);

void rcbgFPm173Proc(V2Obj7C *o);
void rcbgFPm173ProcJect(V2Obj7C *o);
void rcbgFPm173ProcKonjyo(V2Obj7C *o);
void rcbgFPm173ProcState2(V2Obj7C *o);
void rcbgFPm173ProcKieru(V2Obj7C *o);


/* 4-byte value returned in a register (big-endian reader rcdtParseGetIntBEAsLong) */
typedef union V2Word { u32 u; float f; u8 b[4]; } V2Word;

#ifdef FFX_S2_H
void rcefObjFini(RcefObj *o);
void rcefObjProc(RcefObj *o);
#endif
#if defined(FFX_R2_H) && defined(FFX_Q3_H) && defined(FFX_S2_H)
/* ======== 0x1A0Bxx ======== */
void rcefObjDelete(void *p);
#endif

/* ======== 0x1A2400: GS draw block (DEBT(NAME): guesses) ======== */
typedef struct V2GsSub {
    int w00;
    sptr p04;      /* buffer address (g_SgPacketPtr) */
    u8 b08;
    u8 pad09[0xF];
    u8 c18[4];     /* rgba */
    u8 pad1C[4];
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    u8 pad30[0x1C];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} V2GsSub; /* 0x70 */
typedef struct V2GsObj {
    int w00;
    int w04;
    int w08;
    u8 pad0C[4];
    V2GsSub sub;   /* 0x10 */
    float m80[16];
    float mC0[16];
} V2GsObj;

int Sg_MemGetSize(u8 *p);

void rcVec3fLerp(Vec4 *dst, Vec4 *a, Vec4 *b, float t);

/* ======== 0x17AFxx: saved copy of an Obj17A110 (DEBT(NAME): guesses) ======== */
typedef struct V2Save17A {
    s16 h00, h02, h04, h06;
    float f08;
    s32 w0C;
    u8 v10[0x10];
    u8 v20[0x10];
    u8 v30[0x10];
} V2Save17A;
void yiCopyVec4(void *dst, void *src);

int func_002F2110(int c); /* toupper */
int func_002F2130(int c); /* tolower */

/* ======== 0x17A1xx: debug dumps ======== */
/* printf (func_002EF240) is called without a prototype here: these callers evaluate the arguments in K&R order. DEBT(TYPE) */
extern char g_YiMatrixElemFmt[]; /* "%f " style format */
extern char g_YiDumpMatrixNewlineStr[]; /* "\n" */

extern char g_YiDumpVu1AddrFmt[];
extern char g_YiDumpVu1WordFmt[];
extern char g_YiDumpVu1LastWordFmt[];
extern char g_YiDumpVu1CodeFmt[];

void Ch_SetSpecularAlpha(Chr *chr, float f, int b);
int MsSetChrTransparent(int id, float f, int b);

Chr *msSetChrShadowReq(BtlChr *c, int i, int v);

int MsSetChrTransparentVisible(int id, float f1, float f2, int a, int flags);

#ifndef FFX_Q2_H
float Ch_SetClipZ(Chr *chr, float v);
#endif

/* command reference resolved by MsGetChrID (DEBT(NAME): guess) */
extern int g_MsChrModelIds[];

#ifndef FFX_Q2_H
u8 AtelGetAlbhedRikku();
#endif

void MsBattleFree(void);
int MsMenuFreeText(int);
void MsFieldItemFree(void);
void MsWeaponNameFree(void);
void MsMemCheckFree(void);

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_yiCopyVec4_INT ((int (*)(void *, void *))yiCopyVec4)

/* DEBT(NAME): paired state/save layouts inferred from yiObjLoad and yiObjSaveChunk. */
typedef struct V2State17AE {
    u16 h00, h02;
    int w04, w08;
    u8 pad0C[4];
    u8 v10[16], v20[16];
    u16 h30;
    u8 pad32[2];
    int w34;
    u16 h38[4];
} V2State17AE;
typedef struct V2Save17AE {
    u8 pad00[0x50];
    u8 v50[16], v60[16];
    u8 *walkBits; /* 64 by 64 map cells, one bit per cell */
    int frame;
    u8 pad78[8];
    u16 h80, h82, h84, h86;
    int w88, w8C;
    u16 h90[4];
} V2Save17AE;

#endif
