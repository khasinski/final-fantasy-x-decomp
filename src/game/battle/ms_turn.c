/* tu_203 0x1d8c28-0x1dbb50: low; ~Ms (config/tu_map.tsv) */
/* The two battle queues and the turn rules around them: the command queue (chosen actions waiting to run) and the
 * input queue (characters waiting for a command), both worked off by ms_battle_loop.c. It also applies Regen, Poison and
 * status countdowns around a turn and moves a guarding character between attacker and target. A separate part runs
 * the special battles that a script switches on, where the sea tilts under the fight and the camera follows. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_party_stats.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsInputCuePosFmt[], g_MsRegenFmt[], g_MsProtectActorFmt[];
#endif

extern char g_MsSpecialMemLabel[];
extern s8 g_BtlSpecialKind;
void yiDisposeAnimDObj(int a, int b);
void Yn_SeaSetUvSpd(float x, float z);
float MsNearRag(float a, float b);
void MsRotMatrixX(void *dst, void *src, float a);
void MsRotMatrixY(void *dst, void *src, float a);
void MsRotMatrixZ(void *dst, void *src, float a);
void MsApplyMatrix(void *dst, void *mat, void *src);
void MsAddPoint(float *dst, float *a, float *b);
struct Chr;
int MsGetNextCTB(BtlChr *c, int rank, int haste, int slow);
void MsUseChrMpLimit(int id);
void MsCheckLimitUp(int id, BtlChr *c);
int MsCheckStatusAfterInput(void);
int MsCheckStatusAfterAction(int id, BtlChr *c);
void MsDefenseEndProcess(void);
void MsSpecialChrMatrix(float *rot, float unused);


enum {
    CUE_CAPACITY = (int)(sizeof(btl.commandQueue.entries) / sizeof(BattleCommand))
};

int MsCheckCommandCue(int id, int sub)
{
    int n = btl.commandQueue.count;
    BattleCommand *p = btl.commandQueue.entries;
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->id == id && p->sub == sub) {
            return 0;
        }
    }
    return 1;
}

int MsCheckCommandCue2(int id, int hi)
{
    int n = btl.commandQueue.count;
    BattleCommand *p = btl.commandQueue.entries;
    int i;

    hi &= BTL_CUE_PRIORITY_MASK;
    for (i = 0; i < n; i++, p++) {
        if (p->id == id && (p->priority & BTL_CUE_PRIORITY_MASK) == hi) {
            return 0;
        }
    }
    return 1;
}

int MsCheckCommandCueExe(int id) {
    BtlChr *c = MsGetChr(id);
    int i;
    GameState *g = &btl;
    int n = g->commandQueue.count;
    BattleCommand *e = g->commandQueue.entries;
    for (i = 0; i < n; i++, e++) {
        if (e->id == id && c->commandCueIndex != i && (e->priority & BTL_CUE_PRIORITY_MASK) != CUE_AUTO_LIFE) {
            return 1;
        }
    }
    return 0;
}


#ifdef FFX_TARGET_SEP28
extern char g_MsBadInputCueFmt[], g_MsBadCommandCueFmt[];
extern char g_MsCommandCueRegistFmt[], g_MsCommandCueInsertFmt[], g_MsCommandCueDeleteFmt[];
extern char g_MsInputCueRegistFmt[], g_MsInputCueInsertFmt[], g_MsInputCueDeleteFmt[];
#endif

int MsRegistCommandCue(int id, BattleCommand *p, int kind, int priority, int sub)
{
    int n = btl.commandQueue.count;
    if (n < CUE_CAPACITY) {
        BtlChr *ch = MsGetChr(id);
        BattleCommand *e = &btl.commandQueue.entries[n];
        ch->commandCueCount++;
        *e = *p;
        e->priority = priority;
        e->sub = sub;
        e->cueState = BTL_CUE_READY;
        e->actionIndex = 0;
        e->reflectStep = 0;
        e->actionKind = kind;
        e->id = id;
        MsUseItem(id, p, -1);
        btl.commandQueue.count = n + 1;
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsCommandCueRegistFmt, id, sub, n, btl.commandQueue.count);
        }
#endif
        return -1;
    }
    return 0;
}

/* Start after the specified actor or at the first ready entry. Prioritized
 * commands then skip earlier priorities before opening a slot. */
int MsInsertCommandCue(int id, BattleCommand *p, int kind, int priority, int sub, int state, int afterId)
{
    int n = btl.commandQueue.count;
    if (n < CUE_CAPACITY) {
        int findReady = 1;
        int pos = 0;
        int i;
        BtlChr *ch;
        BattleCommand *ent;

        if (MsBtlChrNumCheck(afterId) != 0) {
            pos = MsGetChr(afterId)->commandCueIndex;
            if (pos != 0xFF) {
                ent = &btl.commandQueue.entries[pos];
                if (ent->id == afterId) {
                    pos++;
                    findReady = 0;
                }
            }
        }
        if (findReady != 0) {
            ent = g_BtlCommandCue.entries;
            pos = 0;
            for (i = 0; i < n; i++, ent++) {
                if (ent->cueState == BTL_CUE_READY) {
                    pos = i;
                    break;
                }
            }
        }
        if ((priority & BTL_CUE_PRIORITY_MASK) != 0) {
            ent = &g_BtlCommandCue.entries[pos];
            for (i = pos; i < n; i++, ent++) {
                if ((ent->priority & BTL_CUE_PRIORITY_MASK) == 0 || ent->priority > priority) {
                    pos = i;
                    break;
                }
            }
            if (i == n) {
                pos = i;
            }
        }
        ent = g_BtlCommandCue.entries;
        for (i = n; i > pos; i--) {
            BattleCommand *dst = &ent[i];
            BattleCommand *src = dst - 1;
            *dst = *src;
        }
        ch = MsGetChr(id);
        ch->commandCueCount++;
        ent = &g_BtlCommandCue.entries[pos];
        *ent = *p;
        ent->priority = priority;
        ent->sub = sub;
        ent->cueState = state;
        ent->actionIndex = 0;
        ent->reflectStep = 0;
        ent->actionKind = kind;
        ent->id = id;
        MsUseItem(id, p, -1);
        btl.commandQueue.count = n + 1;
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsCommandCueInsertFmt, id, sub, n, btl.commandQueue.count, pos);
        }
