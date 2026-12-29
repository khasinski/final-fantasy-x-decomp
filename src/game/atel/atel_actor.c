/* tu_072 0x13a940-0x13ca30: low; ~Atel (config/tu_map.tsv) */
/* Core access and control of the script actors: finds the work of an actor by id, resolves script variable addresses,
 * and sets the position, movement and turning of an actor. It also collects the pad input for the scripts and runs
 * all actors of a script controller: the init pass first, then the scripts, the talk request to the chosen actor and
 * the waiting signals. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/inventory_ids.h"
#include "ffx/menu_queue.h"
#include "ffx/op_pad.h"

#ifdef FFX_TARGET_SEP28
#define ATEL_TRACE(args...) printf(args)
extern const char *g_AtelErrorNames[];
extern const char g_AtelTraceActorRange[];
extern const char g_AtelTraceNoBindPC[];
extern const char g_AtelTraceNoPC[];
extern const char g_AtelTraceNoElem[];
extern const char g_AtelTraceTalkRegist[];
extern const char g_AtelTraceInitDecode[];
extern const char g_AtelTraceEffectInit[];
extern char g_AtelTraceEventStart[];
extern const char g_AtelTraceEffectInitialized[];
extern const char g_AtelTraceFatal[];
extern const char g_AtelTraceActorFatal[];
extern const char g_AtelTraceActorMode[];
extern const char g_AtelTraceActorAccess[];
extern const char g_AtelTraceNoLocal[];
extern const char g_AtelTraceVarMode[];
extern const char g_AtelTraceVarFatal[];
extern const char g_AtelTraceVarAccess[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

/* Combine all samples since the last sync. The original tests the
 * address of the getter here, so it never reads the step flag. */
void AtelUpdatePadState(void)
{
    if (TkGetCtrlStepDone != 0) {
        int i = TkGetLastSyncVCounter() - 1;
        g_AtelPadHeld2 = 0;
        g_AtelPadHeld = 0;
        i = -i;
        g_AtelPadRept = 0;
#ifndef FFX_TARGET_JP
        g_AtelPadRept2 = 0;
#endif
        g_AtelPadTrig = 0;
        g_AtelPadTrigR = 0;
        for (; i <= 0; i++) {
            g_AtelPadHeld2 |= TkGetControlerHist(1, 0, i);
            g_AtelPadHeld |= TkGetControlerHist(0, 0, i);
            g_AtelPadRept |= TkGetControlerReptHist(0, 0, i);
#ifndef FFX_TARGET_JP
            g_AtelPadRept2 |= TkGetControlerRept2Hist(0, 0, i);
#endif
            g_AtelPadTrig |= TkGetControlerTrigHist(0, 0, i);
            g_AtelPadTrigR |= TkGetControlerTrigRHist(0, 0, i);
        }
    } else {
        g_AtelPadHeld2 = 0;
        g_AtelPadRept = 0;
#ifndef FFX_TARGET_JP
        g_AtelPadRept2 = 0;
#endif
        g_AtelPadTrig = 0;
        g_AtelPadTrigR = 0;
    }
}

int AtelGetPadHeld(void) {
    return g_AtelPadHeld;
}

int AtelGetPadHeld2(void) {
    return g_AtelPadHeld2;
}

int AtelGetControlerRept(void) {
    return g_AtelPadRept;
}

int AtelGetPadRept2(void) {
    return g_AtelPadRept2;
}

int AtelGetControler(void) {
    return g_AtelPadTrig;
}

int AtelGetPadTrigR(void) {
    return g_AtelPadTrigR;
}

/* Only consecutive high actor IDs share the eight-bit repeat counter. */
s32 AtelReportError(Actor *a, s32 error) {
#ifndef FFX_TARGET_SEP28
    s32 count;
#endif
    if (error != ATEL_ERROR_ID_OUT_OF_RANGE) {
        g_AtelErrorCount = 0;
    }
#ifdef FFX_TARGET_SEP28
    if (g_AtelErrorCount == 0) {
        printf(g_AtelTraceFatal, g_AtelCurCtrlWork->controllerId, g_AtelErrorNames[error]);
    }
    if (error == ATEL_ERROR_ID_OUT_OF_RANGE) {
        g_AtelErrorCount = (g_AtelErrorCount + 1) & 0xFF;
    }
    NO_RESULT;
#else
    /* DEBT(ORDER): keeps the second test of the error code apart from the first, 15 off without it */
    __asm__("");
    if (error == ATEL_ERROR_ID_OUT_OF_RANGE) {
        count = (g_AtelErrorCount + 1) & 0xFF;
        g_AtelErrorCount = count;
        /* DEBT(ORDER): both branches share one return, 5 off without it */
        __asm__("");
    } else {
        count = g_AtelErrorCount;
    }
    return count;
#endif
}

AtelMessageWindow *AtelGetMesWinWork(int id)
{
    id = id < 0 ? 0 : (id < TO_MESSAGE_SLOTS ? id : TO_MESSAGE_SLOTS - 1);
    return &g_AtelMesWinWorks[AtelGetMenuExecStatus()][id];
}

int AtelGetCtrlworkActorTotal(EvGameState *p) {
    return p->actorCount;
}

void Atel_TkCtrlHookStub(int v) {
}

int AtelGetCurrentActorTotal(void) {
    EvGameState *s = g_AtelCurCtrlWork;
    int r = 0;

    if (s->flags.w & ATEL_CTRL_ACTIVE) {
        r = s->actorCount;
    }
    return r;
}

