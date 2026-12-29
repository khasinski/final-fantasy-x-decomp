/* tu_194 0x1c5e90-0x1c8c80: medium; ~Ms (config/tu_map.tsv) */
/* Applies the hits that ms_damage_calc.c has calculated. Mostly called by attack effects at the moment of the hit, it
 * changes HP, MP, CTB and status, shows the numbers and starts the damage motion, then handles death, revival,
 * petrification, ejection and Threaten. It also queues automatic reactions (Auto-Potion, Auto-Med, Auto-Phoenix,
 * Auto-Life), and gives the order of characters whose turns fall together and the CTB cost of commands. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_party_stats.h"

enum DamageProcessFlags {
    DAMAGE_SKIP_MOTION = 2,
    DAMAGE_SUPPRESS_DEATH_MOTION = 4,
    DAMAGE_SKIP_VALUES = 8,
    DAMAGE_SKIP_EFFECTS = 0x10,
    DAMAGE_RANDOM_DIRECTION = 0x20,
    DAMAGE_RELEASE_SLOT = 0x400
};

enum {
    DAMAGE_NUMBER_FLAGS = BTL_NUMBER_CLAMP | BTL_NUMBER_WAIT_DAMAGE,
    DAMAGE_PENDING = 1,
    DAMAGE_APPLIED = 2,
    DEATH_KO = 1,
    DEATH_EJECTED = 2
};

#ifdef FFX_TARGET_SEP28
extern char g_MsDeathTerminateFmt[], g_MsCalcEscapeFmt[];
#endif

int DebugCanTakeDamage(int id);
void Ch_TextureSetAnimTimer(Chr *chr, int value);

extern s8 g_BtlPause;
int AfterDamageProcess(int sourceId, int actionIndex, int id, int *soundTarget, int flags);
int MsCheckHitPending(int sourceId, int actionIndex, int id);
int MsDamageCheckDeath(int sourceId, int id, int skipRewards, int motionFlags);
int MsBlowProcess(int id, BtlChr *c);

/* Count pending targets across the whole action, even when only one target is hit now. */
int MsSetDamage(int sourceId, int targetSelector, int flags) {
    int soundTarget = -1;
    u8 id = sourceId;
    int pending = 0;

    if (MsBtlChrNumCheck(id)) {
        int i = 0;
        BtlChr *c = MsGetChr(id);
        BattleCommand *cmd = MsGetChrCommand(id);
        u8 sub = cmd->actionIndex;
        int mask = MsGetChrBit(id, targetSelector, 1, 1);

        for (; i < BTL_CHR_MAX; i++) {
            if ((mask >> i) & 1) {
                pending += AfterDamageProcess(id, sub, i, &soundTarget, flags) & DAMAGE_PENDING;
            } else {
                pending += MsCheckHitPending(id, sub, i) & 1;
            }
        }
        if (pending == 0 && c->commandRunning != 0 && c->inputCueIndex != 0xFF && cmd->actionIndex + 1 >= cmd->actionCount) {
            if (soundTarget >= 0) {
                MsRegSEplay(soundTarget, 0x3A);
            }
            if (c->params.dieAfterAction != 0) {
                c->params.currentHp = 0;
                c->damageFlags |= DAMAGE_SUPPRESS_DEATH_MOTION;
                c->params.statusFlags2 |= 1 << BTL_ST2_EJECT;
                MsBlowProcess(id, c);
                MsDamageCheckDeath(id, id, 1, 0);
                c->params.dieAfterAction = 0;
            }
            c->commandRunning = 0;
            g_BtlPause = 6;
            MsDeleteInputCue(id, c->inputCueIndex, 1, 0);
        }
    }
    return pending;
}

extern int MsLimitTypeDamageCheck(int, BtlChr *, int, BtlChr *, int, int, int);
extern void MsSubMP(int, BtlChr *, int, int, int, int, int);
extern void MsSubCTB(int, BtlChr *, int, int, int, int);
extern int MsLimitTypeStatusCheck(int, BtlChr *, int, BtlChr *, int, int);
extern int MsAliveProcess(int, BtlChr *, int);
extern int MsStoneProcess(int, BtlChr *);
extern int MsAutoCureProcess(int, BtlChr *, int, int, int, int, int);
extern int MsAutoPotionProcess(int, BtlChr *, int);
extern int MsCounterCommandProcess(int, BtlChr *, int, BtlChr *);
extern int MsSetHitFlagEffect(int, int, int);

#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsCtbDamageFmt[];
#endif

