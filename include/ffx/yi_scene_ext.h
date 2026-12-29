#ifndef FFX_R2_H
#define FFX_R2_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/particle_sim.h"

/* ---- r2 area (0x17B178-0x1BA050) ---- */

extern MsScreen *ms_screen_now;

void rcMat4fSetScale(float *m, float x, float y, float z);
void func_2038588(void);


typedef struct R2Pair08 { int f0; int f4; int f8; } R2Pair08;
typedef struct R2Obj6C { u8 pad0[0x6C]; float f6C; } R2Obj6C;


extern u32 g_YiClutNext;
extern u32 g_YiClutEnd;
extern char g_YiImageGsMallocImageAssertName[];
extern char g_YiImageClutOverflowMsg[];
void yiAssert(int a, char *file, char *fmt, ...);
extern float g_RcBBoxMinInit;
extern float g_RcBBoxMaxInit;
extern float g_GuideSavedLimit;
extern int g_GuideTarget;



typedef struct Obj1A89B0 { u8 pad0[0x8C]; int w8C; } Obj1A89B0;
typedef struct Out1A89B0 { u8 pad0[0x30]; float v30[4]; float v40[4]; float v50[4]; } Out1A89B0;


/* ---- batch 6 ---- */
typedef struct R2Quad { int a, b, c, d; } R2Quad;
void yiClutAlloc_makepacket(void *ctx, const R2Quad *src, int count, u32 mode);
typedef struct R2Buf { void *base; void *cur; u8 pad8[8]; } R2Buf;
void rcPrimDraw2D(int a, float *v, int n, float *col);


/* ---- batch 7 ---- */
typedef struct R2Mark { u8 pad0[0x3A]; s8 b3A; } R2Mark;
typedef struct R2Obj3A { void *p0; u8 pad4[0x36]; s8 b3A; } R2Obj3A;
int MsRegistSEdata(BtlChr *chr, u8 *data);
int MsBtlReadWeapon(void);
MsAtelTarget *MsAtelFindTarget(MsAtelRequestTable *table, int idx, int *out);
MsAtelTarget *MsAtelGetHandler(int a, int b, int c, int *out);


/* ---- batch 8 ---- */
extern u8 g_rcbgPrimSizeTable[];
extern const u64 g_RcbgModelTestRegInit[];
extern char g_RcBBoxSrcFileName[];
void rcbgSetReg(u64 *pkt);
/* One RC DMA quadword. PACKED GIF vertices have one word per component. */
typedef union R2Qw {
    struct { u64 lo, hi; } d;
    u_long128 q;
    u32 w[4];
    struct { u16 qwc; u16 id; u32 addr; u64 pad; } tag;
    struct { u32 u, v, pad[2]; } uv;
    struct { u32 x, y, z, flags; } xyz2;
} R2Qw;
typedef struct R2Pkt { R2Qw *base; R2Qw *cur; } R2Pkt; /* DMA packet being built: base is the tag quadword */
typedef struct R2Vt { u32 id; void *fn4; void *fn8; int wC; } R2Vt;


/* ---- batch 9 ---- */
/* g_MsCameraTracks starts at the first track in g_MsCameras. Keep its own
 * relocation while stepping between full camera states. */
typedef struct MsCameraTrackPair {
    MsCameraTrack rec[2];
    u8 tail[sizeof(MsCameraState) - 2 * sizeof(MsCameraTrack)];
} MsCameraTrackPair;
extern MsCameraTrackPair g_MsCameraTracks[];
struct R2Obj1A44;
typedef struct RcfxForce {
    u32 id;
    void (*destroy)(struct RcfxForce *);
    int w8, wC;
    void (*reset)(struct RcfxForce *, struct R2Obj1A44 *);
    void (*apply)(struct RcfxForce *, struct R2Obj1A44 *);
    s32 priority;
} RcfxForce;

typedef struct R2Obj1A44 {
    float time, step, endTime, fC;
    int count;
    float mass;
    Vec4 *positions;
    Vec4 *normals, *velocity, *force;
    int forceCount;
    RcfxForce **forces;
    int w30;
} R2Obj1A44;
typedef struct RcbgSprayFade {
    int state;
    int particleId;
    float rollThreshold;
    int duration;
    int elapsed;
} RcbgSprayFade;



/* ---- batch 10 ---- */
char *TkResolveMapFileName(u32 group, int idx);
int Yi_OpenHostFile(char *name);
int Yi_FileSeek(int a, int b, int c);
void Yi_FileClose(int a);
void *rcbgModelNew(void);
void rcbgModelCreateFromOMD(struct S2Vt *model, void *omd);
void rcbgModelSetScale(void *p, float v);
typedef struct R2OwnerBC { u8 pad0[0xBC]; void *fBC; } R2OwnerBC;

extern s32 g_BrndMulTable[];
extern s32 g_MsRandState[];
extern u16 g_BrndXorTable[];
extern s32 g_MsDebugFillColor;
float MsCalcChrDir(int id, BtlChr *c);
void Sg_DebugFill(int a);

float Ch_GetRot(Chr *chr);