void AtelClearBasicWorkCache(void) {
    g_AtelBasicWorkCacheActor = 0;
}

extern s16 g_AtelBasicWorkCacheCtrlId;
extern s16 g_AtelBasicWorkCacheId;

/* Follow the storage order from AtelGetActorBufferSize. A bad ID
 * aliases actor zero but retains its original key in the cache. */
Actor *AtelGetBasicWork(int id) {
    u8 *base;
    u8 *res;
    int lines, backgrounds, eventLines, fullActors;
#ifdef FFX_TARGET_SEP28
    int originalId = id;
    int size;
#endif

    if (g_AtelBasicWorkCacheActor != 0 && g_AtelCurCtrlWork->controllerId == g_AtelBasicWorkCacheCtrlId && id == g_AtelBasicWorkCacheId) {
        return g_AtelBasicWorkCacheActor;
    }
    g_AtelBasicWorkCacheCtrlId = g_AtelCurCtrlWork->controllerId;
    base = g_AtelCurCtrlWork->actorWork;
    g_AtelBasicWorkCacheId = id;
    if (id < 0) {
        ATEL_TRACE(g_AtelTraceActorRange, g_AtelCurCtrlWork->controllerId, g_AtelCurCtrlWork->namespaceCount, id);
        id = 0;
        AtelReportError(0, ATEL_ERROR_NEGATIVE_ID);
    }
    if (id >= g_AtelCurCtrlWork->namespaceCount) {
        ATEL_TRACE(g_AtelTraceActorRange, g_AtelCurCtrlWork->controllerId, g_AtelCurCtrlWork->namespaceCount, id);
        id = 0;
        AtelReportError(0, ATEL_ERROR_ID_OUT_OF_RANGE);
    }
    lines = g_AtelCurCtrlWork->lineCount;
    eventLines = g_AtelCurCtrlWork->eventLineCount;
    backgrounds = g_AtelCurCtrlWork->backgroundCount;
    fullActors = g_AtelCurCtrlWork->actorCount - (lines + eventLines + backgrounds);
    if (id < fullActors) {
        res = base + id * ATEL_ACTOR_BYTES;
#ifdef FFX_TARGET_SEP28
        size = ATEL_ACTOR_BYTES;
#endif
    } else {
        id -= fullActors;
        res = base + fullActors * ATEL_ACTOR_BYTES;
        if (id < backgrounds) {
            res += id * ATEL_BACKGROUND_BYTES;
#ifdef FFX_TARGET_SEP28
            size = ATEL_BACKGROUND_BYTES;
#endif
        } else {
            id -= backgrounds;
            res += backgrounds * ATEL_BACKGROUND_BYTES;
            if (id < lines) {
                res += id * ATEL_LINE_BYTES;
#ifdef FFX_TARGET_SEP28
                size = ATEL_LINE_BYTES;
#endif
            } else {
                id -= lines;
                res += lines * ATEL_LINE_BYTES;
                if (id < eventLines) {
                    res += id * ATEL_EVENT_LINE_BYTES;
#ifdef FFX_TARGET_SEP28
                    size = ATEL_EVENT_LINE_BYTES;
#endif
                } else {
                    id -= eventLines;
                    res += eventLines * ATEL_EVENT_LINE_BYTES;
                    res += id * ATEL_NAMESPACE_BYTES;
#ifdef FFX_TARGET_SEP28
                    size = 4;
#endif
                }
            }
        }
    }
    g_AtelBasicWorkCacheActor = (Actor *)res;
#ifdef FFX_TARGET_SEP28
    if (g_AtelCurCtrlWork->actorWorkSize > 0) {
        u8 *end = g_AtelCurCtrlWork->actorWork;
        end += g_AtelCurCtrlWork->actorWorkSize;
        if (size == 0) {
            printf(g_AtelTraceActorFatal);
            printf(g_AtelTraceActorMode, originalId);
        }
        if (res + size > end) {
            printf(g_AtelTraceActorFatal);
            printf(g_AtelTraceActorAccess, originalId);
        }
    }
#endif
    return (Actor *)res;
}

/* Decode the bank before stripping the type and bank bits. The event
 * controller also checks the result against the script and save ranges. */
