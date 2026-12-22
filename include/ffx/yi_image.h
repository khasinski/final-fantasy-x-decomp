#ifndef FFX_T2_H
#define FFX_T2_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/id_map.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
#include "ffx/assert_funcs.h"

/* ---- yiImage resource manager (c_17EDC8, strings "yiImageRman_entry", "yiImage_loadTIM") ---- */
typedef struct YiImage {
    u32 flags;
    char name[0x104];
    u32 bp;                     /* 108: GS buffer pointer in 64-word units */
    u16 psm, tbw;
    u32 referenceCount;         /* 110: most referenced images upload first */
    u32 w114;
    s32 res;                    /* index into Sys597F00.res */
    s32 x, y;
    u32 fadeIndex;              /* 124: index into Sys597F00.ent or -1 */
    u8 pad128[4];
    u32 cbp;
    u16 clutPsm, clutFlag;
    u16 csa;
    u8 pad136[2];
    u16 clutIndex;
    u8 pad13A[2];
    u32 w, h;
    u8 *texData;
    void *clutData;
    u8 pad14C[4];
    u64 tex0, tex0Indexed;      /* 150: separate CLUT load for 4-bit textures */
    u64 regionRepeat, regionClamp;
    struct YiImage *next;
    u32 w174;
} YiImage;

/* GS pixel storage modes (libgraph names, see the SCE_GS_PSM* strings at 0x56CA78) */
#define SCE_GS_PSMCT32  0x00
#define SCE_GS_PSMCT24  0x01
#define SCE_GS_PSMCT16  0x02
#define SCE_GS_PSMCT16S 0x0A
#define SCE_GS_PSMT8    0x13
#define SCE_GS_PSMT4    0x14
#define SCE_GS_PSMT8H   0x1B
#define SCE_GS_PSMT4HL  0x24
#define SCE_GS_PSMT4HH  0x2C

int yiImageVramAlloc(Q3Res *r);
int yiImageTakeLastPage(Q3Res *r, YiImage *img);
int yiImageRman_serch(Sys597F00 *s, Q3Res *r, YiImage *img);
u32 yiImage_AllocVram(u32 size, int psm);
int yiIsPow2(int mask);
int yiPow2Ceil(int a);
int yiImageRectFree(Q3Res *r, YiImage *list, YiImage *img);
int yiImage_dumpall(Sys597F00 *s);
/* names of the pixel storage modes, terminated by a NULL name */
typedef struct YiPsmName { char *name; u32 psm; } YiPsmName;
extern YiPsmName g_YiPsmNameTable[];
int func_002EF240(char *fmt, ...); /* newlib printf (vfprintf on _REENT->_stdout) */
extern char g_YiImageDumpModeFmt[]; /* "mode : '%s' BP:%04x" */
extern char g_YiImageDumpNameFmt[]; /* "    name : '%s'" */
extern char g_YiImageDumpRectFmt[]; /* "        (bx,by,w,h)(%03d,%03d,%03d,%03d)" */
extern char g_YiImageDumpClutFmt[]; /* "        (CLUT BP:0x%04X OFFSET:%02X)" */
extern char g_YiImageDumpTotalFmt[]; /* "..total %5.1f%% used." */
extern char g_YiImageRmanEntryAssertName[]; /* "yiImageRman_entry" */
extern char g_YiImageRmanColorModeMsg[]; /* "Invalid color mode" */
extern char g_YiImageGsMemOverflowFmt[]; /* "GSmem overflow.(%dx%d)\n'%s'" */
extern char g_YiImageGsMemOverflowMsg[]; /* "GSmem overflow." */

/* ---- fork A ---- */
extern char g_YiFileReadErrorMsg[]; /* "Read Error" */
void sceVu0RotMatrixZ(void *dst, void *src, float a); /* rotations of a matrix, by axis */
void sceVu0RotMatrixX(void *dst, void *src, float a);
void sceVu0RotMatrixY(void *dst, void *src, float a);
int yiAnim_StartGroupAnim(void *p, int a, int b, int c);
/* ---- end fork A ---- */

