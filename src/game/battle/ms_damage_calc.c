/* tu_193 0x1c0c98-0x1c5e90: low; ~Ms (config/tu_map.tsv) */
/* Damage calculation of the battle. When a command starts, MsCommandCueProcess calls this file to check MP and
 * overdrive cost, settle the real targets (guards, Reflect, random hits) and compute every hit in advance: damage
 * formula, elements, critical hits, status changes, steal, bribe and drain. The results wait in the damage slots of
 * each target until ms_damage_apply.c applies them. It also looks up command data and starts counterattacks. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

enum {
    DAMAGE_CAP = 9999,
    BREAK_DAMAGE_CAP = 99999,
    BRIBE_GIL_CAP = 999999999,
    STATUS_GUARANTEED = 0xFE, /* Blocked only by immunity. */
    STATUS_UNCONDITIONAL = 0xFF,
    STATUS_IMMUNE = 0xFF
};

BtlDamageSlot *MsAllocDamageSlot(BtlChr *o) {
    BtlDamageSlot *p = 0;
    int i;

    for (i = 0; i < 2; i++) {
        if (o->damage[i].id == BTL_NO_ACTOR) {
            p = &o->damage[i];
            MsStructClear(p, sizeof(BtlDamageSlot));
            break;
        }
    }
    return p;
}

void SetUpDamageInfo(BtlDamageEntry *dst, BtlDamageEntry *src, BtlChr *c) {
    int i;
    if (src != 0) {
        dst->statusFlags = src->statusFlags;
        for (i = 0; i < BTL_TIMED_COUNT; i++) {
            dst->statusTurns[i] = src->statusTurns[i];
        }
        dst->statusFlags2 = src->statusFlags2;
        dst->specialBuffs = src->specialBuffs;
    } else {
        dst->statusFlags = c->params.statusFlags;
        for (i = 0; i < BTL_TIMED_COUNT; i++) {
            dst->statusTurns[i] = c->params.statusTurns[i];
        }
        dst->statusFlags2 = c->params.statusFlags2;
        dst->specialBuffs = c->params.specialBuffs;
    }
}

#ifdef FFX_TARGET_SEP28
extern char g_MsReflectStatusFmt[], g_MsReflectCasterFmt[], g_MsReflectTargetFmt[];
extern char g_DmgCalcStatusFmt[], g_DmgCalcCommandFmt[], g_DmgCalcValuesFmt[];
extern char g_DmgBerserkFmt[], g_DmgAlchemyFmt[], g_DmgCommandErrorFmt[];
extern char g_DmgArmorBreakFmt[], g_DmgMentalBreakFmt[], g_DmgPhysicalFmt[];
extern char g_DmgPhysicalIgnoreFmt[], g_DmgMagicFmt[], g_DmgMagicIgnoreFmt[];
extern char g_DmgCurrentRatioFmt[], g_DmgFixedFmt[], g_DmgMagicRecoveryFmt[];
extern char g_DmgMaxRatioFmt[], g_DmgFixedRandomFmt[], g_DmgMaxMpRatioFmt[];
extern char g_DmgMaxCtbRatioFmt[], g_DmgCurrentMpRatioFmt[], g_DmgCurrentCtbRatioFmt[];
extern char g_DmgPhysicalLimitFmt[], g_DmgMagicLimitFmt[], g_DmgMagic2Fmt[];
extern char g_DmgSourceHpRatioFmt[], g_DmgPropHpFmt[], g_DmgPropMpFmt[];
extern char g_DmgPropHpInverseFmt[], g_DmgConfuseOffFmt[], g_DmgSleepOffFmt[];
extern char g_DmgShellFmt[], g_DmgProtectFmt[], g_DmgCritFmt[];
extern char g_DmgCritMissFmt[], g_DmgGravImmunityFmt[], g_DmgZombieDrainFmt[];
extern char g_DmgWeakFmt[], g_DmgSameFmt[], g_DmgHalfFmt[];
extern char g_DmgNullFmt[], g_DmgAbsorbFmt[], g_DmgArmoredFmt[];
extern char g_DmgDefendFmt[], g_DmgBoostFmt[], g_DmgPowerBreakFmt[];
extern char g_DmgMagicBreakFmt[], g_DmgInvalidPhysicalFmt[], g_DmgInvalidMagicFmt[];
extern char g_DmgInvincibleFmt[], g_DmgReelStartFmt[], g_DmgReelBonusFmt[];
extern char g_DmgShatterFailFmt[], g_DmgPhysicalBoostFmt[], g_DmgPhysicalReductionFmt[];
extern char g_DmgMagicBoostFmt[], g_DmgMagicReductionFmt[], g_DmgHitSleepFmt[];
extern char g_DmgHitStoneFmt[], g_DmgHitDarkFmt[], g_DmgHitTableFmt[];
extern char g_DmgHitCalcFmt[], g_DmgHitFmt[], g_DmgMissFmt[];
extern char g_DmgThreatInvalidFmt[], g_DmgThreatCheckFmt[], g_DmgStatusCheckFmt[];
extern char g_DmgStoneRecoverMissFmt[], g_DmgZombieImmuneFmt[], g_DmgZombieDeathFmt[];
extern char g_DmgRelifeFmt[], g_DmgRecoverFmt[], g_DmgRecoverMissFmt[];
extern char g_DmgStoneSetMissFmt[], g_DmgConfuseFmt[], g_DmgProvokeFmt[];
extern char g_DmgThreatenFmt[], g_DmgBerserkStatusFmt[], g_DmgStoneFmt[];
extern char g_DmgSetFmt[], g_DmgSetMissFmt[], g_DmgCountRecoverFmt[];
extern char g_DmgCountRecoverMissFmt[], g_DmgCountMissFmt[], g_DmgCountSetFmt[];
extern char g_DmgGuardFmt[], g_DmgStatusMissFmt[], g_DmgCtbResetFmt[];
extern char g_DmgShatterRollFmt[], g_DmgExtraStatusFmt[], g_DmgSetMiss2Fmt[];
extern char g_DmgDelayImmunityFmt[], g_DmgStatUpFmt[], g_DmgStealRollFmt[];
extern char g_DmgStealItemFmt[], g_DmgStealEndFmt[], g_DmgDrainResultFmt[];
extern char g_DmgResultFmt[];
#endif

#ifdef FFX_BTL_LEGACY
int MsCalcCommandTarget(int casterId, u8 *targetCounts, u8 *hitsPerTarget, BattleActionData *command, int *targets, int *hitCount);
#else
int MsCalcCommandTarget(int casterId, u8 *targetCounts, u8 *hitsPerTarget, BattleActionData *command, int commandId, int *targets, int *hitCount);
#endif
int Battle_Steal(BtlChr *caster, BtlChr *target, BtlItemSlot *items, BtlDamageSlot *slot, int misses);
int Battle_StealGil(BtlChr *caster, BtlChr *target, BtlItemSlot *items, BtlDamageSlot *slot, int misses);

/* Queue each target's hits first, then return the combined drain to the caster. */
int MsCalcCommand(BattleCommand *command, int actionIndex) {
    int ret = 0;

    if (command != 0) {
        int caster_id = command->id;
        BtlChr *caster = MsGetChr(caster_id);
        int cmd_id;
        BattleActionData *cmd = MsGetCommand(caster_id, 0, -1, &command->actions[actionIndex], &cmd_id);

        caster->currentCommandId = cmd_id;
        caster->commandCtbCost = MsCalcCostCTB(command);
        if (actionIndex < command->actionCount && cmd != 0) {
            u8 targetCounts[0x20];
            u8 hitsPerTarget[0x20];
            int drain_vals[3];
            int hit_cnt = 0;
            int last_tgt = -1;
            int self_cnt = 0;
            BtlDamageSlot *drain_slot;
            int i;

            for (i = 0; i < 3; i++) {
                drain_vals[i] = 0;
            }
            drain_slot = 0;
            if ((cmd->flags >> BTL_ACTION_DRAIN) & 1) {
                drain_slot = MsAllocDamageSlot(caster);
                if (drain_slot != 0) {
                    drain_slot->id = caster_id;
                    drain_slot->sub = actionIndex;
                }
            }
#ifdef FFX_BTL_LEGACY
            command->actions[actionIndex].result = MsCalcCommandTarget(caster_id, targetCounts, hitsPerTarget, cmd, &command->actions[actionIndex].targets, &ret);
#else
            command->actions[actionIndex].result = MsCalcCommandTarget(caster_id, targetCounts, hitsPerTarget, cmd, cmd_id, &command->actions[actionIndex].targets, &ret);
#endif
            for (i = 0; i < BTL_CHR_MAX; i++) {
                if (targetCounts[i] != 0) {
                    if (drain_slot == 0 || i != caster_id) {
                        int misses = 0;
                        BtlChr *tgt;
                        BtlDamageSlot *slot;

                        last_tgt = i;
                        tgt = MsGetChr(last_tgt);
                        slot = MsAllocDamageSlot(tgt);
                        if (slot != 0) {
#ifndef FFX_TARGET_JP
                            tgt->overkillRemaining = tgt->params.overkillThreshold;
#endif
                            MsCalcDamage(caster_id, caster, last_tgt, tgt, cmd, cmd_id, slot, drain_vals, &hit_cnt, &misses, hitsPerTarget[last_tgt]);
                            slot->overdriveKind = cmd->overdriveKind;
                            slot->id = caster_id;
                            slot->sub = actionIndex;
                            if (((cmd->flags >> BTL_ACTION_TRANSFER_OVERDRIVE) & 1) && tgt->condition.bytes.stone == 0) {
                                slot->flags |= 1;
                            }
                            if ((cmd->flags >> BTL_ACTION_RAISES_OVERDRIVE) & 1) {
                                slot->raisesOverdrive = 1;
                            }
                            if ((cmd->flags >> BTL_ACTION_STEAL) & 1) {
                                Battle_Steal(caster, tgt, tgt->items, slot, misses);
                            } else {
                                slot->itemPending = 0;
                                slot->stolenQuantity = 0;
                                slot->stolenItem = 0;
                            }
#ifndef FFX_BTL_EARLY
                            if ((cmd->attackFlags >> BTL_ATTACK_STEAL_GIL) & 1) {
                                Battle_StealGil(caster, tgt, tgt->items, slot, misses);
                            } else {
                                slot->gilPending = 0;
                                slot->stolenGil = 0;
                            }
#endif
                            if (((cmd->flags >> BTL_ACTION_USE_WEAPON) & 1) &&
                                ((caster->params.abilityFlags[2] >> BTL_AB2_CAPTURE) & 1) && btl.battleType == 0) {
                                tgt->captureOnDeath = 1;
                            } else {
                                tgt->captureOnDeath = 0;
                            }
                        }
                    } else {
                        self_cnt++;
                    }
                }
            }
            if (drain_slot != 0) {
                if (hit_cnt != 0) {
                    MsCalcDrainResult(caster_id, caster, cmd, drain_slot, drain_vals, 0);
                } else if (self_cnt != 0) {
                    MsCalcDrainResult(caster_id, caster, cmd, drain_slot, drain_vals, 1);
                } else {
                    drain_slot->sub = 0;
                    drain_slot->id = BTL_NO_ACTOR;
                }
                if (cmd_id == BTL_CMD_LANCET && last_tgt >= 0) {
                    drain_slot->lastTarget = last_tgt;
                    drain_slot->flags |= 2;
                }
            }
        }
        caster->params.attackCount = ret;
    }
    return ret;
}

int DmgCalc(int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *cmd, int commandId,
            BtlDamageEntry *hit, int *drain, int *hits, int *misses, int *statusOut);
int DebugCanTakeDamage(int id);

int MsCalcDamage(int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *cmd, int commandId,
                 BtlDamageSlot *slot, int *drain, int *hits, int *misses, int count)
{
    int statusChanges;
    int total = 0;
    BtlDamageEntry *prev;
    int i;

    target->params.hpBeforeDamage = target->params.currentHp;
    target->params.mpBeforeDamage = target->params.currentMp;
    target->params.ctbBeforeDamage = target->params.ctb;
#ifdef FFX_TARGET_JP
    target->overkillRemaining = target->params.overkillThreshold;
#endif
    target->damageHp = 0;
    target->damageMp = 0;
    target->damageCtb = 0;
    if (slot->first != 0) {
        prev = &slot->ent[slot->first - 1];
    } else {
        prev = 0;
    }
    for (i = slot->first; i < slot->first + count; i++) {
        BtlDamageEntry *old = prev;

        prev = &slot->ent[i];
        SetUpDamageInfo(prev, old, target);
        total += DmgCalc(casterId, caster, targetId, target, cmd, commandId, prev, drain, hits, misses, &statusChanges);
    }
    if (DebugCanTakeDamage(targetId) != 0 && target->params.currentHp - total <= 0) {
        target->willDie = 1;
    } else {
        target->willDie = 0;
    }
    if (casterId == BTL_TIDUS && targetId <= BTL_SEYMOUR) {
        if (total < 0) {
            MsAddLoveParam(targetId, 1);
        } else if (total > 0) {
            MsAddLoveParam(targetId, -1);
        }
    }
    slot->count = slot->first + count;
    slot->statusChanges = statusChanges;
    return total;
}

