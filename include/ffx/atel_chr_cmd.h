#ifndef FFX_R0_H
#define FFX_R0_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* r0 range (0x1008D8..0x1402F8): callees not declared elsewhere.
   DEBT(TYPE): argument lists and void returns read from the disassembly only. */
void Sg_MFIFOReset(void);
void Ch_DrawMain(void);
void Sg_DbReport(void);
void op_gs1_transfer_flush(void);
int sceGsExecLoadImage(void *packet, void *src);
void sceVu0MulMatrix(void *a, const void *b, const void *c);


typedef struct R0Ent12 { sptr w0; s16 h4; s16 h6; s32 w8; } R0Ent12; /* DEBT(NAME): 12-byte records at D_0057E2B0 */
extern R0Ent12 D_0057E2B0[50];

extern V128 g_SgLightDir1, g_SgLightDir2, g_SgLightColor0, g_SgLightColor1, g_SgLightColor2, g_SgLightAmbientColor;
void sceVu0LightColorMatrix(void *a, void *b, void *c, void *d, void *e);
void sceVu0NormalLightMatrix(void *a, void *b, void *c, void *d);

void *Ch_RomReadEventMGRP(int a, int b);
int Ch_RomReadEventMGRPsync(int a);
void Ch_TextureLoadAnim(Chr *chr);
void Sg_FocusReset(void);
typedef struct R0Cmd8 { u8 b0, b1, b2, b3; u16 h4, h6; } R0Cmd8; /* DEBT(NAME): same layout as Cmd8 */
extern R0Cmd8 g_SgBlurCmd;
extern char g_SgViewerUserName[];

void func_2031678(int a);
extern s32 D_003038E8;
extern char g_SgMemCheckMcbAssertName[], g_SgMemMcbBrokenFmt[];
void yiAssert(int a, char *b, char *c, ...); /* DEBT(TYPE): some callers pass a 4th argument, some do not */
void AtelSetEffectState(int v);
typedef struct R0Pkt { u32 w0; u32 w4; u64 q8; } R0Pkt; /* DEBT(NAME): 16-byte packet header written by Ch_EffectPacketAddRefTag */

int SG_AddMotionGroup(sptr a, int b, int c, int d);
void Cache_Entry_NotYet(int a, int b, int c);
void Cache_SweepBGAll(void);
int Sg_GetFocus(int a);
void _Sg_MemDump(void *heap);
/* A payload starts immediately after this 16-byte header. The allocator
 * edits individual fields and also masks whole words during splits. */
typedef struct R0Blk {
    struct R0Blk *end;  /* following block */
    struct R0Blk *next; /* preceding block */
    u32 info;
    u32 flags;
} R0Blk;

void Sg_MemCreateFree(int idx, R0Blk *block, R0Blk *prev, R0Blk *next);
void Sg_MemSetMoveHeapStartAddr(void *payload);

/* Bitfield view of R0Blk used when editing individual header fields. */
typedef struct MemBlk {
    struct MemBlk *end;
    struct MemBlk *next;
    u16 sum;
    u32 name_idx : 11;
    u32 sub_kind : 5;
    u32 kind : 4;
    u32 pc : 22;
    u32 chk : 1;
    u32 heap_id : 2;
    u32 top : 3;
} MemBlk;

typedef struct R0Heap {
    s8 b00;
    s8 flag01;
    u8 pad02[2];
    s32 id;
    u8 *p08;
    MemBlk *first, *last;
    MemBlk *free_min;
} R0Heap;
extern R0Heap g_SgMemHeaps[3];
int Sg_MemCheckMCB(R0Blk *b);
void _Sg_MemCheckMCBerr(R0Blk *b);
extern R0Blk *g_SgMemHeap0Last;
extern u8 g_SgMemCacheDumpTitle[];
extern u8 *g_SgDbBufferStart;
extern char g_SgDbSrcFileName[];
typedef struct R0Blk32 { V128 a, b; } R0Blk32;

typedef struct R0Sort { u8 pad00[4]; s32 w04; u8 pad08[4]; u8 b0C; } R0Sort; /* DEBT(NAME): record compared by Sg_SymCompare */

void func_002E9C18(void);
void Sg_MemSetup(void);
void Sg_InitViewerArgs(int argc, char **argv);
s32 Sg_MainInit(void);
void Sg_MainLoop(void);
/* the original caller passes a second argument that func_0011CB08 ignores */
void func_0011CB08(R0Blk *block, s32 index);

void AtelUpdateBindMaskUnion(void);
void AtelRemoveTotal(void);
void Pad_PortClose(int a, int b);
void TkTermThreads(void);
void func_2064640(void);
s32 scePadEnd(void);
void TkChangeOwnPriority(int a);



/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_func_002ED0E0_INT ((int (*)(void *, u32))func_002ED0E0)

/* DEBT(TYPE): Sg_MainInit uses an int-returning view of the PAL check. */
#define CALL_FFXGetVideoMode_INT ((s32 (*)(void))FFXGetVideoMode)

#endif /* FFX_R0_H */
