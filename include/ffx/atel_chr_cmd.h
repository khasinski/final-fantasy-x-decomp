#ifndef FFX_R0_H
#define FFX_R0_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* r0 range (0x1008D8..0x1402F8): callees not declared elsewhere.
   DEBT(TYPE): func_2031678 and func_2064640 are outside the image, their prototypes come from the callers. */
void Sg_MFIFOReset(void);
void Ch_DrawMain(void);
void Sg_DbReport(void);
void op_gs1_transfer_flush(void);
void sceVu0MulMatrix(void *a, const void *b, const void *c);


/* Loaded motion group (SG_AddMotionGroup). kind: 0 ChN_ReadSystemMGRP, 1 event (ChN_AddEventMgrp), 2 Ch_RegMotionSetup */
typedef struct MotionGroupEntry {
    sptr data; /* 0 for a free entry */
    s16 kind;
    s16 id;
    s32 sub;
} MotionGroupEntry;
extern MotionGroupEntry D_0057E2B0[50];

extern ChrVector g_SgLightDir1, g_SgLightDir2, g_SgLightColor0, g_SgLightColor1, g_SgLightColor2, g_SgLightAmbientColor;

void *Ch_RomReadEventMGRP(int a, int b);
int Ch_RomReadEventMGRPsync(int a);
void Ch_TextureLoadAnim(Chr *chr);
void Sg_FocusReset(void);
extern struct FxSlot g_SgBlurCmd; /* g_SgFxSlots[1] */
extern char g_SgViewerUserName[];

void func_2031678(int a);
extern s32 D_003038E8;
extern char g_SgMemCheckMcbAssertName[], g_SgMemMcbBrokenFmt[];
void yiAssert(int cont, char *file, char *fmt, ...);
/* Source chain DMA tag, with two VIF codes in its upper half */
typedef struct ChrDmaTag {
    u32 tag; /* quadword count and ID: 0x1xxxxxxx cnt, 0x3xxxxxxx ref */
    u32 address;
    u64 vif;
} ChrDmaTag;

void SG_AddMotionGroup(sptr a, int b, int c, int d);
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
typedef struct R0Blk32 { ChrVector a, b; } R0Blk32;

/* Symbol table entry of an ELF32 file (System V ABI). */
typedef struct Elf32Sym {
    u32 st_name;
    u32 st_value;
    u32 st_size;
    u8 st_info; /* binding in the high, type in the low four bits */
    u8 st_other;
    u16 st_shndx;
} Elf32Sym;
enum { ELF_LOCAL_FUNC = 0x02, ELF_GLOBAL_FUNC = 0x12 };

void func_002E9C18(void);
void Sg_MemSetup(void);
void Sg_InitViewerArgs(int argc, char **argv);
void Sg_MainInit(void);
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
#define CALL_func_002ED0E0_INT EE_PROTO(int (*)(void *, u32), func_002ED0E0)

#endif /* FFX_R0_H */