/* Rank guards by HP, doubling the score for Sentinel and adding affinity for Tidus. */
int MsGetGuardChr(int id1, int id2) {
    int start;
    int i;
    int end;
    int best_val;
    int best_id;

    if (MsGetRamChrMonster(id2) != 0) {
        start = BTL_MON_TOP;
        end = BTL_MON_TOP + BTL_MON_COUNT;
    } else {
        start = 0;
        end = BTL_PLAYER_SLOTS;
    }
    best_val = -1;
    best_id = -1;
    for (i = start; i < end; i++) {
        BtlChr *c = MsGetChr(i);
        if (i != id1) {
            if (i != id2 && c->participation.bytes.active != 0 && (((c->params.statusFlags2 >> BTL_ST2_GUARD) & 1) || ((c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1)) && c->condition.bytes.death == 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
                int val = c->params.currentHp;
                val <<= (c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1;
                if (id2 == BTL_TIDUS) {
                    val += MsAddLoveParam(i, 0) / 2;
                }
                if (i == BTL_TIDUS) {
                    val += MsAddLoveParam(id2, 0) / 2;
                }
                if (best_val < val) {
                    best_val = val;
                    best_id = i;
                }
            }
        }
    }
    return (best_id < 0) ? id2 : best_id;
}

/* Assign hits, redirect physical attacks through guards, then resolve Reflect. */
#ifdef FFX_BTL_LEGACY
int MsCalcCommandTarget(int casterId, u8 *targetCounts, u8 *hitsPerTarget, BattleActionData *command, int *targets, int *hitCount) {
#else
int MsCalcCommandTarget(int casterId, u8 *targetCounts, u8 *hitsPerTarget, BattleActionData *command, int commandId, int *targets, int *hitCount) {
#endif
    int recipient;
    int hit_total = *hitCount;
    int tgt_mask = *targets;
    int hits;
    int reflect_mask;
    int new_mask;
    int can_reflect;
    int is_monster;
    int i;
    int sub;
    BtlChr *chr;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        targetCounts[i] = 0;
    }

    hits = command->hitCount;
    if ((command->flags >> BTL_ACTION_RANDOM_TARGETS) & 1) {
        int tmp_total = hit_total + hits;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            hitsPerTarget[i] = 0;
        }
        for (i = 0; i < hits; i++) {
            MsActTargetSearch(casterId, tgt_mask, BTL_STAT_ANY, 0, 5, 0, 1, &recipient);
            if (recipient != BTL_NO_ACTOR) {
                hitsPerTarget[recipient]++;
            }
        }
        hit_total = tmp_total;
    } else {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((tgt_mask >> i) & 1) {
                hitsPerTarget[i] = hits;
                hit_total += hits;
            } else {
                hitsPerTarget[i] = 0;
            }
        }
    }

    sub = (command->targeting >> 2) & 3;
    if ((command->attackFlags & BTL_TYPE_MASK) == BTL_TYPE_PHYSICAL && sub == 0) {
        new_mask = 0;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((tgt_mask >> i) & 1) {
                int cover_id;
                if (i == casterId) {
                    cover_id = i;
                } else {
                    cover_id = MsGetGuardChr(casterId, i);
                }
                new_mask |= 1 << cover_id;
                if (i != cover_id) {
                    btl.defenseState = 1;
                    chr = MsGetChr(cover_id);
                    chr->params.guardAttackerId = casterId;
                    chr->params.guardedId = i;
                    hitsPerTarget[cover_id] += hitsPerTarget[i];
                    hitsPerTarget[i] = 0;
                    MsGetChr(i)->params.useCurrentPos = 0;
                    if (cover_id == BTL_TIDUS && i <= BTL_SEYMOUR && MsGetRamChrMonster(casterId) == 1) {
                        MsAddLoveParam(i, 1);
                    }
                }
            }
        }
        tgt_mask = new_mask;
    }

    reflect_mask = 0;
    new_mask = 0;
    can_reflect = (command->flags >> BTL_ACTION_REFLECTABLE) & 1;
    is_monster = MsGetRamChrMonster(casterId);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((tgt_mask >> i) & 1) {
            recipient = i;
            chr = MsGetChr(i);
            if (can_reflect != 0 && (chr->params.statusTurns[BTL_REFLECT] != 0 || ((chr->params.autoStatus.timed >> BTL_REFLECT) & 1))) {
                reflect_mask |= 1 << i;
#ifdef FFX_TARGET_SEP28
                printf(g_MsReflectStatusFmt, can_reflect, chr->params.statusTurns[BTL_REFLECT], (chr->params.autoStatus.timed >> BTL_REFLECT) & 1);
#endif
                if (is_monster != MsGetRamChrMonster(i)) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsReflectCasterFmt, casterId, i, casterId);
#endif
                    recipient = casterId;
                    hitsPerTarget[recipient] += hitsPerTarget[i];
                    hitsPerTarget[i] = 0;
                } else {
#ifdef FFX_TARGET_SEP28
                    int cursor = is_monster == 0 ? BTL_SELECT_MONSTERS : BTL_SELECT_PARTY;
                    cursor = MsGetCursorTarget(casterId, cursor, command, 1);
#elif defined(FFX_BTL_LEGACY)
                    int cursor = MsGetCursorTarget(casterId, is_monster == 0 ? BTL_SELECT_MONSTERS : BTL_SELECT_PARTY, command, 1);
#else
                    int cursor = MsGetCursorTarget(casterId, is_monster == 0 ? BTL_SELECT_MONSTERS : BTL_SELECT_PARTY, command, commandId, 1);
#endif
                    MsActTargetSearch(casterId, cursor, BTL_STAT_ANY, 0, 6, 0, 1, &recipient);
                    if (recipient != BTL_NO_ACTOR) {
#ifdef FFX_TARGET_SEP28
                        printf(g_MsReflectTargetFmt, casterId, i, recipient, cursor);
#endif
                        hitsPerTarget[recipient] += hitsPerTarget[i];
                    }
                    hitsPerTarget[i] = 0;
                }
            }
            if (recipient != BTL_NO_ACTOR) {
                new_mask |= 1 << recipient;
                targetCounts[recipient]++;
                MsGetChr(recipient)->actionSourceId = casterId;
            }
        }
    }
    if (reflect_mask != 0) {
        btl.reflected = 1;
    }
    btl.requestedTargets = new_mask;
    *targets = new_mask;
    *hitCount = hit_total;
    return reflect_mask;
}

/* The three status tables classify changes for the hit reaction.
 * The applied side also counts the outcome of each attempt, including removals. */
typedef struct BattleEffectCounts {
    int withoutFlag40;
    int withFlag40;
    int withFlag20;
    int death;
    int changed;
    int immune;
    int missed;
    int withFlag80;
} BattleEffectCounts;

typedef union BattleEffectBuffer {
    BattleEffectCounts counts;
    int all[8];
} BattleEffectBuffer;

typedef union BattleHitFailures {
    int all[2];
    struct {
        int blocked;
        int missed;
    } byType;
} BattleHitFailures;

void DmgCalc_QueueRemoveStatusOnHit(int unused, BtlChr *c, BattleActionData *act, BattleEffectCounts *unused2, BattleEffectCounts *cnt, BtlDamageEntry *b);
void DmgCalc_ShatterFail(BtlChr *unused, BtlDamageEntry *hit, int oldStatusFlags, int *changed, BattleEffectCounts *cnt, int *damage);
int DmgCalc_InflictStatus(int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *cmd, BattleEffectCounts *applied, BattleEffectCounts *removed, BtlDamageEntry *res, int flags, int *p_dmg, int *threatened);
int DmgCalc_InflictStatus_Extra(int id, BtlChr *caster, int targetId, BtlChr *c, BattleActionData *cmd, BattleEffectCounts *applied, BattleEffectCounts *cleared, BtlDamageEntry *out,
                  int ret_val, int *damage, int mask);
#ifdef FFX_BTL_EARLY
s32 DmgCalc_Bribe(BtlChr *target, BattleActionData *command, BattleEffectCounts *counts, BtlDamageEntry *hit);
#else
s32 DmgCalc_Bribe(int targetId, BtlChr *target, BattleActionData *command, BattleEffectCounts *counts, BtlDamageEntry *hit);
#endif
int DmgCalc_DelayImmunity(BtlChr *c, int *damage, BattleEffectCounts *applied, BattleEffectCounts *unused, int hitFlags, int threatened);
int DmgCalc_ResultType(int casterId, int targetId, int mode, int armored, int defense, int magicDefense, int *damage, BattleEffectCounts *applied, BattleEffectCounts *removed, BattleActionData *command,
#ifndef FFX_BTL_LEGACY
    int statusFlags,
#endif
    int sleepTurns, int hitFlags, int effectFlags, BattleHitFailures *failures);
int DmgCalc_HitKind(int effectFlags, BattleHitFailures *failures);
int DmgCalc_Threaten(BtlChr *target, BtlDamageEntry *act, u32 *flags, u32 mask, int hitFlags, BattleHitFailures *cnt, int *damage);
int DmgCalc_GravImmunity(BtlChr *c, int kind, u32 *flags, u32 mask, BattleHitFailures *cnt, int ret);
int DmgCalc_DmgImmunity(BtlChr *c, BattleActionData *act, u32 *flags, u32 mask, BattleHitFailures *cnt, int ret);
int DmgCalc_CheckCounter(int queue, int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *act, int *unused_damage);
int DmgCalc_CheckNuls(BattleActionData *command, int mask, BtlDamageEntry *f);
int DmgCalc_CheckHit(BtlChr *src, BtlChr *dst, BattleActionData *act, BtlDamageEntry *b, int mode);
int DmgCalc_ShieldBoost(BtlChr *c, u32 *flags, int dmg);
int DmgCalc_Shell(BattleActionData *act, u32 *flags, int *mode, BtlDamageEntry *f, int dmg);
int DmgCalc_Protect(BattleActionData *act, u32 *flags, int *mode, BtlDamageEntry *f, int dmg);
int DmgCalc_Crit(BtlChr *c, BtlChr *c2, BattleActionData *act, u32 *flags, int dmg);
int DmgCalc_Berserk(BtlChr *c, int dmg);
int DmgCalc_MagicBooster(BtlChr *c, BattleActionData *t, int kind, int *dmg);
int DmgCalc_Alchemy(BtlChr *c, BattleActionData *act, int commandId, int formula, int dmg);
int DmgCalc_StatBoostAbility(int casterId, int targetId, BattleActionData *act, int dmg);
int DmgCalc_ApplyZombieDrainInteraction(BtlChr *c, BattleActionData *a, BtlDamageEntry *b, int dmg);
int DmgCalc_Elem(BtlChr *c, BattleActionData *unused_a1, int mask, int dmg);
int DmgCalc_Armored(BtlChr *caster, BtlChr *target, BattleActionData *cmd, BtlDamageEntry *hit, int *armored, int dmg);
int DmgCalc_Defend(BtlChr *c, BattleActionData *a, u32 *flags, BtlDamageEntry *b, int dmg);
int DmgCalc_PowerMagicBreak(BtlChr *c, BattleActionData *act, int dmg);
int DmgCalc_ReelBonus(BtlChr *c, int dmg);
u32 DmgCalc_Delay(BtlChr *c, BattleActionData *act, u32 flags, int *damage);
u32 DmgCalc_NoDamageDeath(BtlChr *unused, BtlDamageEntry *hit, int oldStatusFlags, u32 flags, int *damage);
void DmgCalc_ApplyStatUpBuffs(BtlChr *unused, BtlChr *chr, const BattleActionData *effect);
int DmgCalc_MarkDamaged(int unused, BtlChr *c, BattleActionData *act, int *damage, int force);

