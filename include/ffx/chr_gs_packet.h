#ifndef FFX_V0_H
#define FFX_V0_H
/* declarations added by worker v0 (round 8) */

void Ch_RomReadEventMGRPcb(CdReadRequest *req);

/* GS register images (field layout of the Sony libgraph sceGs* types) */
typedef struct V0GifTag {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} V0GifTag;

typedef struct V0GsBitbltbuf {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} V0GsBitbltbuf;

typedef struct V0GsTrxpos {
    unsigned long SSAX : 11;
    unsigned long pad11 : 5;
    unsigned long SSAY : 11;
    unsigned long pad27 : 5;
    unsigned long DSAX : 11;
    unsigned long pad43 : 5;
    unsigned long DSAY : 11;
    unsigned long DIR : 2;
    unsigned long pad61 : 3;
} V0GsTrxpos;

typedef struct V0GsTrxreg {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} V0GsTrxreg;

typedef struct V0GsTrxdir {
    unsigned long XDIR : 2;
    unsigned long pad2 : 62;
} V0GsTrxdir;

/* DMA tag + VIF DIRECT + GIF A+D list that sets up a host->local image transfer (0x60 bytes) */
typedef struct V0GsLoadPk {
    /* 0x00 */ u32 dma[2];
    /* 0x08 */ u32 vif0;
    /* 0x0C */ u32 vif1;
    /* 0x10 */ V0GifTag giftag;
    /* 0x20 */ V0GsBitbltbuf bitbltbuf;
    /* 0x28 */ long bitbltbufaddr;
    /* 0x30 */ V0GsTrxpos trxpos;
    /* 0x38 */ long trxposaddr;
    /* 0x40 */ V0GsTrxreg trxreg;
    /* 0x48 */ long trxregaddr;
    /* 0x50 */ V0GsTrxdir trxdir;
    /* 0x58 */ long trxdiraddr;
} V0GsLoadPk;

typedef struct ChrTextureUpload {
    /* 0x00 */ V0GsLoadPk pk;
    /* 0x60 */ u32 data;
    /* 0x64 */ u16 tbw;
    /* 0x66 */ u16 blocks;
    /* 0x68 */ s16 fixedBase;
    /* 0x6A */ u16 tbp;
    /* 0x6C */ union { int i; u16 h; } n; /* DEBT(TYPE): written as int, read back as u16 */
} ChrTextureUpload;

void Sg_GsloadSetBase(ChrTextureUpload *t);
void Sg_GsloadInitPacket(V0GsLoadPk *p, int dbw, int dpsm, int dsax, int dsay, int rrw, int rrh);
void Ch_TextureSetImage(ChrTextureImage *h, ChrTextureUpload *t);
void Ch_TextureSetClut(ChrPaletteSource *in, ChrTextureUpload *t);

/* GS register numbers and value builders (Sony libgraph names/layout) for the c_11D178 writers */
#define GS_REG_RGBAQ      0x01
#define GS_REG_XYOFFSET_1 0x18
#define GS_REG_XYOFFSET_2 0x19
#define GS_REG_ZBUF_2     0x4F
#define GS_REG_TEX1_1     0x14
#define GS_REG_ALPHA_1    0x42
#define GS_REG_TEST_1     0x47
#define GS_REG_TEST_2     0x48
#define SCE_GS_PSMZ24     0x31
#define SCE_GS_SET_RGBAQ(r, g, b, a, q) \
    ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
void Sg_GsRGBAQZ(int r, int g, int b, int a, int q);
void Sg_GsZBUF(int zmsk);
void Sg_GsZBUF2(int zmsk);

/* Clear a command with one quadword store before the cursor is read again. */
static inline void sgClearQword(u_long128 *slot)
{
    *slot = 0;
}

extern s32 g_SgGsPacketStartIdx;    /* index of the open GIF tag in g_SgGsPacket */
extern GsDmaPkt *g_SgGsPacketHead; /* the open GIF tag (NLOOP patched when the list is closed) */

s32 Native_0110_MsgGetInputValue(Actor *a, AtelOpState *op, ScriptCtx *ctx);

s32 sg_getdbtype(int kind);

extern char g_CacheExist2AssertName[], g_CacheFileMissingFmt[]; /* message strings of Cache_Exist2 */

void Atel_SetLevelVectors(Actor *a, float x, float y, float z); /* same as q1.h */

void Atel_SetSpritePos(int i, int a, int b);
void Atel_SetSpriteScale(s32 a, float x, float y);
void TOSetMacroCommandBaseType(int r, int c, int v);
void TOSetMacroCommandNumber(int r, int c, MenuMacroValue v);
void AtelSetEncountBattleEndStatus(s32 a, s32 b, s32 c);

void AtelSetCurMoveDuration(Actor *a, float v);
void AtelSetCurMoveProgress(Actor *a, float v);

void AtelSetPos3d(Actor *a, int flag, float x, float y, float z); /* same as q1.h */

void Atel_CalcSpline(float *out, ScriptSpline *path, float f); /* same as q1.h */
void Atel_CalcSpline3(float *out, ScriptSpline *path, float f); /* same as q1.h */

int Math_InRadius(float w, float x, float y, float z);
float Math_WrapAngle(float a);
float Math_MinAbs(float a, float b);
void Atel_SetSpriteColor(int v, int b, int c, int d); /* DEBT(TYPE): asm (c_14C478); argument roles unknown */

void Math_PolarToVector(float *out, float a, float b, float c); /* DEBT(TYPE): asm, argument roles from the caller */

float sqrtf(float x); /* libm, linked at 0x2E9708 */
void Script_GetWorkerPos(int id, float *px, float *py, float *pz);

int Math_FacingWithin(float a, float b, float c, float d, float e, float f);

#endif
