/* tu_186 0x1b72f0-0x1b89d8: low; ~Ms (config/tu_map.tsv) */
/* Battle places, directions and target sets. It gives the place of a character in the formation, computes the
 * directions in which party and monsters face each other, and stores the angles between a character and its targets
 * for the battle camera and scripts. Its central function changes a target code (party, monsters, actor, targets of
 * the command) into a bit mask of characters. After a command it resets the display state of all characters. */
#include "common.h"
#include "ffx/battle_ids.h"
#include "ms_move.h"
#include "vu0.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"
#include "ffx/battle_party_stats.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsTargetDirFmt[];
#endif

void MsDivVector(float *v, float f);
int MsAtelChrInfo(int actor, int kind, float *out);
int MsGetChrInfoOne(int id, int kind, int attachment, float reference, float *out);

s32 MsGetChrBtlPos(s32 id, float *pos) {
    id &= 0xFF;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);

        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, pos);
        if ((c->params.statusTurns[BTL_SLEEP] == 0 && (c->condition.bytes.death == 0 || c->commandCueCount != 0)) || c->heightOn != 0) {
            pos[1] += c->battleHeight;
        }
        if (c->params.useCurrentPos != 0) {
            float y = pos[1];

            MsGetChrPos(id, pos);
            pos[1] = y;
        }
        return -1;
    }
    return 0;
}

float MsGetChrBtlPosHeight(s32 id) {
    float h = 0.0f;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);

        if ((c->params.statusTurns[BTL_SLEEP] == 0 && (c->condition.bytes.death == 0 || c->commandCueCount != 0)) || c->heightOn != 0) {
            h = c->battleHeight;
        }
    }
    return h;
}

float MsGetChrBtlPosHeight2(int id) {
    u8 i = id;
    float r = 0.0f;
    if (MsBtlChrNumCheck(i) != 0) {
        r = MsGetChr(i)->battleHeight;
    }
    return r;
}

void MsSetBtlChrWeight(int character, int dir) {
    u8 id = character;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        Chr *p = c->chr;
        if (p != 0) {
            float f;
            if (dir > 0) {
                f = c->weight;
            } else if (dir < 0) {
                f = -1.0f;
            } else {
                f = 0.0f;
            }
            Ch_SetWeight(p, f);
        }
    }
}

void msSetChrWeight(Chr **p, float v) {
    if (*p != 0) {
        Ch_SetWeight(*p, v);
    }
}

int MsGetChrEscapePos(int id, float *out) {
    BtlChr *c;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind + BTL_POS_ESCAPE_DELTA, c->battlePosition.index, out);
        return -1;
    }
    return 0;
}

void MsGetChrTargetPos(int character, s32 *x, s32 *y) {
    u8 id = character;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (x != 0) {
            *x = c->cursor.x;
        }
        if (y != 0) {
            *y = c->cursor.y;
        }
    }
}

void MsGetChrGroundPos(int character, s32 *x, s32 *y) {
    u8 id = character;
    if (MsBtlChrNumCheck(id) != 0) {
        BtlChr *c = MsGetChr(id);
        if (x != 0) {
            *x = c->groundPosition.x;
        }
        if (y != 0) {
            *y = c->groundPosition.y;
        }
    }
}

void MsGetChrCenter(int id, int count, float *out) {
    float pos[4];
    int n = 0;
    int i;

    id &= 0xFF;
    MMI_SQ_ZERO(0, out);
    for (i = 0; i < count; i++, id++) {
        if (MsGetChr(id)->participation.bytes.active != 0) {
            MsGetChrBtlPos(id, pos);
            n++;
            MsAddPoint(out, out, pos);
        }
    }
    if (n > 0) {
        MsDivVector(out, n);
    }
}

void MsCalcChrDirAll(void) {
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        float f = MsCalcChrDir(i, c);
        c->battleDirections[BTL_FACING_NORMAL] = f;
        c->battleDirections[BTL_FACING_SUMMON] = f;
        c->targetDirection = f;
    }
}

float MsCalcChrDir(int id, BtlChr *c) {
    float v0[4];
    float v1[4];
    float v2[4];
    float polar[4];

    MsGetChrCenter(0, BTL_PLAYER_SLOTS, v0);
    MsGetChrCenter(BTL_MON_TOP, BTL_MON_COUNT, v1);
    if (MsGetRamChrMonster(id) != 0) {
        MsSubPoint(v2, v0, v1);
        MsMulVector(v2, g_MsBtlCenterScale);
        MsAddPoint(v0, v0, v2);
        MsGetChrBtlPos(id, v1);
        MsVectorRect2Polar(v0, v1, polar, 0, 0);
    } else {
        MsSubPoint(v2, v1, v0);
        MsMulVector(v2, g_MsBtlCenterScale);
        MsAddPoint(v1, v1, v2);
        MsGetChrBtlPos(id, v0);
        MsVectorRect2Polar(v1, v0, polar, 0, 0);
    }
    polar[0] = MsNearRag(0.0f, polar[0]);
    return polar[0];
}