int DmgCalc(int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *cmd, int commandId,
            BtlDamageEntry *hit, int *drainOut, int *hits, int *misses, int *statusOut) {
    BtlDamageEntry *res = hit;
    int *drain = drainOut;
    int *statusChanges = statusOut;
    int dmg_arr[3];
    BattleEffectBuffer applied;
    BattleEffectBuffer removed;
    BattleHitFailures failures;
    int defense;
    int magicDefense;
    int hit_flags;
    int mode_flag;
    int dmg;
    int eff_flags;
    int armored;
    int threatened;
    int formula;
    int power;
    int elements;
    int status_mask;
#ifndef FFX_BTL_LEGACY
    int tmp_mask;
#endif
    int counter;
    int orig_hit_flags;
    int reaction;
    int overkillThreshold;
    int max_dmg;
    int i;
    int useWeapon;
    int *p_dmg;
#ifdef FFX_BTL_LEGACY
    enum { forcedDamageCount = 3 }; /* HP, MP and CTB */
#else
    enum { forcedDamageCount = 2 }; /* HP and MP */
#endif

    for (i = 0; i < 8; i++) {
        applied.all[i] = 0;
        removed.all[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        failures.all[i] = 0;
    }
    p_dmg = dmg_arr;
    overkillThreshold = target->params.overkillThreshold;
    defense = target->params.defense;
    magicDefense = target->params.magicDefense;
    useWeapon = (cmd->flags >> BTL_ACTION_USE_WEAPON) & 1;
#ifndef FFX_BTL_LEGACY
    tmp_mask = cmd->statusMask;
#endif
    threatened = 0;
    orig_hit_flags = 0;
    hit_flags = 0;
    eff_flags = 0;
    armored = 0;
    dmg_arr[0] = 0;
    dmg_arr[1] = 0;
    dmg_arr[2] = 0;
    mode_flag = 0;
    if (useWeapon) {
#ifndef FFX_BTL_LEGACY
        u32 w_stat;
#endif
        formula = caster->params.damageFormula;
        elements = cmd->elements | caster->params.attackElements;
        power = caster->params.attackPower;
#ifdef FFX_BTL_LEGACY
        status_mask = cmd->statusMask | caster->params.attackStatusFlags;
#else
        w_stat = caster->params.attackStatusFlags;
        if (((tmp_mask >> BTL_ST2_DISTILL_POWER) & 1) || ((tmp_mask >> BTL_ST2_DISTILL_MANA) & 1) || ((tmp_mask >> BTL_ST2_DISTILL_SPEED) & 1) || ((tmp_mask >> BTL_ST2_DISTILL_MOVE) & 1) || ((tmp_mask >> BTL_ST2_DISTILL_ABILITY) & 1)) {
            w_stat &= ~2U;
            w_stat &= ~4U;
            w_stat &= ~8U;
            w_stat &= ~0x10U;
            w_stat &= ~0x20U;
        }
        status_mask = tmp_mask | w_stat;
#endif
    } else {
#ifndef FFX_BTL_LEGACY
        status_mask = tmp_mask;
#endif
        formula = cmd->damageFormula;
        power = cmd->power;
        elements = cmd->elements;
#ifdef FFX_BTL_LEGACY
        status_mask = cmd->statusMask;
#endif
    }

    /* Query Evade & Counter before checking accuracy. Queue the response after the hit. */
    counter = DmgCalc_CheckCounter(0, casterId, caster, targetId, target, cmd, 0);
    if (DmgCalc_CheckNuls(cmd, elements, res) != 0) {
        failures.byType.blocked++;
        mode_flag = 2;
        hit_flags = cmd->damageFlags;
        reaction = DmgCalc_ResultType(casterId, targetId, cmd->attackFlags & BTL_TYPE_MASK, 0, 0, 0, dmg_arr, &applied.counts, &removed.counts, cmd,
#ifndef FFX_BTL_LEGACY
            0,
#endif
            res->statusTurns[BTL_SLEEP], hit_flags, eff_flags, &failures);
    } else {
        int r = DmgCalc_CheckHit(caster, target, cmd, res, counter);
        counter = 1;
        if (r == counter) {
            mode_flag = counter;
            (*misses)++;
            if (casterId == targetId) {
                reaction = ((cmd->attackFlags & BTL_TYPE_MASK) != BTL_TYPE_MAGICAL) ? 0x11 : 1;
            } else {
                reaction = 1;
            }
            failures.byType.missed++;
        } else if (r == 2) {
            (*misses)++;
#ifdef FFX_TARGET_SEP28
            counter = 0;
            reaction = 0;
#else
            reaction = 0;
            counter = 0;
#endif
            failures.byType.missed++;
        } else {
            int previousStatus;
            (*hits)++;
            hit_flags = cmd->damageFlags;
            orig_hit_flags = hit_flags;
            eff_flags = hit_flags;
            if (power != 0) {
                if (hit_flags & BTL_DAMAGE_HP) {
                    dmg = 0;
                    DmgCalc_QueueRemoveStatusOnHit(targetId, target, cmd, &applied.counts, &removed.counts, res);
                    dmg = MsCalcDamageCommand(caster, target, cmd, formula, power, res->statusFlags,
                        BTL_DAMAGE_HP, counter - btl.debugNoVariance, &defense, &magicDefense, dmg);
                    dmg = DmgCalc_ShieldBoost(target, &hit_flags, dmg);
                    dmg = DmgCalc_Shell(cmd, &hit_flags, &mode_flag, res, dmg);
                    dmg = DmgCalc_Protect(cmd, &hit_flags, &mode_flag, res, dmg);
                    if (btl.debugNoCrit == 0) {
                        dmg = DmgCalc_Crit(caster, target, cmd, &hit_flags, dmg);
                    }
                    dmg = DmgCalc_Berserk(caster, dmg);
                    DmgCalc_MagicBooster(caster, cmd, commandId, &dmg);
                    dmg = DmgCalc_Alchemy(caster, cmd, commandId, formula, dmg);
                    dmg = DmgCalc_StatBoostAbility(casterId, targetId, cmd, dmg);
                    dmg = DmgCalc_GravImmunity(target, formula, &eff_flags, BTL_DAMAGE_HP, &failures, dmg);
                    dmg = DmgCalc_ApplyZombieDrainInteraction(caster, cmd, res, dmg);
                    dmg = DmgCalc_Elem(target, cmd, elements, dmg);
                    dmg = DmgCalc_Armored(caster, target, cmd, res, &armored, dmg);
                    dmg = DmgCalc_Defend(target, cmd, &hit_flags, res, dmg);
                    dmg = DmgCalc_PowerMagicBreak(caster, cmd, dmg);
                    dmg = DmgCalc_DmgImmunity(target, cmd, &eff_flags, BTL_DAMAGE_HP, &failures, dmg);
                    dmg = DmgCalc_ReelBonus(caster, dmg);
                    dmg_arr[0] = dmg;
                }
                if (hit_flags & BTL_DAMAGE_MP) {
                    dmg = 0;
                    dmg = MsCalcDamageCommand(caster, target, cmd, formula, power, res->statusFlags,
                        BTL_DAMAGE_MP, 1 - btl.debugNoVariance, 0, 0, 0);
                    DmgCalc_MagicBooster(caster, cmd, commandId, &dmg);
                    dmg = DmgCalc_Alchemy(caster, cmd, commandId, formula, dmg);
                    if (dmg > 0 && dmg > target->params.mpBeforeDamage) {
                        dmg = target->params.mpBeforeDamage;
                    }
                    dmg = DmgCalc_ApplyZombieDrainInteraction(caster, cmd, res, dmg);
                    dmg_arr[1] = dmg;
                }
                if (hit_flags & BTL_DAMAGE_CTB) {
                    /* Keep the unsigned complement used by the EE mask load. */
                    eff_flags &= ~(u32)BTL_DAMAGE_CTB;
                    dmg = 0;
                    dmg = MsCalcDamageCommand(caster, target, cmd, formula, power, res->statusFlags,
                        BTL_DAMAGE_CTB, 1 - btl.debugNoVariance, 0, 0, 0);
                    dmg = DmgCalc_ApplyZombieDrainInteraction(caster, cmd, res, dmg);
                    dmg_arr[2] = dmg;
                }
            }
            hit_flags = DmgCalc_Delay(target, cmd, hit_flags, dmg_arr);
            hit_flags = DmgCalc_Threaten(target, res, &eff_flags, BTL_DAMAGE_CTB, hit_flags, &failures, dmg_arr);
            previousStatus = res->statusFlags;
            if (btl.noStatusChange == 0) {
                hit_flags = DmgCalc_InflictStatus(casterId, caster, targetId, target, cmd, &applied.counts, &removed.counts, res, hit_flags, p_dmg, &threatened);
                hit_flags = DmgCalc_InflictStatus_Extra(casterId, caster, targetId, target, cmd, &applied.counts, &removed.counts, res, hit_flags, p_dmg, status_mask);
                if (!((res->statusFlags >> BTL_ST_STONE) & 1)) {
                    res->specialBuffs |= cmd->specialBuffs;
                }
            }
            DmgCalc_ShatterFail(target, res, previousStatus, &eff_flags, &applied.counts, dmg_arr);
            DmgCalc_DelayImmunity(target, dmg_arr, &applied.counts, &removed.counts, hit_flags, threatened);
            orig_hit_flags = hit_flags;
            hit_flags = DmgCalc_NoDamageDeath(target, res, previousStatus, orig_hit_flags, dmg_arr);
            DmgCalc_ApplyStatUpBuffs(caster, target, cmd);
#ifdef FFX_BTL_EARLY
            DmgCalc_Bribe(target, cmd, &applied.counts, res);
#else
            DmgCalc_Bribe(targetId, target, cmd, &applied.counts, res);
#endif
            reaction = DmgCalc_ResultType(casterId, targetId, cmd->attackFlags & BTL_TYPE_MASK, armored, defense, magicDefense, dmg_arr, &applied.counts, &removed.counts, cmd,
#ifndef FFX_BTL_LEGACY
                res->statusFlags,
#endif
                res->statusTurns[BTL_SLEEP], hit_flags, eff_flags, &failures);
        }
    }

    if (counter != 0) {
        DmgCalc_CheckCounter(1, casterId, caster, targetId, target, cmd, dmg_arr);
    }
    if (btl.forceDamage1 != 0) {
        for (i = 0; i < forcedDamageCount; i++) {
            if ((hit_flags >> i) & 1) {
                p_dmg[i] = 1;
            }
        }
    }
    if (btl.forceDamage10000 != 0) {
        for (i = 0; i < forcedDamageCount; i++) {
            if ((hit_flags >> i) & 1) {
                p_dmg[i] = 10000;
            }
        }
    }
    if (btl.forceDamage100000 != 0) {
        for (i = 0; i < forcedDamageCount; i++) {
            if ((hit_flags >> i) & 1) {
                p_dmg[i] = 100000;
            }
        }
    }
    max_dmg = ((caster->params.abilityFlags[1] >> BTL_AB1_BREAK_DAMAGE_LIMIT) & 1) ? BREAK_DAMAGE_CAP : DAMAGE_CAP;
    if ((cmd->attackFlags >> BTL_ATTACK_CAP_99999) & 1) {
        max_dmg = BREAK_DAMAGE_CAP;
    } else if ((cmd->attackFlags >> BTL_ATTACK_CAP_9999) & 1) {
        max_dmg = DAMAGE_CAP;
    }
    if (((caster->params.specialBuffs >> 3) & 1) && (hit_flags & BTL_DAMAGE_HP)) {
        dmg = dmg_arr[0];
        if (dmg > 0 && dmg < DAMAGE_CAP) {
            dmg_arr[0] = DAMAGE_CAP;
        } else if (dmg < 0 && dmg > -DAMAGE_CAP) {
            dmg_arr[0] = -DAMAGE_CAP;
        }
    }
    {
        s32 *totals = &target->damageHp;
        s32 *remaining = &target->params.hpBeforeDamage;
        s32 *p_res = res->value;
        for (i = 0; i < 3; i++) {
            dmg = p_dmg[i];
            if (dmg < -max_dmg) {
                dmg = -max_dmg;
            } else if (dmg > max_dmg) {
                dmg = max_dmg;
            }
            p_res[i] = dmg;
            totals[i] += dmg;
            remaining[i] -= dmg;
            if (drain != 0) {
                drain[i] -= dmg;
            }
            if (remaining[i] < 0) {
                remaining[i] = 0;
            }
        }
    }
    if (overkillThreshold - res->value[0] <= 0) {
        hit_flags |= BTL_HIT_OVERKILL_THRESHOLD;
    }
    {
        res->result = reaction;
        res->hitKind = DmgCalc_HitKind(eff_flags, &failures);
        res->hitFlags = hit_flags;
        res->effectFlags = eff_flags;
        res->mode = mode_flag;
        res->originalHitFlags = orig_hit_flags;
    }
    res->baseDamage = MsCalcDamageCommand(caster, target, cmd, formula, power, 0, BTL_DAMAGE_HP, 0, 0, 0, 0);
    res->appliedFlag80 = applied.counts.withFlag80;
    DmgCalc_MarkDamaged(casterId, caster, cmd, res->value, applied.counts.changed);
    if (removed.counts.death != 0) {
        caster->actionKind = 7;
    }
    if (statusChanges != 0) {
        *statusChanges = applied.counts.changed;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_DmgCalcStatusFmt, applied.counts.withoutFlag40, removed.counts.withoutFlag40,
           applied.counts.withFlag40, removed.counts.withFlag40, applied.counts.withFlag20, removed.counts.withFlag20,
           applied.counts.death, removed.counts.death, applied.counts.changed, applied.counts.immune,
           applied.counts.missed, applied.counts.withFlag80, failures.byType.blocked, failures.byType.missed);
    printf(g_DmgCalcCommandFmt, casterId, targetId, formula, power, reaction, res->hitKind, hit_flags, eff_flags);
    printf(g_DmgCalcValuesFmt, res->value[0], res->value[1], res->value[2]);
#endif
    return res->value[0];
}

int DmgCalc_MarkDamaged(int unused, BtlChr *c, BattleActionData *act, int *damage, int force) {
    int r = 0;
    if ((act->attackFlags >> BTL_ATTACK_HEALS) & 1) {
        if (damage[0] < 0 || damage[1] < 0 || damage[2] < 0) r = 1;
    } else {
        if (damage[0] > 0 || damage[1] > 0 || damage[2] > 0) r = 1;
    }
    if (force) r = 1;
    if (r) c->params.gainHit = 1;
    return r;
}

int MsCalcMagic(BattleCommand *command, int idx) {
    int commandId;
    if (command != 0) {
        int id = command->id;
        BtlChr *c = MsGetChr(id);
        BattleActionData *t;
        int mp;
        int lim;

        if (c->params.mimicPending != 0) {
            commandId = BTL_CMD_COPYCAT;
            t = MsGetCommand(id, 0, -1, 0, &commandId);
            mp = MsCheckUseCommand(id, t, 0);
            if (command->actionIndex != 0) {
                mp = 0;
            }
        } else {
            t = MsGetCommand(id, 0, BTL_CMD_QUICK_POCKETS, &command->actions[idx], &commandId);
            mp = MsCheckUseCommand(id, t, 0);
        }
        lim = 0;
        if (g_BtlDebugNoCost == 0) {
            if (t != 0) {
                lim = t->overdriveCost;
            }
        }
        if (t != 0 && t->overdriveCost != 0) {
            c->params.usingOverdrive = 1;
        } else {
            c->params.usingOverdrive = 0;
        }
        if (c->params.currentMp >= mp && mp >= 0 && c->params.overdrive >= lim && lim >= 0) {
            c->params.useMp = mp;
            c->params.useOverdrive = lim;
            return -1;
        }
    }
    return 0;
}

void MsUseChrMpLimit(int id) {
    BtlChr *c = MsGetChr(id);
    c->params.currentMp = MsCheckRange(c->params.currentMp - c->params.useMp, 0, BTL_MP_BREAK_CAP);
    c->params.overdrive = MsCheckRange(c->params.overdrive - c->params.useOverdrive, 0, c->params.maxOverdrive);
    if (c->params.useOverdrive != 0) {
        MsSummonLimitLoad(c);
        MsLimitTidusLearn(id);
    }
    c->params.useMp = 0;
    c->params.useOverdrive = 0;
}

int DmgCalc_ShieldBoost(BtlChr *c, u32 *flags, int dmg) {
    u16 f = c->params.statusFlags2;
    if ((f >> BTL_ST2_SHIELD) & 1) {
        c->params.blockedHit = 1;
        dmg /= 4;
        *flags |= BTL_HIT_SHIELD;
    }
    if ((f >> BTL_ST2_BOOST) & 1) {
        dmg = dmg * 3 / 2;
    }
    return dmg;
}

int DmgCalc_Berserk(BtlChr *c, int dmg) {
    if (((c->params.statusFlags >> BTL_ST_BERSERK) & 1) && c->currentCommandId == c->params.forcedCommand) {
        dmg = dmg * 3 / 2;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgBerserkFmt, dmg);
#endif
    }
    return dmg;
}

int DmgCalc_MagicBooster(BtlChr *c, BattleActionData *t, int kind, int *dmg) {
    int r = 0;
    if (kind == BTL_CMD_AUTO_LIFE) {
        if (c->params.autoLifeBoosted != 0) {
            c->params.autoLifeBoosted = 0;
            if (dmg != 0) {
                *dmg = *dmg * 3 / 2;
            }
        }
    } else if (((c->params.abilityFlags[0] >> BTL_AB0_MAGIC_BOOSTER) & 1) && (u32)(t->submenu - 1) < 2) {
        if (dmg != 0) {
            *dmg = *dmg * 3 / 2;
        }
        r = -1;
    }
    return r;
}

