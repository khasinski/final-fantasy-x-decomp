#ifndef FFX_V2_H
#define FFX_V2_H

#include "common.h"
#include "ffx/rcef_obj.h"
#include "ffx/types.h"

/* ======== 0x197xxx: helper object behind RcbgMainWork.guide ======== */
struct RcbgGuide {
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

struct S2Vt *Guide_MeshObject(struct RcbgGuide *sub);
int rcbgGuideGetFlags(void);
int rcbgGuideGetTarget(void);

/* ======== 0x1785xx: VIF packet builders ======== */
typedef struct V2Blk40 { u64 d[8]; } V2Blk40; /* 64-byte block copied into a packet */

typedef struct V2Quad { int w0, w4, w8, wC; } V2Quad;

/* GIF packet of yiSendTexFlush: a tag for one A+D register write, then the write to TEXFLUSH (0x3F). */
typedef struct YiTexFlushPacket {
    V2Quad tag;
    V2Quad reg;     /* value in w0 and w4, register in w8 */
    u8 pad20[0x20];
} YiTexFlushPacket;

/* ======== 0x19Axxx-0x19Bxxx ======== */
void rcbgFPmRestart(int id, Chr *chr, int bone);
typedef struct RcbgFPm173 { /* scripted sequence object stepped by rcbgFPm173Proc */
    RcbgObject item;
    Chr *chr;    /* 0x10: character handle */
    Chr *chr2;   /* 0x14 */
    int state;   /* 0x18: selects the step function */
    int time;    /* 0x1C: frames in the current state */
    int active;  /* 0x20 */
    int done;    /* 0x24: set by rcbgFPm173End */
} RcbgFPm173;

/* ======== 0x1921xx ======== */
void func_001921C0(void);
void func_001921C8(void);
void func_001921D0(void);
void func_001921D8(void);
void rcbgSetUnitMatrix(float *m);

/* ======== 0x1AAxxx: effect camera, the arguments of MsCameraMatrix ======== */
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
int rcdtParseIsEmpty(RcdtParse *r);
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
        p = c ? c->pool : (RcbgScene *)c; \
    } else { \
        c = g_pMainWork->core; \
        p = c ? c->pool : (RcbgScene *)c; \
    }

void rcbgSceneDraw(RcbgScene *p);
void rcbgSceneDrawLayerChadist(RcbgScene *p);

void rcbgSceneFini(RcbgScene *p);
#ifndef FFX_V1_H
void MsSetCameraMatrix(float f, int a, void *b, void *c, void *d, void *e);
#endif

void rcbgSceneAddObject(RcbgScene *p, RcbgObject *o);

void rcbgLayerFini(RcbgLayer *v);

#ifdef FFX_T2_H
R2AnimFrame *rcbgLayerAnimStep(R2Anim *a);
#endif
void rcbgLayerMoveProc(RcbgLayer *v);

void sceVu0FTOI4Vector(void *out, void *in);

void rcbgTrxSetRegsAlloc(void *o, short a, short b, short c, short d, short e, short f, short g, int x);
void rcbgPalAlloc(RcPaletteAnimation *b, int n);

u8 *rcbgLayerGetPalData(RcbgLayer *v);

void rcbgFPm173Proc(RcbgFPm173 *o);
void rcbgFPm173ProcJect(RcbgFPm173 *o);
void rcbgFPm173ProcKonjyo(RcbgFPm173 *o);
void rcbgFPm173ProcState2(RcbgFPm173 *o);
void rcbgFPm173ProcKieru(RcbgFPm173 *o);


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

int Sg_MemGetSize(u8 *p);

void rcVec3fLerp(Vec4 *dst, Vec4 *a, Vec4 *b, float t);

/* The saved form of a YiPacketNode: chunk type 1 of a map file, followed by the packet. */
typedef struct YiPacketNodeChunk {
    s16 h00, h02, h04, dobj;
    float f08;
    u32 qwc;
    float v10[4];
    float v20[4];
    float v30[4];
} YiPacketNodeChunk;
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
#define CALL_yiCopyVec4_INT EE_PROTO(int (*)(void *, void *), yiCopyVec4)

/* The saved form of a YiDObj: chunk type 0 of a map file, see yiObjLoad and yiObjSaveChunk. */
typedef struct YiDObjChunk {
    u16 h00, h02;
    int w04, w08;
    u8 pad0C[4];
    float v10[4], v20[4];
    u16 h30;
    u8 pad32[2];
    u32 animCount;
    u16 anims[4];
} YiDObjChunk;

#endif