/* Consume the next hit of each matching slot. Only the last hit can start death processing. */
int AfterDamageProcess(int sourceId, int actionIndex, int id, int *soundTarget, int flags)
{
    int i;
    int ret;
    int diff_chr;
    int old_poison;
    int old_zombie;
    int old_darkness;
    int old_silence;
    int old_threat;
    int hp_dmg;
    BtlDamageEntry *lastHit;
    BtlChr *src_chr;
    BtlChr *chr;

    src_chr = MsGetChr(sourceId);
    ret = 0;
    chr = MsGetChr(id);
    lastHit = 0;
    diff_chr = (sourceId != id);

    for (i = 0; i < 2; i++) {
        BtlDamageSlot *slot = &chr->damage[i];
        if (slot->id != sourceId || slot->sub != actionIndex) {
            continue;
        }
        chr->damageFlags = flags & 0x7F;
        chr->actionSourceId = sourceId;
        if (!(flags & DAMAGE_SKIP_VALUES)) {
            if (slot->itemPending != 0) {
                MsMenuCloseTitleWindow(0);
                slot->itemPending = 0;
                MsMessageCueRegist(BTL_MSG_STOLEN_ITEM, slot->stolenItem, slot->stolenQuantity, 0x1B, 0x23);
                if (slot->stolenQuantity > 0) {
                    MsSetStealEffect(id, slot->count);
                    MsRegSEplay2(id, 0x41);
                }
                slot->processingFlags |= 1;
            }
#ifndef FFX_BTL_EARLY
            if (slot->gilPending != 0) {
                MsMenuCloseTitleWindow(0);
                slot->gilPending = 0;
                MsMessageCueRegist(BTL_MSG_STOLEN_GIL, slot->stolenGil, 0, 0x1B, 0x23);
                if (slot->stolenGil > 0) {
                    MsPayGIL(-slot->stolenGil);
                    MsSetStealGillEffect(id, slot->count);
                    MsRegSEplay2(id, 0x41);
                }
                slot->processingFlags |= 1;
            }
#endif
        }
        if (slot->flags != 0) {
            if (slot->flags & 1) {
                u8 v = src_chr->params.overdrive;
                src_chr->params.overdrive = 0;
                chr->params.overdrive = MsCheckRange(chr->params.overdrive + v, 0, chr->params.maxOverdrive);
            }
            if (slot->flags & 2) {
                BtlItemSlot *p = MsGetChr(slot->lastTarget)->items;
                if (id == BTL_KIMAHRI && p != 0) {
                    if (p->learnCommand != 0) {
                        int cmd = p->learnCommand;
                        if (MsGetSaveCommand(BTL_KIMAHRI, cmd) == 0) {
                            MsSetSaveCommand(BTL_KIMAHRI, cmd, 1);
                            MsMessageCueRegist(BTL_MSG_LEARN_COMMAND, BTL_KIMAHRI, cmd, 0x1E, 0x32);
                            chr->params.overdrive = chr->params.maxOverdrive;
                        }
                    }
                }
            }
            slot->flags = 0;
        }
        if (slot->first < slot->count) {
            BtlDamageEntry *hit = &slot->ent[slot->first];
            hp_dmg = 0;
            if (!(flags & DAMAGE_SKIP_VALUES)) {
                s8 hitKind = hit->hitKind;
                u8 effectFlags = hit->effectFlags;
                int j;
                int old_dead, old_stone, old_blow;
                u8 old_regen;
                switch (hitKind) {
                case 1:
                    MsNumberRegist(id, BTL_NUMBER_MISS, 0, 0, 1, effectFlags, DAMAGE_NUMBER_FLAGS);
                    break;
                case 2:
                    MsNumberRegist(id, BTL_NUMBER_BLOCK, 0, 0, 2, effectFlags, DAMAGE_NUMBER_FLAGS);
                    break;
                }
                MsLimitTypeDamageCheck(sourceId, src_chr, id, chr, hit->value[0], hit->baseDamage, slot->raisesOverdrive);
                for (j = 0; j < 3; j++) {
                    s32 val = hit->value[j];
                    if ((hit->hitFlags >> j) & 1) {
                        switch (j) {
                        case 0:
                            hp_dmg += val;
                            MsSubHP(id, chr, val, hit->value[1], hitKind, effectFlags, DAMAGE_NUMBER_FLAGS);
                            chr->overkillRemaining -= val;
                            break;
                        case 1:
                            MsSubMP(id, chr, val, hit->value[0], hitKind, effectFlags, DAMAGE_NUMBER_FLAGS);
                            break;
                        case 2:
                            MsSubCTB(id, chr, val, hitKind, effectFlags, DAMAGE_NUMBER_FLAGS);
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
                            printf(g_MsCtbDamageFmt, id, val, chr->params.ctb);
#endif
                            break;
                        }
                    }
                }
                MsLimitTypeStatusCheck(sourceId, src_chr, id, chr, hit->appliedFlag80, hit->mode);
                old_darkness = chr->params.statusTurns[BTL_DARKNESS];
                old_silence = chr->params.statusTurns[BTL_SILENCE];
                old_dead = chr->params.statusFlags & (1 << BTL_ST_DEATH);
                old_regen = chr->params.statusTurns[BTL_REGEN];
                old_blow = (chr->params.statusFlags2 >> BTL_ST2_EJECT) & 1;
                old_stone = (chr->params.statusFlags >> BTL_ST_STONE) & 1;
                old_poison = (chr->params.statusFlags >> BTL_ST_POISON) & 1;
                old_zombie = (chr->params.statusFlags >> BTL_ST_ZOMBIE) & 1;
                old_threat = (chr->params.statusFlags >> BTL_ST_THREATEN) & 1;
                chr->params.statusFlags = hit->statusFlags;
                for (j = 0; j < BTL_TIMED_COUNT; j++) {
                    chr->params.statusTurns[j] = hit->statusTurns[j];
                }
                chr->params.statusFlags2 = hit->statusFlags2;
                MsLimitStatusProcess(id, chr, hit->specialBuffs);
                if (chr->params.statusTurns[BTL_REGEN] != 0 && old_regen == 0) {
                    chr->params.regenCounter = 0;
                }
                chr->condition.bytes.stone = (chr->params.statusFlags >> BTL_ST_STONE) & 1;
                if ((chr->params.statusFlags & (1 << BTL_ST_DEATH)) != old_dead) {
                    MsAliveProcess(id, chr, sourceId);
                }
                if (((chr->params.statusFlags >> BTL_ST_STONE) & 1) != old_stone) {
                    MsStoneProcess(id, chr);
                }
                if (((chr->params.statusFlags2 >> BTL_ST2_EJECT) & 1) != old_blow) {
                    MsBlowProcess(id, chr);
                }
                if (((chr->params.statusFlags >> BTL_ST_THREATEN) & 1) != old_threat) {
                    MsThreatProcess(id, chr);
                }
                slot->processingFlags |= 1;
                if ((chr->params.abilityFlags[0] >> BTL_AB0_AUTO_MED) & 1) {
                    MsAutoCureProcess(id, chr, sourceId, old_poison, old_zombie, old_darkness, old_silence);
                }
                if (hp_dmg > 0 && ((chr->params.abilityFlags[0] >> BTL_AB0_AUTO_POTION) & 1)) {
                    MsAutoPotionProcess(id, chr, sourceId);
                }
                MsSetChrWeak(id, -1);
                ret |= DAMAGE_APPLIED;
                slot->first++;
            }
            if (chr->params.counterPending != 0) {
                MsCounterCommandProcess(sourceId, src_chr, id, chr);
            }
            if (!(flags & DAMAGE_SKIP_MOTION)) {
                if (hit->result != BTL_REACT_EVADE || !(slot->processingFlags & 4)) {
                    lastHit = hit;
                    slot->processingFlags |= 4;
                }
            }
            if (!(flags & DAMAGE_SKIP_EFFECTS)) {
                MsStatusEffectCheck(id);
                if (MsSetHitFlagEffect(sourceId, id, hit->hitFlags) != 0) {
                    *soundTarget = id;
                }
            }
            if (slot->first < slot->count) {
                ret |= DAMAGE_PENDING;
                continue;
            }
        }
        if ((slot->processingFlags & 1) && !(slot->processingFlags & 2)) {
            chr->params.useCurrentPos = 0;
            slot->processingFlags |= 2;
            MsActionRequest(id, sourceId, BTL_EVENT_REACT, 0, BTL_REQUEST_INSERT, 0);
        }
        if (flags & DAMAGE_RELEASE_SLOT) {
            slot->id = BTL_NO_ACTOR;
        } else {
            MsPopBtlPos(chr);
        }
    }

    if (!(ret & DAMAGE_PENDING)) {
        if (MsDamageCheckDeath(sourceId, id, 0, diff_chr) != 0) {
            lastHit = 0;
        }
    }
    if (lastHit != 0) {
        int kind = lastHit->result;
        if (flags & DAMAGE_RANDOM_DIRECTION) {
            switch (kind) {
            case BTL_REACT_DAMAGE:
            case BTL_REACT_STATUS_DAMAGE:
                kind = (brnd(9) & 3) + BTL_REACT_DAMAGE_POSITIVE;
                break;
            case BTL_REACT_CRITICAL:
                kind = (brnd(9) & 1) + BTL_REACT_CRITICAL_POSITIVE;
                break;
            }
        }
        MsDamageSetMotion(id, kind, diff_chr);
    }
    return ret;
}