int DmgCalc_Alchemy(BtlChr *c, BattleActionData *act, int commandId, int formula, int dmg) {
    if (((c->params.abilityFlags[0] >> BTL_AB0_ALCHEMY) & 1) && (commandId >> 12) == TABLE_ITEM &&
        ((act->attackFlags >> BTL_ATTACK_HEALS) & 1)) {
        if (formula == BTL_FORMULA_FIXED || formula == BTL_FORMULA_MAX_RATIO) {
            dmg <<= 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgAlchemyFmt, dmg, formula);
#endif
        }
    }
    return dmg;
}

int MsCheckUseCommand(int id, BattleActionData *t, int add) {
    BtlChr *c;
    int v;

    if (t != 0) {
        c = MsGetChr(id);
        if (t->overdriveCost != 0 && (c->params.overdrive < c->params.maxOverdrive || ((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1)) && g_BtlDebugNoCost == 0) {
            return -1;
        }
        if (((t->flags >> BTL_ACTION_BLOCKED_BY_SILENCE) & 1) && c->params.statusTurns[BTL_SILENCE] != 0) {
            return -1;
        }
        v = MsGetCommandMP(id, t);
        if (MsGetRamChrMonster(id) == 1 || g_BtlDebugFreeMp != 0) {
            v = 0;
            add = 0;
        }
        return (c->params.currentMp < v + add) ? -1 : v;
    }
    return -1;
}

int MsGetCommandMP(int id, BattleActionData *t) {
    int mp = 0;
    if (t != 0) {
        BtlChr *c = MsGetChr(id);
        int mul;
        int div;
        int add;

        if (c->params.useMp0 == 0) {
            mp = t->mpCost;
        }
        mul = 1;
        div = 1;
        add = 0;
        if ((c->params.abilityFlags[0] >> BTL_AB0_HALF_MP) & 1) {
            div = 2;
            add = 1;
        }
        if ((c->params.abilityFlags[0] >> BTL_AB0_ONE_MP) & 1) {
            if (mp != 0) {
                mp = 1;
                div = 1;
                add = 0;
            }
        }
        if (DmgCalc_MagicBooster(c, t, 0, 0) != 0) {
            mul = 2;
            add = 0;
        }
        mp = (mp * mul + add) / div;
        if ((c->params.specialBuffs >> 2) & 1) {
            mp = 0;
        }
    }
    return mp;
}

BattleActionData *MsGetCommand(int id, int logError, int stop_cmd, const BattleAction *cmd_list, int *io_cmd) {
    int count = (cmd_list != 0) ? 2 : 1;
    int found_cmd = 0;
    int i = 0;
    BattleActionData *res = 0;

    for (; i < count; i++) {
        int cmd;
        BattleActionData *t;
        int sub;

        if (cmd_list != 0) {
            cmd = cmd_list->commandIds[i];
        } else {
            cmd = 0xFF;
            if (io_cmd != 0) {
                cmd = *io_cmd;
            }
        }
        sub = cmd & TABLE_ROW_MASK;
        t = 0;
        switch (cmd >> 12) {
        case TABLE_COMMAND:
            /* The action is the first member. Preserve a null result from the table lookup. */
            t = (BattleActionData *)MsGetRomPlyCommand(sub, 0);
            break;
        case 4:
            t = MsGetRomMonCommand1(sub, 0);
            break;
        case 6:
            t = MsGetRomMonCommand2(sub, 0);
            break;
        case TABLE_ITEM:
            t = (BattleActionData *)MsGetRomItem(sub, 0);
            break;
        }
        if (t != 0) {
            int kind = t->menuFlags & 0xF8;
            if (res == 0 || (kind != 8 && kind != 0x10)) {
                res = t;
                found_cmd = cmd;
            }
        }
#ifdef FFX_BTL_LEGACY
        if (cmd == BTL_CMD_MIX || cmd == BTL_CMD_SPARE_CHANGE || cmd == BTL_CMD_BRIBE) {
#else
        if (cmd == BTL_CMD_MIX || cmd == BTL_CMD_SPARE_CHANGE || cmd == BTL_CMD_BRIBE || cmd == stop_cmd) {
#endif
            break;
        }
    }
    if (io_cmd != 0) {
        if (res != 0) {
            *io_cmd = found_cmd;
        } else {
            *io_cmd = 0;
        }
    }
#ifdef FFX_TARGET_SEP28
    if (res == 0 && logError != 0) {
        printf(g_DmgCommandErrorFmt, (u32)res, id, cmd_list->commandIds[0], cmd_list->commandIds[1], cmd_list->targets);
    }
#endif
    return res;
}

/* The ATEL query returns damage masks directly but normalizes element tests to 0 or 1. */
s32 MsGetComInfo(s32 id, s32 commandId, s32 property) {
    BtlChr *caster;
    BattleActionData *cmd;
    s32 result;
    s32 elements;
    s32 formula;

    cmd = MsGetComData(commandId, 0);
    result = 0;
    if (cmd != 0) {
        caster = MsGetChr(id);
        if ((cmd->flags >> BTL_ACTION_USE_WEAPON) & 1) {
            formula = caster->params.damageFormula;
            elements = cmd->elements | caster->params.attackElements;
        } else {
            formula = cmd->damageFormula;
            elements = cmd->elements;
        }
        switch (property) {
        case 0:
            result = formula;
            break;
        case 1:
            result = cmd->attackFlags & BTL_TYPE_MASK;
            break;
        case 10:
            result = (cmd->targeting >> 2) & 3;
            break;
        case 2:
            result = cmd->damageFlags & BTL_DAMAGE_HP;
            break;
        case 3:
            result = cmd->damageFlags & BTL_DAMAGE_MP;
            break;
        case 4:
            result = cmd->damageFlags & BTL_DAMAGE_CTB;
            break;
        case 5:
            /* Keep shift-and-mask here. Boolean tests change the result register. */
            result = (elements >> 4) & 1; /* Holy */
            break;
        case 6:
            result = (elements >> 3) & 1; /* Water */
            break;
        case 7:
            result = (elements >> 2) & 1; /* Thunder */
            break;
        case 8:
            result = (elements >> 1) & 1; /* Ice */
            break;
        case 9:
            result = elements & BTL_ELEM_FIRE;
            break;
        }
    }
    return result;
}

/* Hit and status checks use separate banks of 16 RNG streams. Aeons share one stream per bank. */
int MsGetRndChr(int id, int kind) {
    int off = 0;
    int v;
    switch (kind) {
    case 1: off = 0x10; break;
    case 2: off = 0x20; break;
    }
    if (MsGetRamChrMonster(id) == 0) {
        if (MsGetRamChrSummon(id) != 0) {
            v = 0x1B;
        } else {
            v = id + 0x14;
        }
    } else {
        v = id + 8;
    }
    return v + off;
}

int MsSetChrImageDamageAttack(BtlChr *c) {
    int a = MsCalcDamageCommand(c, c, 0, BTL_FORMULA_STRENGTH_LIMIT, 16, 0, BTL_DAMAGE_HP, 0, 0, 0, 0);
    int b = MsCalcDamageCommand(c, c, 0, BTL_FORMULA_MAGIC_LIMIT, 16, 0, BTL_DAMAGE_HP, 0, 0, 0, 0);
    if (b < a) b = a;
    return c->params.expectedDamage = b;
}

/* Compute one damage channel. A neutral variance multiplier is 256, and healing is negative. */
int MsCalcDamageCommand(BtlChr *src, BtlChr *dst, const BattleActionData *cmd, int formula, int power,
                        int targetStatus, int channel, int useVariance, int *out_def, int *out_mdef, int initialDamage)
{
    u16 flags = targetStatus;
    int cur_val = 0;
    int max_val = 0;
    int ret = initialDamage;
    int rnd_id;
    int def;
    int mdef;
    int rnd;
    int s;

    rnd_id = MsGetRndChr(src->id, 0);
    def = dst->params.defense;
    mdef = dst->params.magicDefense;
    switch (channel) {
    case BTL_DAMAGE_HP:
        cur_val = dst->params.hpBeforeDamage;
        max_val = dst->params.maxHp;
        break;
    case BTL_DAMAGE_MP:
        cur_val = dst->params.mpBeforeDamage;
        max_val = dst->params.maxMp;
        break;
    case BTL_DAMAGE_CTB:
        cur_val = dst->params.ctbBeforeDamage;
        max_val = dst->params.baseCtb;
        break;
    }
    if (cmd != 0 && (cmd->damageFlags & BTL_DAMAGE_HP)) {
        if ((flags >> BTL_ST_ARMOR_BREAK) & 1) {
            def = 0;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgArmorBreakFmt);
#endif
        }
        if ((flags >> BTL_ST_MENTAL_BREAK) & 1) {
            mdef = 0;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgMentalBreakFmt);
#endif
        }
    }
    if (useVariance != 0) {
        rnd = (brnd(rnd_id) & 0x1F) + 0xF0;
    } else {
        rnd = 0x100;
    }
    switch (formula) {
    case BTL_FORMULA_PHYSICAL: {
        int base;
        int d_num;
        int v;

        s = src->params.strength + src->params.statLevels[0];
        base = (s * s * s) / 32 + 30;
        d_num = 730 - (def * 51 - (def * def) / 11) / 10;
        v = base * d_num / 730;
        v = v * (15 - dst->params.statLevels[0]) / 15;
        ret = (v * power / 16) * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPhysicalFmt, ret, power, src->params.strength, src->params.statLevels[0], def, dst->params.statLevels[0]);
        }
#endif
        break;
    }
    case BTL_FORMULA_IGNORE_DEFENSE:
        s = src->params.strength + src->params.statLevels[0];
        ret = ((((s * s * s) / 32 + 30) * power) / 16) * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPhysicalIgnoreFmt, ret, power, src->params.strength, src->params.statLevels[0]);
        }
#endif
        break;
    case BTL_FORMULA_MAGIC: {
        int base;
        int d_num;
        int v;

        s = src->params.magic + src->params.statLevels[2];
        base = ((s * s) / 6 + power) * power / 4;
        d_num = 730 - (mdef * 51 - (mdef * mdef) / 11) / 10;
        v = base * d_num / 730;
        v = v * (15 - dst->params.statLevels[2]) / 15;
        ret = v * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMagicFmt, ret, power, src->params.magic, src->params.statLevels[2], mdef, dst->params.statLevels[2]);
        }
#endif
        break;
    }
    case BTL_FORMULA_IGNORE_MAGIC_DEFENSE:
        s = src->params.magic + src->params.statLevels[2];
        ret = ((((s * s) / 6 + power) * power) / 4) * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMagicIgnoreFmt, ret, power, src->params.magic, src->params.statLevels[2]);
        }
#endif
        break;
    case BTL_FORMULA_CURRENT_RATIO:
        ret = cur_val * power / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgCurrentRatioFmt, ret, power, cur_val);
        }
#endif
        break;
    case BTL_FORMULA_FIXED:
        ret = power * 50;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgFixedFmt, ret, power);
        }
#endif
        break;
    case BTL_FORMULA_MAGIC_RECOVERY:
        ret = ((src->params.magic + src->params.statLevels[2] + power) / 2) * power * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMagicRecoveryFmt, ret, power, src->params.magic, src->params.statLevels[2]);
        }
#endif
        break;
    case BTL_FORMULA_MAX_RATIO:
        ret = max_val * power / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMaxRatioFmt, ret, power, max_val);
        }
#endif
        break;
    case BTL_FORMULA_FIXED_RANDOM: {
        int tmp = rnd * 50;

        ret = power * tmp / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgFixedRandomFmt, ret, power);
        }
#endif
        break;
    }
    case BTL_FORMULA_MAX_MP_RATIO:
        ret = (u32)(dst->params.maxMp * power) / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMaxMpRatioFmt, ret, power, dst->params.maxMp);
        }
#endif
        break;
    case BTL_FORMULA_BASE_CTB_RATIO:
        ret = dst->params.baseCtb * power / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMaxCtbRatioFmt, ret, power, dst->params.baseCtb);
        }
#endif
        break;
    case BTL_FORMULA_CURRENT_MP_RATIO:
        ret = dst->params.mpBeforeDamage * power / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgCurrentMpRatioFmt, ret, power, dst->params.mpBeforeDamage);
        }
#endif
        break;
    case BTL_FORMULA_CURRENT_CTB_RATIO:
        ret = dst->params.ctbBeforeDamage * power / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgCurrentCtbRatioFmt, ret, power, dst->params.ctbBeforeDamage);
        }
#endif
        break;
    case BTL_FORMULA_STRENGTH_LIMIT:
        s = src->params.strength;
        ret = (((s * s * s) / 32 + 30) * power) / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPhysicalLimitFmt, ret, power, src->params.strength);
        }
#endif
        return ret;
    case BTL_FORMULA_MAGIC_LIMIT:
        s = src->params.magic;
        ret = (((s * s * s) / 32 + 30) * power) / 16;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMagicLimitFmt, ret, power, src->params.magic);
        }
#endif
        return ret;
    case BTL_FORMULA_MAGIC_CUBED:
        s = src->params.magic + src->params.statLevels[2];
        ret = ((((s * s * s) / 32 + 30) * power) / 16) * rnd / 256;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgMagic2Fmt, ret, power, src->params.magic, src->params.statLevels[2]);
        }
#endif
        break;
    case BTL_FORMULA_CASTER_MAX_HP:
        ret = (u32)(src->params.maxHp * power) / 10U;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgSourceHpRatioFmt, ret, power, src->params.maxHp);
        }
#endif
        break;
    case BTL_FORMULA_SCALE_WITH_HP: {
        u32 pct;
        u32 v;

        s = src->params.strength + src->params.statLevels[0];
        pct = (u32)(src->params.currentHp * 100) / (u32)src->params.maxHp + 10;
        v = (u32)(((s * s * s) / 32 + 30) * pct) / 110U;
        ret = (u32)((u32)(v * power) >> 4) * rnd >> 8;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPropHpFmt, ret, power, src->params.strength, src->params.statLevels[0], src->params.currentHp, src->params.maxHp);
        }
