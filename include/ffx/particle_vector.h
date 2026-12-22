#ifndef FFX_R6_H
#define FFX_R6_H

#include "common.h"
#include "ffx/types.h"

extern char g_SqsBuildDateFmt[];   /* "%s" */
extern char g_SqsBuildDateStr[];   /* build date string */

extern char g_OpFpEffectInitMsg[];
extern char g_OpFpEffectFreeMsg[];
extern char g_OpEtBattleEffectInitMsg[];
extern char g_OpEtPrayEffSendReadThroughMsg[];
extern u8 g_OpBattleEffect;
extern OpusPool *D_0054D5E8[];
ScriptSub *opus_no_get(OpusPool *pool, ScriptSub *sub, s16 id);

/* DEBT(CAST): direct indexing swaps the EE address registers in the removal loops. */
static inline ScriptSub *opusSlotAt(OpusPool *pool, int index)
{
    return (ScriptSub *)((u8 *)pool->slots.subs + (index << 8));
}


/* The slot retains the key whose delta is subtracted at teardown. */
typedef struct ParticleFloatVectorKey { s32 frameTime; u8 pad4[0xC]; float delta[3]; } ParticleFloatVectorKey;
typedef struct ParticleIntVectorKey { s32 frameTime; u8 pad4[0xC]; int delta[3]; } ParticleIntVectorKey;

typedef struct ParticleFloatVectorWork {
    float x, y, z;
    u8 padC[4];
    ParticleFloatVectorKey *key;
} ParticleFloatVectorWork;

typedef struct ParticleIntVectorWork {
    int x, y, z;
    u8 padC[4];
    ParticleIntVectorKey *key;
} ParticleIntVectorWork;

typedef union ConeDirection {
    Vec4 vector;
    u64 halves[2];
} ConeDirection;

typedef struct ConeForce {
    ConeDirection direction;
    float radius;
    float spread;
    float minDot;
    float strength;
} ConeForce;

/* Unbound script references share one address. Channel updates write
 * here for dst == -1, while other callbacks compare the address itself.
 * Only the views used by these callbacks are described. */
typedef union ParticleScratch {
    ConeForce cone;
    float vector[4];
    int signedVector[4];
    u32 words[4];
    u16 halves[4];
    u8 bytes[4];
    char raw[4];
} ParticleScratch;

extern ParticleScratch g_KeLensDummy;

void opu_unit_free_by_oef2(OpusPool *obj, struct Oef2Hdr *a);
void opu_unit_free_by_id(OpusPool *obj, int a);
void KeLnsShpPlay_Reset(ParticleFrameCursor *dst, DISC_WORD(ShapeAnimation) *p);

typedef struct R6Wkw0w1C {
    int w0;
    u8 pad4[0x18];
    int w1C;
} R6Wkw0w1C;




extern char g_MenuItemSeqRectIScroll[];   /* "rect_iscroll" */
extern char g_MenuAbilitySeqRectAbScroll[];   /* "rect_abscroll" */
extern s16 g_TkMenuItemListRect[4];
extern s16 g_TkMenuAbilityListRect[4];

typedef struct R6HeapRef2 {
    u8 pad0[4];
    void *p4;
} R6HeapRef2;

typedef struct R6Dump {     /* record printed by abmap_dump_panel. DEBT(NAME): guessed */
    u16 h0;
    u8 pad2[2];
    u16 h4;
    u8 pad6[2];
    u16 h8;
    u8 padA[2];
    u16 hC;
    u8 padE[2];
    u16 h10;
    u16 h12;
    u8 b14;
    u8 b15;
    u8 b16;
} R6Dump;
extern char g_AbmapDumpPanelFmt[];

typedef struct R6Ptr0 { void *p0; } R6Ptr0;


void AbmapDrawGridTexture(int a, int b);

typedef struct Oef2SoundRef { int id; int flags; } Oef2SoundRef;
extern Oef2SoundRef g_OpOef2SepRefTable[OEF2_CUE_CAPACITY];

extern u8 g_pppScreenMatrix[];



extern char g_OpOvlEffectInitMsg[];
extern char g_pppDumpPobjMsg[];
extern char g_pppDumpPobjAddrFmt[];
extern char g_pppDumpHeapBlockFmt[];
void op_mdc_mem_transfer_cue_free_all(void);

typedef struct R6Link { struct R6Link *next; } R6Link;

typedef struct R6Blk {      /* DEBT(NAME): heap block header printed by pppDumpHeap */
    struct R6Blk *next;
    int w4;
    int w8;
} R6Blk;
typedef struct R6BlkHead { u8 pad0[4]; R6Blk *first; } R6BlkHead;

void func_206C440(int a, int b);

typedef struct R6Vec3 { float x; float y; float z; } R6Vec3;


extern R6Vec3 g_OpuDebugCamTarget;
void opu_dbg_draw_sprite(ScriptThread *th, ScriptSub *sub, u16 *target);

#endif