/* ---- fork C ---- */
/* 16-byte chunk header of the rcbg binary data ("YNED", "YNGM", ... tags in g_rcbgChunkTags) */
typedef struct YnChunk {
    char tag[4];
    int size;      /* payload size in 16-byte units */
    u16 h8;
    u16 index;     /* 0xA */
    u8 padC[4];
} YnChunk;
extern char *g_rcbgChunkTags[]; /* NULL-terminated chunk tag table */
extern char g_RcbgMainSrcFileName[]; /* "rcbgMain.c" */
extern char g_RcbgMainErrorFmt[]; /* "Error in %s, line %d: " */
extern char g_RcbgBinHeaderErrorMsg[]; /* "Bin Data: Header Error" */
int func_002F0A58(const char *a, const char *b, unsigned n); /* newlib strncmp (as called by _findenv_r) */
int rcbgChkId(char *tag);
void rcdtParseInit(W3Reader *cs);
void rcdtParseSet(W3Reader *cs, W3Pair *p);
W3Pair *rcdtChunkNew(void);
W3Reader *rcdtParseNew(void);
void rcdtParseSetMode(W3Reader *r, int mode);
int rcdtParseGetMode(W3Reader *r);
void rcbgPreInit(void);
void rcbgPreLoad(W3Reader *r);
void rcbgSceneLoad(W3Pool *p, W3Reader *r);
void rcbgSceneModelLoad(W3Pool *owner, W3Reader *r);
void rcbgSceneTrxLoad(W3Pool *owner, W3Reader *r);
W3ImgPair *rcbgFpTrxTexNew(void);
void rcbgPreAddObject(void *o);
#define W3_CORE() (g_pMainWork != 0 ? g_pMainWork->core : 0) /* core of the global owner, or 0 */
void rcbgTrxLoad(W3Img *o, W3Reader *r);
void rcbgTrxTexLoad(W3ImgPair *o, W3Reader *r);
W3Item *rcbgSceneGetObject(W3Pool *p, int id, int n);
void rcbgSceneDelObject(W3Pool *p, W3Item *o);
void rcbgSceneDelObjects(W3Pool *p, int id);
void rcbgSceneProc(W3Pool *p);
void rcbgSceneProcLayer(W3Pool *p);
void rcbgSceneDrawLayer(W3Pool *p);
void func_00199620(void *pool, void *unused);
void func_00199630(W3Pool *p, int a, int b);
void rcbgSceneSetChadist(W3Pool *p);
void rcbgSceneWaveC0Update(W3Pool *p);
void rcbgSceneWaveDCProc(W3Pool *p);
void rcbgLayerProc(W3Voice *v);
extern char g_RcbgSceneSrcFileName[];
void *_rcCalloc(int n, int size, const char *file, int line); /* allocator taking the caller's file/line */
void *rcbgGuideNew(void);
void func_001910A0(void);
void func_001910A8(void);
void rcbgDebugDraw(void);
void rcbgPreFini(void);
void func_00198F10(void);
void func_00198F38(void);
void func_00198F60(void);
void rcbgGuideDelete(void *p);
void Yn_BattleCaptureNum(void);
void rcbgPreAddFpObjects(void);
extern float g_RcbgScreenWorldMatrix[16];
extern float g_RcbgClipWorldMatrix[16];
/* polygon record of an RSD model (0x60 bytes) */
typedef struct RsdPrim {
    u32 flags;     /* bit0: set from the first value of the record */
    u32 vtx[4];    /* vertex indices */
    u32 nrm[4];    /* normal indices */
    int tex;       /* 0x24: texture index, -1: none */
    u8 pad28[8];
    struct RsdUV { int u, v; } uv[4]; /* 0x30 */
    u8 col[4][4];  /* 0x50: RGBA per vertex */
} RsdPrim;