#endif
        break;
    }
    case BTL_FORMULA_SCALE_WITH_MP: {
        u32 pct;
        u32 v;

        s = src->params.strength + src->params.statLevels[0];
        pct = (u32)(src->params.currentMp * 100) / (u32)src->params.maxMp + 10;
        v = (u32)(((s * s * s) / 32 + 30) * pct) / 110U;
        ret = (u32)((u32)(v * power) >> 4) * rnd >> 8;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPropMpFmt, ret, power, src->params.strength, src->params.statLevels[0], src->params.currentMp, src->params.maxMp);
        }
#endif
        break;
    }
    case BTL_FORMULA_SCALE_WITH_LOST_HP: {
        u32 pct;
        u32 v;

        s = src->params.strength + src->params.statLevels[0];
        pct = 130 - (u32)(src->params.currentHp * 100) / (u32)src->params.maxHp;
#ifdef FFX_TARGET_JP
        v = (u32)(((s * s * s) / 32 + 30) * pct) / 30U;
#else
        v = (u32)(((s * s * s) / 32 + 30) * pct) / 60U;
#endif
        ret = (u32)((u32)(v * power) >> 4) * rnd >> 8;
#ifdef FFX_TARGET_SEP28
        if (useVariance != 0) {
            printf(g_DmgPropHpInverseFmt, ret, power, src->params.strength, src->params.statLevels[0], src->params.currentHp, src->params.maxHp);
        }
#endif
        break;
    }
    case BTL_FORMULA_GIL:
        ret = g_BtlGilAmount / 10;
        break;
    case BTL_FORMULA_TARGET_KILLS:
        if (dst->id < BTL_PLAYER_SLOTS) {
            ret = g_SaveData.slot[dst->id].kills * power;
        }
        break;
    case BTL_FORMULA_MULTIPLE_OF_9999:
        ret = power * DAMAGE_CAP;
        break;
    }
    if (cmd != 0 && ((cmd->attackFlags >> BTL_ATTACK_HEALS) & 1)) {
        if (!((flags >> BTL_ST_ZOMBIE) & 1)) {
            ret = -ret;
        }
    }
    if (out_def != 0) {
        *out_def = def;
    }
    if (out_mdef != 0) {
        *out_mdef = mdef;
    }
    return ret;
}

int DmgCalc_CheckNuls(BattleActionData *command, int mask, BtlDamageEntry *f) {
    int r = 0;
    int e = 0;
    int g = 0;
    int h = 0;
    int d = 0;
    int have = 0;
    int need = 0;

    if (mask & BTL_ELEM_FIRE) {
        need++;
        if (f->statusTurns[BTL_NUL_BLAZE] != 0) {
            e = f->statusTurns[BTL_NUL_BLAZE];
            have++;
        }
    }
    if ((mask >> 2) & 1) {
        need++;
        if (f->statusTurns[BTL_NUL_SHOCK] != 0) {
            g = f->statusTurns[BTL_NUL_SHOCK];
            have++;
        }
    }
    if ((mask >> 1) & 1) {
        need++;
        if (f->statusTurns[BTL_NUL_FROST] != 0) {
            h = f->statusTurns[BTL_NUL_FROST];
            have++;
        }
    }
    if ((mask >> 3) & 1) {
        need++;
        if (f->statusTurns[BTL_NUL_TIDE] != 0) {
            d = f->statusTurns[BTL_NUL_TIDE];
            have++;
        }
    }
    if (have > 0 && have >= need) {
        if (e != 0 && e < BTL_STATUS_TURNS_FIXED) {
            e--;
            f->statusTurns[BTL_NUL_BLAZE] = e;
        }
        if (g != 0 && g < BTL_STATUS_TURNS_FIXED) {
            g--;
            f->statusTurns[BTL_NUL_SHOCK] = g;
        }
        if (h != 0 && h < BTL_STATUS_TURNS_FIXED) {
            h--;
            f->statusTurns[BTL_NUL_FROST] = h;
        }
        if (d != 0 && d < BTL_STATUS_TURNS_FIXED) {
            d--;
            f->statusTurns[BTL_NUL_TIDE] = d;
        }
        r = -1;
    }
    return r;
}

int DmgCalc_CheckCounter(int queue, int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *act, int *unused_damage) {
    int r = 0;
    int mode = act->attackFlags & BTL_TYPE_MASK;
    if (((act->targeting >> 2) & 3) == 0 && caster->activeCommandSub == 0) {
        if (casterId != targetId && g_BtlCounterOn != 0) {
            if (mode == BTL_TYPE_PHYSICAL) {
                if ((target->params.abilityFlags[0] >> BTL_AB0_EVADE_COUNTER) & 1) {
                    r = 2;
                } else if ((target->params.abilityFlags[0] >> BTL_AB0_COUNTER) & 1) {
                    r = 1;
                }
            } else if (mode == BTL_TYPE_MAGICAL) {
                if ((target->params.abilityFlags[0] >> BTL_AB0_MAGIC_COUNTER) & 1) r = 1;
            }
            if (queue != 0 && r != 0 && MsCheckWrongStatus(act) != 0) {
                target->params.counterPending = 1;
            }
        }
    }
    return r;
}

int MsCounterCommandProcess(int id, BtlChr *c, int counterId, BtlChr *counter) {
    int r = 0;
    if (MsAutoCommandStatusCheck(counter, 1, 1, 1) != 0) {
        BattleCommand e;
        r = 1;
        if (c->commandType == 1) {
            c->params.useCurrentPos = 1;
        } else {
            c->params.useCurrentPos = 0;
        }
        MsStructClear(&e, sizeof(e));
        e.id = counterId;
        e.actionCount = 1;
        e.actions[0].commandIds[0] = counter->params.forcedCommand;
        e.actions[0].commandIds[1] = SLOT_EMPTY;
        e.actions[0].targets = 1 << id;
        MsInsertBtlCommand(&e, 0, 1, id);
    }
    counter->params.counterPending = 0;
    return r;
}

void DmgCalc_QueueRemoveStatusOnHit(int unused, BtlChr *c, BattleActionData *act, BattleEffectCounts *unused2, BattleEffectCounts *cnt, BtlDamageEntry *b) {
    if ((act->attackFlags & BTL_TYPE_MASK) == BTL_TYPE_PHYSICAL) {
        if (((b->statusFlags >> BTL_ST_CONFUSE) & 1) && !((c->params.autoStatus.flags >> BTL_ST_CONFUSE) & 1)) {
            b->statusFlags &= ~(1 << BTL_ST_CONFUSE);
            cnt->withFlag40++;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgConfuseOffFmt);
#endif
        }
        if ((u32)(b->statusTurns[BTL_SLEEP] - 1) < BTL_STATUS_TURNS_FIXED) {
            c->sleepRecoverNext = 1;
            b->statusTurns[BTL_SLEEP] = 0;
            cnt->withFlag20++;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgSleepOffFmt);
#endif
        }
    }
}

int DmgCalc_Shell(BattleActionData *act, u32 *flags, int *mode, BtlDamageEntry *f, int dmg) {
    int m = act->attackFlags & BTL_TYPE_MASK;
    if (m == BTL_TYPE_MAGICAL && f->statusTurns[BTL_SHELL] != 0) {
        *mode = m;
        dmg /= 2;
        *flags |= BTL_HIT_SHELL;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgShellFmt, dmg);
#endif
    }
    return dmg;
}

int DmgCalc_Protect(BattleActionData *act, u32 *flags, int *mode, BtlDamageEntry *f, int dmg) {
    if ((act->attackFlags & BTL_TYPE_MASK) == BTL_TYPE_PHYSICAL && f->statusTurns[BTL_PROTECT] != 0) {
        *mode = 2;
        dmg /= 2;
        *flags |= BTL_HIT_PROTECT;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgProtectFmt, dmg);
#endif
    }
    return dmg;
}

int DmgCalc_Crit(BtlChr *c, BtlChr *c2, BattleActionData *act, u32 *flags, int dmg) {
    int r;
    int v;

    if ((act->attackFlags >> BTL_ATTACK_CAN_CRIT) & 1) {
        r = brnd(MsGetRndChr(c->id, 0)) % 101;
        v = c->params.luck + c->params.statLevels[4] - c2->params.luck + c2->params.statLevels[5];
        if ((act->attackFlags >> BTL_ATTACK_WEAPON_CRIT) & 1) {
            v += c->params.critBonus;
        } else {
            v += act->critBonus;
        }
        if (r < v || ((c->params.specialBuffs >> 4) & 1) || g_BtlDebugAlwaysCrit != 0) {
            dmg *= 2;
            *flags |= BTL_HIT_CRITICAL;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgCritFmt, dmg, r, v, (act->attackFlags >> BTL_ATTACK_WEAPON_CRIT) & 1,
                   c->params.luck, c->params.statLevels[4], c2->params.luck, c2->params.statLevels[5]);
        } else {
            printf(g_DmgCritMissFmt, dmg, r, v, (act->attackFlags >> BTL_ATTACK_WEAPON_CRIT) & 1,
                   c->params.luck, c->params.statLevels[4], c2->params.luck, c2->params.statLevels[5]);
#endif
        }
    }
    return dmg;
}

int DmgCalc_GravImmunity(BtlChr *c, int kind, u32 *flags, u32 mask, BattleHitFailures *cnt, int ret) {
    if (kind == BTL_FORMULA_MAX_RATIO || kind == BTL_FORMULA_CURRENT_RATIO) {
        int immune = (c->params.specialFlags >> BTL_SPECIAL_NO_FRACTIONAL_DAMAGE) & 1;
        if (immune) {
            *flags &= ~mask;
            ret = 0;
            cnt->byType.blocked++;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgGravImmunityFmt, kind, immune);
#endif
        }
    }
    return ret;
}

int DmgCalc_ApplyZombieDrainInteraction(BtlChr *c, BattleActionData *a, BtlDamageEntry *b, int dmg) {
    int s = ((c->params.statusFlags >> BTL_ST_ZOMBIE) & 1) + ((b->statusFlags >> BTL_ST_ZOMBIE) & 1);
    if ((a->flags >> BTL_ACTION_DRAIN) & 1) {
        if (s == 1) {
            dmg = -dmg;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgZombieDrainFmt, (a->flags >> BTL_ACTION_DRAIN) & 1, (c->params.statusFlags >> BTL_ST_ZOMBIE) & 1,
                   (b->statusFlags >> BTL_ST_ZOMBIE) & 1);
#endif
        }
    }
    return dmg;
}

int DmgCalc_Elem(BtlChr *c, BattleActionData *unused_a1, int mask, int dmg) {
    u8 absorb;
    u8 weak;
    u8 resist;
    u8 null;
    int found;
    int i;

    if (mask == 0) {
        return dmg;
    }
    found = 0;
    weak = c->params.elementWeak;
    resist = c->params.elementResist;
    null = c->params.elementNull;
    absorb = c->params.elementAbsorb;
    for (i = 0; i < 8; i++) {
        if (((mask >> i) & 1) && ((weak >> i) & 1)) {
            found = 1;
            dmg = dmg * 3 / 2;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgWeakFmt, i, dmg);
#endif
        }
    }
    if (found) {
        return dmg;
    }
    for (i = 0; i < 8; i++) {
        if (((mask >> i) & 1) && !((null >> i) & 1) && !((resist >> i) & 1) && !((absorb >> i) & 1)) {
            found = 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgSameFmt, i, dmg);
#endif
        }
    }
    if (found) {
        return dmg;
    }
    for (i = 0; i < 8; i++) {
        if (((mask >> i) & 1) && ((resist >> i) & 1) && !((null >> i) & 1) && !((absorb >> i) & 1)) {
            found = 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgHalfFmt, i, dmg);
#endif
        }
    }
    if (found) {
        return dmg / 2;
    }
    for (i = 0; i < 8; i++) {
        if (((mask >> i) & 1) && ((null >> i) & 1) && !((absorb >> i) & 1)) {
            dmg = 0;
            found = 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgNullFmt, i, dmg);
#endif
        }
    }
    if (found) {
        return dmg;
    }
    for (i = 0; i < 8; i++) {
        if (((mask >> i) & 1) && ((absorb >> i) & 1)) {
            found = 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgAbsorbFmt, i, dmg);
#endif
        }
    }
    if (found) {
        return -dmg;
    }
    return dmg;
}

int DmgCalc_Armored(BtlChr *caster, BtlChr *target, BattleActionData *cmd, BtlDamageEntry *hit, int *armored, int dmg) {
    if (((cmd->flags >> BTL_ACTION_IGNORE_ARMOR) & 1) == 0 && (target->params.specialFlags & (1 << BTL_SPECIAL_ARMORED)) != 0) {
        if (((caster->params.abilityFlags[0] >> BTL_AB0_PIERCING) & 1) == 0 && ((hit->statusFlags >> BTL_ST_ARMOR_BREAK) & 1) == 0) {
            dmg /= 3;
            *armored = 1;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgArmoredFmt, dmg, (caster->params.abilityFlags[0] >> BTL_AB0_PIERCING) & 1,
                   target->params.specialFlags & (1 << BTL_SPECIAL_ARMORED), (hit->statusFlags >> BTL_ST_ARMOR_BREAK) & 1);
#endif
        }
    }
    return dmg;
}

int DmgCalc_Defend(BtlChr *c, BattleActionData *a, u32 *flags, BtlDamageEntry *b, int dmg) {
    if ((a->attackFlags & BTL_TYPE_MASK) == BTL_TYPE_PHYSICAL && (((b->statusFlags2 >> BTL_ST2_DEFEND) & 1) || ((b->statusFlags2 >> BTL_ST2_SENTINEL) & 1))) {
        c->params.blockedHit = 1;
        dmg /= 2;
        if ((b->statusFlags2 >> BTL_ST2_DEFEND) & 1) {
            *flags |= BTL_HIT_DEFEND;
        } else {
            *flags |= BTL_HIT_SENTINEL;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_DmgDefendFmt, dmg, (b->statusFlags2 >> BTL_ST2_DEFEND) & 1, (b->statusFlags2 >> BTL_ST2_SENTINEL) & 1);
#endif
    }
    return dmg;
}

int DmgCalc_Boost(BattleActionData *a, BtlDamageEntry *b, int dmg) {
    if ((a->attackFlags & BTL_TYPE_MASK) != BTL_TYPE_PHYSICAL && ((b->statusFlags2 >> BTL_ST2_BOOST) & 1) != 0) {
        dmg /= 5;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgBoostFmt, dmg, (b->statusFlags2 >> BTL_ST2_BOOST) & 1);
#endif
    }
    return dmg;
}