int MsCheckHitPending(int sourceId, int actionIndex, int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    BtlDamageSlot *p = c->damage;
    int i;
    for (i = 1; i >= 0; i--, p++) {
        if (p->id == sourceId && p->sub == actionIndex) {
            r |= p->first < p->count;
        }
    }
    return r;
}

int MsResetChrPos(int id, BtlChr *c) {
    int r = 0;
    Chr *chr = c->chr;
    if (chr != 0) {
        int ok = 0;
        float pos[4];
        if (c->linkParent == BTL_NO_ACTOR && c->adjustPosFlag == 0 && !(c->flags & BTL_CHR_NO_GROUND_CHECK)) {
            s8 s = c->heightOn;
            c->heightOn = 1;
            ok = MsCheckBtlPos(id, c, c->gravityMode);
            c->heightOn = s;
        }
        if (ok) {
            r = 1;
            Ch_OptposGet(chr, 6, pos);
            MsSetChrPos(id, pos);
        }
    }
    return r;
}

void MsSetChrMovePos(int id, BtlChr *c) {
    c->avoidFlag = 1;
    MsGetChrPos(id, c->savedMovePos);
}

/* The reacting model may be a substitute for the original target. */
void MsDamageSetMotion(int targetId, int kind, int motionFlags)
{
    int mot = -1;
    BtlChr *c = MsGetChr((u8)targetId);
    int id = c->damageChr;
    int trackMotion;
    int reset_pos;

    c = MsGetChr(id);
    MsEffectResetMotionDisable(c);
    msResetHeadTarget(c);
    c->sleepRecoverFlag = c->sleepRecoverNext;
    c->sleepRecoverNext = 0;
    c->damageDirection = 0;
    if (c->dying != 0) {
        /* JP shares the final mot < 0 check. An early return adds eight bytes. */
#ifndef FFX_TARGET_JP
        return;
#endif
    } else if (c->condition.bytes.stone == 0) {
        trackMotion = 1;
        reset_pos = 1;
        switch (kind) {
        case BTL_REACT_EVADE:
            if (!(c->flags & BTL_CHR_EVADE_IN_PLACE)) {
                c->hitTerminateFlag = 1;
                c->evadedSourceId = c->actionSourceId;
                MsSetChrMovePos(id, c);
                mot = 0xC;
            }
            break;
        case BTL_REACT_RECOVER:
        case BTL_REACT_STATUS_RECOVERY:
            if (c->liveMotion != 0) {
                reset_pos = 0;
            }
            c->hitTerminateFlag = 1;
            mot = 0x10;
            break;
        case BTL_REACT_MAGIC_GUARD:
            c->hitTerminateFlag = 1;
            mot = 0xE;
            break;
        case BTL_REACT_PHYSICAL_GUARD:
            c->hitTerminateFlag = 1;
            mot = 0xF;
            break;
        case BTL_REACT_GROUP20_REMOVED:
            reset_pos = 0;
            c->hitTerminateFlag = 1;
            mot = 0x1B;
            break;
        case BTL_REACT_DAMAGE:
        case BTL_REACT_STATUS_DAMAGE:
            c->hitTerminateFlag = 1;
            mot = 9;
            break;
        case BTL_REACT_CRITICAL:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            break;
        case BTL_REACT_DAMAGE_POSITIVE:
            c->hitTerminateFlag = 1;
            mot = 9;
            c->damageDirection = 1;
            break;
        case BTL_REACT_DAMAGE_NEGATIVE:
            c->hitTerminateFlag = 1;
            mot = 9;
            c->damageDirection = -1;
            break;
        case BTL_REACT_CRITICAL_POSITIVE:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            c->damageDirection = 1;
            break;
        case BTL_REACT_CRITICAL_NEGATIVE:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            c->damageDirection = -1;
            break;
        case BTL_REACT_GROUP20_APPLIED:
            mot = 0;
            trackMotion = 0;
            break;
        default:
            if (c->skipHitMotion != 0) {
                mot = 0;
                trackMotion = 0;
            }
            break;
        }

        if (c->params.blockedHit != 0 && (mot == 9 || mot == 0x30)) {
            mot = 0x43;
        }
        if (mot >= 0) {
            if (reset_pos != 0) {
                MsResetChrPos(id, c);
            }
            MsSetMotion(id, mot, trackMotion, 0, motionFlags, 0, 0);
        }
        c->skipHitMotion = 0;
    } else {
        c->directionChangeFlag = 0;
        c->skipHitMotion = 1;
        MsResetChrPos(id, c);
#ifdef FFX_TARGET_JP
        mot = 0x38;
#elif !defined(FFX_BTL_LEGACY)
        if (c->actionSourceId == id) {
            if (id == BTL_LULU) {
                MsSetMotion(BTL_LULU_WEAPON, 0, 1, 0, motionFlags, 0, 0);
            }
            MsAttachWeapon(id, 0);
        }
#endif
        MsSetMotion(id, 0x38, 1, 0, motionFlags, 0, 0);
        c->adjustPos = 0;
    }
#ifdef FFX_TARGET_JP
    if (mot < 0) {
        return;
    }
    MsAttachWeapon(id, 0);
#endif
}

void MsSetDamageMotion(int sourceId, int targetSelector, int reaction) {
    u8 id = sourceId;
    int sub;
    int mask;
    int i;
    int k;
    BtlChr *c;
    BtlDamageSlot *s;

    if (MsBtlChrNumCheck(id)) {
        MsGetChr(id);
        i = 0;
        sub = MsGetChrCommand(id)->actionIndex;
        mask = MsGetChrBit(id, targetSelector, 1, 1);
        for (; i < BTL_CHR_MAX; i++) {
            if (!((mask >> i) & 1)) {
                continue;
            }
            if (i == id) {
                continue;
            }
            c = MsGetChr(i);
            if (c->condition.bytes.death != 0) {
                continue;
            }
            s = c->damage;
            for (k = 0; k < 2; k++, s++) {
                if (s->id == id && s->sub == sub) {
                    MsDamageSetMotion(i, reaction, 1);
                }
            }
        }
    }
}

