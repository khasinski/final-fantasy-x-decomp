#ifndef FFX_S0_H
#define FFX_S0_H

#include "common.h"

/* c_1008D8: 8-byte rodata strings (resource-name suffixes: "skl", ...) */
extern char g_ChrDbNameSkl[];
extern char g_ChrDbNamePc[];
extern char g_ChrDbNameMon[];
extern char g_ChrDbNameNpc[];
extern char g_ChrDbNameSum[];
extern char g_ChrDbNameWep[];
extern char g_ChrDbNameObj[];

s32 Ch_SetMotionSeq(Chr *chr, void *arg, s32 id, s32 x, s32 y);

/* c_126830 */
extern char g_AtelChNDataDisposeFmt[];
u32 AtelGetBindMaskStatus(void);
void Atel_SetBindMask(int id); /* v0: was u16; the asm compares and divides it signed */
int Ch_DataReadSync(int chr);
int func_002EF240(const char *fmt, ...);
void MsBindOffCamera(Actor *a);

/* c_1402F8 */
void Atel_CheckLineTouch(Actor *a, ActorBind *op, Actor *t);
void Atel_CheckLineCrosses(Actor *a, ActorBind *op);
void Atel_CheckBoxTrigger(Actor *a, ActorBind *op, Actor *t);
int Atel_CheckBoxTouch(Actor *a, ActorBind *op);
void Atel_MoveUpdate(Actor *a, ActorBind *op);
void Atel_TurnUpdate(Actor *a, void *op);
void AtelApplyMoveToChr(Actor *a, ActorBind *op);
void AtelApplyChrRot(Actor *a, ActorBind *op);
void Atel_ApplyPolarMove(Actor *a, ActorBind *op);
int Atel_CheckTouchTalk(Actor *a, ActorBind *op, Actor *t);

/* DEBT(NAME): result block written by the 0x1406F0/0x140878 opcode handlers */
typedef struct OpVec3 {
    u8 pad00[0x1F];
    u8 b1F;
    u8 pad20[0xC];
    s16 v[3];
} OpVec3;

extern char g_SgMemUsageSrcPath[]; /* "src/main/mem.c" */

/* c_117E18: 16-byte screen-effect slot of g_SgFxSlots[5] (fades / ramps). DEBT(NAME): guessed names */
typedef struct FxSlot {
    u8 kind;
    u8 b1;
    u8 b2;
    u8 b3;
    u16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    u8 pad0C[4];
} FxSlot;
extern GsDmaPkt g_SgDrawEnvPacket[];
void Sg_GsStart(void);
void Sg_GsEnd(void);
void Sg_GsTEST(int a, int b, int c, int d, int e, int f, int g, int h);
void Sg_GsALPHA(int a, int b, int c, int d, int e);
void Sg_DrawFilterFill(FxSlot *s, int v);
void Sg_DrawFilterDispQuad(int v);
void Sg_AccDrawAlphaQuad(int v);
void Sg_DrawFilterQuad(int v);
void Sg_DrawFilter(void);

/* c_103C28: 100 records of 0x14 bytes; Ch_SeqLink chains records with equal h4 into lists. DEBT(NAME) */
typedef struct HdlRec {
    struct RelObj *w0;
    s16 h4;
    s16 h6;
    struct HdlRec *next;
    struct HdlRec *link;
    s32 w10;
} HdlRec;
/* c_103C28: relocatable record sets; wC/w10 are addresses of 16-byte entries (stored as ints, rebased by Ch_RelObjRelocate) */
typedef struct RelEnt { u8 pad00[8]; s32 w8; s32 wC; } RelEnt;
typedef struct RelObj { s32 w0; u16 h4; u16 h6; u16 h8; u16 hA; s32 wC; s32 w10; } RelObj;
typedef struct RelTop { struct RelTop *self; s32 count; s32 w8; RelObj *objs; } RelTop;
extern HdlRec g_ChrSequences[100];
extern char g_ChrAssertAddMseqFunc[], g_ChrAssertMseqErrMsg[], g_ChrAssertAddMgrpFunc[], g_ChrAssertMgrpErrMsg[];
void SG_AddSequence(RelObj *src, s32 arg);
void Ch_RelObjRelocate(RelObj *o, s32 d);
void SG_RelocateGroup(int top);
void SG_RemoveSequence(RelObj *src);
s32 SG_FindMotionGroup(int a, int b, int c);
void SG_RemoveMotionGroup(s32 w);
extern HdlRec *g_ChrSequenceHead;
void Ch_SeqLink(void);