#endif
        return -1;
    }
    return 0;
}

BattleCommand *MsGetCommandCue(void)
{
    if (btl.commandQueue.count > 0) {
        return btl.commandQueue.entries;
    }
    return 0;
}

int MsDeleteCommandCue(int id, int idx, int keepCurrent)
{
#ifdef FFX_TARGET_SEP28
    BattleCommandQueue *tbl = &btl.commandQueue;
    int n = btl.commandQueue.count;
#else
    BattleCommandQueue *tbl = &g_BtlCommandCue;
    int n = tbl->count;
#endif
    BtlChr *chr;
    int i;
    int dst;
    int deleted;

    if (n > 0 && idx != 0xFF) {
        chr = MsGetChr(id);
        for (i = 0, dst = 0, deleted = 0; i < n; i++) {
            if (i == idx && tbl->entries[i].id == id && (i != chr->commandCueIndex || keepCurrent == 0)) {
                if (i == chr->commandCueIndex) {
                    chr->commandCueIndex = 0xFF;
                }
                chr->params.mimicPending = 0;
#ifndef FFX_TARGET_SEP28
                deleted++;
#endif
                chr->params.mixResolved = 0;
                chr->commandCueCount--;
                chr->commandType = 0;
#ifdef FFX_TARGET_SEP28
                if (btl.debugTrace != 0) {
                    printf(g_MsCommandCueDeleteFmt, id, idx, n, n - 1, chr->commandCueCount);
                }
                deleted++;
#endif
            } else {
                if (i != dst) {
                    tbl->entries[dst] = tbl->entries[i];
                }
                dst++;
            }
        }
        if (deleted > 0) {
            n--;
            g_BtlCommandCueCount = n;
        }
        return deleted;
    }
#ifdef FFX_TARGET_SEP28
    if (btl.debugTrace != 0) {
        printf(g_MsBadCommandCueFmt, id, n, idx);
    }
#endif
    return 0;
}

int MsCleanCommandCue(int id, int keepCurrent) {
    int sum = 0;
    int i;
    for (i = g_BtlCommandCueCount - 1; i >= 0; i--) {
        sum += MsDeleteCommandCue(id, i, keepCurrent);
    }
    return sum;
}

BattleCommand *MsGetChrCommand(int id)
{
    BtlChr *c = MsGetChr(id);

    if (c->commandCueIndex != 0xFF) {
        return &g_BtlCommandCue.entries[c->commandCueIndex];
    }
    return &c->command;
}

BattleCommand *MsGetChrCommand2(int id)
{
    BtlChr *c = MsGetChr(id);

    if (c->commandCueIndex != 0xFF) {
        return &g_BtlCommandCue.entries[c->commandCueIndex];
    }
    return 0;
}

int MsExeComandCue(int id, int state) {
    BattleCommandQueue *t = &g_BtlCommandCue;
    int r = 0;
    if (t->count > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->commandCueIndex != 0xFF) {
            BattleCommand *e = &t->entries[c->commandCueIndex];
            if (e->id == id) {
                e->cueState = state;
                r = 1;
            }
        }
    }
    return r;
}

/* Mix consumes its ingredients later in MsSetRikkuLimit. */
int MsUseItem(int id, BattleCommand *e, int delta) {
    int n = 0;
    int i;
    int tmp;
    BattleAction *s = e->actions;
    for (i = 0; i < e->actionCount; s++, i++) {
        MsGetCommand(id, 0, -1, s, &tmp);
        if (tmp == BTL_CMD_MIX) break;
        if ((tmp >> 12) == TABLE_ITEM && MsGetRamChrMonster(id) == 0) {
            n += MsSaveItemUse(tmp, delta);
        }
    }
    return n;
}

int MsCheckNoInputCue(int id, int sub)
{
    int n = btl.commandQueue.inputCount;
    GsEnt8 *p = btl.ent8;
    int i;

    for (i = 0; i < n; i++, p++) {
        if (p->id == id && p->sub == sub) {
            return 0;
        }
    }
    return 1;
}

int MsCheckInputCueExe(int id)
{
    int n;
    GsEnt8 *p;
    int i;

    MsGetChr(id);
    n = btl.commandQueue.inputCount;
    p = btl.ent8;
    for (i = 0; i < n; i++, p++) {
        if (p->id == id && (p->priority & BTL_CUE_PRIORITY_MASK) != CUE_AUTO_LIFE) {
            return 1;
        }
    }
    return 0;
}

int MsRegistInputCue(int id, int priority, int turnInput, int sub) {
    int n = btl.commandQueue.inputCount;
    if (n < CUE_CAPACITY) {
        BtlChr *ch = MsGetChr(id);
        GsEnt8 *e = &btl.ent8[n];
        ch->inputCueCount++;
        e->priority = priority;
#ifndef FFX_TARGET_SEP28
        e->id = id;
#endif
        e->sub = sub;
        e->turnInput = turnInput;
        e->cueState = BTL_CUE_READY;
#ifdef FFX_TARGET_SEP28
        e->id = id;
#endif
        btl.commandQueue.inputCount = n + 1;
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsInputCueRegistFmt, id, sub, n, btl.commandQueue.inputCount);
        }
#endif
        return -1;
    }
    return 0;
}

