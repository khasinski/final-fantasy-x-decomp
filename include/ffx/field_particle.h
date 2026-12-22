#ifndef FFX_S2_H
#define FFX_S2_H

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/rcef_obj.h"
#include "ffx/types.h"

typedef struct S2Load {
    s32 w0;
    u32 buf;
    s32 w8;
    u32 state;
} S2Load;

extern u32 yiImage_AllocVram(u32 a, int b);

float AtelGetRotYawFromID(int id);

extern char g_MsCountryNameJp[], g_MsCountryNameUs[], g_MsCountryNameDe[], g_MsCountryNameFr[], g_MsCountryNameIt[], g_MsCountryNameEs[], g_MsCountryNameUk[];

typedef struct FieldParticleEntry {
    s16 id;
    s16 arg;
    s16 arg2;
    u8 type;
    u8 active;
    u8 pad08[8];
    Vec4 position;
    Vec4 rotation;
    Vec4 scale;
} FieldParticleEntry;

float spline_get_near_point_init(ScriptSpline *sp, float x, float y, float z, int flag);
float spline_get_near_point(ScriptSpline *sp, float x, float y, float z, float *ox, float *oy, float *oz, int flag);

extern void rcbgFPmGetMatrix(FieldParticleEntry *e, void *sub);

extern int g_MsBattleDataLang, g_MsBattleReadState, g_MsBattleReadStep;
extern void MsBattleExe(int a, int b, int c, int d);
extern int MsBtlReadSetScene(void);
extern void MsBtlScriptRecordShift(void);
extern int Kernel_LoadTables(int a);
extern int MsImportantRead(void);
extern void MsWeaponNameRead(void);
extern void eiAbmSetLang(void);

extern char g_MsCommandMemLabel[], g_MsPlyRomMemLabel[], g_MsAutoAbilityMemLabel[], g_MsItemMemLabel[], g_MsMonMagic1MemLabel[], g_MsMonMagic2MemLabel[];
extern int MsGetFileSize(int a, int b, int c);

extern int MsGetChrOrgCenterPos(int id, float *pos);
extern float MsGetChrTargetDir(int id, float f);
extern void MsGetChrPredictPos(int id, float *pos);
extern void MsSubPoint(float *dst, float *a, float *b);
extern void MsAddPoint(float *dst, float *a, float *b);

typedef struct S2Ctx {
    u8 pad0[0x67F38];
    u32 mode;
} S2Ctx;


extern u32 g_YiClutCbp, g_YiClutCsaCounter, g_YiClutIndex;
extern int yiImage_GSmallocclut(int n);
extern int yiClutAlloc_get256(int mode);
struct R2Sys460;
struct R2Quad;
extern void yiClutAlloc_copy256(struct R2Sys460 *o, struct R2Quad *src, int idx);
extern void yiClutAlloc_copy16(struct R2Sys460 *o, struct R2Quad *src, int idx, int sub);
extern int sceGsSetDefLoadImage(void *buf, short h, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f);

extern void rcefScaleMatrix100(float *v);
extern int rcefGetChrElemNo(int a, int b);
extern void rcefGetChrPos(int a, int b, float *c);
extern void rcefGetChrPosY0(int a, int b, float *c);