void *AtelGetRealVarAdrs(Actor *a, u32 var) {
    enum { SAVE_CHECK_BYTES = 0x2000 };
    char *res = 0;
    u32 offset = var;
    enum AtelVarBank bank = (offset >> ATEL_VAR_BANK_SHIFT) & ATEL_VAR_BANK_MASK;
    offset &= ATEL_VAR_ADDRESS_MASK;

    switch (bank) {
    case ATEL_BANK_SAVE:
        offset &= ATEL_VAR_CLEAR_BANK;
        res = (char *)g_AtelCurCtrlWork->saveVars->bytes + offset;
        break;
    case ATEL_BANK_EXTERNAL:
#ifdef FFX_TARGET_SEP28
        if (!g_AtelCurCtrlWork->externalVars) {
            printf(g_AtelTraceNoLocal);
        }
#endif
        offset &= ATEL_VAR_CLEAR_BANK;
        res = g_AtelCurCtrlWork->externalVars + offset;
        break;
    case ATEL_BANK_SHARED:
        res = (char *)a->blob + a->blob->sharedVarsOffset;
        offset &= ATEL_VAR_CLEAR_BANK;
        res += offset;
        break;
    case ATEL_BANK_OFFSETS:
        res = (char *)a->blob + a->hdr->offsetTableOffset;
        offset &= ATEL_VAR_CLEAR_BANK;
        res += offset;
        break;
    case ATEL_BANK_LOCAL:
        if (g_AtelCurCtrlWork->resolveLocal == 0) {
            res = (char *)a->blob + a->hdr->localsOffset;
            offset &= ATEL_VAR_CLEAR_BANK;
            res += offset;
        } else {
            res = g_AtelCurCtrlWork->resolveLocal(a, offset & ATEL_VAR_CLEAR_BANK);
        }
        break;
    case ATEL_BANK_EMBEDDED:
        res = (char *)a->blob + a->hdr->embeddedDataOffset;
        offset &= ATEL_VAR_CLEAR_BANK;
        res += offset;
        break;
    case ATEL_BANK_REGISTERS:
        offset &= ATEL_VAR_CLEAR_BANK;
        res = (char *)a + (offset + offsetof(Actor, intRegs));
        break;
    default:
    {
        ActorBind *bind = AtelGetSlotBind(a, a->slotIdx);
        ATEL_TRACE(g_AtelTraceVarMode, a->id, AtelGetBindPCOffset(a, bind));
    }
        break;
    }
    if (g_AtelCurCtrlWork->controllerId == ATEL_EVENT_CTRL) {
        char *base = (char *)TkGetSaveEventAddress();
        char *blob = (char *)a->blob;
        if (!(res < blob + a->blob->byteSize && res >= blob)) {
            if (!(res >= base && res < base + SAVE_CHECK_BYTES)) {
                ActorBind *bind = AtelGetSlotBind(a, a->slotIdx);
                ATEL_TRACE(g_AtelTraceVarFatal);
                ATEL_TRACE(g_AtelTraceVarAccess, a->id, AtelGetBindPCOffset(a, bind), a->blob, res);
            }
        }
    }
    return res;
}

int AtelGetIDFromBindPC(int id) {
    int n = g_AtelCurCtrlWork->actorCount;
    int i;

    for (i = 0; i < n; i++) {
        if (id == AtelGetBasicWork(i)->boundPcId) {
            return i;
        }
    }
    return -1;
}

int AtelGetPartyWorker(int slotOrCharacter) {
    int party[ATEL_PARTY_SIZE];
    int worker;

    if (slotOrCharacter >= ATEL_PARTY_SIZE) {
        worker = -1;
    } else {
        MsGetSavePartyMember(&party[0], &party[1], &party[2]);
        /* Reuse the slot register for the character ID (s0 on EE). */
        slotOrCharacter = party[slotOrCharacter];
        if (slotOrCharacter == SLOT_EMPTY) {
            worker = -1;
        } else {
            worker = AtelGetIDFromBindPC(slotOrCharacter);
        }
    }
    return worker;
}

int AtelGetBoundPcId(Actor *a) {
    return a->boundPcId;
}

int AtelGetBindPCFromID(int id) {
    return AtelGetBoundPcId(AtelGetBasicWork(id));
}

int AtelGetHideStatus(Actor *a) {
    return a->savedHideEvent;
}

int AtelGetHideStatusFromID(int id) {
    return AtelGetBasicWork(id)->savedHideEvent;
}

int AtelGetKeepBattleParty(Actor *a) {
    return a->flags38.bits.keepBattlePosParty;
}

int AtelGetKeepBattlePartyFromID(int id) {
    return AtelGetBasicWork(id)->flags38.bits.keepBattlePosParty;
}

Chr *AtelGetCharHandleFromBindPC(int id) {
    int i = AtelGetIDFromBindPC(id);
    Actor *a;

    if (i < 0) {
        ATEL_TRACE(g_AtelTraceNoBindPC, id);
        return 0;
    }
    a = AtelGetBasicWork(i);
    if (AtelIsBind(i)) {
        return a->character;
    }
    ATEL_TRACE(g_AtelTraceNoBindPC, id);
    return 0;
}

Chr *AtelGetCharHandleFromBindPC2(int id) {
    int i = AtelGetIDFromBindPC(id);
    Actor *a;

    if (i < 0) {
        return 0;
    }
    a = AtelGetBasicWork(i);
    if (AtelIsBind(i)) {
        return a->character;
    }
    return 0;
}

int AtelGetElemHandleFromBindPC(int id, int idx) {
    int i = AtelGetIDFromBindPC(id);

    if (i >= 0) {
        if (AtelIsElemBind(i, idx)) {
            return AtelGetElemHandle(AtelGetBasicWork(i), idx);
        }
        ATEL_TRACE(g_AtelTraceNoElem, i, idx);
    } else {
        ATEL_TRACE(g_AtelTraceNoPC, i);
    }
    return 0;
}

int AtelGetElemHandleFromBindPC2(int id, int idx) {
    int i = AtelGetIDFromBindPC(id);

    if (i < 0) {
        return 0;
    }
    if (AtelIsElemBind(i, idx)) {
        return AtelGetElemHandle(AtelGetBasicWork(i), idx);
    }
    return 0;
}

int AtelGetActorNumber(ScrBlobQ *bin) {
    return bin->actorCount;
}

int AtelGetLineNumber(ScrBlobQ *bin) {
    return bin->lineCount;
}

int AtelGetELineNumber(ScrBlobQ *bin) {
    return bin->eventLineCount;
}

int AtelGetBgNumber(ScrBlobQ *bin) {
    return bin->backgroundCount;
}

int AtelGetBgNumber_thunk(ScrBlobQ *bin) {
    return AtelGetBgNumber(bin);
}