#ifdef FFX_TARGET_SEP28
#define BTL_INPUT_ENTRIES btl.ent8
#else
#define BTL_INPUT_ENTRIES g_BtlInputCue.inputs
#endif

int MsInsertInputCue(int id, int priority, int turnInput, int sub, int afterId, int state)
{
    int n = btl.commandQueue.inputCount;
    if (n < CUE_CAPACITY) {
        int findReady = 1;
        int pos = 0;
        int i;
        BtlChr *ch;
        GsEnt8 *ent;

        if (MsBtlChrNumCheck(afterId) != 0) {
            pos = MsGetChr(afterId)->inputCueIndex;
            if (pos != 0xFF) {
                ent = &btl.ent8[pos];
                if (ent->id == afterId) {
                    pos++;
                    findReady = 0;
                }
            }
        }
        if (findReady != 0) {
            ent = BTL_INPUT_ENTRIES;
            pos = 0;
            for (i = 0; i < n; i++, ent++) {
                if (ent->cueState == BTL_CUE_READY) {
                    pos = i;
                    break;
                }
            }
        }
        if ((priority & BTL_CUE_PRIORITY_MASK) != 0) {
            ent = &BTL_INPUT_ENTRIES[pos];
            for (i = pos; i < n; i++, ent++) {
                if ((ent->priority & BTL_CUE_PRIORITY_MASK) == 0 || ent->priority > priority) {
                    pos = i;
                    break;
                }
            }
            if (i == n) {
                pos = i;
            }
        }
        ent = BTL_INPUT_ENTRIES;
        for (i = n; i > pos; i--) {
            ent[i] = ent[i - 1];
        }
        ch = MsGetChr(id);
        ch->inputCueCount++;
        ent = &BTL_INPUT_ENTRIES[pos];
        ent->priority = priority;
#ifdef FFX_TARGET_SEP28
        ent->sub = sub;
        ent->turnInput = turnInput;
        ent->cueState = state;
        ent->id = id;
#else
        ent->id = id;
        ent->turnInput = turnInput;
        ent->cueState = state;
        ent->sub = sub;
#endif
        if (sub == 0) {
            ch->params.ctb = 0;
        }
#ifdef FFX_TARGET_SEP28
        btl.commandQueue.inputCount = n + 1;
        if (btl.debugTrace != 0) {
            printf(g_MsInputCueInsertFmt, id, sub, n, btl.commandQueue.inputCount, pos);
        }
#else
        g_BtlInputCue.commands.inputCount = n + 1;
#endif
        return -1;
    }
    return 0;
}

#undef BTL_INPUT_ENTRIES

GsEnt8 *MsGetInputCue(void)
{
    if (btl.commandQueue.inputCount > 0) {
        return btl.ent8;
    }
    return 0;
}

int MsDeleteInputCue(int id, int idx, int checkPoison, int keepCurrent)
{
    GsEnt8 *tbl = g_BtlInputCue.inputs;
    int n = g_BtlInputCue.commands.inputCount;
    if (n > 0 && idx != 0xFF) {
#ifndef FFX_TARGET_SEP28
        int act = 0;
        BtlChr *chr = MsGetChr(id);
#endif
        int i;
        int dst;
        int deleted;
#ifdef FFX_TARGET_SEP28
        int act = 0;
        BtlChr *chr = MsGetChr(id);
#endif

        for (i = 0, dst = 0, deleted = 0; i < n; i++) {
            if (i == idx && tbl[i].id == id && (i != chr->inputCueIndex || keepCurrent == 0)) {
                if (i == chr->inputCueIndex) {
                    chr->inputCueIndex = 0xFF;
                }
                act = 1;
                btl.commandGil = 0;
                chr->inputCueCount--;
                MsDefenseEndProcess();
                MsCheckStatusAfterInput();
                MsCheckLimitUp(id, chr);
                if (tbl[i].sub == 0) {
                    chr->params.ctb += MsGetNextCTB(chr, chr->commandCtbCost, chr->params.statusTurns[BTL_HASTE], chr->params.statusTurns[BTL_SLOW]);
                    MsCheckStatusAfterAction(id, chr);
                    MsUseChrMpLimit(id);
                    if (checkPoison != 0 && ((chr->params.statusFlags >> BTL_ST_POISON) & 1) &&
                        chr->condition.bytes.death == 0 && chr->participation.bytes.active != 0 && chr->switchedOut == 0) {
                        btl.turnEndActor = id;
                    }
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsInputCueDeleteFmt, id, idx, n, n - 1, chr->inputCueCount, chr->params.ctb);
#endif
                deleted++;
            } else {
                if (i != dst) {
                    tbl[dst] = tbl[i];
                }
                dst++;
            }
        }
        if (deleted > 0) {
            n -= deleted;
            g_BtlInputCueCount = n;
        }
        if (act != 0) {
            MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_REMOVE_INPUT, 0, BTL_REQUEST_QUEUE, 0);
        }
        return deleted;
    }
#ifdef FFX_TARGET_SEP28
    if (btl.debugTrace != 0) {
        printf(g_MsBadInputCueFmt, id, n, idx);
    }
#endif
    return 0;
}

int MsCleanInputCue(int id, int keepCurrent) {
    int sum = 0;
    int i;
    for (i = g_BtlInputCueCount - 1; i >= 0; i--) {
        sum += MsDeleteInputCue(id, i, 0, keepCurrent);
    }
    return sum;
}

int MsExeInputCue(int id, int state) {
    int r = 0;
    if (g_BtlInputCue.commands.inputCount > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->inputCueIndex != 0xFF) {
            GsEnt8 *e = &g_BtlInputCue.inputs[c->inputCueIndex];
            if (e->id == id) {
                e->cueState = state;
                r = 1;
            }
        }
    }
    return r;
}

