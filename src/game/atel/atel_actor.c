/* tu_072 0x13a940-0x13ca30: low; ~Atel (config/tu_map.tsv) */
/* Core access and control of the script actors: finds the work of an actor by id, resolves script variable addresses,
 * and sets the position, movement and turning of an actor. It also collects the pad input for the scripts and runs
 * all actors of a script controller: the init pass first, then the scripts, the talk request to the chosen actor and
 * the waiting signals. */
#include "common.h"
#include "ffx/atel_expansion.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"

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

s32 AtelReportError(Actor *a, s32 b) {
#ifndef FFX_TARGET_SEP28
    s32 v0;
#endif
    if (b != 0xA) {
        g_AtelErrorCount = 0;
    }
#ifdef FFX_TARGET_SEP28
    if (g_AtelErrorCount == 0) {
        printf(g_AtelTraceFatal, g_AtelCurCtrlWork->controllerId, g_AtelErrorNames[b]);
    }
    if (b == 0xA) {
        g_AtelErrorCount = (g_AtelErrorCount + 1) & 0xFF;
    }
    NO_RESULT;
#else
    /* DEBT(ORDER): keeps the second test of the error code apart from the first, 15 off without it */
    __asm__("");
    if (b == 0xA) {
        v0 = (g_AtelErrorCount + 1) & 0xFF;
        g_AtelErrorCount = v0;
        /* DEBT(ORDER): both branches share one return, 5 off without it */
        __asm__("");
    } else {
        v0 = g_AtelErrorCount;
    }
    return v0;
#endif
}

AtelMessageWindow *AtelGetMesWinWork(int id)
{
    id = id < 0 ? 0 : (id < 8 ? id : 7);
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

    if (s->flags.w & 1) {
        r = s->actorCount;
    }
    return r;
}

void AtelClearBasicWorkCache(void) {
    g_AtelBasicWorkCacheActor = 0;
}