int AtelGetNamespaceNumber(ScrBlobQ *bin) {
    return bin->namespaceCount;
}

ActorHdr *AtelGetIndexWork(ScrBlobQ *bin, int i) {
    return (ActorHdr *)((u8 *)bin + bin->actorOffsets[i]);
}

float func_0013B2D8(ScrBlobQ *bin) {
    return bin->data28.value;
}

void AtelSetMoveFrameLimit(Actor *a, int slot, int frames) {
    a->movements[slot].frameLimit = frames;
}

void AtelSetTurnFrameLimit(Actor *a, int slot, int frames) {
    a->rotations[slot].frameLimit = frames;
}

Chr *AtelGetCharHandle(Actor *a) {
    return a->character;
}

int AtelGetElemHandle(Actor *a, int i) {
    return a->attachments.bindings.entries[i].value;
}

void AtelSetElemHandle(Actor *a, int i, int handle) {
    a->attachments.bindings.entries[i].value = handle;
}

void AtelSetMoveFrameLimitAll(Actor *a, int frames) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetMoveFrameLimit(a, i++, frames);
    }
}

void AtelSetTurnFrameLimitAll(Actor *a, int frames) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetTurnFrameLimit(a, i++, frames);
    }
}

void AtelSetMoveArrivalRadius(Actor *a, int i, float radius) {
    a->movements[i].arrivalRadius = radius;
}

void AtelSetMoveArrivalRadiusAll(Actor *a, float arrivalRadius) {
    int i;

    for (i = ATEL_ACTOR_SLOTS - 1; i >= 0; i--) {
        a->movements[i].arrivalRadius = arrivalRadius;
    }
}

void AtelSetCurMoveSpeed(Actor *a, float speed) {
    a->movements[a->slotIdx].speed = speed;
}

void AtelSetCurMoveSpline(Actor *a, ScriptSpline *data) {
    a->movements[a->slotIdx].spline = data;
}

void AtelSetCurMoveDuration(Actor *a, float duration) {
    a->movements[a->slotIdx].durationOrStep = duration;
}

void AtelSetCurMoveProgress(Actor *a, float progress) {
    a->movements[a->slotIdx].progress = progress;
}

void AtelSetCurMoveAcceleration(Actor *a, float acceleration) {
    a->movements[a->slotIdx].acceleration = acceleration;
}

void AtelSetMoveSpeedAll(Actor *a, float speed) {
    int i;

    for (i = ATEL_ACTOR_SLOTS - 1; i >= 0; i--) {
        a->movements[i].speed = speed;
    }
}

float AtelSetMoveYawStep(Actor *a, int i, float step) {
    return a->movements[i].yawStep = step;
}

float AtelSetMovePitchStep(Actor *a, int i, float step) {
    return a->movements[i].pitchStep = step;
}

float AtelSetTurnSpeed(Actor *a, int i, float speed) {
    return a->rotations[i].speed = speed;
}

float AtelSetTurnAlternateSpeed(Actor *a, int i, float speed) {
    return a->rotations[i].alternateSpeed = speed;
}

float AtelSetTurnPitchStep(Actor *a, int i, float step) {
    return a->rotations[i].pitchStep = step;
}

float AtelSetTurnRollStep(Actor *a, int i, float step) {
    return a->rotations[i].rollStep = step;
}

void AtelSetMoveYawStepAll(Actor *a, float step) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetMoveYawStep(a, i++, step);
    }
}

float AtelSetTurnAlternateSpeedAll(Actor *a, float speed)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnAlternateSpeed(a, i, speed);
    }
    return speed;
}

void AtelSetMovePitchStepAll(Actor *a, float step)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetMovePitchStep(a, i, step);
    }
}

void AtelSetTurnSpeedAll(Actor *a, float speed)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnSpeed(a, i, speed);
    }
}

void AtelSetTurnPitchStepAll(Actor *a, float step)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnPitchStep(a, i, step);
    }
}

void AtelSetTurnRollStepAll(Actor *a, float step)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnRollStep(a, i, step);
    }
}

float AtelGetRotYawFromID(int id) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(id))->pose.rotation.yaw;
}

float AtelGetRotPitchFromID(int id) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(id))->pose.rotation.pitch;
}

float AtelGetRotRollFromID(int id) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(id))->pose.rotation.roll;
}

float AtelGetMoveYawFromID(int id) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(id))->moveYaw;
}

float AtelGetMovePitchFromID(int id) {
    return AtelGetPosWorkAdrs(AtelGetBasicWork(id))->movePitch;
}

int AtelIsBind(int id) {
    Actor *a = AtelGetBasicWork(id);

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character) {
        return 1;
    }
    return 0;
}

int AtelIsElemBind(int id, int idx) {
    Actor *a = AtelGetBasicWork(id);

    if (a->bindingType == ATEL_BIND_CHARACTER && a->character && a->attachments.bindings.entries[idx].value) {
        return 1;
    }
    return 0;
}

/* Synchronizing both samples prevents a teleport from counting as
 * distance walked. The first placement always resets the samples. */