int MsCheckTurnInputCue(int id) {
    int r = 0;
    if (g_BtlInputCue.commands.inputCount > 0) {
        BtlChr *c = MsGetChr(id);
        if (c->inputCueIndex != 0xFF) {
            GsEnt8 *e = &g_BtlInputCue.inputs[c->inputCueIndex];
            if (e->id == id) {
                r = e->turnInput != 0;
            }
        }
    }
    return r;
}

void MsCheckInputCuePos(int id) {
    GameState *g = &btl;
    GsEnt8 *e = g->ent8;
    if (g->commandQueue.inputCount > 0) {
        if (e->cueState != 0 && g->ent8[0].id == id) {
            BtlChr *c = MsGetChr(id);
            if (c->inputCueIndex == 0xFF) {
                c->inputCueIndex = 0;
#ifdef FFX_TARGET_SEP28
                if (g->debugTrace != 0) {
                    printf(g_MsInputCuePosFmt, id, c->inputCueIndex);
                }
#endif
            }
        }
    }
}

s8 MsBattleSpecialCameraKind(void) {
    /* This test uses lb. Saving the pause flag below uses lbu. */
    if (btl.mainPhaseStarted == 1 && (s8)btl.specialCameraPaused == 0) {
        return btl.specialKind;
    }
    return 0;
}

void MsBattleSpecialCameraPause(int paused)
{
    if (btl.specialCameraPauseSaved == 0) {
        btl.specialCameraPauseSaved = 1;
        btl.savedSpecialCameraPaused = btl.specialCameraPaused;
    }
    btl.specialCameraPaused = paused;
}

void MsBattleSpecialCameraFree(void)
{
    if (btl.specialCameraPauseSaved != 0) {
        btl.specialCameraPauseSaved = 0;
        btl.specialCameraPaused = btl.savedSpecialCameraPaused;
    }
}

enum {
    SEA_TILT = 1,
    SEA_ATTACHMENT_14 = 2,
    SEA_ATTACHMENT_5 = 3,
    SPECIAL_WORK_SIZE = 0x870 /* includes tail space beyond the known fields */
};

void MsBattleSpecialInit(int mode)
{
    BattleSpecialWork *p;
    int i;

    g_BtlSpecialMem = 0;
    switch (mode) {
    case SEA_TILT:
        func_0019D0B0();
        func_0019D0B8();
        p = user_malloc(SPECIAL_WORK_SIZE, MEM_OWNER_MASA, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->rollVelocity = 0.002f;
        p->up = 0;
        p->rollReversed = 0;
        p->previousHeadingStep = 0;
        p->previousRollVelocity = 0;
        p->previousAngle = 0;
        p->object2Pitch = 0;
        p->yawDrift = 0;
        p->height = 0;
        p->bobPhase = 0;
        p->shakePhase = 0;
        p->shakeDelay = 0;
        p->shakeFramesLeft = 0;
        {
            s32 *q = &p->rotation.words[4];
            for (i = 0; i < 4; i++, q++) {
                q[-4] = 0;
                q[0] = 0;
            }
        }
        for (i = 0; i < 3; i++) {
            yiDisposeAnimDObj(i + 0x1C, -1);
        }
        break;
    case SEA_ATTACHMENT_14:
        p = user_malloc(SPECIAL_WORK_SIZE, MEM_OWNER_MASA, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->up = 0;
        p->height = 0;
        break;
    case SEA_ATTACHMENT_5:
        p = user_malloc(SPECIAL_WORK_SIZE, MEM_OWNER_MASA, g_MsSpecialMemLabel, -1);
        g_BtlSpecialMem = p;
        p->up = 0;
        p->height = 0;
        break;
    default:
        mode = 0;
        break;
    }
    btl.specialKind = mode;
}

void MsBattleSpecialFree(void) {
    switch (btl.specialKind) {
    case SEA_TILT:
        MsScreenResetShake(0);
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, MEM_OWNER_MASA);
        g_BtlSpecialMem = 0;
        break;
    case SEA_ATTACHMENT_14:
        Yn_SeaResetMatrix();
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, MEM_OWNER_MASA);
        g_BtlSpecialMem = 0;
        break;
    case SEA_ATTACHMENT_5:
        Yn_SeaResetMatrix();
        MsSetNormalUpVector(g_BtlSpecialMem->up);
        user_free(g_BtlSpecialMem, MEM_OWNER_MASA);
        g_BtlSpecialMem = 0;
        break;
    }
    btl.specialKind = 0;
}

#define SP g_BtlSpecialMem