int MsGetChrInfoOne(int id, int kind, int attachment, float reference, float *out) {
    float value[4];
    float origin[4];
    int ret = 1;
    BtlChr *c;
    Chr *chr;

    id &= 0xFF;
    c = MsGetChr(id);
    MMI_SQ_ZERO(0, value);
    chr = c->chr;
    switch (kind) {
    case BTL_INFO_POSITION:
        MsGetChrPos(id, value);
        break;
    case BTL_INFO_BOTTOM_POSITION:
        MsGetChrBottomPos(id, value);
        break;
    case BTL_INFO_ORIGIN_CENTER:
        MsGetChrOrgCenterPos(id, value);
        break;
    case BTL_INFO_DIRECTION:
        MsGetChrDir(id, value);
        break;
    case BTL_INFO_HEIGHT:
        value[0] = MsGetChrHeight(id);
        break;
    case BTL_INFO_WIDTH:
        value[0] = MsGetChrWidth(id);
        break;
    case BTL_INFO_BATTLE_POSITION:
        MsGetChrBtlPos(id, value);
        break;
    case BTL_INFO_BATTLE_DIRECTION:
        /* Each component stores all four facing modes consecutively. */
        value[0] = c->battleDirections[c->battleDirectionIndex];
        value[1] = c->battleDirectionsY[c->battleDirectionIndex];
        break;
    case BTL_INFO_TARGET_DIRECTION:
        value[0] = MsGetChrTargetDir(id, reference);
        break;
    case BTL_INFO_CAMERA_HEIGHT:
        value[0] = MsGetChrCamHeight(id);
        break;
    case BTL_INFO_CAMERA_WIDTH:
        value[0] = MsGetChrCamWidth(id);
        break;
    case BTL_INFO_PREDICTED_POSITION:
        MsGetChrPredictPos(id, value);
        break;
    case BTL_INFO_ATTACHMENT_OFFSET:
        if (chr != 0) {
            MsGetChrPos(id, origin);
            Ch_OptposGet(chr, attachment, value);
            MsSubPoint(value, value, origin);
        }
        break;
    default:
        ret = 0;
        break;
    }
    if (out != 0) {
        MsAddPoint(out, out, value);
    }
    return ret;
}

int MsGetChrInfo(int kind, int mask, int actorOrAttachment, float *out) {
    int count = 0;

    if (out != 0) {
        int is_atel = kind & BTL_INFO_ATEL;

        kind &= 0xFF;
        if (is_atel) {
            count = MsAtelChrInfo(actorOrAttachment, kind, out);
        } else {
            float f;
            int first;
            int i;

            MMI_SQ_ZERO(0, out);
            f = 0.0f;
            first = 1;
            for (i = 0; i < BTL_CHR_MAX; i++) {
                if ((mask >> i) & 1) {
                    count += MsGetChrInfoOne(i, kind, actorOrAttachment, f, out);
                    if (first != 0) {
                        f = out[0];
                        first = 0;
                    }
                }
            }
            if (count > 0) {
                MsDivVector(out, count);
            }
        }
    }
    return count;
}

/* Negative selectors describe sets. Positive values are actor slots or
 * monster row IDs, which can match several actors in the same encounter. */