void AtelSetPos(Actor *a, int resetMotion, float x, float z) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorState *st2;
    EvGameState *g;

    st->x = x;
    st->y = 0.0f;
    st->z = z;
    if (a->bindingType == ATEL_BIND_CHARACTER && a->character != 0) {
        Ch_SetPos(a->character, x, z);
        Ch_ClothReset(a->character);
    }
    if (a->id == g_AtelCurCtrlWork->controlledActorId) {
        st2 = AtelGetPosWorkAdrs(a);
        g = g_AtelCurCtrlWork;
        g->motion.previous[0] = g->motion.current[0];
        g->motion.previous[1] = g->motion.current[1];
        g->motion.previous[2] = g->motion.current[2];
        g->motion.previous[3] = g->motion.current[3];
        g->motion.current[0] = st2->x;
        g->motion.current[1] = st2->y;
        g->motion.current[2] = st2->z;
        g->motion.current[3] = 1.0f;
        if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE) || resetMotion) {
            g->motion.previous[0] = g->motion.current[0];
            g->motion.previous[1] = g->motion.current[1];
            g->motion.previous[2] = g->motion.current[2];
            g->motion.previous[3] = g->motion.current[3];
        }
        if (a->character != 0) {
            AtelSetBattleSceneGroup(Ch_IdGetEncount(a->character));
            AtelSetSaveDicIndex(Ch_IdGetDictionary(a->character));
        } else {
            AtelSetBattleSceneGroup(0);
            AtelSetSaveDicIndex(0);
        }
    }
    if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE) || resetMotion) {
        st->px = st->x;
        st->py = st->y;
        st->pz = st->z;
    }
    g_AtelCurCtrlWork->flags.w |= ATEL_CTRL_POSITION_SET;
}

void Ch_SetPos3_thunk(Chr *c, float x, float y, float z) {
    Ch_SetPos3(c, x, y, z);
}

void AtelSetPos3d(Actor *a, int resetMotion, float x, float y, float z) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    float v[4];

    if (st == 0) {
        return;
    }
    st->x = x;
    st->y = y;
    st->z = z;
    switch (a->bindingType) {
    case ATEL_BIND_CHARACTER:
        if (a->character != 0) {
            Ch_SetPos3_thunk(a->character, x, y, z);
            Ch_ClothReset(a->character);
        }
        break;
    case ATEL_BIND_CAMERA:
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = 1.0f;
        MsCameraSetRect(a->cameraHandle, 1, v);
        break;
    }
    if (a->id == g_AtelCurCtrlWork->controlledActorId) {
        g_AtelCurCtrlWork->motion.previous[0] = g_AtelCurCtrlWork->motion.current[0];
        g_AtelCurCtrlWork->motion.previous[1] = g_AtelCurCtrlWork->motion.current[1];
        g_AtelCurCtrlWork->motion.previous[2] = g_AtelCurCtrlWork->motion.current[2];
        g_AtelCurCtrlWork->motion.previous[3] = g_AtelCurCtrlWork->motion.current[3];
        g_AtelCurCtrlWork->motion.current[0] = st->x;
        g_AtelCurCtrlWork->motion.current[1] = st->y;
        g_AtelCurCtrlWork->motion.current[2] = st->z;
        g_AtelCurCtrlWork->motion.current[3] = 1.0f;
        if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE) || resetMotion) {
            g_AtelCurCtrlWork->motion.previous[0] = g_AtelCurCtrlWork->motion.current[0];
            g_AtelCurCtrlWork->motion.previous[1] = g_AtelCurCtrlWork->motion.current[1];
            g_AtelCurCtrlWork->motion.previous[2] = g_AtelCurCtrlWork->motion.current[2];
            g_AtelCurCtrlWork->motion.previous[3] = g_AtelCurCtrlWork->motion.current[3];
        }
        if (a->character != 0) {
            AtelSetBattleSceneGroup(Ch_IdGetEncount(a->character));
            AtelSetSaveDicIndex(Ch_IdGetDictionary(a->character));
        } else {
            AtelSetBattleSceneGroup(0);
            AtelSetSaveDicIndex(0);
        }
    }
    if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE) || resetMotion) {
        st->px = st->x;
        st->py = st->y;
        st->pz = st->z;
    }
    g_AtelCurCtrlWork->flags.w |= ATEL_CTRL_POSITION_SET;
}

ActorMovement *AtelGetCurMoveBlock(Actor *a) {
    return &a->movements[a->slotIdx];
}

void Atel_SetLevelVectors(Actor *a, float x, float y, float z) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorMovement *s = &a->movements[a->slotIdx];

    s->target.x = x;
    s->target.y = y;
    s->target.z = z;
    s->start.x = st->x;
    s->start.y = st->y;
    s->start.z = st->z;
}

void Atel_SetLevelVectorsXZ(Actor *a, float x, float z) {
    Atel_SetLevelVectors(a, x, 0.0f, z);
}

/* Detach every slot sharing the stopped movement and preserve its target. */
void Script_StopMove(Actor *actor, s32 slotIndex)
{
    ActorBind *bind;
    ActorMovement *destination;
    s32 selected;
    s32 i;
    ActorMovement *source;

    selected = slotIndex;
    if (selected < 0)
    {
        selected = actor->slotIdx;
    }
    source = AtelGetSlotBind(actor, selected)->movement;
    if (source->flags & ATEL_MOVE_STOP_TURN)
    {
        Script_StopTurn(actor, selected);
    }
    for (i = 0; i < ATEL_ACTOR_SLOTS; i++)
    {
        destination = &actor->movements[i];
        bind = AtelGetSlotBind(actor, i);
        if (bind->movement == source)
        {
            bind->movement = destination;
            destination->target.x = source->target.x;
            destination->flags = 0;
            destination->target.y = source->target.y;
            destination->target.z = source->target.z;
            destination->arrivalRadius = source->arrivalRadius;
            destination->yaw = source->yaw;
            destination->turnAngle = source->turnAngle;
            destination->progress = source->progress;
            destination->durationOrStep = source->durationOrStep;
        }
    }
}