void MsBattleSpecial(void)
{
    float pos0[4];
    float v1[4];
    float rot[4];
    float tr[4];
    float mat[16];
    float ang;
    sptr handle;
    Chr *ch;
    int n;
    int i;
    float headingStep, rollOrSpeed, damping, heading;
    float yawDelta;

    switch (g_BtlSpecialKind) {
    case SEA_TILT:
        ch = MsGetChrHandle(BTL_MON_TOP + 3);
        handle = Yn_PSimGetHandle(0);
        ang = 1.569738f;
        if (ch != 0) {
            pos0[0] = 63.0f;
            pos0[1] = -60.0f;
            pos0[2] = 267.0f;
            Ch_OptposGet(ch, 0xE, v1);
            Yn_PSimSetPos((void *)handle, 1, v1);
            Ch_GetPos(ch, &v1[0], &v1[1], &v1[2]);
            MsVectorRect2Polar(v1, 0, &ang, 0, 0);
            ang = MsNearRag(0.0f, ang);
        }
        /* Quantize the heading before driving roll and the three yaw tracks. */
        heading = ang;
        n = (int)((heading - 1.569738) * 100.0);
        headingStep = (float)n;
        /* Reuse the roll goal for UV speed below. Splitting them moves f23 to f20. */
        rollOrSpeed = headingStep * 0.001953125f;
        damping = (float)(5 - SP->rollReversed) / 5.0f;
        if (rollOrSpeed < SP->rotation.pair.current.roll) {
            SP->rollVelocity = (float)(SP->rollVelocity - 0.00013);
            ang = SP->rotation.pair.current.roll - rollOrSpeed;
        } else if (rollOrSpeed > SP->rotation.pair.current.roll) {
            SP->rollVelocity = (float)(SP->rollVelocity + 0.00013);
            ang = rollOrSpeed - SP->rotation.pair.current.roll;
        }
        SP->rollVelocity = (float)(SP->rollVelocity * 0.96);
        if (SP->previousHeadingStep == n) {
            if ((SP->previousRollVelocity < 0.0f && SP->rollVelocity > 0.0f) ||
                (SP->previousRollVelocity > 0.0f && SP->rollVelocity < 0.0f)) {
                if (SP->rollReversed <= 0) {
                    SP->rollReversed++;
                }
            }
        } else {
            SP->rollReversed = 0;
        }
        SP->rollVelocity *= damping;
        SP->rotation.pair.target.roll += SP->rollVelocity;
        SP->rotation.pair.current.roll += (MsNearRag(SP->rotation.pair.current.roll, SP->rotation.pair.target.roll) - SP->rotation.pair.current.roll) * 0.0625f;
        SP->rotation.pair.current.roll = MsNearRag(0.0f, SP->rotation.pair.current.roll);
        SP->previousRollVelocity = SP->rollVelocity;
        SP->previousHeadingStep = n;
        if (--SP->shakeDelay < 0) {
            SP->shakeDelay = (brnd(3) & 0x1F) + 0x78;
            SP->shakeFramesLeft = SP->shakeDuration = (brnd(3) & 7) + 0x14;
            SP->shakePhase = 0.0f;
        }
        SP->shakePhase += 3.14;
        SP->yawDrift = MsNearRag(0.0f, (float)(SP->yawDrift + 0.0004));
        SP->bobPhase += 0.04;
        {
            BattleSpecialWork *q = SP;
            q->height = (sinf(q->bobPhase) + 1.0) * 3.0;
        }
        {
            BattleSpecialWork *q = SP;
            if (q->shakeFramesLeft > 0) {
                double tmp;
                q->shakeFramesLeft--;
                tmp = q->height;
                q->height = tmp + (cosf(SP->shakePhase) + 1.0) * SP->shakeFramesLeft / SP->shakeDuration * 0.0625;
            }
        }
        yawDelta = headingStep / 100.0f;
        for (i = 0; i < 3; i++) {
            SP->rotation.pair.target.yaw[i] += yawDelta / (float)(0x100 - i * 0x20);
            SP->rotation.pair.current.yaw[i] += (MsNearRag(SP->rotation.pair.current.yaw[i], SP->rotation.pair.target.yaw[i]) - SP->rotation.pair.current.yaw[i]) * 0.25f;
            SP->rotation.pair.current.yaw[i] = MsNearRag(0.0f, SP->rotation.pair.current.yaw[i]);
            rot[0] = 0.0f;
            rot[1] = MsNearRag(0.0f, SP->rotation.pair.current.yaw[i] + SP->yawDrift);
            rot[2] = SP->rotation.pair.current.roll;
            rot[3] = 1.0f;
            tr[0] = 0.0f;
            tr[1] = 0.0f;
            tr[2] = 0.0f;
            tr[3] = 1.0f;
            yiSetRotTransDObj(i + 0x1C, rot, tr);
        }
        rollOrSpeed = SP->previousAngle - ang;
        SP->previousAngle = ang;
        if (rollOrSpeed < 0.0f) {
            rollOrSpeed = -rollOrSpeed;
        }
        rollOrSpeed = 6.0f - rollOrSpeed * 200.0f;
        if (rollOrSpeed < 0.0f) {
            rollOrSpeed = 0.0f;
        }
        SP->seaAngle[0] = 0.0f;
        SP->seaAngle[1] = SP->rotation.pair.current.yaw[1];
        SP->seaAngle[2] = SP->rotation.pair.current.roll;
        SP->seaAngle[3] = 1.0f;
        tr[0] = 0.0f;
        tr[1] = 0.0f;
        tr[2] = 0.0f;
        tr[3] = 1.0f;
        Yn_SeaSetPos(tr);
        Yn_SeaSetAng(SP->seaAngle);
        Yn_SeaSetUvSpd(-sinf(SP->seaAngle[1]) * rollOrSpeed, -cosf(SP->seaAngle[1]) * rollOrSpeed);
        SP->object2Pitch = (float)(SP->object2Pitch - rollOrSpeed * 0.03);
        rot[0] = MsNearRag(0.0f, SP->object2Pitch);
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = 0.0f;
        tr[1] = -20.0f;
        tr[2] = -140.0f;
        tr[3] = 1.0f;
        yiSetRotTransDObj(2, rot, tr);
        rot[0] = 0.0f;
        rot[1] = 3.1415927f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = pos0[0];
        tr[1] = pos0[1];
        tr[2] = pos0[2];
        tr[3] = 1.0f;
        yiSetRotTransDObj(0x15, rot, tr);
        rot[1] = -1.5707964f - heading;
        rot[1] = MsNearRag(0.0f, rot[1]);
        yiSetRotTransDObj(0x14, rot, tr);
        tr[0] = 0.0f;
        tr[1] = -13.3f;
        tr[2] = -12.0f;
        tr[3] = 1.0f;
        sceVu0UnitMatrix(mat);
        MsRotMatrixY(mat, mat, -rot[1]);
        MsRotMatrixZ(mat, mat, -rot[2]);
        MsRotMatrixX(mat, mat, -rot[0]);
        MsApplyMatrix(tr, mat, tr);
        MsAddPoint(tr, tr, pos0);
        Yn_PSimSetPos((void *)handle, 0, tr);
        rot[0] = 0.0f;
        rot[1] = 3.1415927f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        tr[0] = -61.0f;
        tr[1] = -60.0f;
        tr[2] = 267.0f;
        tr[3] = 1.0f;
        yiSetRotTransDObj(0x18, rot, tr);
        yiSetRotTransDObj(0x19, rot, tr);
        yiSetRotTransDObj(0x1A, rot, tr);
        MsSpecialChrMatrix(SP->seaAngle, 0.0f);
        break;
    case SEA_ATTACHMENT_14:
        MsGetChr(BTL_MON_TOP);
        ch = MsGetChrHandle(BTL_MON_TOP);
        if (ch != 0) {
            MsSpecialSeaMatrix(ch, 0xE, g_BtlSpecialMem);
        }
        Yn_SeaSetUvSpd(0.0f, 6.0f);
        break;
    case SEA_ATTACHMENT_5:
        MsGetChr(BTL_MON_TOP);
        ch = MsGetChrHandle(BTL_MON_TOP);
        if (ch != 0) {
            MsSpecialSeaMatrix(ch, 5, g_BtlSpecialMem);
        }
        Yn_SeaSetUvSpd(0.0f, 6.0f);
        break;
    }
}
#undef SP