int MsGetChrBit(int id, int kind, int dead, int all) {
    int mask = 0;
    int i;
    BtlChr *c;
    int sel;

    if ((kind >> 12) == 1) {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && c->chrNum == kind) {
                mask |= 1 << i;
            }
        }
        return mask;
    }
    switch (kind) {
    case BTL_SELECT_ACTIVE:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if ((c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0) || dead) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_ALL_SLOTS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            mask |= 1 << i;
        }
        break;
    case BTL_SELECT_OWNER:
        c = MsGetChr(id);
        if (MsBtlChrNumCheck(c->ownerId)) {
            mask = 1 << c->ownerId;
        }
        break;
    case BTL_SELECT_ACTION_TARGETS:
        i = g_BtlCommandActor;
        sel = 0;
        if (i != 0xFF && MsGetChr(i)->actionState != 0) {
            BattleCommand *e = MsGetChrCommand(i);
            sel = e->actions[e->actionIndex].targets;
        }
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if ((sel >> i) & 1) {
                if ((c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0) || all) {
                    mask |= 1 << i;
                }
            }
        }
        break;
    case BTL_SELECT_REQUESTED:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (((u32)btl.requestedTargets >> i) & 1) {
                if ((c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0) || all) {
                    mask |= 1 << i;
                }
            }
        }
        break;
    case BTL_SELECT_COMMAND_ACTOR:
        i = g_BtlCommandActor;
        if (i != 0xFF) {
            if (MsGetChr(i)->actionState != 0) {
                mask = 1 << i;
            }
        }
        break;
    case BTL_SELECT_PARTY:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && !MsGetRamChrMonster(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_PARTY_NO_AEONS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && !MsGetRamChrMonster(i) && !MsGetRamChrSummon(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_PARTY_NOT_DEAD_OR_STONE:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && !MsGetRamChrMonster(i) && !MsGetChrStatDeath(i) && !MsGetChrStatStone(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_ALL_PARTY_SLOTS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (!MsGetRamChrMonster(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_ALL_NON_AEON_PARTY_SLOTS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (!MsGetRamChrMonster(i) && !MsGetRamChrSummon(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_AEONS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && MsGetRamChrSummon(i)) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_MONSTERS:
        for (i = 0; i < BTL_CHR_MAX; i++) {
            c = MsGetChr(i);
            if (c->participation.bytes.active != 0 && c->condition.bytes.escaped == 0 && MsGetRamChrMonster(i) == 1) {
                mask |= 1 << i;
            }
        }
        break;
    case BTL_SELECT_PARTY_SLOT_6:
    case BTL_SELECT_PARTY_SLOT_5:
    case BTL_SELECT_PARTY_SLOT_4:
    case BTL_SELECT_PARTY_SLOT_3:
    case BTL_SELECT_PARTY_SLOT_2:
    case BTL_SELECT_PARTY_SLOT_1:
    case BTL_SELECT_PARTY_SLOT_0:
        i = btl.activeParty[BTL_SELECT_PARTY_SLOT_0 - kind];
        if (MsBtlChrNumCheck(i)) {
            mask = 1 << i;
        }
        break;
    case BTL_SELECT_TARGETS:
        mask = MsGetChr(id)->targets;
        break;
    case BTL_SELECT_COMMAND_TARGETS:
        mask = MsGetChr(id)->commandTargets;
        break;
    case BTL_SELECT_SOURCE:
        mask = 1 << MsGetChr(id)->actionSourceId;
        break;
    case BTL_SELECT_LATEST_ACTOR:
        if (MsBtlChrNumCheck(btl.latestActor)) {
            mask = 1 << btl.latestActor;
        }
        break;
    case BTL_SELECT_SELF:
        kind = id;
        /* fall through */
    default:
        if (MsBtlChrNumCheck(kind)) {
            mask = 1 << kind;
        }
        break;
    }
    return mask;
}

int Battle_FirstSelectedActor(int id, int selector, int dead, int all) {
    int bits = MsGetChrBit(id, selector, dead, all);
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((bits >> i) & 1) {
            return i;
        }
    }
    return -1;
}

int MsSetChrTarget(int id, int mask) {
    id &= 0xFF;
    if (MsBtlChrNumCheck(id) != 0) {
        int i;
        int n;
        MsGetChr(id)->targets = mask;
        n = 0;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            n += (mask >> i) & 1;
        }
        return n;
    }
    return 0;
}

float MsGetChrBtlDir(int id);
float MsNearRag(float a, float b);

void MsSetTargetDir(int id, int mask)
{
    float pos[4];
    float tgt[4];
    float dir;
    BtlChr *chr;
    int i;

    id &= 0xFF;
    chr = MsGetChr(id);
    MsGetChrBtlPos(id, pos);
    dir = MsGetChrBtlDir(id);
    if (msCheckSameTarget(id, chr, mask) != 0) {
        MsGetChrInfo(BTL_INFO_BATTLE_POSITION, MsEffectCheckTarget(mask), 0, tgt);
        MsVectorRect2Polar(tgt, pos, &dir, 0, 0);
    }
    dir = MsNearRag(0.0f, dir + 3.1415927f);
    chr->targetDirection = dir;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if (i != id) {
            chr = MsGetChr(i);
            if ((mask >> i) & 1) {
                MsGetChrBtlPos(i, tgt);
                MsVectorRect2Polar(pos, tgt, &dir, 0, 0);
            } else {
                dir = MsGetChrBtlDir(id);
            }
            dir = MsNearRag(0.0f, dir + 3.1415927f);
            chr->targetDirection = dir;
        }
    }
}

int msCheckSameTarget(int id, BtlChr *c, int mask) {
    int bit = 1 << id;
    int r = -1;
    int n;
    int i;

    if (mask == bit || mask == 0) {
        r = 0;
    } else if ((mask & bit) && c->centerChrFlag != 0) {
        n = 0;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((mask >> i) & 1) {
                n++;
                if (n >= 3) {
                    r = 0;
                    break;
                }
            }
        }
    }
    return r;
}

void MsGetChrHeadPos(int id, float *v) {
    Chr *c = MsGetChrHandle(id);

    if (c != 0) {
        Ch_OptposGet(c, 1, v);
        v[1] -= 2.0;
    }
}