extern s16 g_AtelBasicWorkCacheCtrlId;
extern s16 g_AtelBasicWorkCacheId;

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
        AtelReportError(0, 9);
    }
    if (id >= g_AtelCurCtrlWork->namespaceCount) {
        ATEL_TRACE(g_AtelTraceActorRange, g_AtelCurCtrlWork->controllerId, g_AtelCurCtrlWork->namespaceCount, id);
        id = 0;
        AtelReportError(0, 10);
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

void *AtelGetRealVarAdrs(Actor *a, u32 var) {
    char *res = 0;
    u32 uvar = var;
    enum AtelVarBank bank = (uvar >> ATEL_VAR_BANK_SHIFT) & ATEL_VAR_BANK_MASK;
    uvar &= ATEL_VAR_ADDRESS_MASK;

    switch (bank) {
    case ATEL_BANK_SAVE:
        uvar &= ATEL_VAR_CLEAR_BANK;
        res = (char *)g_AtelCurCtrlWork->saveVars->bytes + uvar;
        break;
    case ATEL_BANK_EXTERNAL:
#ifdef FFX_TARGET_SEP28
        if (!g_AtelCurCtrlWork->externalVars) {
            printf(g_AtelTraceNoLocal);
        }
#endif
        uvar &= ATEL_VAR_CLEAR_BANK;
        res = g_AtelCurCtrlWork->externalVars + uvar;
        break;
    case ATEL_BANK_SHARED:
        res = (char *)a->blob + a->blob->sharedVarsOffset;
        uvar &= ATEL_VAR_CLEAR_BANK;
        res += uvar;
        break;
    case ATEL_BANK_OFFSETS:
        res = (char *)a->blob + a->hdr->offsetTableOffset;
        uvar &= ATEL_VAR_CLEAR_BANK;
        res += uvar;
        break;
    case ATEL_BANK_LOCAL:
        if (g_AtelCurCtrlWork->resolveLocal == 0) {
            res = (char *)a->blob + a->hdr->localsOffset;
            uvar &= ATEL_VAR_CLEAR_BANK;
            res += uvar;
        } else {
            res = g_AtelCurCtrlWork->resolveLocal(a, uvar & ATEL_VAR_CLEAR_BANK);
        }
        break;
    case ATEL_BANK_EMBEDDED:
        res = (char *)a->blob + a->hdr->embeddedDataOffset;
        uvar &= ATEL_VAR_CLEAR_BANK;
        res += uvar;
        break;
    case ATEL_BANK_REGISTERS:
        uvar &= ATEL_VAR_CLEAR_BANK;
        res = (char *)a + (uvar + offsetof(Actor, intRegs));
        break;
    default:
    {
        ActorBind *bind = AtelGetSlotBind(a, a->slotIdx);
        ATEL_TRACE(g_AtelTraceVarMode, a->id, AtelGetBindPCOffset(a, bind));
    }
        break;
    }
    if (g_AtelCurCtrlWork->controllerId == 0) {
        char *base = (char *)TkGetSaveEventAddress();
        char *blob = (char *)a->blob;
        if (!(res < blob + a->blob->byteSize && res >= blob)) {
            if (!(res >= base && res < base + 0x2000)) {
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

int AtelGetPartyWorker(int v) {
    int id[3];
    int r;

    if (v >= 3) {
        r = -1;
    } else {
        MsGetSavePartyMember(&id[0], &id[1], &id[2]);
        v = id[v];
        if (v == 0xFF) {
            r = -1;
        } else {
            r = AtelGetIDFromBindPC(v);
        }
    }
    return r;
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
    return ((u32)a->flags38.raw >> 8) & 1;
}

int AtelGetKeepBattlePartyFromID(int id) {
    return ((u32)AtelGetBasicWork(id)->flags38.raw >> 8) & 1;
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

void AtelSetMoveFrameLimit(Actor *a, int slot, int v) {
    a->movements[slot].frameLimit = v;
}

void AtelSetTurnFrameLimit(Actor *a, int slot, int v) {
    a->rotations[slot].frameLimit = v;
}

Chr *AtelGetCharHandle(Actor *a) {
    return a->character;
}

int AtelGetElemHandle(Actor *a, int i) {
    return a->attachments.bindings.entries[i].value;
}

void AtelSetElemHandle(Actor *a, int i, int v) {
    a->attachments.bindings.entries[i].value = v;
}

void AtelSetMoveFrameLimitAll(Actor *a, int v) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetMoveFrameLimit(a, i++, v);
    }
}

void AtelSetTurnFrameLimitAll(Actor *a, int v) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetTurnFrameLimit(a, i++, v);
    }
}

void AtelSetMoveArrivalRadius(Actor *a, int i, float f) {
    a->movements[i].arrivalRadius = f;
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

void AtelSetCurMoveDuration(Actor *a, float v) {
    a->movements[a->slotIdx].durationOrStep = v;
}

void AtelSetCurMoveProgress(Actor *a, float v) {
    a->movements[a->slotIdx].progress = v;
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

float AtelSetMoveYawStep(Actor *a, int i, float v) {
    return a->movements[i].yawStep = v;
}

float AtelSetMovePitchStep(Actor *a, int i, float v) {
    return a->movements[i].pitchStep = v;
}

float AtelSetTurnSpeed(Actor *a, int i, float v) {
    return a->rotations[i].speed = v;
}

float AtelSetTurnAlternateSpeed(Actor *a, int i, float v) {
    return a->rotations[i].alternateSpeed = v;
}

float AtelSetTurnPitchStep(Actor *a, int i, float v) {
    return a->rotations[i].pitchStep = v;
}

float AtelSetTurnRollStep(Actor *a, int i, float v) {
    return a->rotations[i].rollStep = v;
}

void AtelSetMoveYawStepAll(Actor *a, float f) {
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; ) {
        AtelSetMoveYawStep(a, i++, f);
    }
}

float AtelSetTurnAlternateSpeedAll(Actor *a, float f)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnAlternateSpeed(a, i, f);
    }
    return f;
}

void AtelSetMovePitchStepAll(Actor *a, float f)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetMovePitchStep(a, i, f);
    }
}

void AtelSetTurnSpeedAll(Actor *a, float f)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnSpeed(a, i, f);
    }
}

void AtelSetTurnPitchStepAll(Actor *a, float f)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnPitchStep(a, i, f);
    }
}