void MsSpecialSeaMatrix(Chr *model, int attachment, BattleSpecialWork *work)
{
    Ch_OptposGetMatrix(model, attachment, 0, work->seaMatrix);
    MsVectorNormal(work->seaMatrix, work->seaMatrix);
    MsVectorNormal(work->seaMatrix + 4, work->seaMatrix + 4);
    MsVectorNormal(work->seaMatrix + 8, work->seaMatrix + 8);
    Yn_SeaSetMatrix(work->seaMatrix);
}

void MsSpecialChrMatrix(float *rot, float unused)
{
    float pos[4];
    float tmp[16];
    float ang;
    int i;

    if (g_BtlSpecialMem != 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *c = MsGetChr(i);
            Chr *ch = c->chr;
            float *m;

            if (ch == 0 || c->enMapId != 0 || c->isSpecialWeapon != 0) {
                continue;
            }
            Ch_GetPos(ch, &pos[0], &pos[1], &pos[2]);
            m = g_BtlSpecialMem->chrMatrix[i];
            sceVu0UnitMatrix(tmp);
            MsRotMatrixZ(tmp, tmp, rot[2]);
            MsRotMatrixX(tmp, tmp, rot[0]);
            MsApplyMatrix(pos, tmp, pos);
            sceVu0UnitMatrix(m);
            m[0] = (float)(c->scaleX * 0.01);
            m[5] = (float)(c->scaleY * 0.01);
            m[10] = (float)(c->scaleZ * 0.01);
            MsGetChrDir(i, &ang);
            ang += 1.5707964f;
            MsRotMatrixY(m, m, ang);
            MsRotMatrixZ(m, m, rot[2]);
            MsRotMatrixX(m, m, rot[0]);
            m[12] = pos[0];
            m[13] = pos[1];
            m[14] = pos[2];
            Ch_SetOrgMatrix(ch, m);
        }
    }
}

void MsTransSpPos(int inverse, float *pos) {
    float mat[16];

    switch (g_BtlSpecialKind) {
    case SEA_TILT:
        sceVu0UnitMatrix(mat);
        pos[1] -= g_BtlSpecialMem->height;
        if (inverse != 0) {
            MsRotMatrixX(mat, mat, -g_BtlSpecialMem->seaAngle[0]);
            MsRotMatrixZ(mat, mat, -g_BtlSpecialMem->seaAngle[2]);
        } else {
            MsRotMatrixZ(mat, mat, g_BtlSpecialMem->seaAngle[2]);
            MsRotMatrixX(mat, mat, g_BtlSpecialMem->seaAngle[0]);
        }
        MsApplyMatrix(pos, mat, pos);
        break;
    case SEA_ATTACHMENT_14:
    case SEA_ATTACHMENT_5:
        g_BtlSpecialMem->seaMatrix[12] = 0.0f;
        g_BtlSpecialMem->seaMatrix[13] = 0.0f;
        g_BtlSpecialMem->seaMatrix[14] = 0.0f;
        MsApplyMatrix(pos, g_BtlSpecialMem->seaMatrix, pos);
        break;
    }
}

void MsSpCameraProcess(float *at, float *eye, V2Vec4 *up) {
    if (g_BtlSpCameraOn != 0) {
        MsTransSpPos(0, at);
        MsTransSpPos(0, eye);
        g_BtlSpecialMem->up = &up->vec;
        MsSetNormalUpVector(&up->vec);
        MsTransSpPos(0, up->f);
    }
}

void MsSetSleepRecoverFlag(BtlChr *c)
{
    if (c->params.statusTurns[BTL_SLEEP] != 0) {
        c->sleepRecoverFlag = 1;
        c->sleepRecoverNext = 1;
    }
}

int MsCheckChrHitMotionAll(void)
{
    int i;
    BtlChr *c;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        if (c->participation.bytes.active != 0 && c->hitTerminateFlag != 0 && c->params.statusTurns[BTL_REGEN] != 0) {
            return -1;
        }
    }
    return 0;
}

enum { ALLOW_STEAL_MOTION = 1, SKIP_STEAL_MOTION = 2 };