void MsSetDeathProcess(int id, BtlChr *c);
void MsDeathTerminate(int id, BtlChr *c);
void MsProvOff(int provokerId);
int MsAutoRelifeProcess(int id, BtlChr *c, int sourceId, u32 flags);
int MsAutoPhenixProcess(int id, BtlChr *unusedChr, int sourceId);
int MsSetDeath(int id, int motionFlags);

/* Ejection takes precedence over a KO and prevents automatic revival. */
int MsDamageCheckDeath(int sourceId, int id, int skipRewards, int motionFlags) {
    int ret = 0;
    BtlChr *source = MsGetChr(sourceId);
    BtlChr *target = MsGetChr(id);
    int mode = ((target->params.statusFlags2 >> BTL_ST2_EJECT) & 1) ? DEATH_EJECTED : (target->params.currentHp <= 0);

    if (target->inUse != 0 && mode != 0 && target->condition.bytes.death == 0) {
        target->params.deathStatus = target->params.deathCause ? target->params.deathCause : (mode == DEATH_EJECTED);
        target->params.deathMode = mode;
        target->deathSourceId = sourceId;
        source->params.useCurrentPos = 0;
        if (target->condition.bytes.escaped != 0 && target->condition.bytes.stone != 0) {
            target->condition.bytes.shattered = 1;
        }
        if (MsGetRamChrMonster(id) != 0 && skipRewards == 0) {
            u16 cap;
            MsSetMonsterCheck(target->chrNum, MsGetSaveMonsterDefeat());
            cap = target->params.captureId;
            if (target->captureOnDeath != 0) {
                target->captureOnDeath = MsMonsterCapture(id, cap);
            }
#ifndef FFX_BTL_LEGACY
            target->captureResult = target->captureOnDeath;
#endif
            btl.defeatedMonsters++;
            MsSaveAddInfoData(sourceId, 1);
            if (target->overkillRemaining <= 0 && btl.noOverkill == 0) {
                target->overkillAchieved = 1;
                MsNumberRegist(id, BTL_NUMBER_OVERKILL, -1, -1, 0, 0, DAMAGE_NUMBER_FLAGS);
            }
        } else {
            target->captureOnDeath = 0;
        }
        MsSaveAddInfoData(id, 2);
        {
            u16 savedFlags2 = target->params.statusFlags2;
            target->condition.bytes.death = 1;
            MsProvOff(id);
            MsThreatOff(id, target);
            MsClearStatus(id, 0);
            if (MsGetRamChrSummon(id) != 0) {
                target->params.overdrive = 0;
            }
            target->params.statusFlags |= 1;
            if (target->params.doublecast != 0) {
                BattleCommand *cmd = MsGetChrCommand2(id);
                if (cmd != 0) {
                    cmd->actionCount = cmd->actionIndex + 1;
                }
            }
            MsCleanInputCue(id, 1);
            MsCleanCommandCue(id, 1);
            if (target->deathPattern != 0) {
                target->participation.bytes.active = 0;
            }
            MsActionRequest(id, sourceId, BTL_EVENT_DEATH, 0, BTL_REQUEST_INSERT, 0);
            if (skipRewards == 0) {
                MsGetItem(sourceId, target, target->items, target->overkillAchieved, savedFlags2);
            }
            if (mode == DEATH_KO) {
                if (MsAutoRelifeProcess(id, target, sourceId, savedFlags2) != 0) {
                    MsAutoPhenixProcess(id, target, sourceId);
                }
            }
            MsLimitTypeDeathCheck(sourceId, source, id, target);
            ret = MsSetDeath(id, motionFlags);
            MsSetChrWeak(id, -1);
        }
    }
    return ret;
}

int MsSetDeath(int id, int motionFlags) {
    int ret = 0;
    BtlChr *c = MsGetChr(id);

    if (c->condition.bytes.death == 1) {
        if (MsCheckDeathMotion(id, c)) {
            c->dying = 1;
            g_MsDyingChr = id;
            MsEffectResetMotionDisable(c);
#ifdef FFX_TARGET_JP
            MsAttachWeapon(id, 0);
#endif
            MsResetChrPos(id, c);
            MsSetDeathProcess(id, c);
            switch (c->effectEndMode) {
            case 1:
                if (c->condition.bytes.escaped) {
                    MsSetMotion(id, 0x39, 1, 0, motionFlags, 0, 0);
                } else {
                    MsDeathTerminate(id, c);
                }
                break;
            case 6:
                MsDeathEffectStart(id, c->deathPattern);
                MsDeathTerminate(id, c);
                break;
            default:
                if (c->condition.bytes.escaped && c->condition.bytes.stone) {
                    MsStoneRegist(id);
                    MsSetMotion(id, 0x3A, 1, 0, motionFlags, 0, 0);
                } else if (c->condition.bytes.escaped) {
                    MsSetMotion(id, 0x39, 1, 0, motionFlags, 0, 0);
                } else if (c->captureOnDeath) {
                    MsDeathEffectStart(id, 2);
                    MsSetMotion(id, 0x40, 1, 0, motionFlags, 0, 0);
                } else {
                    MsDeathEffectStart(id, c->deathPattern);
                    MsSetMotion(id, 8, 1, 0, motionFlags, 0, 0);
                }
                break;
            }
            ret = 1;
        }
    }
    return ret;
}

int MsCheckDeathMotion(int id, BtlChr *c) {
    int r = 1;

    if (c->damageFlags & DAMAGE_SKIP_MOTION) {
        r = 0;
    }
    if (c->damageFlags & DAMAGE_SUPPRESS_DEATH_MOTION) {
        r = 0;
    }
    if (c->deathReturn != 0 && c->adjustPos != 0) {
        r = 0;
    }
    if (MsCheckInputCueExe(id) || MsCheckCommandCueExe(id)) {
        r = 0;
    }
    return r;
}

void MsSetDeathProcess(int id, BtlChr *c) {
    float pos[4];

    c->condition.bytes.death = 2;
    MsGetChrPos(id, pos);
    c->deathPositionY = pos[1];
    MsAtelRequestCamera(0, id, 0x3F, 0xFFFF, 0, 1, 0, 0);
    c->sleepRecoverFlag = 0;
    c->sleepRecoverNext = 0;
    msSetChrBodyHit(c, 3, 0);
    c->directionChangeFlag = 0;
}

void MsDeathTerminate(int id, BtlChr *c) {
#ifdef FFX_TARGET_SEP28
    if (g_BtlDebugTrace != 0) {
        printf(g_MsDeathTerminateFmt, id);
    }
#endif
    if (c->deathEffectActive == 0) {
        c->dying = 0;
    }
    c->deathLevel = 1;
    MsStatusEffectCheck(id);
    MsResetBindEffect(id);
}

void MsSetEternalRelife(BtlChr *c) {
    if (c->eternalRelife != 0) {
        c->params.statusFlags2 |= 1 << BTL_ST2_AUTO_LIFE;
    }
}