extern float MsPointLen2D(float *a, float *b);
extern void MsAtelRegistInit(void);extern char g_YiReadMapFileFmt[], g_RcbgPreBgHiResoMsg[];
extern int Yi_FileGetSize(int h);
extern int Yi_ReadFileChunked(int h, char *buf, int size);
void rcbgSceneChkLayer(W3Pool *t);
void rcbgSceneChkSortLayer(W3Pool *t);
extern void rcPrint(char *fmt, ...);extern void rcbgPreDummyInit(void);
extern void rcbgFpSaveSub(void);
extern void rcbgPreAddFp(int a);
extern int MsBattleGetNum(void);
extern void *rcefObjNew(void);
extern void rcefObjInit(void *p);
extern void rcefTaskCtrlAdd(W3Task *t, W3Task *n);/* DEBT(CAST): the 32 twelve-byte command records at D_003172F0 + 0x15D0 (GameState.ent starts 8 bytes earlier) */
typedef struct S2Cmd { u8 b0, b1, b2, b3, b4, pad5; u16 h6; int w8; } S2Cmd;
#define S2_CMDQ ((S2Cmd *)((u8 *)&D_003172F0 + 0x15D0))
extern void MsBtlReadCueManage(void);typedef struct S2RecTail { u8 pad0[0x5B0]; struct { u8 b0; u8 pad1[0x23]; } e[3]; } S2RecTail;
extern void MsAtelCameraPriority(int a, int b, int c, int d);extern char g_RcbgLoadSrcFileName[], g_RcbgPreSrcFileName[];
extern float eff_sin_t[];
extern void rcbgSceneInit(W3Pool *p);
extern float D_00313910[16];

extern void rcefObjCalcLocalMatrix(RcefObj *o);
extern void rcefObjCalcWorldMatrix(RcefObj *o);
extern void rcefParProc(void *b);
extern void rcefAnimeProc(void *b);
void rcefParInit(RcefPar *o);
void rcefAnimeInit(RcefAnimation *o);
void rcefModelInit(RcefDrawObj *o);
void rcefObjDraw(RcefDrawObj *o);
extern void rcefModelFini(void *b);
extern void rcefParFini(void *b);
extern void rcefAnimeFini(void *b);

extern void rcbgTrxSetRegs(void *o, int a, int b, int c, int d, int e, int f, int g);
extern void rcbgTrxAllocEntries(void *o, short a, short b, short c, int d);
typedef struct RcModelPartDesc {
    s32 type;
    s32 count;
    s32 flags;
} RcModelPartDesc;

typedef struct RcModelDesc {
    s32 num_parts;
    RcModelPartDesc *parts;
    s32 num_vtx;
    s32 num_nrm;
} RcModelDesc;

typedef struct RcModelHdr {
    s32 w00;
    s32 partsOffset;
    s32 verticesOffset;
    s32 normalsOffset;
    s16 primitiveCount;
    s16 vertexCount;
    s16 normalCount;
    u8 b16;
    u8 b17;
    s16 h18;
    s16 h1A;
    s32 w1C;
} RcModelHdr;

typedef struct RcModelPartHdr {
    s8 b00;
    s8 type;
    s16 count;
    u8 flags;
    u8 b05;
    u8 b06;
    u8 b07;
    u64 d08;
} RcModelPartHdr;

typedef struct RcQuad {
    u8 color[16];
    u16 v[4];
    s16 uv[4][2];
} RcQuad;

/* The model constructor writes draw ID and color components byte by byte. */
typedef struct RcDrawSetup {
    s32 w00;
    sptr p04;
    u8 b08;
    u8 b09;
    u8 b0A;
    u8 b0B;
    s16 h0C;
    s16 h0E;
    s32 w10;
    s32 w14;
    u8 c18[4];
    u8 c1C[4];
    void *p20;
    u8 pad24[0xC];
    void *p30;
    u8 pad34[0x10];
    s32 w44;
    u8 pad48[0x28];
} RcDrawSetup;