int DmgCalc_PowerMagicBreak(BtlChr *c, BattleActionData *act, int dmg) {
    int m = act->attackFlags & BTL_TYPE_MASK;
    if (m == BTL_TYPE_PHYSICAL) {
        if ((c->params.statusFlags >> BTL_ST_POWER_BREAK) & 1) {
            dmg /= 2;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgPowerBreakFmt, dmg);
#endif
        }
    }
    if (m == BTL_TYPE_MAGICAL) {
        if ((c->params.statusFlags >> BTL_ST_MAGIC_BREAK) & 1) {
            dmg /= 2;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgMagicBreakFmt, dmg);
#endif
        }
    }
    return dmg;
}

int DmgCalc_DmgImmunity(BtlChr *c, BattleActionData *act, u32 *flags, u32 mask, BattleHitFailures *cnt, int ret) {
    int r = 0;
    int m = act->attackFlags & BTL_TYPE_MASK;
    if (m == BTL_TYPE_PHYSICAL && ((c->params.specialFlags >> BTL_SPECIAL_NO_PHYSICAL) & 1)) {
        r = 1;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgInvalidPhysicalFmt);
#endif
    }
    if (m == BTL_TYPE_MAGICAL && ((c->params.specialFlags >> BTL_SPECIAL_NO_MAGIC) & 1)) {
        r = 1;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgInvalidMagicFmt);
#endif
    }
    if ((c->params.specialFlags >> BTL_SPECIAL_NO_DAMAGE) & 1) {
        r = 1;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgInvincibleFmt);
#endif
    }
    if (r) {
        *flags &= ~mask;
        ret = 0;
        cnt->byType.blocked++;
    }
    return ret;
}

int DmgCalc_ReelBonus(BtlChr *c, int dmg) {
    if (c->limitBonusOn != 0) {
        float d;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgReelStartFmt, dmg);
#endif
        d = c->limitBonusBase + c->limitBonusBase;
        dmg = dmg * (d + c->limitBonusValue) / d;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgReelBonusFmt, dmg, c->limitBonusValue, c->limitBonusBase);
#endif
    }
    return dmg;
}

void DmgCalc_ShatterFail(BtlChr *unused, BtlDamageEntry *hit, int oldStatusFlags, int *changed, BattleEffectCounts *cnt, int *damage) {
    int i;
    if (((hit->statusFlags >> BTL_ST_STONE) & 1) != 0 && ((oldStatusFlags >> BTL_ST_STONE) & 1) != 0 && ((hit->statusFlags2 >> BTL_ST2_EJECT) & 1) == 0) {
        *changed = 0;
        for (i = 2; i >= 0; i--) {
            damage[i] = 0;
        }
        cnt->missed++;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgShatterFailFmt);
#endif
    }
}

int DmgCalc_StatBoostAbility(int casterId, int targetId, BattleActionData *act, int dmg) {
    BattleDamagePercent *p1 = &g_MsDamagePercentMods[casterId];
    BattleDamagePercent *p2 = &g_MsDamagePercentMods[targetId];
    int m = act->attackFlags & BTL_TYPE_MASK;

    if (m == BTL_TYPE_PHYSICAL) {
        if (p1->physicalBoost != 0) {
            dmg += dmg * p1->physicalBoost / 100;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgPhysicalBoostFmt, casterId, p1->physicalBoost, dmg);
#endif
        }
        if (p2->physicalReduction != 0) {
            dmg -= dmg * p2->physicalReduction / 100;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgPhysicalReductionFmt, targetId, p2->physicalReduction, dmg);
#endif
        }
    } else if (m == BTL_TYPE_MAGICAL) {
        if (p1->magicBoost != 0) {
            dmg += dmg * p1->magicBoost / 100;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgMagicBoostFmt, casterId, p1->magicBoost, dmg);
#endif
        }
        if (p2->magicReduction != 0) {
            dmg -= dmg * p2->magicReduction / 100;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgMagicReductionFmt, targetId, p2->magicReduction, dmg);
#endif
        }
    }
    return dmg;
}

extern s8 g_BtlAccuracyTable[];

int DmgCalc_CheckHit(BtlChr *src, BtlChr *dst, BattleActionData *act, BtlDamageEntry *b, int mode) {
    u32 flags = act->flags;
    int type;
    int acc;
    int hit;
    int base_hit;
    int r;

    if (((flags >> BTL_ACTION_REQUIRE_DEAD_OR_ZOMBIE) & 1) && !(dst->params.statusFlags & (1 << BTL_ST_DEATH)) && !((dst->params.statusFlags >> BTL_ST_ZOMBIE) & 1)) {
        return 2;
    }
    type = (flags >> 3) & 7;
    acc = 0;
    switch (type) {
    case 0:
        return 0;
    case 1:
    case 2:
        acc = act->accuracy;
        break;
    case 3:
    case 4:
        acc = src->params.accuracy;
        break;
    case 5:
        acc = (src->params.accuracy * 5) >> 1;
        break;
    case 6:
        acc = (src->params.accuracy * 3) >> 1;
        break;
    case 7:
        acc = src->params.accuracy >> 1;
        break;
    }
    {
        int sleep = b->statusTurns[BTL_SLEEP];
        if (sleep > 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_DmgHitSleepFmt);
#endif
            return 0;
        }
    }
    if ((b->statusFlags >> BTL_ST_STONE) & 1) {
#ifdef FFX_TARGET_SEP28
    printf(g_DmgHitStoneFmt);
#endif
        return 0;
    }
    if (btl.forceMiss != 0) {
        return 1;
    }
    r = brnd(MsGetRndChr(src->id, 1)) % 101;
    hit = 0;
    switch (type) {
    case 1:
    case 3:
    case 5:
    case 6:
    case 7: {
        int idx;
        int e;
        idx = (acc * 2) / 5;
        e = dst->params.evasion - 10;
        idx -= e;
        if (idx < 0) {
            idx = 0;
        }
        if (idx > 8) {
            idx = 8;
        }
        base_hit = g_BtlAccuracyTable[idx];
        if (((act->flags >> BTL_ACTION_DARKNESS_PENALTY) & 1) && src->params.statusTurns[BTL_DARKNESS] != 0) {
#ifdef FFX_TARGET_SEP28
            printf(g_DmgHitDarkFmt);
#endif
            base_hit /= 10;
        }
        {
            int a = src->params.statLevels[1] * 10 + base_hit;
            int b = src->params.statLevels[4] + src->params.luck;
            hit = a + b - dst->params.luck + dst->params.statLevels[5] - dst->params.statLevels[3] * 10;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_DmgHitTableFmt, idx, base_hit, acc, src->params.luck, src->params.statLevels[4], src->params.statLevels[1],
               dst->params.evasion, dst->params.luck, dst->params.statLevels[5], dst->params.statLevels[3]);
#endif
        break;
    }
    case 2:
    case 4:
        base_hit = acc - dst->params.evasion;
        if (((act->flags >> BTL_ACTION_DARKNESS_PENALTY) & 1) && src->params.statusTurns[BTL_DARKNESS] != 0) {
#ifdef FFX_TARGET_SEP28
            printf(g_DmgHitDarkFmt);
#endif
            base_hit /= 10;
        }
        {
            int a = src->params.statLevels[1] * 10 + base_hit;
            int b = src->params.statLevels[4] + src->params.luck;
            hit = a + b - dst->params.luck + dst->params.statLevels[5] - dst->params.statLevels[3] * 10;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_DmgHitCalcFmt, acc, src->params.luck, src->params.statLevels[4], src->params.statLevels[1],
               dst->params.evasion, dst->params.luck, dst->params.statLevels[5], dst->params.statLevels[3]);
#endif
        break;
    }
    if ((r < hit && mode != 2) || btl.forceHit != 0) {
#ifdef FFX_TARGET_SEP28
        printf(g_DmgHitFmt, r, hit);
#endif
        return 0;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_DmgMissFmt, r, hit);
#endif
    return 1;
}

u32 DmgCalc_Delay(BtlChr *c, BattleActionData *act, u32 flags, int *damage) {
    int k;
    if ((act->flags >> BTL_ACTION_FULL_DELAY) & 1) {
        k = 2;
    } else {
        k = (act->flags >> BTL_ACTION_HALF_DELAY) & 1;
    }
    if (k != 0) {
        int v;
        flags |= BTL_DAMAGE_CTB;
        v = MsGetRomCTBcount(c->params.agility) * 3;
        damage[2] += v * k / 2;
    }
    return flags;
}

int DmgCalc_Threaten(BtlChr *target, BtlDamageEntry *act, u32 *flags, u32 mask, int hitFlags, BattleHitFailures *cnt, int *damage) {
    if ((hitFlags & BTL_DAMAGE_CTB) && ((act->statusFlags >> BTL_ST_THREATEN) & 1)) {
        damage[2] = 0;
        *flags &= ~mask;
        cnt->byType.missed += 1;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgThreatInvalidFmt);
#endif
    }
    return hitFlags;
}

extern s8 g_BtlDebugAlwaysHit;

/* Apply the command and weapon status rates to a single hit. */
int DmgCalc_InflictStatus(int casterId, BtlChr *caster, int targetId, BtlChr *target, BattleActionData *cmd, BattleEffectCounts *applied, BattleEffectCounts *removed, BtlDamageEntry *res, int flags, int *p_dmg, int *threatened)
{
    int i;
    int mask;
    int did, undid, immune;
    int useWeapon = (cmd->flags >> BTL_ACTION_USE_WEAPON) & 1;
    u8 *cmd_rate = cmd->status.rate;
    u8 *cmd_dur = cmd->status.turns;
    u8 *cst_rate = caster->params.attackStatus.rate;
    u8 *cst_dur = caster->params.attackStatus.turns;
    u8 *res_t = res->statusTurns;

    for (i = 0; i < BTL_STATUS_RATE_COUNT; i++) {
        u8 rate = cmd_rate[i];
        int j, hit, resist, st, bit;
        int canChangeSpeed;   /* shared by both status branches (one pseudo, as in the original register allocation) */
        int oldTurns;

        mask = 0;
        if (useWeapon && rate < cst_rate[i]) {
            rate = cst_rate[i];
        }
        if (rate != 0) {
            j = i - BTL_TIMED_FIRST;
            hit = 0;
            resist = target->params.statusResist[i];
            if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                hit = 1;
            } else {
                if (j < 0 && (((1 << i) >> BTL_ST_THREATEN) & 1)) {
                    int r = brnd(MsGetRndChr(casterId, 2)) % 100;
#ifdef FFX_TARGET_SEP28
                    printf(g_DmgThreatCheckFmt, r, resist);
#endif
                    if (r < resist) {
                        hit = 1;
                    } else if (resist == 0) {
                        resist = STATUS_IMMUNE;
                    }
                } else {
                    int r = brnd(MsGetRndChr(casterId, 2)) % 101;
                    if (i == BTL_ST_DEATH) {
                        if ((res->statusFlags >> BTL_ST_ZOMBIE) & 1) {
                            resist = 0xFE;
                        }
                    }
                    if (rate == STATUS_UNCONDITIONAL) {
                        hit = 1;
                    } else if (resist == STATUS_IMMUNE) {
                    } else if (rate == STATUS_GUARANTEED || r < rate - resist || g_BtlDebugAlwaysHit != 0) {
                        hit = 1;
                    }
#ifdef FFX_TARGET_SEP28
                    printf(g_DmgStatusCheckFmt, i, r, rate, resist);
#endif
                }
            }
            did = 0;
            undid = 0;
            immune = 0;
            st = 0;
            if (hit && btl.forceMiss == 0) {
                if (j < 0) {
                    bit = 1 << i;
                    st = MsCheckStat(i);
                    if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                        if (((res->statusFlags >> BTL_ST_STONE) & 1) && !((bit >> BTL_ST_STONE) & 1)) {
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgStoneRecoverMissFmt);
#endif
                        } else if (i == BTL_ST_DEATH && ((res->statusFlags >> BTL_ST_ZOMBIE) & 1)) {
                            if ((target->params.specialFlags >> BTL_SPECIAL_NO_LIFE) & 1) {
                                immune++;
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgZombieImmuneFmt);
#endif
                            } else {
                                res->statusFlags |= bit;
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgZombieDeathFmt);
#endif
                                did++;
                            }
                        } else if ((res->statusFlags & bit) && !(target->params.autoStatus.flags & bit)) {
                            res->statusFlags &= ~bit;
                            undid++;
                            if (bit & 1) {
                                removed->death++;
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgRelifeFmt);
                            } else {
                                printf(g_DmgRecoverFmt);
#endif
                            }
#ifdef FFX_TARGET_SEP28
                        } else {
                            printf(g_DmgRecoverMissFmt);
#endif
                        }
                    } else {
                        if ((res->statusFlags >> BTL_ST_STONE) & 1) {
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgStoneSetMissFmt);
#endif
                        } else if (!(target->params.statusFlags & bit)) {
                            int ok;
                            u16 e = target->params.autoStatus.flags;
                            if (((e >> BTL_ST_CONFUSE) & 1) || ((e >> BTL_ST_PROVOKE) & 1) || ((e >> BTL_ST_THREATEN) & 1) || ((e >> BTL_ST_BERSERK) & 1)) {
                                ok = 0;
                            } else {
                                ok = 1;
                            }
                            if (bit & 1) {
                                switch (caster->currentCommandId) {
                                case BTL_CMD_ZANMATO:
                                    target->params.deathCause = 3;
                                    break;
                                case BTL_CMD_DEATH:
                                    target->params.deathCause = 4;
                                    break;
                                }
                                res->statusFlags |= bit;
                                did++;
                            } else if ((bit >> 8) & 1) {
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgConfuseFmt, ok);
#endif
                                if (ok) {
                                    res->statusFlags = (res->statusFlags | bit) & 0xF1FF;
                                    did++;
                                }
                            } else if ((bit >> BTL_ST_PROVOKE) & 1) {
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgProvokeFmt, ok, casterId);
#endif
                                if (ok) {
                                    res->statusFlags |= bit;
                                    did++;
                                    target->params.provokerId = casterId;
                                    res->statusFlags &= 0xF4FF;
                                }
                            } else if ((bit >> BTL_ST_THREATEN) & 1) {
                                if (res->statusTurns[BTL_HASTE] == BTL_STATUS_TURNS_PERMANENT ||
                                    res->statusTurns[BTL_SLOW] == BTL_STATUS_TURNS_PERMANENT) {
                                    canChangeSpeed = 0;
                                } else {
                                    canChangeSpeed = 1;
                                }
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgThreatenFmt, ok, canChangeSpeed, casterId);
#endif
                                if (ok) {
                                    if (canChangeSpeed) {
                                        *threatened = 1;
                                        did++;
                                        if (resist != 0) {
                                            resist = (u8)(resist * 7 / 10);
                                            if (resist == 0) {
                                                resist = 1;
                                            }
                                            target->params.statusResist[i] = resist;
                                        }
                                        res->statusFlags |= bit;
                                        flags |= BTL_DAMAGE_CTB;
                                        target->params.threatenedBy = casterId;
                                        p_dmg[2] = caster->params.ctb + MsGetNextCTB(caster, caster->commandCtbCost, caster->params.statusTurns[BTL_HASTE], caster->params.statusTurns[BTL_SLOW]) - target->params.ctb;
                                        res->statusFlags &= 0xF8FF;
                                        res->statusTurns[BTL_HASTE] = 0;
                                        res->statusTurns[BTL_SLOW] = 0;
                                    }
                                }
                            } else if ((bit >> 9) & 1) {
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgBerserkStatusFmt, ok);
#endif
                                if (ok) {
                                    res->statusFlags = (res->statusFlags | bit) & 0xF2FF;
                                    did++;
                                }
                            } else if ((bit >> 2) & 1) {
                                int k;
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgStoneFmt);
#endif
                                res->statusFlags = bit;
                                did++;
                                for (k = 0; k < BTL_TIMED_COUNT; k++) {
                                    *(res->statusTurns + k) = 0;
                                }
                                res->statusFlags2 &= 0x813F;
                                if (MsGetRamChrMonster(target->id) != 0 || btl.underwater != 0) {
                                    res->statusFlags2 |= 1 << BTL_ST2_EJECT;
                                    res->statusFlags |= 1;
                                }
                            } else {
#ifdef FFX_TARGET_SEP28
                                printf(g_DmgSetFmt);
#endif
                                res->statusFlags |= bit;
                                did++;
                            }