/* GS upload and save-block helpers */
int sceGsSetDefLoadImage(void *packet, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);
void Sg_RegSetString(int idx, char *str);
void Sg_RegUploadVram(void);
void Sg_LoadVramResource(void);

typedef struct ChrTimHeader {
    s32 magic;
    s32 flags;
} ChrTimHeader;

typedef struct ChrTimRect {
    s16 x, y;
    s16 widthWords;
    u16 height;
} ChrTimRect;

typedef struct ChrTimBlock {
    s32 bytes;
    ChrTimRect rect;
} ChrTimBlock;

typedef struct ChrTimView {
    s32 flags;
    ChrTimRect *palette;
    s16 *colors;
    ChrTimRect *image;
    u8 *pixels;
} ChrTimView;
ChrTimView *Ch_TimGetView(ChrTimView *out);
void func_002EA328(s32 status) __attribute__((noreturn)); /* never returns: the error exit */

/* c_111500 */
extern Handle *g_CacheSweepList[]; /* DEBT(TYPE): second pointer table of handles, sorted by Cache_SortSweepList */
extern char g_CacheAssertModuleName[], g_CacheNotFoundFmt[], g_CacheKindNameMot[], g_CacheAssertEmptyTypeName[], g_CacheKindNameChr[];
char *ch_create_name(int v);
void Cache_SortSweepList(int n, int desc);

/* c_11D178: command writers (DEBT(NAME): argument names guessed) */
void Sg_GsXYOFFSET2(int x, int y);
void Sg_GsXYOFFSET(int x, int y);
void Sg_GsSCISSOR2(int a, int b, int c, int d);
void Sg_GsSCISSOR(int a, int b, int c, int d);
void Sg_GsXYZF2(int x, int y);

/* c_11C0B0: heap block helpers (DEBT(TYPE): prototypes inferred from the asm) */
void *func_002EEFCC(void *dst, const void *source, int count);
void Sg_MemSetFree(R0Blk *blk);
void *Sg_MemCache_SlideNextFree(void *mem);
R0Blk *Sg_MemMergeFree(R0Blk *blk);
void *Sg_MemCache_MoveToFree(void *a, void *b);
extern char g_SgMemAlreadyFreeMsg[], g_SgMemOwnerDiffersMsg[];
void Sg_MemClearStr(void *p);
void Sg_MemErrMCB(R0Blk *blk, char *msg, int c);

/* c_101B70: character pool setup */
ChrSlotData *func_00100178(int i, int a, int b);
extern u8 g_ChrWorkLabel[];
void Ch_Allocate_InitAll(int n);
void ChN_DisposeSystemMGRP(int, int);
int Sg_CacheDisposeChr(int);
int ch_create_chrname(int id);
extern char g_ChrAssertDisposeFunc[], g_ChrAssertDisposeMsg[];
int ChN_DataDispose(int id, int quiet);

/* c_102B98 */
void func_2026AC0(void);
void Sg_InitFilter(void);
void Sg_DbInitAll(void);
void Ch_SysSetKeepSpeed(int v);
void Ch_TextureSpecInitAll(void);
void Sg_InitAll(void);

/* c_10D380 */
s32 Sg_MFIFOInitState(s32 a);

#endif