/* A status ending can interrupt Steal or Mug. Regen recovery skips both. */
int MsCheckSetMotion(BtlChr *c, int mode) {
    int r = 0;
    if (c->adjustPos == 0 && c->params.statusTurns[BTL_SLEEP] == 0) {
        s8 playing;
        u8 motion;
        switch (mode) {
        case ALLOW_STEAL_MOTION:
            playing = c->motionPlaying;
            motion = c->currentMotion;
            if (!playing || motion == BTL_MOTION_STEAL || motion == BTL_MOTION_MUG) r = 1;
            break;
        case SKIP_STEAL_MOTION:
            playing = c->motionPlaying;
            motion = c->currentMotion;
            if (!playing && motion != BTL_MOTION_STEAL && motion != BTL_MOTION_MUG) r = 1;
            break;
        default:
            if (c->motionPlaying == 0) r = 1;
            break;
        }
    }
    return r;
}

void MsStatusEndMotion(int id, BtlChr *c)
{
    if (MsCheckSetMotion(c, ALLOW_STEAL_MOTION)) {
        c->hitTerminateFlag = 1;
        MsSetMotion(id, 0x36, 1, 0, 1, 0, 0);
    }
}

int MsCheckStatusBeforeAction(int id, BtlChr *c)
{
    int i;

    if (c->participation.bytes.active != 0 && c->params.commandInputActive == 0) {
        u8 *st;
        BattleStatusEffect *e;

        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *d = MsGetChr(i);
            if (d->params.statusTurns[BTL_REGEN] != 0 && d->participation.bytes.active != 0 && d->params.currentHp > 0 && (d->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                int val = ((u32)(d->params.maxHp * d->params.regenCounter) >> 8) + 100;
#ifdef FFX_TARGET_SEP28
                printf(g_MsRegenFmt, d->params.currentHp, d->params.maxHp, d->params.regenCounter, val, d->params.statusTurns[BTL_REGEN]);
#endif
                if (val > 0) {
                    d->captureOnDeath = 0;
                    if ((d->params.statusFlags >> BTL_ST_ZOMBIE) & 1) {
                        d->actionSourceId = i;
                        MsSubHP(i, d, val, val, 0, 1, BTL_REGEN_DAMAGE_FLAG(d) != 0 ?
                                BTL_NUMBER_CLAMP | BTL_NUMBER_WAIT_DAMAGE : BTL_NUMBER_WAIT_DAMAGE);
                        MsSetChrWeak(i, -1);
                        MsCheckAutoStatus(i, d);
                        if (MsDamageCheckDeath(i, i, 0, 1) == 0) {
                            MsDamageSetMotion(i, BTL_REACT_STATUS_DAMAGE, 1);
                        }
                    } else {
                        MsSubHP(i, d, -val, -val, 0, 1, BTL_NUMBER_NO_WAIT);
                        MsSetChrWeak(i, -1);
                        MsCheckAutoStatus(i, d);
                        if (MsCheckSetMotion(d, SKIP_STEAL_MOTION) != 0) {
                            MsDamageSetMotion(i, BTL_REACT_RECOVER, 1);
                        }
                    }
                }
                d->params.regenCounter = 0;
            }
        }
        st = c->params.statusTurns;
        e = g_BtlEffectTables.timed;
        for (i = 0; i < BTL_TIMED_COUNT; i++, e++) {
            u8 v = st[i];
            if ((u32)(v - 1) < BTL_STATUS_TURNS_MAX && (e->flags & BTL_TICK_ROUND)) {
                st[i] = v - 1;
                if (e->flags & BTL_UPDATE_ROUND_EFFECT) {
                    MsStatusEffect(id, c, e, v - 1, c->statusEffects);
                }
            }
        }
    }

    if (((c->params.statusFlags2 >> BTL_ST2_DEFEND) & 1) && !((c->params.autoStatus.flags2 >> BTL_ST2_DEFEND) & 1)) {
        c->params.statusFlags2 &= ~(1 << BTL_ST2_DEFEND);
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_GUARD) & 1) && !((c->params.autoStatus.flags2 >> BTL_ST2_GUARD) & 1)) {
        c->params.statusFlags2 &= ~(1 << BTL_ST2_GUARD);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) && !((c->params.autoStatus.flags2 >> BTL_ST2_SENTINEL) & 1)) {
        c->params.statusFlags2 &= ~(1 << BTL_ST2_SENTINEL);
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1) && !((c->params.autoStatus.flags2 >> BTL_ST2_SHIELD) & 1)) {
        c->params.statusFlags2 &= ~(1 << BTL_ST2_SHIELD);
        MsStatusEndMotion(id, c);
    }
    if (((c->params.statusFlags2 >> BTL_ST2_BOOST) & 1) && !((c->params.autoStatus.flags2 >> BTL_ST2_BOOST) & 1)) {
        c->params.statusFlags2 &= ~(1 << BTL_ST2_BOOST);
    }

    MsThreatOff(id, c);
    return 0;
}

int MsCheckRegenBeforeAction(BtlChr *c) {
    int healing = 0;
    int damaging = 0;
    int i;
    if (c->participation.bytes.active != 0 && c->params.commandInputActive == 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *d = MsGetChr(i);
            if (d->participation.bytes.active != 0 && d->params.statusTurns[BTL_REGEN] != 0 && (int)((u32)(d->params.maxHp * d->params.regenCounter) >> 8) + 100 > 0) {
                if ((d->params.statusFlags >> BTL_ST_ZOMBIE) & 1) {
                    damaging++;
                } else {
                    healing++;
                }
            }
        }
    }
    if (damaging != 0) {
        return 2;
    }
    return healing != 0;
}