/* Restore each binding's own rotation block before the next turn. */
void Script_StopTurn(Actor *actor, s32 slotIndex)
{
    ActorBind *bind;
    ActorRotation *destination;
    ActorRotation *source;
    s32 i;
    s32 selected;

    selected = slotIndex;
    if (selected < 0)
    {
        selected = actor->slotIdx;
    }
    source = AtelGetSlotBind(actor, selected)->rotation;
    for (i = 0; i < ATEL_ACTOR_SLOTS; i++)
    {
        destination = &actor->rotations[i];
        bind = AtelGetSlotBind(actor, i);
        if (bind->rotation == source)
        {
            bind->rotation = destination;
            destination->target.yaw = source->target.yaw;
            destination->flags = 0;
            destination->target.pitch = source->target.pitch;
            destination->target.roll = source->target.roll;
            destination->delta.yaw = source->delta.yaw;
            destination->delta.pitch = source->delta.pitch;
            destination->delta.roll = source->delta.roll;
            destination->durationOrStep = source->durationOrStep;
            destination->progress = source->progress;
        }
    }
}

/* Sharing stops at level seven even though each actor has nine slots. */
enum { LAST_SHARED_LEVEL = 7 };

void Atel_ShareMoveBlock(Actor *a, int n, int mask, int flags) {
    ActorMovement *slot;
    int i = 0;

    AtelGetSlotBind(a, n)->movement = slot = &a->movements[n];
    mask |= 1 << n;
    if (flags & ATEL_SHARE_ALL_LEVELS) {
        n = LAST_SHARED_LEVEL;
    }
    if (n >= 0) {
        do {
            ActorBind *b = AtelGetSlotBind(a, i);

            if ((mask >> i) & 1) {
                if (!(flags & ATEL_PRESERVE_CONFIGURED) || !(b->movement->flags & ATEL_MOVE_OPTIONS)) {
                    b->movement = slot;
                }
            }
            i++;
        } while (i <= n);
    }
}

void AtelShareTurnBlock(Actor *a, int n, int mask, int flags) {
    ActorRotation *slot;
    int i = 0;

    AtelGetSlotBind(a, n)->rotation = slot = &a->rotations[n];
    mask |= 1 << n;
    if (flags & ATEL_SHARE_ALL_LEVELS) {
        n = LAST_SHARED_LEVEL;
    }
    if (n >= 0) {
        do {
            ActorBind *b = AtelGetSlotBind(a, i);

            if ((mask >> i) & 1) {
                if (!(flags & ATEL_PRESERVE_CONFIGURED) || !(b->rotation->flags & ATEL_ROT_OPTIONS)) {
                    b->rotation = slot;
                }
            }
            i++;
        } while (i <= n);
    }
}

void Atel_StartMoveBlock(Actor *a, int shareMask, int flags, int targetActor) {
    AtelGetSlotBind(a, a->slotIdx);
    a->movements[a->slotIdx].targetActor = targetActor;
    a->movements[a->slotIdx].flags = flags;
    a->movements[a->slotIdx].elapsedFrames = 0;
    Atel_ShareMoveBlock(a, a->slotIdx, shareMask, flags);
}

void AtelStartTurnBlock(Actor *a, int shareMask, int flags, int targetActor) {
    a->rotations[a->slotIdx].targetActor = targetActor;
    a->rotations[a->slotIdx].flags = flags;
    a->rotations[a->slotIdx].elapsedFrames = 0;
    AtelShareTurnBlock(a, a->slotIdx, shareMask, flags);
}

void Atel_CopyTurnAngles(Actor *a, int mask) {
    enum { COPY_YAW = 1, COPY_PITCH = 2, COPY_ROLL = 4 };
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorRotation *b = AtelGetSlotBind(a, a->slotIdx)->rotation;

    if (mask & COPY_YAW) {
        b->saved.yaw = st->pose.rotation.yaw;
    }
    if (mask & COPY_PITCH) {
        b->saved.pitch = st->pose.rotation.pitch;
    }
    if (mask & COPY_ROLL) {
        b->saved.roll = st->pose.rotation.roll;
    }
}

/* Finish every initializer before delivering any queued signals. */
void AtelExecInitFunc(EvGameState *ctrl) {
    int count = AtelGetCtrlworkActorTotal(ctrl);
    u8 debugMode = ctrl->debugMode;
    int id;

    for (id = 0; id < count; id++) {
        Actor *actor = AtelGetBasicWork(id);
        do {
            Script_Run(actor, debugMode, 1);
        } while (!(actor->flags34.w & ATEL_ACTOR_INIT_DONE));
    }
    for (id = 0; id < count; id++) {
        AtelDecodeSignal(id, -1);
    }
    ctrl->flags.u |= ATEL_CTRL_INIT_DONE;
}

void AtelSetInteractionEvent(int event) {
    g_AtelCurCtrlWork->interactionEvent = event;
    g_AtelCurCtrlWork->interactionActive = 1;
    g_AtelCurCtrlWork->interactionActorId = ATEL_NO_ACTOR;
}

void AtelClearInteractionActive(void) {
    g_AtelCurCtrlWork->interactionActive = 0;
}

extern int AtelGetPadHeld2(void);
extern int Atel_WindowsBusy(void);
extern void Atel_AddLoveParam(int, int);
extern int g_AtelCtrlWorkIndex;

/* A full pass polls input and runs every actor. Between full passes
 * only actors with queued work consume cycles and decode signals. */