#ifdef FFX_TARGET_SEP28
                        } else {
                            printf(g_DmgSetMissFmt);
#endif
                        }
                    }
                } else {
                    int dur = cmd_dur[j];
                    bit = 1 << j;
                    if (useWeapon) {
                        if (dur < cst_dur[j]) {
                            dur = cst_dur[j];
                        }
                    }
                    st = MsCheckStatCount(j);
                    if ((res->statusFlags >> BTL_ST_STONE) & 1) {
#ifdef FFX_TARGET_SEP28
                        printf(g_DmgStoneSetMissFmt);
#endif
                        mask = bit;
                    } else if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                        u8 *p = &res_t[j];
                        if ((u8)(*p - 1) < BTL_STATUS_TURNS_FIXED) {
                            *p = MsCheckRange(*p - dur, 0, BTL_STATUS_TURNS_PERMANENT);
                            undid++;
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgCountRecoverFmt, j, dur, *p);
#endif
                        } else {
                            mask = bit;
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgCountRecoverMissFmt, j, dur, *p);
#endif
                        }
                    } else {
                        if (casterId == targetId) {
                            if (dur < BTL_STATUS_TURNS_MAX) {
                                if (g_BtlEffectTables.timed[j].flags & BTL_TICK_TURN) {
                                    dur++;
                                }
                            }
                        }
                        oldTurns = target->params.statusTurns[j];
                        if (oldTurns > 0) {
                            mask = bit;
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgCountMissFmt, j, dur, oldTurns);
#endif
                        } else {
                            if (res->statusTurns[BTL_HASTE] == BTL_STATUS_TURNS_PERMANENT ||
                                res->statusTurns[BTL_SLOW] == BTL_STATUS_TURNS_PERMANENT ||
                                ((res->statusFlags >> BTL_ST_THREATEN) & 1)) {
                                canChangeSpeed = 0;
                            } else {
                                canChangeSpeed = 1;
                            }
                            if (bit & 1) {
                                res_t[j] = dur;
                                did++;
                                res->statusFlags2 &= 0xF7FF;
                            } else if ((bit >> BTL_HASTE) & 1) {
                                if (canChangeSpeed) {
                                    res_t[j] = dur;
                                    did++;
                                    res->statusTurns[BTL_SLOW] = 0;
                                    res->statusFlags &= 0xF7FF;
                                } else {
                                    mask = bit;
                                }
                            } else if ((bit >> BTL_SLOW) & 1) {
                                if (canChangeSpeed) {
                                    res_t[j] = dur;
                                    did++;
                                    res->statusTurns[BTL_HASTE] = 0;
                                    res->statusFlags &= 0xF7FF;
                                } else {
                                    mask = bit;
                                }
                            } else {
                                res_t[j] = dur;
                                did++;
                            }
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgCountSetFmt, j, dur, oldTurns, canChangeSpeed);
#endif
                        }
                    }
                }
            } else {
                if (j >= 0) {
                    mask = 1 << j;
                }
                if (resist == STATUS_IMMUNE) {
#ifdef FFX_TARGET_SEP28
                    printf(g_DmgGuardFmt);
#endif
                    immune++;
                    if (j < 0) {
                        bit = 1 << i;
                        if ((bit >> BTL_ST_STONE) & 1) {
                            flags |= BTL_HIT_IMMUNE_STONE;
                        }
                        if ((bit >> 1) & 1) {
                            flags |= BTL_HIT_IMMUNE_ZOMBIE;
                        }
                    } else {
                        bit = 1 << j;
                        if (bit & 1) {
                            flags |= BTL_HIT_IMMUNE_SLEEP;
                        }
                        if ((bit >> 1) & 1) {
                            flags |= BTL_HIT_IMMUNE_SILENCE;
                        }
                        if ((bit >> BTL_DARKNESS) & 1) {
                            flags |= BTL_HIT_IMMUNE_DARKNESS;
                        }
                    }
#ifdef FFX_TARGET_SEP28
                } else {
                    printf(g_DmgStatusMissFmt);
#endif
                }
            }
            if (!did && !undid) {
                if (immune) {
                    applied->immune++;
                } else {
                    applied->missed++;
                }
            } else {
                applied->changed++;
            }
            if (st & BTL_STATUS_GROUP_40) {
                applied->withFlag40 += did;
                removed->withFlag40 += undid;
            } else {
                applied->withoutFlag40 += did;
                removed->withoutFlag40 += undid;
            }
            if (st & BTL_STATUS_GROUP_20) {
                applied->withFlag20 += did;
                removed->withFlag20 += undid;
            }
            if (st & BTL_STATUS_GROUP_80) {
                applied->withFlag80 += did;
                removed->withFlag80 += undid;
            }
            if (((mask >> BTL_HASTE) & 1) || ((mask >> BTL_SLOW) & 1)) {
                p_dmg[2] = 0;
#ifdef FFX_TARGET_SEP28
                printf(g_DmgCtbResetFmt);
#endif
            }
        }
    }
    return flags;
}


int DmgCalc_IsDistill(int x) {
    if (((x >> BTL_ST2_DISTILL_POWER) & 1) || ((x >> BTL_ST2_DISTILL_MANA) & 1) || ((x >> BTL_ST2_DISTILL_SPEED) & 1) || ((x >> BTL_ST2_DISTILL_MOVE) & 1) || ((x >> BTL_ST2_DISTILL_ABILITY) & 1)) {
        return -1;
    }
    return 0;
}

int DmgCalc_InflictStatus_Extra(int id, BtlChr *caster, int targetId, BtlChr *c, BattleActionData *cmd, BattleEffectCounts *applied, BattleEffectCounts *cleared, BtlDamageEntry *out,
                  int ret_val, int *damage, int mask) {
    int i;
    int st;
    int resisted;

    if ((out->statusFlags >> BTL_ST_STONE) & 1) {
        int roll = brnd(MsGetRndChr(id, 2)) % 101;
        int chance = cmd->shatterChance;
#ifdef FFX_TARGET_SEP28
        printf(g_DmgShatterRollFmt, roll, chance);
#endif
        if (roll < chance) {
            mask |= 1 << BTL_ST2_EJECT;
            out->statusFlags |= 1;
        }
    }
    for (i = 0; i < 16; i++) {
        int bit = 1 << i;
        if (mask & bit) {
            int added = 0;
            int removed = 0;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgExtraStatusFmt, i);
#endif
            st = MsCheckStat2(i);
            resisted = 0;

            if (btl.forceMiss == 0) {
                if (((out->statusFlags >> BTL_ST_STONE) & 1) &&
#ifdef FFX_BTL_LEGACY
                    !((mask >> BTL_ST2_EJECT) & 1) && !(mask & 1)) {
#else
                    !((mask >> BTL_ST2_EJECT) & 1) && !(mask & 1) && !((mask >> BTL_ST2_DISTILL_POWER) & 1) && !((mask >> BTL_ST2_DISTILL_MANA) & 1) &&
                    !((mask >> BTL_ST2_DISTILL_SPEED) & 1) && !((mask >> BTL_ST2_DISTILL_MOVE) & 1) && !((mask >> BTL_ST2_DISTILL_ABILITY) & 1)) {
#endif
#ifdef FFX_TARGET_SEP28
                    printf(g_DmgStoneSetMissFmt);
#endif
                } else {
                    if ((cmd->attackFlags >> BTL_ATTACK_CURES) & 1) {
                        if ((out->statusFlags2 & bit) && !(c->params.autoStatus.flags2 & bit)) {
                            if ((bit >> BTL_ST2_AUTO_LIFE) & 1) {
                                c->params.autoLifeBoosted = 0;
                            }
                            removed++;
                            out->statusFlags2 &= ~bit;
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgRecoverFmt);
                        } else {
                            printf(g_DmgRecoverMissFmt);
#endif
                        }
                    } else if (c->params.extraStatusResist & bit) {
                        resisted = 1;
#ifdef FFX_TARGET_SEP28
                        printf(g_DmgGuardFmt);
#endif
#ifdef FFX_TARGET_SEP28
                    } else if ((c->params.statusFlags2 & bit) && !(bit & 1)) {
                        printf(g_DmgSetMissFmt);
                    } else {
#else
                    } else if (!((c->params.statusFlags2 & bit) && !(bit & 1))) {
#endif
                        if (DmgCalc_IsDistill(c->params.autoStatus.flags2) == 0 || DmgCalc_IsDistill(bit) == 0) {
                            added++;
                            if ((bit >> BTL_ST2_DISTILL_POWER) & 1) {
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MANA);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_SPEED);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MOVE);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_ABILITY);
                            } else if ((bit >> BTL_ST2_DISTILL_MANA) & 1) {
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_POWER);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_SPEED);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MOVE);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_ABILITY);
                            } else if ((bit >> BTL_ST2_DISTILL_SPEED) & 1) {
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_POWER);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MANA);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MOVE);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_ABILITY);
                            } else if ((bit >> BTL_ST2_DISTILL_MOVE) & 1) {
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_POWER);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MANA);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_SPEED);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_ABILITY);
                            } else if ((bit >> BTL_ST2_DISTILL_ABILITY) & 1) {
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_POWER);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MANA);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_SPEED);
                                out->statusFlags2 &= ~(1 << BTL_ST2_DISTILL_MOVE);
                            } else if ((bit >> BTL_ST2_DOOM) & 1) {
                                c->params.doomCount = c->params.doomDuration;
                            } else if ((bit >> BTL_ST2_EJECT) & 1) {
                                out->statusFlags &= ~(1 << BTL_ST_THREATEN);
                            } else if ((bit >> BTL_ST2_AUTO_LIFE) & 1) {
                                if (DmgCalc_MagicBooster(caster, cmd, 0, 0) != 0) {
                                    c->params.autoLifeBoosted = 1;
                                }
                            }
                            out->statusFlags2 |= bit;
#ifdef FFX_TARGET_SEP28
                            printf(g_DmgSetFmt);
                        } else {
                            printf(g_DmgSetMiss2Fmt);
#endif
                        }
                    }
                }
            }
            if (added == 0 && removed == 0) {
                if (resisted) {
                    applied->immune++;
                } else {
                    applied->missed++;
                }
            } else {
                applied->changed++;
            }
            if (st & BTL_STATUS_GROUP_40) {
                applied->withFlag40 += added;
                cleared->withFlag40 += removed;
            } else {
                applied->withoutFlag40 += added;
                cleared->withoutFlag40 += removed;
            }
            if (st & BTL_STATUS_GROUP_80) {
                applied->withFlag80 += added;
                cleared->withFlag80 += removed;
            }
        }
    }
    return ret_val;
}

/* The early releases use a fixed gil threshold. Only the original JP
 * release ignores previous bribes. */