u8 MsGetDeathLevel(u8 id) {
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->deathLevel;
    }
    return 0;
}

int MsGetChrMotionSpeedNormal(int character) {
    u8 id = character;
    u16 r = 0;
    if (MsBtlChrNumCheck(id)) {
        r = MsGetChr(id)->motionSpeedNormal;
    }
    return r;
}

int MsCheckChrDisableMove(int id) {
    int r = 0;
    BtlChr *c;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        if (c->disableMoveFlag != 0 || c->condition.bytes.stone != 0) {
            r = 1;
        }
    }
    return r;
}

int MsCheckChrDisableJump(int character) {
    u8 id = character;
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->disableJumpFlag;
    }
    return 0;
}

int MsGetDeathPattern(u8 id) {
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->deathPattern;
    }
    return -1;
}

s8 MsGetChrAdjustPos(u8 id) {
    if (MsBtlChrNumCheck(id)) {
        return MsGetChr(id)->adjustPos;
    }
    return 0;
}

int MsSetChrTargetDir(int id, int on, float f) {
    BtlChr *c;

    id &= 0xFF;
    if (MsBtlChrNumCheck(id)) {
        c = MsGetChr(id);
        c->targetDirectionForced = on & 1;
        c->forcedTargetDirection = f;
#ifdef FFX_TARGET_SEP28
        printf(g_MsTargetDirFmt, id, f, c->targetDirectionForced);
#endif
        return -1;
    }
    return 0;
}

void MsSetChrTargetDirFlagAll(int on) {
    int v = on & 1;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        MsGetChr(i)->targetDirectionForced = v;
    }
}

void func_001B8720(void) {
}

void MsClearChrMotionSignalAll(void) {
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        MsGetChr(i)->motionSignals = 0;
    }
}

#ifdef FFX_BTL_LEGACY
void MsCommandReturnChrStatusAll(void)
#else
void MsCommandReturnChrStatusAll(s32 reset)
#endif
{
    BtlChr *chr;
    Chr *model;
    s32 id;

    id = 0;
    do
    {
        chr = MsGetChr(id);
        chr->bodyHitRequests[2] = 1;
        chr->shadowRequests[2] = -1;
        if (id < BTL_CHR_MAX)
        {
#ifndef FFX_BTL_LEGACY
            if (reset != 0)
#endif
            {
                msResetHeadTarget(chr);
                MsEffectEndMotion(id, 0);
                model = chr->chr;
                chr->targetDirectionForced = 0;
                if (model != 0)
                {
                    Ch_SetCalcNorm(model, chr->calcNorm);
                    Ch_SetOrgMatrix(model, 0);
                }
                chr->params.limitBarFlagCam = 1;
                chr->defensePosOn = 0;
                chr->footSoundOn = 1;
                chr->avoidFlag = 0;
                chr->moveFlag = 0;
                chr->clearMotionSignals = 0;
                chr->effectMotionSpeedOn = 0;
                chr->motionSpeedNormalStart = 0;
                MsSetChrSpecular(id, chr->specular, 0x1E);
                msSetChrVisibleReq(id, 2, 1);
            }
            if ((chr->condition.bytes.stone != 0) && (chr->condition.bytes.shattered == 0) && (btl.summonExchanged == 0) && (MsCheckBtlPos(id, chr, chr->gravityMode) != 0))
            {
                MsStoneMove(id, chr);
            }
        }
        id += 1;
    } while (id < BTL_CHR_MAX + BTL_WEAPON_MAX);
}

int MsSetDirThetaMode(BtlChr *c)
{
    int state;

    if ((((u16)c->params.statusFlags >> BTL_ST_THREATEN) & 1) != 0)
    {
        state = BTL_FACING_THREATEN;
    }
    else if (c->params.guardedId != 0xFF)
    {
        state = BTL_FACING_GUARD;
    }
    else
    {
        state = g_BtlSummonExchanged != 0;
    }
    c->battleDirectionIndex = state;
    return state;
}

void MsChangeMonsterDir(void)
{
    BtlChr *chr;
    int i = BTL_MON_TOP;
    s8 enabled = g_BtlSummonExchanged;

    do {
        chr = MsGetChr(i);
        if (chr->inUse != 0 && chr->condition.bytes.escaped == 0 && (chr->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK)
#ifndef FFX_TARGET_JP
            && chr->condition.bytes.death == 0
#endif
            && chr->battleDirectionFixed == 0) {
            MsSetDirThetaMode(chr);
            chr->directionChangeFlag = 1;
            if (enabled != 0) {
                chr->battleDirections[BTL_FACING_SUMMON] = MsCalcChrDir(i, chr);
            }
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        }
        i++;
    } while (i < BTL_MON_TOP + BTL_MON_COUNT);
}