void Atel_RunCtrlWorkers(EvGameState *w, int fullPass, int clearPropagation)
{
    int debugMode;
    SaveData *save;
    int total;
    int runFlags;
    int i;
    u16 trig;
#ifdef FFX_TARGET_SEP28
    u16 held;
#endif

    save = TkGetSaveEventAddress();
    total = AtelGetCtrlworkActorTotal(w);
    debugMode = w->debugMode;

    do {
        runFlags = 0;
        if (fullPass != 0) {
            AtelClearInteractionActive();
            w->flags.init.closeMessage = 0;
            if (g_AtelCtrlWorkIndex < 2) {
                trig = TkGetControlerBind(0, 0, AtelGetControler());
                TkGetControlerBind(0, 0, AtelGetPadHeld());
#ifdef FFX_TARGET_SEP28
                held = TkGetControlerBind(0, 0, AtelGetPadHeld2());
#else
                TkGetControlerBind(0, 0, AtelGetPadHeld2());
#endif
            } else {
                trig = 0;
#ifdef FFX_TARGET_SEP28
                held = 0;
#endif
            }
#ifdef FFX_TARGET_SEP28
            if (save->control10.flags & SAVE_DUMMY_ENCOUNTERS) {
                g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_DEBUG_NO_ENCOUNTER;
                MsBattleEncountFlag(1);
            } else {
                MsBattleEncountFlag(0);
                if (TkIsDebug()) {
                    if (held & (OP_PAD_CIRCLE | OP_PAD_SQUARE)) {
                        if (save->control10.flags & SAVE_ENCOUNTERS) {
                            g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_DEBUG_NO_ENCOUNTER;
                            MsBattleEncountFlag(1);
                        } else {
                            g_AtelCurCtrlWork->flags.w |= ATEL_CTRL_DEBUG_NO_ENCOUNTER;
                        }
                    } else {
                        g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_DEBUG_NO_ENCOUNTER;
                    }
                } else {
                    g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_DEBUG_NO_ENCOUNTER;
                }
            }
#else
            MsBattleEncountFlag(0);
            save->control10.flags = (save->control10.flags | SAVE_ENCOUNTERS) & ~SAVE_DUMMY_ENCOUNTERS;
            g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_DEBUG_NO_ENCOUNTER;
#endif
            if (trig & (OP_PAD_CIRCLE | OP_PAD_SQUARE)) {
                switch (Atel_WindowsBusy()) {
                    case ATEL_WINDOWS_IDLE:
                        if (g_AtelCurCtrlWork->flags.w & (ATEL_CTRL_UC | ATEL_CTRL_CHAR)) {
                            int event = ATEL_EVENT_SQUARE;
                            if (trig & OP_PAD_CIRCLE) {
                                event = ATEL_EVENT_INTERACT;
                            }
                            AtelSetInteractionEvent(event);
                        }
                        break;
                    case ATEL_WINDOWS_WAIT:
                        if (trig & OP_PAD_CIRCLE) {
                            w->flags.init.closeMessage = 1;
                        }
                        break;
                    case ATEL_WINDOWS_CHOICE:
                        break;
                }
            }
        }

        for (i = 0; i < total; i++) {
            Actor *a;
            int r;
            g_AtelCurActorIndex = i;
            a = AtelGetBasicWork(i);
            if (fullPass != 0) {
                r = Script_Run(a, debugMode, 1);
            } else if (a->flags34.w & ATEL_ACTIVE_CYCLES) {
                r = Script_Run(a, debugMode, 0);
            } else {
                r = 0;
            }
            runFlags |= r;
        }

        g_AtelCurCtrlWork->flags.w &= ~ATEL_CTRL_POSITION_SET;
        if (g_AtelCurCtrlWork->interactionActive == 1 &&
            g_AtelCurCtrlWork->interactionActorId != ATEL_NO_ACTOR &&
            (g_AtelCurCtrlWork->flags.w & (ATEL_CTRL_UC | ATEL_CTRL_CHAR)) && fullPass != 0) {
            ATEL_TRACE(g_AtelTraceTalkRegist, g_AtelCurCtrlWork->interactionActorId);
            Atel_AddLoveParam(g_AtelCurCtrlWork->interactionActorId, g_AtelCurCtrlWork->interactionEvent);
            AtelEventSystemRequestFreeLevel(ATEL_NO_ACTOR, g_AtelCurCtrlWork->interactionActorId, g_AtelCurCtrlWork->interactionEvent);
        }

        for (i = 0; i < total; i++) {
            Actor *a = AtelGetBasicWork(i);
            if (fullPass != 0) {
                AtelDecodeSignal(i, -1);
                a->flags34.b.activeCycles = a->flags34.b.queuedCycles;
                a->flags34.b.queuedCycles = 0;
            } else {
                if (a->flags34.u & ATEL_QUEUED_CYCLES) {
                    a->flags34.b.activeCycles = a->flags34.b.queuedCycles;
                    a->flags34.b.queuedCycles = 0;
                }
                if (a->flags34.u & ATEL_ACTIVE_CYCLES) {
                    AtelDecodeSignal(i, -1);
                    a->flags34.b.activeCycles--;
                }
            }
            if (clearPropagation != 0) {
                a->flags34.b.propagateCycle = 0;
            }
        }

        if (runFlags & ATEL_EXEC_BREAKPOINT) {
            g_AtelCurCtrlWork->debugMode = ATEL_DEBUG_PAUSED;
            runFlags &= ~ATEL_EXEC_BREAKPOINT;
        }
        runFlags &= ~(ATEL_EXEC_BREAKPOINT | ATEL_EXEC_STEP);
    } while (runFlags != 0);
}

