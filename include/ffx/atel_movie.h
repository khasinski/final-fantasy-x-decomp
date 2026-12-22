#ifndef FFX_R1_H
#define FFX_R1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* ---- worker r1: chunks c_141FF0 .. c_17A110 ---- */

/* thread context slot of the c_170BC4 scheduler, size 0x1310 */
typedef struct Ctx171 {
    u8 pad0[0xB0];
    u_long128 entry; /* 0 = slot free */
} Ctx171;

void Ch_MotionCancel(Chr *c);
void Chr_LoadMotionGroup(int v);
void ChN_ReadSystemMGRP(int a, int b);
int Ch_ReadEventMgrp(int v);

/* DEBT(TYPE): the originals pass the full int to these narrow-parameter setters (no sign/zero extension at the call),
   so the callers see them unprototyped. Other compilers use the prototypes in funcs_chr.h. */
#if defined(_R5900) || defined(__R5900__)
void Sg_AccSetDrawMap();
void Sg_AccSetDrawChr();
void Sg_AccEnableBG();
void Sg_PlayerSetDiving();
void Sg_SetMovieGomiAvoid();
void Sg_MemSetFast();
void Sg_SetMapAlphaFast();
#endif

extern AtelBattleEndStatus g_AtelBattleEndStatus;
extern u8 g_TkVibrateVolume0;
extern u8 g_TkVibrateVolume1;
void Ch_NeckSetTargetCamera(Chr *c);
int MsScreenCheckShake(int v);
int Ch_CheckHandle(Chr *chr);

#ifdef FFX_Q2_H
/* table indices clamped to the table size */
static inline int AtelShapeIndex(int i)
{
    if (i >= 0) {
        if (i >= 0x80) {
            return 0x7F;
        }
        return i;
    }
    return 0;
}

static inline int RumbleSlotIndex(int i)
{
    if (i >= 0) {
        if (i >= 8) {
            return 7;
        }
        return i;
    }
    return 0;
}

#define ATEL_SHAPE(i) (&atelShapeSlots[AtelShapeIndex(i)])
#define RUMBLE_SLOT(i) (&g_AtelRumbleSlots[RumbleSlotIndex(i)])
void Vibrate_SetStream(AtelRumbleChannel *r, AtelRumbleKey *p);
#endif /* FFX_Q2_H */

extern AtelOperation g_AtelOperationsEmpty[];


void Ch_WorkRestore(Chr *dst, Chr *src);
void AtelClearSepGroupMask(void);
void *AbmapGetBuildDateStr(void);
extern char g_AtelForceDisableHideFmt[];
extern s32 g_AtelPartyMask;

extern int g_AtelCtrlWorkIndex;
void AtelUpdatePadState();
void AtelUpdateWindowStatus(void);
void AtelRemoveActorBuffer(void);
void AtelClearBasicWorkCache(void);

SaTask *task_create_in_group(int group, SaTaskEntry entry, int arg, int priority);

extern MovieHeader *g_AtelMovieHeader;
typedef union { void *allocation; SaTaskGroup *group; } AtelMovieTasks;
typedef union { void *allocation; MovieWork *work; } AtelMovieBuffer;
extern AtelMovieTasks g_AtelMovieTaskBuffer;
extern AtelMovieBuffer g_AtelMovieBuffer;

extern SaGroupRef g_SaTaskGroups[8];

#endif