void MsRelife(int id, BtlChr *c, int full) {
    if (c->params.currentHp <= 0) {
        c->params.currentHp = 1;
    }
    MsSetEternalRelife(c);
    c->condition.bytes.death = 0;
    c->deathPattern = c->defaultDeathPattern;
    c->condition.bytes.escaped = 0;
    c->condition.bytes.stone = 0;
    c->condition.bytes.shattered = 0;
    c->captureOnDeath = 0;
#ifndef FFX_BTL_LEGACY
    c->captureResult = 0;
#endif
    c->stoneEffectDone = 0;
    c->params.deathStatus = 0;
    c->params.deathCause = 0;
    c->params.statusFlags &= ~1;
    btl.stoneStartedMask &= ~(1 << id);
    msSetChrWeight(&c->chr, c->weight);
    MsSetEscapeFlag(id, c, 0);
    c->effectEndMode = 0;
    c->directionChangeFlag = 1;
    c->deathLevel = 0;
    c->willDie = 0;
    c->overkillAchieved = 0;
    c->params.ctb = c->params.baseCtb;
    msSetChrBodyHit(c, 3, 1);
    if (full) {
        c->liveMotion = 1;
        MsSetChrWeak(id, -1);
#ifdef FFX_TARGET_JP
        MsClearAutoStatus(c);
#else
        MsResetAutoStatus(c);
#endif
        MsSetAutoStatus(c);
    }
}

void MsSetEscapeFlag(int id, BtlChr *chr, int on) {
    if (on == 0) {
        chr->condition.bytes.escaped = 0;
        chr->participation.bytes.active = 1;
        MsSetChrVisibleAppear(id, 1);
    } else {
        chr->condition.bytes.escaped = 1;
        chr->participation.bytes.active = 0;
    }
}

void MsSetEscapeFlagAll(int on) {
    int i;
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        MsSetEscapeFlag(i, MsGetChr(i), on);
    }
}

/* A negative argument recomputes both caps using the current double-HP and double-MP buffs. */
int MsLimitStatusProcess(int id, BtlChr *c, int buffs) {
    int old_hp = c->params.specialBuffs & 1;
    int old_mp = (c->params.specialBuffs >> 1) & 1;
    int force;
    int chg;

    if (buffs < 0) {
        force = 1;
        buffs = c->params.specialBuffs;
    } else {
        c->params.specialBuffs = buffs;
        force = 0;
    }
    chg = 0;
    if ((buffs & 1) && (old_hp == 0 || force != 0)) {
        c->params.maxHp = MsCheckRange(c->params.baseMaxHp * 2, 0,
            ((c->params.abilityFlags[1] >> BTL_AB1_BREAK_HP_LIMIT) & 1) ? BTL_HP_BREAK_CAP : BTL_HP_CAP);
        chg = 1;
    } else if ((old_hp != 0 || force != 0) && !(buffs & 1)) {
        c->params.maxHp = c->params.baseMaxHp;
        chg = 1;
    }
    if (chg != 0) {
        c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
    }
    chg = 0;
    if (((buffs >> 1) & 1) && (old_mp == 0 || force != 0)) {
        chg = 1;
        c->params.maxMp = MsCheckRange(c->params.baseMaxMp * 2, 0,
            ((c->params.abilityFlags[1] >> BTL_AB1_BREAK_MP_LIMIT) & 1) ? BTL_MP_BREAK_CAP : BTL_MP_CAP);
    } else if ((old_mp != 0 || force != 0) && !((buffs >> 1) & 1)) {
        c->params.maxMp = c->params.baseMaxMp;
        chg = 1;
    }
    if (chg != 0) {
        c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
    }
    return 0;
}

int MsBlowProcess(int id, BtlChr *c) {
    int r;
    if ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) {
        r = 1;
        MsSetEscapeFlag(id, c, 1);
    } else {
        r = 0;
        MsRelife(id, c, 1);
    }
    return r;
}

int MsAliveProcess(int id, BtlChr *c, int unused) {
    int r;
    if ((c->params.statusFlags & (1 << BTL_ST_DEATH)) != 0) {
        c->params.currentHp = 0;
        r = 1;
    } else {
        MsRelife(id, c, 1);
        r = 0;
        MsSetVoiceCheck(id, 10, 1, 0, 0);
    }
    return r;
}

int MsStoneProcess(int id, BtlChr *chr)
{
    int result = 0;
    if (chr->chr != 0) {
        if ((chr->params.statusFlags >> BTL_ST_STONE) & 1) {
            MsRegSEplay(id, 0x59);
            result = 1;
            msSetChrWeight(&chr->chr, -1.0f);
            MsProvOff(id);
            if (chr->params.currentHp <= 0) chr->params.statusFlags2 |= 1 << BTL_ST2_EJECT;
        } else {
            MsSetEternalRelife(chr);
            msSetChrWeight(&chr->chr, chr->weight);
#ifdef FFX_TARGET_JP
            MsClearAutoStatus(chr);
#else
            MsResetAutoStatus(chr);
#endif
            MsSetAutoStatus(chr);
        }
    }
    return result;
}

void MsProvOff(int provokerId) {
    int i;
    BtlChr *c;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        if ((c->params.statusFlags >> BTL_ST_PROVOKE) & 1) {
            if (c->params.provokerId == provokerId) {
                c->params.statusFlags &= ~(1 << BTL_ST_PROVOKE);
            }
        }
    }
}

void MsThreatOff(int id, BtlChr *c) {
    int t;
    BtlChr *d;

    if ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) {
        t = c->params.threatTargetId;
        if (t != BTL_NO_ACTOR) {
            d = MsGetChr(t);
        } else {
            t = id;
            d = c;
        }
        d->params.statusFlags &= ~(1 << BTL_ST_THREATEN);
        MsThreatProcess(t, d);
    }
}

#ifdef FFX_TARGET_SEP28
extern char g_MsThreatMotionClearFmt[];
#endif

void MsThreatEndMotion(int id, BtlChr *c) {
    if (c->condition.bytes.death == 0 && ((c->params.statusFlags >> BTL_ST_STONE) & 1) == 0 && ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) == 0 && MsCheckSetMotion(c, 0) != 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_MsThreatMotionClearFmt, id);
#endif
        c->directionChangeFlag = 1;
        MsSetMotion(id, 0, 1, 0, 1, 0, 0);
    }
}