extern char g_AtelCtrlEventIniFmt[];
extern char g_AtelMsgDecodeSignal[];
extern char g_AtelMsgEventStart[];
extern char g_AtelCtrlEventInitFmt[];
void op_event_effect_init(void);
void AtelClearPauseFlag(void);

void AtelExecCtrlEventInit(EvGameState *w, int clearBattle)
{
    char buf[0x80];
    int total;
    int i;
    int done;
    int trig;

    if (clearBattle != 0) {
        MsBattleExeClear();
    }
    done = 1;
    total = AtelGetCtrlworkActorTotal(w);
    w->flags.init.closeMessage = 0;
    if (g_AtelCtrlWorkIndex < 2) {
        trig = TkGetControlerBind(0, 0, AtelGetControler());
    } else {
        trig = 0;
    }
    if (trig & OP_PAD_CIRCLE) {
        if (Atel_WindowsBusy() == ATEL_WINDOWS_WAIT) {
            w->flags.init.closeMessage = 1;
        }
    }
    if (w->script->initOffset != 0) {
        AtelPs2DebugString2((char *)w->script + w->script->initOffset);
    }
    for (i = 0; i < total; i++) {
        Actor *a;

        g_AtelCurActorIndex = i;
        sprintf(buf, g_AtelCtrlEventIniFmt, i, w->initPass);
        AtelPs2DebugString(buf);
        a = AtelGetBasicWork(g_AtelCurActorIndex);
        if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE)) {
            Script_Run(a, ATEL_DEBUG_NORMAL, 1);
        }
        if (!(a->flags34.w & ATEL_ACTOR_INIT_DONE)) {
            done = 0;
        }
    }
    w->flags.init.initDone = done;
    if (done != 0) {
        AtelPs2DebugString(g_AtelMsgDecodeSignal);
        ATEL_TRACE(g_AtelTraceInitDecode);
        for (i = 0; i < total; i++) {
            AtelDecodeSignal(i, -1);
        }
#ifdef FFX_TARGET_SEP28
        AtelPs2DebugString("EVENT START");
#else
        AtelPs2DebugString(g_AtelMsgEventStart);
#endif
        ATEL_TRACE(g_AtelTraceEventStart);
        ATEL_TRACE(g_AtelTraceEffectInit);
        op_event_effect_init();
        ATEL_TRACE(g_AtelTraceEffectInitialized);
        AtelClearPauseFlag();
        w->eventFlags.b.inputReady = 1;
    } else {
        sprintf(buf, g_AtelCtrlEventInitFmt, w->initPass);
        EE_PROTO(int (*)(const char *), AtelPs2DebugString)(buf); /* an int result is reserved here, AtelEventSetUp calls it as void */
        w->initPass++;
    }
}

void Atel_CtrlExec(EvGameState *w) {
    if (w->flags.w & ATEL_CTRL_INIT_DONE) {
        Atel_RunCtrlWorkers(w, 1, 1);
    } else {
        AtelExecCtrlEventInit(w, 0);
    }
}

/* The event gets two extra signal passes before clearing propagation. */
void AtelExecCtrlEvent(EvGameState *w) {
    if (w->flags.w & ATEL_CTRL_INIT_DONE) {
        Atel_RunCtrlWorkers(w, 1, 0);
        Atel_RunCtrlWorkers(w, 0, 0);
        Atel_RunCtrlWorkers(w, 0, 1);
    } else {
        AtelExecCtrlEventInit(w, 1);
    }
    if (AtelCheckCallbackQue(0)) {
        AtelExecCallbackQue(0);
    }
}

ActorBind *AtelGetSlotBind(Actor *a, int slot) {
    int t;

    slot = slot > -1 ? slot : 0;
    t = a->hdr->type;
    if (t < ATEL_ACTOR_INVALID) {
        if (t >= ATEL_ACTOR_COMPACT_LINE) {
            slot = slot < ATEL_COMPACT_SLOTS ? slot : ATEL_COMPACT_SLOTS - 1;
            return &a->work.compact.bindings[slot];
        }
    }
    slot = slot < ATEL_ACTOR_SLOTS ? slot : ATEL_ACTOR_SLOTS - 1;
    return &a->work.bindings[slot];
}

#ifndef FFX_PARTIAL_EE
/* PAL retains this directory even though only the September build
 * prints the native error description in the fatal error path. */
extern const char g_AtelErrorNone[], g_AtelErrorStackOverflow[], g_AtelErrorStackUnderflow[];
extern const char g_AtelErrorNoSignals[], g_AtelErrorCallOverflow[], g_AtelErrorCallUnderflow[];
extern const char g_AtelErrorExecutionLimit[], g_AtelErrorBadOpcode[], g_AtelErrorNoActorWork[];
extern const char g_AtelErrorNegativeId[], g_AtelErrorIdOutOfRange[];
const char *g_AtelErrorNames[11] PAL_DATA("atel_errors") = {
    g_AtelErrorNone, g_AtelErrorStackOverflow, g_AtelErrorStackUnderflow,
    g_AtelErrorNoSignals, g_AtelErrorCallOverflow, g_AtelErrorCallUnderflow,
    g_AtelErrorExecutionLimit, g_AtelErrorBadOpcode, g_AtelErrorNoActorWork,
    g_AtelErrorNegativeId, g_AtelErrorIdOutOfRange
};
#endif