#ifdef FFX_BTL_EARLY
s32 DmgCalc_Bribe(BtlChr *target, BattleActionData *command, BattleEffectCounts *counts, BtlDamageEntry *hit) {
    int success = 0;

    if ((s32)command->flags < 0) {
        if (((target->params.specialFlags >> BTL_SPECIAL_NO_BRIBE) & 1) || hit->statusTurns[BTL_SLEEP] != 0) {
            counts->immune++;
#ifdef FFX_TARGET_JP
        } else if ((u32)btl.commandGil < target->params.maxHp * 20U) {
#else
        } else if ((u32)(btl.commandGil + target->params.bribeGil) < target->params.maxHp * 20U) {
#endif
            counts->missed++;
        } else {
            target->params.deathCause = 2;
            success = 1;
            hit->statusFlags2 |= 1 << BTL_ST2_EJECT;
            counts->changed++;
        }
#ifndef FFX_TARGET_JP
        target->params.bribeGil = MsCheckRange(target->params.bribeGil + btl.commandGil, 0, BRIBE_GIL_CAP);
#endif
#ifdef FFX_TARGET_SEP28
        {
            extern const char g_MsBribeFormat[];
            printf(g_MsBribeFormat, btl.commandGil, target->params.maxHp * 10, (target->params.specialFlags >> BTL_SPECIAL_NO_BRIBE) & 1);
        }
#endif
    }
    return success;
}
#else
s32 DmgCalc_Bribe(int targetId, BtlChr *target, BattleActionData *command, BattleEffectCounts *counts, BtlDamageEntry *hit) {
    int success = 0;

    if ((s32)command->flags < 0) {
        int threshold = ((u32)((btl.commandGil + target->params.bribeGil) << 8) / (u32)target->params.maxHp) / 20U - 0x40;
        int roll = brnd(MsGetRndChr(targetId, 2)) & 0xFF;
        if (((target->params.specialFlags >> BTL_SPECIAL_NO_BRIBE) & 1) || hit->statusTurns[BTL_SLEEP] != 0) {
            counts->immune++;
#ifdef FFX_BTL_US
        } else if (roll < threshold || btl.forceHit != 0) {
#else
        } else if ((roll < threshold && btl.commandGil > 0) || btl.forceHit != 0) {
#endif
            target->params.bribeThreshold = threshold;
            target->params.deathCause = 2;
            success = 1;
            hit->statusFlags2 |= 1 << BTL_ST2_EJECT;
            counts->changed++;
        } else {
            counts->missed++;
        }
        target->params.bribeGil = MsCheckRange(target->params.bribeGil + btl.commandGil, 0, BRIBE_GIL_CAP);
    }
    return success;
}
#endif

int DmgCalc_DelayImmunity(BtlChr *c, int *damage, BattleEffectCounts *applied, BattleEffectCounts *unused, int hitFlags, int threatened) {
    if (hitFlags & 4) {
        if (((c->params.specialFlags >> BTL_SPECIAL_NO_DELAY) & 1) && threatened == 0) {
            applied->immune++;
            damage[2] = 0;
#ifdef FFX_TARGET_SEP28
            printf(g_DmgDelayImmunityFmt);
#endif
        } else if (damage[2] != 0) {
            applied->changed++;
        }
    }
    return hitFlags;
}

u32 DmgCalc_NoDamageDeath(BtlChr *unused, BtlDamageEntry *hit, int oldStatusFlags, u32 flags, int *damage) {
    if ((oldStatusFlags & 1) == 0 && (hit->statusFlags & 1) != 0) {
        damage[0] = 0;
        damage[1] = 0;
        damage[2] = 0;
        flags &= ~7;
    }
    return flags;
}

void DmgCalc_ApplyStatUpBuffs(BtlChr *unused, BtlChr *chr, const BattleActionData *effect) {
    int i = 0;
    u8 *stat = chr->params.statLevels;
    int mask = effect->statMask;

    do {
        int amount = effect->statIncrement;
        if ((mask & (1 << i)) != 0U) {
            if (!amount) {
                amount = 1;
            }
            *stat = MsCheckRange(*stat + amount, 0, 5);
#ifdef FFX_TARGET_SEP28
            printf(g_DmgStatUpFmt, i, *stat);
#endif
        }
        i++;
        stat++;
    } while (i < 6);
}

extern s8 g_BtlDebugRareSteal;

int Battle_Steal(BtlChr *caster, BtlChr *target, BtlItemSlot *items, BtlDamageSlot *slot, int misses) {
    if (items != 0) {
        u8 stealRate = items->stealRate;
        int roll;
        int rareThreshold;

        if (stealRate == 0 || items->stealQuantities[0] == 0 || (items->stealItems[0] >> 12) != 2 || (u8)g_BtlBattleType == (items->stealItems[0] >> 12)) {
            stealRate = 0;
            slot->stolenQuantity = 0;
        } else {
            slot->stolenQuantity = -1;
        }
        slot->stolenItem = 0;
        slot->itemPending = 1;
        roll = brnd(10) % 255;
        rareThreshold = 0x20;
        if ((caster->params.abilityFlags[1] >> BTL_AB1_MASTER_THIEF) & 1) {
            rareThreshold = 0x100;
        } else if ((caster->params.abilityFlags[1] >> BTL_AB1_PICKPOCKET) & 1) {
            rareThreshold = 0x80;
        }
#ifdef FFX_TARGET_SEP28
        printf(g_DmgStealRollFmt, roll, stealRate, misses);
#endif
        if ((roll < stealRate || g_BtlDebugAlwaysHit != 0) && misses == 0) {
            int nextRate = items->stealRate;
            int rareRoll;
            int idx;

            nextRate >>= 1;
            items->stealRate = nextRate;
            if (nextRate == 0) {
                items->stealRate = 1;
            }
            rareRoll = brnd(11) & 0xFF;
            idx = 0;
            if (rareRoll < rareThreshold || g_BtlDebugRareSteal != 0) {
                if (items->stealQuantities[1] != 0) {
                    idx = (items->stealItems[1] >> 12) == 2;
                }
            }
            slot->stolenQuantity = items->stealQuantities[idx];
            slot->stolenItem = items->stealItems[idx];
            if (target != 0) {
                if (target->stealCount < 0xFF) {
                    target->stealCount++;
                }
            }
#ifdef FFX_TARGET_SEP28
            printf(g_DmgStealItemFmt, idx, rareRoll, rareThreshold, slot->stolenItem, slot->stolenQuantity, slot->itemPending);
#endif
            MsSaveItemUse(slot->stolenItem, slot->stolenQuantity);
        }
#ifdef FFX_TARGET_SEP28
        printf(g_DmgStealEndFmt);
#endif
    }
    return 0;
}


#ifndef FFX_BTL_EARLY
int Battle_StealGil(BtlChr *caster, BtlChr *target, BtlItemSlot *items, BtlDamageSlot *slot, int misses) {
    if (items != 0) {
        slot->gilPending = 1;
#ifdef FFX_BTL_US
        if (items->gilStealBase == 0) {
#else
        if (items->gilStealBase == 0 || btl.battleType == 2) {
#endif
            slot->stolenGil = -1;
        } else {
            s16 rate = target->params.gilStealRate;
            slot->stolenGil = 0;
            if (((brnd(10) % 255) < rate || btl.forceHit != 0) && misses == 0) {
                int tmp = brnd(10);
                int baseGil = items->gilStealBase;
                int pct = ((tmp % 101) + 100) * 100;
                int val = (baseGil * pct / 200) * target->params.gilStealRate / 255;
                rate = rate / 2;
                if (rate <= 0) {
                    rate = 1;
                }
                target->params.gilStealRate = rate;
                slot->stolenGil = val;
            }
        }
    }
    return 0;
}

#endif

void MsCalcDrainResult(int casterId, BtlChr *caster, BattleActionData *cmd, BtlDamageSlot *slot, int *drain, int missed) {
    if (slot->count < 0x10) {
        BattleEffectBuffer effects;
        BattleHitFailures failures;
        int i;
        BattleEffectBuffer *effectBuffer = &effects;
        int orig_kind = cmd->damageFlags;
        int sleepTurns = caster->params.statusTurns[BTL_SLEEP];
        BattleHitFailures *failureBuffer = &failures;
        int kind;
        int res;
        u8 idx;
        BtlDamageEntry *ent;

        for (i = 7; i >= 0; i--) {
            effectBuffer->all[i] = 0;
        }
        for (i = 1; i >= 0; i--) {
            failureBuffer->all[i] = 0;
        }
        kind = orig_kind;
        if (missed != 0) {
            failures.byType.missed++;
            kind = 0;
        }
        res = DmgCalc_ResultType(casterId, casterId, 0, 0, 0, 0, drain, &effectBuffer->counts, &effectBuffer->counts, cmd,
#ifndef FFX_BTL_LEGACY
            0,
#endif
            sleepTurns, kind, kind, failureBuffer);
        idx = slot->count;
        slot->flags |= 4;
        slot->count = idx + 1;
        ent = &slot->ent[idx];
        ent->hitFlags = kind;
        ent->effectFlags = kind;
        ent->result = res;
        ent->hitKind = DmgCalc_HitKind(kind, failureBuffer);
        for (i = 0; i < 3; i++) {
            ent->value[i] = drain[i];
        }
        SetUpDamageInfo(ent, 0, caster);
#ifdef FFX_TARGET_SEP28
        printf(g_DmgDrainResultFmt, kind, drain[0], drain[1], drain[2], res, ent->hitKind);
#endif
    }
}

int MsResetAvoidFlag(int casterId, int targetSelector) {
    int n = 0;
    if (MsBtlChrNumCheck(casterId) != 0) {
        int m = MsGetChrBit(casterId, targetSelector, 1, 1);
        int i;
        for (i = 0; i < 0x1F; i++) {
            if ((m >> i) & 1) {
                n++;
                MsGetChr(i)->avoidFlag = 0;
            }
        }
    }
    return n;
}

int DmgCalc_ResultType(int casterId, int targetId, int mode, int armored, int defense, int magicDefense, int *damage, BattleEffectCounts *applied, BattleEffectCounts *removed, BattleActionData *command,
#ifndef FFX_BTL_LEGACY
    int statusFlags,
#endif
    int sleepTurns, int hitFlags, int effectFlags, BattleHitFailures *failures)
{
    int i;
    int max_val;
    int max_idx;
    int min_idx;
    int min_val;
    int low2;
    int ret;
    s8 reactionFlags;
    BtlChr *chr;

    if (applied->changed == 0) {
        if (applied->missed != 0) {
            failures->byType.missed++;
        } else if (applied->immune != 0) {
            failures->byType.blocked++;
        }
    }
    low2 = hitFlags & (BTL_DAMAGE_HP | BTL_DAMAGE_MP);
    max_idx = -1;
    min_idx = -1;
    max_val = 0;
    min_val = 0;
    for (i = 0; i < 2; i++) {
        int val = damage[i];
        if (max_idx < 0 || max_val < val) {
            max_idx = i;
            max_val = val;
        }
        if (min_idx < 0 || val < min_val) {
            min_val = val;
            min_idx = i;
        }
    }
    ret = BTL_REACT_NONE;
    chr = MsGetChr(targetId);
    reactionFlags = chr->hitReactionFlags;
    if (max_val > 0) {
        int denom;
        int flag;
        int damageRatio;

        switch (max_idx) {
        case 1:
            denom = MsGetRamChrMPmax(targetId);
            break;
        case 2:
            denom = MsGetRamChrCTBmax(targetId);
            break;
        default:
            denom = MsGetRamChrHPmax(targetId);
            break;
        }
        flag = 0;
        if (denom == 0) {
            denom = 1;
        }
        ret = BTL_REACT_DAMAGE;
        /* The EE computes this ratio but never uses it to select a reaction. */
        damageRatio = max_val / denom;
        if (armored != 0 || (magicDefense >= 100 && mode == BTL_TYPE_MAGICAL) || (defense >= 100 && mode == BTL_TYPE_PHYSICAL)) {
#ifdef FFX_BTL_LEGACY
            if (mode == BTL_TYPE_MAGICAL && (reactionFlags & 2)) {
#else
            if (mode == BTL_TYPE_MAGICAL && (reactionFlags & 2) && !((statusFlags >> BTL_ST_MENTAL_BREAK) & 1)) {
#endif
                flag = 1;
                ret = BTL_REACT_MAGIC_GUARD;
            }
#ifdef FFX_BTL_LEGACY
            if (mode == BTL_TYPE_PHYSICAL && (reactionFlags & 1)) {
#else
            if (mode == BTL_TYPE_PHYSICAL && (reactionFlags & 1) && !((statusFlags >> BTL_ST_ARMOR_BREAK) & 1)) {
#endif
                flag = 1;
                ret = BTL_REACT_PHYSICAL_GUARD;
            }
        }
        if (hitFlags & BTL_HIT_CRITICAL) {
            ret = flag ? BTL_REACT_DAMAGE : BTL_REACT_CRITICAL;
        }
    } else if (mode == BTL_TYPE_PHYSICAL && low2 != 0) {
        ret = (reactionFlags & 1) ? BTL_REACT_PHYSICAL_GUARD : BTL_REACT_DAMAGE;
    } else if (applied->withFlag40 != 0) {
        ret = BTL_REACT_STATUS_DAMAGE;
    } else if (applied->withFlag20 != 0) {
        ret = BTL_REACT_GROUP20_APPLIED;
    } else if (removed->withFlag20 != 0) {
        ret = BTL_REACT_GROUP20_REMOVED;
    } else if (removed->death != 0) {
        ret = BTL_REACT_RECOVER;
    } else if (min_val < 0) {
        if (casterId != targetId) {
            ret = sleepTurns ? BTL_REACT_NONE : BTL_REACT_RECOVER;
        }
    } else if (mode == BTL_TYPE_MAGICAL && low2 != 0 && (reactionFlags & 2)) {
        ret = BTL_REACT_MAGIC_GUARD;
    } else if (low2 != 0) {
        ret = BTL_REACT_NONE;
    } else if (damage[2] != 0) {
        ret = BTL_REACT_NONE;
    } else if (removed->withFlag40 != 0) {
        if (casterId != targetId) {
            ret = sleepTurns ? BTL_REACT_NONE : BTL_REACT_STATUS_RECOVERY;
        }
    } else if (applied->withoutFlag40 != 0) {
        ret = BTL_REACT_STATUS_APPLIED;
    } else {
        ret = removed->withoutFlag40 ? BTL_REACT_STATUS_REMOVED : BTL_REACT_NONE;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_DmgResultFmt, ret, hitFlags, armored, magicDefense, defense, min_val, max_val);
#endif
    return ret;
}

int DmgCalc_HitKind(int effectFlags, BattleHitFailures *failures) {
    int r = 0;
    if (effectFlags == 0) {
        r = failures->byType.missed != 0;
    }
    if (failures->byType.missed == 0) {
        if (failures->byType.blocked != 0) {
            r = 2;
        }
    }
    return r;
}

#ifndef FFX_PARTIAL_EE
/* DmgCalc_CheckHit clamps the accuracy and evasion index to 0..8
 * before applying darkness and other adjustments to this percentage. */
s8 g_BtlAccuracyTable[9] PAL_DATA("btl_accuracy") = {
    25, 30, 30, 40, 40, 50, 60, 80, 100,
};
#endif