void rcdtParseGetBin(RcdtParse *r, void *dst, int n);
void rcbgTrxInitImageTags(RcbgTrx *o);
void rcfxParticleClearForces(struct R2Obj1A44 *o);
void MsGetTransChrPos(BtlChr *c, float *v);
void MsSaveAddHP(int i, int v);
void MsSaveAddMP(int i, int v);
void Ch_SetPos3(Chr *chr, float x, float y, float z);
int MsCameraIDcheck(u32 a);
int MsSetCheckChange(int a, int b, int c, int d);

void *_rcRealloc(void *p, int size, const char *file, int line);

int AtelDecodeCommand(int id, int c);
void AtelDecodeSignal(int i, int v);
int AtelGetRequestLevel(int id);
void MsMotionProcess(void);
void MsBattleSpecial(void);


void MsVectorNormal2(float *dst, float *src, float *origin, float scale);


/* ---- batch 12 ---- */
void yiCopyVec4(void *dst, void *src);

typedef struct RcfxEdge {
    s32 a, b;
} RcfxEdge;

typedef struct RcfxSpring {
    RcfxForce base;
    int count;
    RcfxEdge *pairs;
    float *rest;
    float k, damp;
} RcfxSpring;

typedef struct RcfxGravity {
    RcfxForce base;
    u8 pad1C[4];
    Vec4 acceleration;
} RcfxGravity;

typedef struct RcfxDamp {
    RcfxForce base;
    float damping;
} RcfxDamp;

RcfxSpring *rcfxSpringNew(void);
void rcfxSpringInit(RcfxSpring *o);
void rcfxSpringFini(RcfxSpring *o);
void rcfxSpringSetCnt(RcfxSpring *o, s32 n);
void rcfxSpringResetStub(RcfxForce *base, R2Obj1A44 *particles);
void rcfxSpringCalc(RcfxForce *base, R2Obj1A44 *particles);
RcfxGravity *rcfxGravityNew(void);
void rcfxGravityInit(RcfxGravity *o);
void rcfxGravityCalc(RcfxForce *base, R2Obj1A44 *particles);
RcfxDamp *rcfxDampNew(void);
void rcfxDampInit(RcfxDamp *o);
void rcfxDampCalc(RcfxForce *base, R2Obj1A44 *particles);

typedef struct RcfxWind {
    RcfxForce base;
    u8 pad1C[4];
    Vec4 direction, variation;
    float interval;
    float startTime, endTime;
    float startValue, endValue;
    u8 pad54[12];
} RcfxWind;

RcfxWind *rcfxWindNew(void);
void rcfxWindInit(RcfxWind *o);
void rcfxWindSet(RcfxWind *wind, const Vec4 *direction, const Vec4 *variation, float windInterval);
void rcfxWindCalc(RcfxForce *force, R2Obj1A44 *particles);

void *rcbgFPm097New(void);
void rcbgFPm097Fini(void *p);
void *rcbgFPm173New(void);
void rcbgFPm173Fini(void *p);
void *rcbgFPm565New(void);
void rcbgFPm565Fini(void *p);
typedef struct RcfxNail {
    RcfxForce base;
    s32 count;
    s32 *indices;
    Vec4 *local, *target, *current;
    float lastTime;
    float (*anchor)[4];
} RcfxNail;

RcfxNail *rcfxNailNew(void);
void rcfxNailDelete(RcfxForce *force);
void rcfxNailInit(RcfxNail *o);
void rcfxNailFini(RcfxNail *p);
void rcfxNailUpdate(RcfxForce *force, R2Obj1A44 *particles);
void rcfxNailCalc(RcfxForce *force, R2Obj1A44 *particles);
void rcfxNailSetCnt(RcfxNail *o, s32 n);


extern u32 g_YiVramRegion2Start;
extern u32 g_YiVramRegion3Start;
extern u32 g_YiVramRegion0Start;
extern u32 g_YiVramRegion1Start;
extern u32 g_YiVramRegion2Next;
extern u32 g_YiVramRegion3Next;
extern u32 g_YiVramRegion0Next;
extern u32 g_YiVramRegion1Next;
extern u32 g_YiVramRegion2Limit;
extern u32 g_YiVramRegion3Limit;
extern u32 g_YiVramRegion0Limit;
extern u32 g_YiVramRegion1Limit;
extern u32 g_YiPsmt4PageCache;
extern u32 g_YiLastAreaStart;
extern u32 g_YiLastAreaNext;
extern u32 g_YiLastAreaEnd;

extern int g_GuideSize;
extern int g_GuidePosX;
extern int g_GuidePosY;
void rcbgGuideSetFlag8(struct RcbgGuide *sub, int a);
int Guide_HasMeshObject(struct RcbgGuide *sub);

R2Obj1A44 *rcfxParticleNew(void);
void rcfxParticleSetCnt(R2Obj1A44 *o, int n);
void rcfxParticleAddForce(R2Obj1A44 *particles, RcfxForce *force);
void rcfxParticleResetForce(struct R2Obj1A44 *o);

#endif