int MsCheckStatusAfterAction(int id, BtlChr *c)
{
    if (c->participation.bytes.active != 0) {
        u8 sleep = c->params.statusTurns[BTL_SLEEP];
        u8 silence = c->params.statusTurns[BTL_SILENCE];
        u8 darkness = c->params.statusTurns[BTL_DARKNESS];
        u8 *p = c->params.statusTurns;
        BattleStatusEffect *e = g_BtlEffectTables.timed;
        int i;

        for (i = 0; i < BTL_TIMED_COUNT; i++, e++) {
            int v = p[i];
            if (v > 0 && v < BTL_STATUS_TURNS_FIXED) {
                if ((e->flags & BTL_TICK_TURN) != 0) {
                    p[i] = v - 1;
                    if ((e->flags & BTL_UPDATE_TURN_EFFECT) != 0 && c->participation.bytes.awayForSummon == 0) {
                        MsStatusEffect(id, c, e, v - 1, c->statusEffects);
                    }
                }
            }
        }
        if (sleep != 0 && c->params.statusTurns[BTL_SLEEP] == 0) {
            c->sleepRecoverNext = 0;
            c->sleepRecoverFlag = 1;
            c->hitTerminateFlag = 1;
            MsSetMotion(id, 0x1B, 1, 0, 1, 0, 0);
        } else if ((silence != 0 && c->params.statusTurns[BTL_SILENCE] == 0) ||
                   (darkness != 0 && c->params.statusTurns[BTL_DARKNESS] == 0)) {
            if (MsCheckSetMotion(c, 0) != 0) {
                MsDamageSetMotion(id, BTL_REACT_RECOVER, 1);
            }
        }
    }
    return 0;
}

int MsCheckStatusAfterInput(void) {
    int i;
    int n = 0;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        c->params.creditedModeMask = 0;
        c->params.blockedHit = 0;
        MsPopBtlPos(c);
        n += MsCheckAutoStatus(i, c);
    }
    return n;
}

int MsCheckAutoStatus(int id, BtlChr *c)
{
    int r = 0;

    if (c->params.hasConditionalAuto != 0 && c->params.weakLevel != c->params.appliedWeakLevel) {
        MsResetAutoStatus(c);
        r = 1;
        MsSetAutoStatus(c);
        MsStatusEffectCheck(id);
    }
    return r;
}

void MsPoisonProcess(int id, BtlChr *c) {
    int v;

    c->switchedOut = 0;
    if (id == btl.turnEndActor) {
        c->captureOnDeath = 0;
        MsResetDirMove(c);
        c->directionChangeFlag = 1;
        v = (u32)(c->params.maxHp * c->params.poisonPercent) / 100;
        MsSubHP(id, c, v, v, 0, 1, BTL_NUMBER_CLAMP | BTL_NUMBER_WAIT_END);
        MsActionRequest(id, id, BTL_EVENT_POISON, 0, BTL_REQUEST_INSERT, 0);
        MsSetChrWeak(id, -1);
        MsCheckAutoStatus(id, c);
        c->actionSourceId = id;
        if (!MsDamageCheckDeath(id, id, 0, 1)) {
            MsDamageSetMotion(id, BTL_REACT_STATUS_DAMAGE, 1);
        }
    }
    btl.turnEndActor = -1;
}

void MsVectorNormal2(float *dst, float *a, float *b, float t);

void MsDefenseStartProcess(void)
{
    float guardedPos[4];
    float attackerPos[4];
    float guardOffset[4];
    int i;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->participation.bytes.active != 0) {
            int guarded = c->params.guardedId;
            int attacker = c->params.guardAttackerId;
            if (guarded != BTL_NO_ACTOR) {
                c->defensePosOn = 1;
                MsGetChr(guarded);
                MsGetChrBtlPos(attacker, attackerPos);
                MsGetChrBtlPos(guarded, guardedPos);
                MsVectorNormal2(guardOffset, attackerPos, guardedPos, (MsGetChrWidth(i) + MsGetChrWidth(guarded)) + 5.0);
                MsAddPoint(c->positionOverride, guardedPos, guardOffset);
                MsVectorRect2Polar(attackerPos, c->positionOverride, &c->battleDirections[BTL_FACING_GUARD], 0, 0);
                MsSetDirThetaMode(c);
                MsSetMotion(i, ((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1) ? 0x3D : 0x3C, 0, 0, 1, 0, 0);
                if (MsCheckSetMotion(MsGetChr(attacker), 0)) {
                    MsSetMotion(attacker, 0x34, 0, 0, 1, 0, 0);
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsProtectActorFmt, i, guarded, attacker);
#endif
            }
        }
    }
}

int MsDefenseProcess(void) {
    int r = 1;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        int t = c->params.guardedId;
        if (t != BTL_NO_ACTOR && c->participation.bytes.active != 0) {
            btl.touchIgnoredChrs |= (1 << i) | (1 << t);
            if (c->adjustPos != 0) {
                r = 0;
                break;
            }
            if (MsGetChr(t)->adjustPos != 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

void MsDefenseEndProcess(void) {
    int i;
    if (btl.defenseState != 0) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *c = MsGetChr(i);
            if (c->params.guardedId != BTL_NO_ACTOR) {
                MsDefensePosOff(c);
            }
        }
        btl.defenseState = 0;
    }
}

void MsDefensePosOff(BtlChr *c)
{
    c->params.guardAttackerId = BTL_NO_ACTOR;
    c->params.guardedId = BTL_NO_ACTOR;
    MsSetDirThetaMode(c);
}

int MsCheckDefenseMotion(BtlChr *c)
{
    if ((c->params.statusFlags2 >> BTL_ST2_DEFEND & 1) || (c->params.statusFlags2 >> BTL_ST2_SENTINEL & 1) || (c->params.statusFlags2 >> BTL_ST2_SHIELD & 1)) {
        return 1;
    }
    return 0;
}

void MsPaymentProcessStart(BtlChr *c)
{
    MsSetMotion(c->params.summonerId, 0x4E, 1, 0, 1, 0, 0);
}