void AtelSetTurnRollStepAll(Actor *a, float f)
{
    int i;

    for (i = 0; i < ATEL_ACTOR_SLOTS; i++) {
        AtelSetTurnRollStep(a, i, f);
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

void AtelSetPos(Actor *a, int flag, float x, float z) {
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
        if (!(a->flags34.w & 0x10) || flag) {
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
    if (!(a->flags34.w & 0x10) || flag) {
        st->px = st->x;
        st->py = st->y;
        st->pz = st->z;
    }
    g_AtelCurCtrlWork->flags.w |= 0x100000;
}

void Ch_SetPos3_thunk(Chr *c, float x, float y, float z) {
    Ch_SetPos3(c, x, y, z);
}

void AtelSetPos3d(Actor *a, int flag, float x, float y, float z) {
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
        if (!(a->flags34.w & 0x10) || flag) {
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
    if (!(a->flags34.w & 0x10) || flag) {
        st->px = st->x;
        st->py = st->y;
        st->pz = st->z;
    }
    g_AtelCurCtrlWork->flags.w |= 0x100000;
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
        selected = (s32) actor->slotIdx;
    }
    source = AtelGetSlotBind(actor, selected)->movement;
    if (source->flags & 0x4000)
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
            destination->arrivalRadius = (float) source->arrivalRadius;
            destination->f44 = source->f44;
            destination->f48 = source->f48;
            destination->progress = source->progress;
            destination->durationOrStep = source->durationOrStep;
        }
    }
}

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
        selected = (s32) actor->slotIdx;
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

void Atel_ShareMoveBlock(Actor *a, int n, int mask, int flags) {
    ActorMovement *slot;
    int i = 0;

    AtelGetSlotBind(a, n)->movement = slot = &a->movements[n];
    mask |= 1 << n;
    if (flags & 0x20) {
        n = 7;
    }
    if (n >= 0) {
        do {
            ActorBind *b = AtelGetSlotBind(a, i);

            if ((mask >> i) & 1) {
                if (!(flags & 0x100) || !(b->movement->flags & ATEL_MOVE_OPTIONS)) {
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
    if (flags & 0x20) {
        n = 7;
    }
    if (n >= 0) {
        do {
            ActorBind *b = AtelGetSlotBind(a, i);

            if ((mask >> i) & 1) {
                if (!(flags & 0x100) || !(b->rotation->flags & ATEL_ROT_OPTIONS)) {
                    b->rotation = slot;
                }
            }
            i++;
        } while (i <= n);
    }
}

void Atel_StartMoveBlock(Actor *a, int p, int q, int h) {
    AtelGetSlotBind(a, a->slotIdx);
    a->movements[a->slotIdx].targetActor = h;
    a->movements[a->slotIdx].flags = q;
    a->movements[a->slotIdx].elapsedFrames = 0;
    Atel_ShareMoveBlock(a, a->slotIdx, p, q);
}

void AtelStartTurnBlock(Actor *a, int p, int q, int h) {
    a->rotations[a->slotIdx].targetActor = h;
    a->rotations[a->slotIdx].flags = q;
    a->rotations[a->slotIdx].elapsedFrames = 0;
    AtelShareTurnBlock(a, a->slotIdx, p, q);
}

void Atel_CopyTurnAngles(Actor *a, int mask) {
    ActorState *st = AtelGetPosWorkAdrs(a);
    ActorRotation *b = AtelGetSlotBind(a, a->slotIdx)->rotation;

    if (mask & 1) {
        b->saved.yaw = st->pose.rotation.yaw;
    }
    if (mask & 2) {
        b->saved.pitch = st->pose.rotation.pitch;
    }
    if (mask & 4) {
        b->saved.roll = st->pose.rotation.roll;
    }
}

void AtelExecInitFunc(EvGameState *p) {
    s32 temp_2;
    s32 var_16;
    u8 temp_19;
    Actor *temp_16;

    temp_2 = AtelGetCtrlworkActorTotal(p);
    temp_19 = p->debugMode;
    for (var_16 = 0; var_16 < temp_2; var_16++) {
        temp_16 = AtelGetBasicWork(var_16);
        do {
            Script_Run(temp_16, temp_19, 1);
        } while (!((temp_16->flags34.w) & 0x10));
    }
    for (var_16 = 0; var_16 < temp_2; var_16++) {
        AtelDecodeSignal(var_16, -1);
    }
    p->flags.u |= 8;
}

void AtelSetInteractionEvent(int v) {
    g_AtelCurCtrlWork->interactionEvent = v;
    g_AtelCurCtrlWork->interactionActive = 1;
    g_AtelCurCtrlWork->interactionActorId = 0xFFFF;
}

void AtelClearInteractionActive(void) {
    g_AtelCurCtrlWork->interactionActive = 0;
}

extern int AtelGetPadHeld2(void);
extern int Atel_WindowsBusy(void);
extern void Atel_AddLoveParam(int, int);
extern int g_AtelCtrlWorkIndex;

void Atel_RunCtrlWorkers(EvGameState *w, int flag, int clear_flag)
{
    int b8;
    SaveData *save;
    int total;
    int res;
    int i;
    u16 trig;
#ifdef FFX_TARGET_SEP28
    u16 held;
#endif

    save = TkGetSaveEventAddress();
    total = AtelGetCtrlworkActorTotal(w);
    b8 = w->debugMode;

    do {
        res = 0;
        if (flag != 0) {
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
            if (save->control10.flags & 0x04000000) {
                g_AtelCurCtrlWork->flags.w &= ~0x10;
                MsBattleEncountFlag(1);
            } else {
                MsBattleEncountFlag(0);
                if (TkIsDebug()) {
                    if (held & 0xA0) {
                        if (save->control10.flags & 0x02000000) {
                            g_AtelCurCtrlWork->flags.w &= ~0x10;
                            MsBattleEncountFlag(1);
                        } else {
                            g_AtelCurCtrlWork->flags.w |= 0x10;
                        }
                    } else {
                        g_AtelCurCtrlWork->flags.w &= ~0x10;
                    }
                } else {
                    g_AtelCurCtrlWork->flags.w &= ~0x10;
                }
            }
#else
            MsBattleEncountFlag(0);
            save->control10.flags = (save->control10.flags | 0x02000000) & ~0x04000000;
            g_AtelCurCtrlWork->flags.w &= ~0x10;
#endif
            if (trig & 0xA0) {
                switch (Atel_WindowsBusy()) {
                    case 0:
                        if (g_AtelCurCtrlWork->flags.w & 0x22) {
                            int arg = 1;
                            if (trig & 0x20) {
                                arg = 0;
                            }
                            AtelSetInteractionEvent(arg);
                        }
                        break;
                    case 1:
                        if (trig & 0x20) {
                            w->flags.init.closeMessage = 1;
                        }
                        break;
                    case 2:
                        break;
                }
            }
        }

        for (i = 0; i < total; i++) {
            Actor *a;
            int r;
            g_AtelCurActorIndex = i;
            a = AtelGetBasicWork(i);
            if (flag != 0) {
                r = Script_Run(a, b8, 1);
            } else if (a->flags34.w & ATEL_ACTIVE_CYCLES) {
                r = Script_Run(a, b8, 0);
            } else {
                r = 0;
            }
            res |= r;
        }

        g_AtelCurCtrlWork->flags.w &= ~0x00100000;
        if (g_AtelCurCtrlWork->interactionActive == 1 && g_AtelCurCtrlWork->interactionActorId != 0xFFFF && (g_AtelCurCtrlWork->flags.w & 0x22) && flag != 0) {
            ATEL_TRACE(g_AtelTraceTalkRegist, g_AtelCurCtrlWork->interactionActorId);
            Atel_AddLoveParam(g_AtelCurCtrlWork->interactionActorId, g_AtelCurCtrlWork->interactionEvent);
            AtelEventSystemRequestFreeLevel(0xFFFF, g_AtelCurCtrlWork->interactionActorId, g_AtelCurCtrlWork->interactionEvent);
        }

        for (i = 0; i < total; i++) {
            Actor *a = AtelGetBasicWork(i);
            if (flag != 0) {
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
            if (clear_flag != 0) {
                a->flags34.b.propagateCycle = 0;
            }
        }

        if (res & 0x8000) {
            g_AtelCurCtrlWork->debugMode = 3;
            res &= ~0x8000;
        }
        res &= ~0xC000;
    } while (res != 0);
}

extern char g_AtelCtrlEventIniFmt[];
extern char g_AtelMsgDecodeSignal[];
extern char g_AtelMsgEventStart[];
extern char g_AtelCtrlEventInitFmt[];
void op_event_effect_init(void);
void AtelClearPauseFlag(void);

void AtelExecCtrlEventInit(EvGameState *w, int flag)
{
    char buf[0x80];
    int total;
    int i;
    int done;
    int trig;

    if (flag != 0) {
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
    if (trig & 0x20) {
        if (Atel_WindowsBusy() == 1) {
            w->flags.init.closeMessage = 1;
        }
    }
    if (w->script->initOffset != 0) {
        AtelPs2DebugString2((char *)w->script + w->script->initOffset);
    }
    for (i = 0; i < total; i++) {
        Actor *a;

        g_AtelCurActorIndex = i;
        sprintf(buf, g_AtelCtrlEventIniFmt, i, w->w20C);
        AtelPs2DebugString(buf);
        a = AtelGetBasicWork(g_AtelCurActorIndex);
        if (!(a->flags34.w & 0x10)) {
            Script_Run(a, 0, 1);
        }
        if (!(a->flags34.w & 0x10)) {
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
        w->f210.b.b4 = 1;
    } else {
        sprintf(buf, g_AtelCtrlEventInitFmt, w->w20C);
        EE_PROTO(int (*)(const char *), AtelPs2DebugString)(buf); /* an int result is reserved here, AtelEventSetUp calls it as void */
        w->w20C++;
    }
}

void Atel_CtrlExec(EvGameState *w) {
    if (w->flags.w & 8) {
        Atel_RunCtrlWorkers(w, 1, 1);
    } else {
        AtelExecCtrlEventInit(w, 0);
    }
}

void AtelExecCtrlEvent(EvGameState *w) {
    if (w->flags.w & 8) {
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
    if (t < 7) {
        if (t >= 5) {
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