int MsThreatProcess(int id, BtlChr *c) {
    float pos1[4];
    float pos2[4];
    int ret;
    int t;
    BtlChr *d;

    if ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) {
        t = c->params.threatenedBy;
        ret = 1;
        d = MsGetChr(t);
        MsGetChrBtlPos(id, pos1);
        MsVectorRect2Polar(pos2, pos1, &c->battleDirections[2], 0, 0);
        MsSetDirThetaMode(c);
        if (t != BTL_NO_ACTOR) {
            MsGetChrBtlPos(t, pos2);
            MsVectorRect2Polar(pos1, pos2, &d->battleDirections[2], 0, 0);
            d->params.threatTargetId = id;
            d->params.statusFlags |= 1 << BTL_ST_THREATEN;
            MsSetDirThetaMode(d);
        }
    } else {
        t = c->params.threatenedBy;
        ret = 0;
        if (t == BTL_NO_ACTOR) {
            t = c->params.threatTargetId;
        }
        d = MsGetChr(t);
        c->params.threatenedBy = BTL_NO_ACTOR;
        c->params.threatTargetId = BTL_NO_ACTOR;
        MsSetDirThetaMode(c);
        MsThreatEndMotion(id, c);
        if (t != BTL_NO_ACTOR) {
            d->params.threatenedBy = BTL_NO_ACTOR;
            d->params.threatTargetId = BTL_NO_ACTOR;
            d->params.statusFlags &= ~(1 << BTL_ST_THREATEN);
            MsSetDirThetaMode(d);
            MsThreatEndMotion(t, d);
        }
    }
    return ret;
}

void MsSetPartyRelifeTime(void) {
    int i;
    for (i = 0; i < 7; i++) {
        int id = g_BtlParty[i];
        if (id != BTL_NO_ACTOR) {
            BtlChr *c = MsGetChr(id);
            c->params.currentHp = 0;
            c->params.recoveryBattles = c->params.recoveryDuration + 1;
        }
    }
}

void MsOrderInit(void) {
    g_BtlOrderCount = 0;
}

void MsOrderRegist(int id) {
    if (g_BtlOrderCount < BTL_CHR_MAX) {
        g_BtlOrders[g_BtlOrderCount++] = id;
    }
}

/* Break CTB ties by descending agility then ID. Monsters follow in ID order. */
int MsOrderKey(int id) {
    if (MsGetRamChrMonster(id) == 0) {
        return ((0xFF - MsGetChr(id)->params.agility) << 8) + id;
    }
    return id + 0x10000;
}

u8 *MsOrderCalc(int *outCount) {
    int i;
    int j;
    int best;
    int bestKey;
    int key;
    u8 t;

    if (outCount != 0) {
        *outCount = g_BtlOrderCount;
    }
    for (i = 0; i < g_BtlOrderCount - 1; i++) {
        best = i;
        bestKey = MsOrderKey(g_BtlOrders[i]);
        for (j = i + 1; j < g_BtlOrderCount; j++) {
            key = MsOrderKey(g_BtlOrders[j]);
            if (key < bestKey) {
                bestKey = key;
                best = j;
            }
        }
        if (best != i) {
            t = g_BtlOrders[i];
            g_BtlOrders[i] = g_BtlOrders[best];
            g_BtlOrders[best] = t;
        }
    }
    return g_BtlOrders;
}