typedef struct S2Vt {
    u32 id;
    void (*destroy)(void *);
    void (*update)(struct S2Vt *);
    void (*draw)(struct S2Vt *);
    u32 flags;
    RcModelHdr *data;
    u8 pad18[8];
    union {
        OpMdDrawReq request;
        RcDrawSetup setup;
        u8 bytes[0x70];       /* complete block read by rcbgModelLoad */
    } drawState;
    W3Obj20 v90;
    float fB0, fB4, fB8, fBC;
    float matC0[16];
    float mat100[16];
} S2Vt;
extern void rcbgModelDelete(void *p);
void rcbgModelCreate(S2Vt *o, RcModelDesc *desc);
void rcbgModelSetAlpha(S2Vt *model, s32 alpha);
void rcbgModelProcStub(S2Vt *model);
RcModelPartHdr *rcbgModelGetPrimHeader(S2Vt *model, int n);
u8 *rcbgModelGetPrim(S2Vt *model, int n);
void rcbgModelDraw(S2Vt *model);
extern void rcbgModelInit(void *p);
extern char g_MsFootDataMemLabel[];
extern float MsVectorLen(float *v);
extern void MsMulVector(float *v, float f);
extern char g_MsBtlItemGetMemLabel[], g_MsBtlPlyWinMemLabel[];
extern char g_RcPacketSrcFileName[];
extern s8 g_BtlDebugPcFileTblSelect;
extern char D_00319438[], g_MsCdromCdFndPathFmt[], g_MsCdromLcFndPathFmt[];
#define S2_PcFileTblSet(s, n) (((void (*)(char *, int))PcFileTblSet)((s), (n))) /* DEBT(CAST): C definition takes one int, the original callers pass a string and a count */
extern void rcfxParticleFiniForces(void *o);
extern char g_RcbgTrxTexSrcFileName[], g_RcfxSpringSrcName[], g_RcfxNailSrcName[];
extern void rcbgTrxTexDelete(W3ImgPair *p);
extern void rcbgTrxTexInit(W3ImgPair *p);
extern void rcbgTrxTexFini(W3ImgPair *p);
extern char g_RcbgFPSrcFileName[], g_RcdtSrcFileName[];
struct R2Vt2;
extern void rcbgFPm097Init(struct R2Vt2 *p);
extern void rcbgFPm173Init(struct R2Vt2 *p);
extern void rcbgFPm565Init(struct R2Vt2 *p);
extern void rcbgFPm097Delete(void *p);
extern void rcbgFPm173Delete(void *p);
extern void rcbgFPm565Delete(void *p);
extern void rcdtRsd2Delete(void *p);
extern int MsBtlGetPos(int mode, BtlChr *chr, int a2, int type, int idx, float *out);
extern float MsNearRag(float a, float b);
#define S2_MsGetMon(i) MsGetMon(i)
extern char g_MsBtlChrMemLabel[], g_MsBtlWeaponMemLabel[];
extern void MsBtlChrGetMem(void);
extern void MsHideArm(int id, int a);
extern s8 Ch_ModelSetHide(Chr *chr, s32 i, s32 v);
extern int MsAtelSetHandlerByte(int a, int b, int c, int v);
extern int MsAtelRegist(int a, const void *name, ScrBlobQ *script);
extern void MsBtlListInit(void);
extern u8 *AtelGetBattleIdAdrs(int id);
extern int MsBindCamera(Actor *a, int kind, int i);
extern void MsAtelSetUp(int a);
extern void MsAtelActorWorkInit(int a, int b, int c);
extern int MsChrDispose(int id, BtlChr *c, int flags);
extern int Ch_DataReadSync(int h);
extern int MsCDreadWeapon(int id, BtlChr *c, int mode);
extern void MsBtlReadPlayerProcess(int id, int v);
extern void MsBtlReadMonsterProcess(int id, int v);
extern void *MsBtlWeaponRegist(int chr_id, int a1, int slot);

/* DEBT(TYPE): in[] is really 64 entries overlapping t0..; sizes fixed to match stride 0x720 */
typedef struct { int a, b, c, d, e, f, g; } S2ClrIn;
typedef struct { int w00, w04, w08, w0C, w10, w14, w18, w1C, w20; S2ClrIn in[63]; int t0, t1, t2, t3, t4, t5; } S2ClrEnt;
typedef struct { char pad[0xA0108]; S2ClrEnt e[64]; } S2ClrBig;


void AtelExecReturn2(int id, int b, int c);

#endif