typedef struct RsdUV RsdUV;
/* RSD model description loaded by func_0019E248 (strings "rcdtRsd2.c", "rcdtRsdLoad") */
typedef struct RsdData {
    int nvtx;
    Vec4 *vtx;
    int nnrm;
    Vec4 *nrm;
    int nprim;
    RsdPrim *prim;
    int count;     /* 0x18: entries of names */
    char **names;  /* 0x1C */
} RsdData;
typedef struct RsdKeys { u8 *key[7]; } RsdKeys; /* NULL-terminated keyword table */
extern RsdKeys g_RcdtRsdKeys; /* DEBT(CAST): the original is probably an initialised local array; kept as extern data */
extern char g_RcdtErrorFmt[]; /* "Error in %s, line %d: " */
extern char g_RcdtRsdNotFoundMsg[]; /* "rcdtRsdLoad : File not found." */
extern char g_RcdtRsdSeparators[]; /* "[]=" */
extern char g_RcdtRsdLoadPlyNotFoundMsg[];
extern char g_RcdtExtMat[]; /* "mat" */
extern char g_RcdtExtMa2[]; /* "ma2" */
extern char g_RcdtRsdLoadMatRsdNotFoundMsg[]; /* "rcdtRsdLoad::LoadMatRsd : File not found." */
extern char g_RcdtRsdAssertFmt[]; /* "Assertion failed : %s, file:%s, line:%d" */
extern char g_RcdtRsdAssertPolygonCount[]; /* "cnt == self->m_cntPolygon" */
extern char g_RcdtRsdLoadMatRsd2NotFoundMsg[];
extern char g_RcdtTm2SrcName[];
int strcasecmp(const char *a, const char *b); /* newlib strcasecmp (tolower compare) */
void rcdtRsdLoad_LoadMatRsd(RsdData *d, char *file);
void rcdtRsdLoad_LoadMatRsd2(RsdData *d, char *file);
int rcdtChunkLoadFromFile(W3Pair *p, char *file);
char *func_002F0DD0(char *s, int c); /* newlib strrchr */
void yiStrToLower(char *s);
void rcdtRsdLoad_LoadPly(RsdData *d, char *file);
void rcdtRsdLoad_LoadMat(RsdData *d, char *file);
/* TIM2 picture header (strings "rcdtTm2.c", "Image Type Error") */
typedef struct Tim2Pic {
    u32 totalSize;
    u32 clutSize;
    u32 imageSize;
    u16 headerSize;
    u16 clutColors;
    u8 picFormat;
    u8 mipMaps;
    u8 clutType;
    u8 imageType;   /* 4: 4 bit, 5: 8 bit */
    u16 width;
    u16 height;
    u64 gsTex0;
    u64 gsTex1;
    u32 gsRegs;
    u32 gsTexClut;
} Tim2Pic;
typedef struct Tim2FileHeader {
    u32 magic;
    u8 version, format;
    u16 pictureCount;
    u8 reserved[8];
} Tim2FileHeader;

int rcdtTm2GetPsm(Tim2Pic *pic);

typedef struct Tim2Img {
    Tim2FileHeader fileHdr;
    Tim2Pic pic;
    void *image;   /* 0x40 */
    void *clut;    /* 0x44 */
    int texType;   /* 0x48: from rcdtTm2GetPsm */
    u8 pad4C[4];
} Tim2Img;

void rcdtTm2Init(Tim2Img *image);
void rcdtTm2Fini(Tim2Img *image);
extern char g_RcdtTm2ErrorFmt[]; /* "Error in %s, line %d: " */
extern char g_RcdtTm2NotFoundMsg[]; /* "File not found" */
extern char g_RcdtTm2ImageTypeErrorMsg[]; /* "Image Type Error" */
void rcdtTm2ClutAlphaToPs2(void *clut);
int rcdtTm2LoadEx(Tim2Img *o, char *file, int swizzle);
void rcdtTm2CopyRect(Tim2Img *t, u8 *dst, int x, int y, int w, int h);
int sceGsExecLoadImage(void *packet, void *src); /* same as r0.h; sceGsExecLoadImage-like */
typedef struct Tim2Clut16 { u32 c[16]; } Tim2Clut16; /* a 16 colour CLUT */
/* polygon written into the model by func_00195C58 */
typedef struct GuidePoly { u8 col[3][4]; u16 v[3]; u16 h12; } GuidePoly;
/* the W3Sub object (0x80 bytes, see rcbgGuideNew). DEBT(NAME): guess */
typedef struct W3Sub GuideMap;
extern char g_RcbgGuideSrcFileName[];
extern char g_RcbgGuideTooManyPolygonsFmt[]; /* "Guide Map Error:ID MAP no POLYGON oosugi desu!! [%d MAX:%d]" */
void rcbgModelCreateOnePrimH(S2Vt *m, int type, int n, int nvtx, int normals);
void rcbgRestoreReg(void);
void rcMat4fSetTranslate(float *matrix, float x, float y, float z);
void rcMat4fSetTranslateVec3f(void *out, float *v);
void rcBBoxSet(W3Obj20 *box, Vec4 *v, int n);
float rcBBoxGetShortConvertScale(W3Obj20 *box);
void rcbgModelFToS0(void *dst, Vec4 *v, int n, float f);
void rcbgGuideSetModelSub(GuideMap *g);
void func_00195C58(GuideMap *g);
/* ---- end fork C ---- */