int DebugCanTakeDamage(int id) {
    int r;
    if ((MsGetRamChrMonster(id) == 1 && g_BtlDebugNoDamageMonster != 0) || (MsGetRamChrMonster(id) == 0 && g_BtlDebugNoDamageParty != 0)) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

void MsSubHP(int id, BtlChr *c, int hp, int mp, int hitKind, int effectFlags, int displayFlags) {
    if ((effectFlags & BTL_DAMAGE_HP) != 0) {
        MsNumberRegist(id, BTL_NUMBER_HP, hp, mp, hitKind, effectFlags, displayFlags);
    }
    if (DebugCanTakeDamage(id) != 0) {
        c->params.currentHp -= hp;
        c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
    }
}

void MsSubMP(int id, BtlChr *c, int mp, int hp, int hitKind, int effectFlags, int displayFlags) {
    if ((effectFlags & BTL_DAMAGE_MP) != 0) {
        MsNumberRegist(id, BTL_NUMBER_MP, mp, hp, hitKind, effectFlags, displayFlags);
    }
    if (DebugCanTakeDamage(id) != 0) {
        c->params.currentMp -= mp;
        c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
    }
}

void MsSubCTB(int id, BtlChr *c, int delay, int hitKind, int effectFlags, int displayFlags) {
    if ((effectFlags & BTL_DAMAGE_CTB) != 0) {
        MsNumberRegist(id, BTL_NUMBER_CTB, delay, delay, hitKind, effectFlags, displayFlags);
    }
#ifdef FFX_BTL_EARLY
    c->params.ctb += delay;
    c->params.ctb = MsCheckRange(c->params.ctb, 0, 0xFF);
#else
    c->params.ctb = MsCheckRange(c->params.ctb + delay, 0, 0xFF);
#endif
}

/* For compound commands the outer action can supply the rank instead of the selected item or spell. */
int MsCalcCostCTB(BattleCommand *command) {
    BattleAction action;
    BattleActionData *selected = 0;

    if (command != 0) {
        BattleAction *p = command->actions;
        int id = command->id;
        BtlChr *c;
        u16 *cmd_p;
        int done;
        int i;

        action.commandIds[1] = 0xFF;
        action.targets = p->targets;
        c = MsGetChr(id);
        cmd_p = &p->commandIds[0];
        done = 0;
        for (i = 0; i < 2; i++, cmd_p++) {
            u16 cmd = *cmd_p;
#ifdef FFX_BTL_LEGACY
            if (cmd == 0xFF) {
                continue;
            }
            {
                BattleActionData *res;
                if (c->params.mimicPending == 0) {
                    cmd = *cmd_p;
                } else {
                    cmd = BTL_CMD_COPYCAT;
                }
#else
            if (cmd != 0xFF) {
                BattleActionData *res;
                if (c->params.mimicPending != 0) {
                    cmd = BTL_CMD_COPYCAT;
                }
#endif
                action.commandIds[0] = cmd;
                res = MsGetCommand(id, 0, -1, &action, 0);
                switch (cmd) {
                case BTL_CMD_DOUBLECAST:
                    done = 1;
                    break;
#ifndef FFX_BTL_LEGACY
                case BTL_CMD_QUICK_POCKETS:
                    done = 1;
                    break;
#endif
                case BTL_CMD_MIX:
                    done = 1;
                    break;
                }
                if (res != 0) {
                    selected = res;
                }
                if (done != 0) {
                    break;
                }
            }
        }
    }
    if (selected != 0 && selected->ctbRank != 0) {
        return selected->ctbRank;
    }
    return BTL_CTB_DEFAULT_RANK;
}

/* Preview delay and speed changes in the turn list before committing any hits. */
void MsCalcDamageCTB(BattleCommand *command, int *ctb, int rank, u8 *hasteTurns, u8 *slowTurns) {
    int i = 0;
    int j;
    int id = command->id;
    BtlChr *caster = MsGetChr(id);

    for (; i < command->actionCount; i++) {
        BattleActionData *cmd = MsGetCommand(id, 0, -1, &command->actions[i], 0);
        if (cmd != 0) {
            int useWeapon;
            int formula;
            int power;
            int targets;

            if ((cmd->flags >> BTL_ACTION_USE_WEAPON) & 1) {
                formula = caster->params.damageFormula;
                useWeapon = 1;
                power = caster->params.attackPower;
            } else {
                useWeapon = 0;
                formula = cmd->damageFormula;
                power = cmd->power;
            }
            targets = command->actions[i].targets;
            for (j = 0; j < BTL_CHR_MAX; j++) {
                if (((targets >> j) & 1) && ctb[j] >= 0) {
                    int haste = 0;
                    int slow;
                    int mul;
                    int old_ctb;
                    BtlChr *target = MsGetChr(j);

                    target->params.hpBeforeDamage = target->params.currentHp;
                    target->params.mpBeforeDamage = target->params.currentMp;
                    target->params.ctbBeforeDamage = target->params.ctb;
                    if (cmd->status.rate[BTL_TIMED_FIRST + BTL_HASTE] != 0 ||
                        (caster->params.attackStatus.rate[BTL_TIMED_FIRST + BTL_HASTE] != 0 && useWeapon != 0)) {
                        int weaponHaste = caster->params.attackStatus.turns[BTL_HASTE];
                        haste = cmd->status.turns[BTL_HASTE];
                        if (haste < weaponHaste) {
                            haste = useWeapon ? weaponHaste : haste;
                        }
                    }
                    slow = 0;
                    if (cmd->status.rate[BTL_TIMED_FIRST + BTL_SLOW] != 0 ||
                        (caster->params.attackStatus.rate[BTL_TIMED_FIRST + BTL_SLOW] != 0 && useWeapon != 0)) {
                        int weaponSlow = caster->params.attackStatus.turns[BTL_SLOW];
                        slow = cmd->status.turns[BTL_SLOW];
                        if (slow < weaponSlow) {
                            slow = useWeapon ? weaponSlow : slow;
                        }
                    }
                    mul = ((cmd->flags >> BTL_ACTION_FULL_DELAY) & 1) ? 2 : ((cmd->flags >> BTL_ACTION_HALF_DELAY) & 1);
                    if (mul != 0) {
                        int delay = MsGetRomCTBcount(target->params.agility) * BTL_CTB_DEFAULT_RANK;
                        ctb[j] += (delay * mul) / 2;
                    }
                    if (cmd->status.rate[BTL_ST_THREATEN] != 0 || (caster->params.attackStatus.rate[BTL_ST_THREATEN] != 0 && useWeapon != 0)) {
                        ctb[j] = caster->params.ctb + MsGetNextCTB(caster, rank, caster->params.statusTurns[BTL_HASTE], caster->params.statusTurns[BTL_SLOW]);
                        hasteTurns[j] = 0;
                        slowTurns[j] = 0;
                    }
                    old_ctb = ctb[j];
                    if (cmd->damageFlags & BTL_DAMAGE_CTB) {
                        ctb[j] += MsCalcDamageCommand(caster, target, cmd, formula, power,
                            target->params.statusFlags, BTL_DAMAGE_CTB, 0, 0, 0, 0);
                        if (ctb[j] < 0) {
                            ctb[j] = 0;
                        }
                    }
                    if (haste != 0) {
                        if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                            if (hasteTurns[j] < BTL_STATUS_TURNS_PERMANENT) {
                                hasteTurns[j] = MsCheckRange(hasteTurns[j] - haste, 0, 0xFF);
                            } else {
                                ctb[j] = old_ctb;
                            }
                        } else if (hasteTurns[j] == 0) {
                            hasteTurns[j] = haste;
                            slowTurns[j] = 0;
                        } else {
                            ctb[j] = old_ctb;
                        }
                    }
                    if (slow != 0) {
                        if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                            if (slowTurns[j] < BTL_STATUS_TURNS_PERMANENT) {
                                slowTurns[j] = MsCheckRange(slowTurns[j] - slow, 0, 0xFF);
                            } else {
                                ctb[j] = old_ctb;
                            }
                        } else if (slowTurns[j] == 0) {
                            slowTurns[j] = slow;
                            hasteTurns[j] = 0;
                        } else {
                            ctb[j] = old_ctb;
                        }
                    }
                }
            }
        }
    }
}

int MsCalcMotionSpeed(BtlChr *c) {
    int mul = 8;
    Chr *chr = c->chr;
    int spd;

    if (c->isSpecialWeapon != 0) {
        mul = MsGetChr(c->ownerId)->scaleMultiplier;
    } else if (c->condition.bytes.stone != 0) {
        mul = 0;
    } else if (((c->params.statusFlags >> BTL_ST_THREATEN) & 1) && c->params.threatTargetId == BTL_NO_ACTOR) {
        if (c->motionPlaying == 0) {
            if (c->adjustPos == 0) {
                mul = 0;
            }
        }
    } else if (c->params.statusTurns[BTL_HASTE] != 0) {
        mul = 16;
    } else if (c->params.statusTurns[BTL_SLOW] != 0) {
        if ((u32)(c->currentMotion - 0x10) <= 0x1A) {
            mul = 4;
        }
    }
    c->scaleMultiplier = mul;
    if (c->effectMotionSpeedOn == 1) {
        spd = (u16)c->effectMotionSpeed;
    } else {
        spd = (c->motionSpeed * mul) / 8;
    }
    if (chr != 0 && spd != c->motionSpeedNormal && c->motionReady != 0) {
        if (c->motionSpeedNormal == 0 && spd != 0) {
            Ch_TextureSetAnimTimer(chr, 1);
        }
        if (c->motionSpeedNormal != 0 && spd == 0) {
            Ch_TextureSetAnimTimer(chr, 0);
        }
        Ch_SetMotionSpeed(chr, spd);
        c->motionSpeedNormal = spd;
    }
    return spd;
}

int MsCalcEscape(int id, BtlChr *unusedChr) {
    enum { ESCAPE_FORBIDDEN = 1, ESCAPE_GUARANTEED = 2, ESCAPE_THRESHOLD = 191 };
    s8 rule = btl.escapeRule;
    int roll = (u8)brnd(MsGetRndChr(id, 0));
#ifdef FFX_TARGET_SEP28
    printf(g_MsCalcEscapeFmt, roll, rule);
#endif
    if (rule != ESCAPE_FORBIDDEN && btl.forceMiss == 0 && (roll < ESCAPE_THRESHOLD || rule == ESCAPE_GUARANTEED)) return 1;
    return 0;
}

