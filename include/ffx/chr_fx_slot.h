#ifndef FFX_S0_H
#define FFX_S0_H

#include "common.h"
#include "ffx/disc_ptr.h"

/* c_1008D8: 8-byte rodata strings (resource-name suffixes: "skl", ...) */
extern char g_ChrDbNameSkl[];
extern char g_ChrDbNamePc[];
extern char g_ChrDbNameMon[];
extern char g_ChrDbNameNpc[];
extern char g_ChrDbNameSum[];
extern char g_ChrDbNameWep[];
extern char g_ChrDbNameObj[];

int Ch_SetMotionSeq(Chr *chr, void *arg, s32 id, s32 x, s32 y);

/* c_126830 */
extern char g_AtelChNDataDisposeFmt[];
u32 AtelGetBindMaskStatus(void);
void Atel_SetBindMask(int id); /* v0: was u16; the asm compares and divides it signed */
int Ch_DataReadSync(int chr);
int printf(const char *fmt, ...);
void MsBindOffCamera(Actor *a);

/* c_1402F8 */
void Atel_CheckLineTouch(Actor *a, ActorBind *op, Actor *t);
void Atel_CheckLineCrosses(Actor *a, ActorBind *op);
void Atel_CheckBoxTrigger(Actor *a, ActorBind *op, Actor *t);
void Atel_CheckBoxTouch(Actor *a, ActorBind *op);
void Atel_MoveUpdate(Actor *a, ActorBind *op);
void Atel_TurnUpdate(Actor *a, void *op);
void AtelApplyMoveToChr(Actor *a, ActorBind *op);
void AtelApplyChrRot(Actor *a, ActorBind *op);
void Atel_ApplyPolarMove(Actor *a, ActorBind *op);
int Atel_CheckTouchTalk(Actor *a, ActorBind *op, Actor *t);

extern char g_SgMemUsageSrcPath[]; /* "src/main/mem.c" */

typedef union FxSlotValue {
    s16 duration; /* initial frame count for fades and flashes */
    s16 alpha;    /* current blend level for accumulation, blur and filters */
} FxSlotValue;

/* 16-byte screen effect slot of g_SgFxSlots[5]: 0 accumulation, 1 blur, 2 flash, 3 filter, 4 fade. Sg_DrawFilter draws them. */
typedef struct FxSlot {
    u8 kind; /* 0 accumulation, 1 blur, 2-5 fades, 6 flash, 7 and 8 filter */
    u8 r;
    u8 g;
    u8 b;
    s16 counter; /* frames left, 0 is off */
    FxSlotValue value;
    s16 target; /* kind 0: alpha to reach, and the change per frame */
    s16 step;
    u8 pad0C[4];
} FxSlot;
extern FxSlot g_SgFxSlots[5];
extern GsDmaPkt g_SgDrawEnvPacket[];
void Sg_GsStart(void);
void Sg_GsEnd(void);
void Sg_GsTEST(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst);
void Sg_GsALPHA(int a, int b, int c, int d, int fix);
void Sg_DrawFilterFill(FxSlot *s, int v);
void Sg_DrawFilterDispQuad(int v);
void Sg_AccDrawAlphaQuad(int v);
void Sg_DrawFilterQuad(int v);
void Sg_DrawFilter(void);

/* One loaded motion file (SG_AddSequence). Ch_SeqLink chains the records of one id by next and the first records by nextId. */
typedef struct ChrSequence {
    ChrVmRes *res; /* 0 in a free record */
    s16 id; /* upper half of a sequence number */
    s16 linked; /* already in a list, not its first record */
    struct ChrSequence *next;
    struct ChrSequence *nextId;
    sptr group; /* address of the owning RelTop */
} ChrSequence;
/* Header of a motion group file. self is the address the file is relocated for, objs the address of ChrVmRes[count]. */
typedef struct RelTop { u32 self; s32 count; s32 w8; u32 objs; } RelTop;
extern ChrSequence g_ChrSequences[100];
extern char g_ChrAssertAddMseqFunc[], g_ChrAssertMseqErrMsg[], g_ChrAssertAddMgrpFunc[], g_ChrAssertMgrpErrMsg[];
void SG_AddSequence(ChrVmRes *src, sptr arg);
void Ch_RelObjRelocate(ChrVmRes *o, s32 d);
void SG_RelocateGroup(sptr top);
void SG_RemoveSequence(ChrVmRes *src);
sptr SG_FindMotionGroup(int a, int b, int c);
void SG_RemoveMotionGroup(sptr w);
void Ch_MgrpMove(sptr a, sptr b);
extern ChrSequence *g_ChrSequenceHead;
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
extern CacheEntry *g_CacheSweepList[]; /* the entries Cache_SweepBG may move, sorted by Cache_SortSweepList */
extern char g_CacheAssertModuleName[], g_CacheNotFoundFmt[], g_CacheKindNameMot[], g_CacheAssertEmptyTypeName[], g_CacheKindNameChr[];
char *ch_create_name(int v);
void Cache_SortSweepList(int n, int desc);

/* GS register writers of sggs_packet.c */
void Sg_GsXYOFFSET2(int x, int y);
void Sg_GsXYOFFSET(int x, int y);
void Sg_GsSCISSOR2(int x0, int x1, int y0, int y1);
void Sg_GsSCISSOR(int x0, int x1, int y0, int y1);
void Sg_GsXYZF2(int x, int y);

/* src/game/main/mem.c: heap block helpers */
void *memmove(void *dst, const void *source, int count); /* memmove */
void Sg_MemSetFree(MemBlk *blk);
void *Sg_MemCache_SlideNextFree(void *mem);
MemBlk *Sg_MemMergeFree(MemBlk *blk);
void *Sg_MemCache_MoveToFree(void *a, void *b);
extern char g_SgMemAlreadyFreeMsg[], g_SgMemOwnerDiffersMsg[];
void Sg_MemClearStr(void *p);
void Sg_MemErrMCB(MemBlk *blk, char *msg, int c);

/* c_101B70: character pool setup */
ChrSlotData *Ch_ModelGetData(int i, int a, int b);
extern u8 g_ChrWorkLabel[];
void Ch_Allocate_InitAll(int n);
void ChN_DisposeSystemMGRP(int, int);
int Sg_CacheDisposeChr(int);
char *ch_create_chrname(int id);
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