/* ---- fork E ---- */
extern u8 g_BtlCommandActor;
int AtelGetMyBufferSize(ScrBlobQ *bin);
void AtelBattleSetUp(ScrBlobQ **bins, s32 *scriptFlags, int count, void *vars, void *localWork, void *actorWork, int ctrl_id, AtelCtrlHook onEvent);
void MsBattleError(char *name);
void MsAtelUpdate0(EvGameState *ctrl);
void MsAtelUpdate1(EvGameState *ctrl);
void MsAtelUpdate2(EvGameState *ctrl);
extern u8 g_MsAtelBattleWorkBuf[];
extern u8 g_MsAtelActorWorkBuf[];
extern char g_MsAtelActorWorkMemLabel[]; /* "act_work" */
extern char g_MsAtelLocalWorkMemLabel[]; /* "act_local" */
extern char g_MsAtelCamWorkErrMsg[]; /* "cam" */
/* ---- end fork E ---- */

/* ---- fork B ---- */
#include "ffx/yi_scene_ext.h"
#include "ffx/field_particle.h"
/* Event-script operation table g_AtelNativeTableId8. */
int func_002EF240(char *fmt, ...);
extern char g_YiFpBindPosDebugFmt[]; /* "**** mpfpbindpos id:%d pos:%f,%f,%f" */
void AtelBindFp(Actor *a, int b, int c);
void AtelBindFpPos(Actor *a, int id, float x, float y, float z);
void AtelBindFpOff(Actor *a, int v);
void Atel_JumpToEntrance(int v);
void yiGetBackColor(int *v);
void func_00173828(float *x, float *y, float *z);
void yiGetFogColor(int *v);
void yiSetFogParam(float x, float y, float z);
void yiSetFogColor(int *v);
int yiCheckDObj(int v);
void yiSetRenderParam(int v);
void func_001750E8(float a, float b, float c, float d);
void func_00175110(float a, float b, float c, float d, float e, float f);
void Native_MapSpriteWaitEnd(Actor *a, AtelOpState *op, ScriptCtx *ctx);
void func_0019BBA0(int v);
int Yn_MapPartAnimeGetCount(int idx);
void Yn_PreBgSetScrOffset(float a, float b);
float func_0019C5C0(void);
float Yn_SceneGetBC(void);
void func_0019C630(int idx, float f, int a, int b, int c);
void Yn_SceneWaveC0Stop(void);
void Yn_PreBgSetScrBank(float f);
float Yn_SceneGetAC(void);
void Yn_SceneSetDC(int idx, float a, int b, float c);
void Yn_SceneWaveDCStop(void);
void YnMapChain_clearBit0(void);
void Yn_MapPartScaleTo(int idx, float a, float b, int c);
void Yn_MapPartMoveTo(int idx, float a, float b, int c);
void Yn_GuideMapSetMapNo(int v);
void pppFpDispDebug_thunk(void);
void pppFpIDfree(u16 id);
void pppFpIDonAll(void);
void pppFpFreeAll(void);
void pppFpGrpForceOff(u16 id);
/* debug dumps of c_18EF98 (printf stub rcPrint) */
typedef struct RsdPoly { s32 type; s32 v[4]; u8 pad14[0x10]; s32 w24; u8 pad28[0x38]; } RsdPoly; /* 0x60 bytes */
typedef struct Rsd { s32 nvert; float (*vert)[4]; s32 nnorm; float (*norm)[4]; s32 npoly; RsdPoly *poly; } Rsd;
typedef struct OmdPrimSize { u8 size[8]; } OmdPrimSize;   /* byte stride for each primitive type */
typedef struct OmdPrimName { char *name[8]; } OmdPrimName; /* "OMD_G3", "OMD_G3L", ... */
extern OmdPrimSize g_RcbgOmdPrimSizes;
extern OmdPrimName g_RcbgOmdPrimTypeNames;
extern char g_RcDumpTex0TextureFmt[], g_RcDumpTex0ClutFmt[], g_RcdtRsdDumpBeginMsg[], g_RcdtRsdDumpVertexCountFmt[], g_RcdtRsdDumpVectorFmt[], g_RcdtRsdDumpNormalCountFmt[], g_RcdtRsdDumpPolygonCountFmt[], g_RcdtRsdDumpPolygonFmt[], g_RcdtRsdDumpEndMsg[];
extern char g_RcbgOmdDumpHeaderMsg[], g_RcbgOmdDumpFlagFmt[], g_RcbgOmdDumpAddrsFmt[], g_RcbgOmdDumpCountsFmt[], g_RcbgOmdDumpAlphaFmt[], g_RcbgOmdDumpReservedFmt[], g_RcbgOmdDumpVnaFmt[], g_RcbgOmdDumpPrimHeaderMsg[];
extern char g_RcbgOmdDumpPrimTypeFmt[], g_RcbgOmdDumpPrimCountFmt[], g_RcbgOmdDumpPrimTexFmt[], g_RcbgOmdDumpPrimTex0Fmt[], g_RcbgOmdDumpEndMsg[], g_RcFopenModeWriteText[];
extern W11File *g_RcBBoxDumpFile;
W11File *func_002ED670(const char *file, const char *mode); /* fopen */
struct W11File;
int func_002ED128(struct W11File *fp);
/* GIF packet helpers of c_1921B8 (R2Pkt = DMA packet being built) */
typedef struct R2DbgWork { u8 pad0[0x174]; char dir[1]; } R2DbgWork; /* DEBT(NAME): only the members used so far */
void rcPacketDataInit(R2Pkt *pkt);
void rcPacketDataOpenAdr(R2Pkt *pkt, void *buf);
int rcPacketDataCloseAdr(R2Pkt *pkt);
void rcPacketDataDraw(R2Pkt *pkt);
int rcLog2(int n);
R2Qw *func_00192848(R2Qw *p);
void rcbgPalInit(RcPaletteAnimation *p);
void func_00198880(RcPaletteAnimation *p);
void *func_0011D678(s32 size);
extern char g_RcbgMapIdPathFmt[];
/* debug work area; its pointer is kept at the fixed address 0x02000088 (devkit memory above the 32 MB of retail RAM) */
#define R2_DBGWORK (*(struct R2DbgWork **)0x02000088)
void rcbgLayerInit(W3Voice *v);
/* frame-animation block at W3Voice+0x90 (0x20 bytes, cleared by rcbgAnimeInit) */
void rcbgAnimeSetDataCnt(R2Anim *a, int n);
void rcbgAnimeInit(R2Anim *a);
void rcbgLayerAnimeFini(R2Anim *a);
extern char g_RcbgAnimeSrcFileName[];
W3Img *rcbgTrxNew(void);
void rcbgTrxLoad(W3Img *o, W3Reader *r);
void rcbgLayerLoad(W3Voice *v, W3Reader *r);
void rcbgLayerLoadCalcCenter(W3Voice *v);
void rcbgModelLoad(S2Vt *o, W3Reader *r);
extern char g_RcbgLoadSrcFileName[];
/* ---- end fork B ---- */

/* ---- fork D ---- */
float sqrtf(float x);
float func_002E8370(float x); /* atanf (newlib s_atan.c) */
int MsVectorGetSide(float nx, float nz, float dx, float dz);

typedef struct R2MoveOut {
    u8 pad_00[0x30];
    float pos[3];
    u8 pad_3C[0x30];
    float dy;
} R2MoveOut;
void MsCameraFocusWeights(MsCameraTrack *rec, MsCameraArea *area);
/* ---- end fork D ---- */

#endif