int MsAutoCommandStatusCheck(BtlChr *c, int requireActive, int checkProvoke, int checkThreaten) {
    int r = 0;
    if (c->condition.bytes.stone == 0 && ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) == 0 && ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) == 0 && c->params.statusTurns[BTL_SLEEP] == 0 && ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) == 0) {
        if (requireActive == 0 || c->participation.bytes.active != 0) {
            if (checkProvoke == 0 || ((c->params.statusFlags >> BTL_ST_PROVOKE) & 1) == 0) {
                if (checkThreaten == 0 || ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) == 0) {
                    r = 1;
                }
            }
        }
    }
    return r;
}

void MsAutoInsertCommand(int id, int targetId, int sourceId, int item, int cue) {
    BattleCommand e;
    BattleAction *p;
    MsStructClear(&e, sizeof(e));
    p = e.actions;
    e.id = id;
    e.actionCount = 1;
    p->commandIds[0] = BTL_CMD_ITEM;
    p->commandIds[1] = item;
    p->targets = 1 << targetId;
    MsInsertBtlCommand(&e, cue, 1, sourceId);
}

void MsAutoInsertAbility(int id, int targetId, int sourceId, int ability, int cue) {
    BattleCommand e;
    BattleAction *p;
    MsStructClear(&e, sizeof(e));
    p = e.actions;
    e.id = id;
    e.actionCount = 1;
    p->commandIds[0] = ability;
    p->commandIds[1] = 0xFF;
    p->targets = 1 << targetId;
    MsInsertBtlCommand(&e, cue, 1, sourceId);
}

int MsAutoPotionProcess(int id, BtlChr *c, int sourceId) {
    int sub = 0;
    int item = 0;

    if ((u32)c->params.currentHp <= (u32)c->params.maxHp / 2 && MsCheckCommandCue2(id, CUE_AUTO_POTION) != 0 &&
        MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
        if (MsGetSaveItemNum(ITEM_POTION) > 0) {
            sub = 1;
            item = ITEM_POTION;
        } else if (MsGetSaveItemNum(ITEM_HI_POTION) > 0) {
            sub = 2;
            item = ITEM_HI_POTION;
        } else if (MsGetSaveItemNum(ITEM_X_POTION) > 0) {
            sub = 3;
            item = ITEM_X_POTION;
        }
        if (item > 0) {
            MsAutoInsertCommand(id, id, sourceId, item, sub | CUE_AUTO_POTION);
        }
    }
    return item;
}

/* Auto-Med prioritizes Remedy for multiple new ailments and otherwise conserves it. */
int MsAutoCureProcess(int id, BtlChr *c, int sourceId, int oldPoison, int oldZombie, int oldDarkness, int oldSilence) {
    int sub = 0;
    int item = 0;
    int cnt;

    if (MsCheckCommandCue2(id, CUE_AUTO_MED) != 0) {
        int poison = 0;
        int zombie = 0;
        int darkness = 0;
        int silence = 0;
        cnt = 0;

        if (((c->params.statusFlags >> BTL_ST_POISON) & 1) && oldPoison == 0 && !((c->params.autoStatus.flags >> BTL_ST_POISON) & 1)) {
            cnt = 1;
            poison = 1;
        }
        if (((c->params.statusFlags >> BTL_ST_ZOMBIE) & 1) && oldZombie == 0 && !((c->params.autoStatus.flags >> BTL_ST_ZOMBIE) & 1)) {
            cnt++;
            zombie = 1;
        }
        if (c->params.statusTurns[BTL_DARKNESS] != 0 && oldDarkness == 0 && !((c->params.autoStatus.timed >> BTL_DARKNESS) & 1)) {
            cnt++;
            darkness = 1;
        }
        if (c->params.statusTurns[BTL_SILENCE] != 0 && oldSilence == 0 && !((c->params.autoStatus.timed >> BTL_SILENCE) & 1)) {
            cnt++;
            silence = 1;
        }
        if (cnt > 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
            if (cnt >= 2 && MsGetSaveItemNum(ITEM_REMEDY) > 0) {
                sub = 5;
                item = ITEM_REMEDY;
            } else if (poison != 0 && MsGetSaveItemNum(ITEM_ANTIDOTE) > 0) {
                sub = 1;
                item = ITEM_ANTIDOTE;
            } else if (zombie != 0 && MsGetSaveItemNum(ITEM_HOLY_WATER) > 0) {
                sub = 2;
                item = ITEM_HOLY_WATER;
            } else if (darkness != 0 && MsGetSaveItemNum(ITEM_EYE_DROPS) > 0) {
                sub = 3;
                item = ITEM_EYE_DROPS;
            } else if (silence != 0 && MsGetSaveItemNum(ITEM_ECHO_SCREEN) > 0) {
                sub = 4;
                item = ITEM_ECHO_SCREEN;
            } else if (MsGetSaveItemNum(ITEM_REMEDY) > 0) {
                sub = 5;
                item = ITEM_REMEDY;
            }
        }
        if (item > 0) {
            MsAutoInsertCommand(id, id, sourceId, item, sub | CUE_AUTO_MED);
        }
    }
    return item;
}

int MsAutoPhenixProcess(int id, BtlChr *unusedChr, int sourceId) {
    int r = 0;
    int i;
    int end;
    int ok;
    if (MsGetRamChrMonster(id) == 0) {
        ok = MsGetSaveItemNum(ITEM_PHOENIX_DOWN);
        i = 0;
        end = BTL_MON_TOP;
    } else {
        i = BTL_MON_TOP;
        end = BTL_MON_TOP + BTL_MON_COUNT;
        ok = 1;
    }
    if (ok > 0) {
        for (; i < end; i++) {
            BtlChr *chr = MsGetChr(i);
            if (chr->condition.bytes.death == 0 && ((chr->params.abilityFlags[0] >> BTL_AB0_AUTO_PHOENIX) & 1) &&
                MsAutoCommandStatusCheck(chr, 1, 1, 1) != 0) {
                r = ITEM_PHOENIX_DOWN;
                MsAutoInsertCommand(i, id, sourceId, ITEM_PHOENIX_DOWN, CUE_AUTO_PHOENIX);
                break;
            }
        }
    }
    return r;
}

int MsAutoRelifeProcess(int id, BtlChr *c, int sourceId, u32 flags) {
    int r = -1;
    if ((flags >> BTL_ST2_AUTO_LIFE) & 1) {
        MsAutoInsertAbility(id, id, sourceId, BTL_CMD_AUTO_LIFE, CUE_AUTO_LIFE);
        r = 0;
    } else {
        c->params.autoLifeBoosted = 0;
    }
    return r;
}
