/* tu_194 0x1c5e90-0x1c8c80: medium; ~Ms (config/tu_map.tsv) */
/* Applies the hits that ms_damage_calc.c has calculated. Mostly called by attack effects at the moment of the hit, it
 * changes HP, MP, CTB and status, shows the numbers and starts the damage motion, then handles death, revival,
 * petrification, ejection and Threaten. It also queues automatic reactions (Auto-Potion, Auto-Med, Auto-Phoenix,
 * Auto-Life), and gives the order of characters whose turns fall together and the CTB cost of commands. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_party_stats.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsDeathTerminateFmt[], g_MsCalcEscapeFmt[];
#endif

int DebugCanTakeDamage(int id);
void Ch_TextureSetAnimTimer(Chr *chr, int value);

extern s8 g_BtlPause;
int AfterDamageProcess(int a, int b, int id, int *out, int z);
int MsCheckHitPending(int a, int b, int id);
int MsDamageCheckDeath(int a, int b, int c, int d);
int MsBlowProcess(int a, BtlChr *c);

int MsSetDamage(int a, int v, int z) {
    int sp0 = -1;
    u8 id = a;
    int r = 0;

    if (MsBtlChrNumCheck(id)) {
        int i = 0;
        BtlChr *c = MsGetChr(id);
        BattleCommand *cmd = MsGetChrCommand(id);
        u8 sub = cmd->actionIndex;
        int mask = MsGetChrBit(id, v, 1, 1);

        for (; i < 31; i++) {
            if ((mask >> i) & 1) {
                r += AfterDamageProcess(id, sub, i, &sp0, z) & 1;
            } else {
                r += MsCheckHitPending(id, sub, i) & 1;
            }
        }
        if (r == 0 && c->fAA9 != 0 && c->inputCueIndex != 0xFF && cmd->actionIndex + 1 >= cmd->actionCount) {
            if (sp0 >= 0) {
                MsRegSEplay(sp0, 0x3A);
            }
            if (c->params.dieAfterAction != 0) {
                c->params.currentHp = 0;
                c->damageFlags |= 4;
                c->params.statusFlags2 |= 0x100;
                MsBlowProcess(id, c);
                MsDamageCheckDeath(id, id, 1, 0);
                c->params.dieAfterAction = 0;
            }
            c->fAA9 = 0;
            g_BtlPause = 6;
            MsDeleteInputCue(id, c->inputCueIndex, 1, 0);
        }
    }
    return r;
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

int AfterDamageProcess(int sourceId, int actionIndex, int id, int *out, int flags)
{
    int i;
    int ret;
    int diff_chr;
    int old_sleep;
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
        if (!(flags & 8)) {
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
                if (id == 3 && p != 0) {
                    if (p->learnCommand != 0) {
                        int cmd = p->learnCommand;
                        if (MsGetSaveCommand(3, cmd) == 0) {
                            MsSetSaveCommand(3, cmd, 1);
                            MsMessageCueRegist(BTL_MSG_LEARN_COMMAND, 3, cmd, 0x1E, 0x32);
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
            if (!(flags & 8)) {
                s8 st = hit->hitKind;
                u8 b2 = hit->effectFlags;
                int j;
                int old_dead, old_stone, old_blow;
                u8 old_regen;
                switch (st) {
                case 1:
                    MsNumberRegist(id, 3, 0, 0, 1, b2, 0x81);
                    break;
                case 2:
                    MsNumberRegist(id, 4, 0, 0, 2, b2, 0x81);
                    break;
                }
                MsLimitTypeDamageCheck(sourceId, src_chr, id, chr, hit->value[0], hit->baseDamage, slot->raisesOverdrive);
                for (j = 0; j < 3; j++) {
                    s32 val = hit->value[j];
                    if ((hit->hitFlags >> j) & 1) {
                        switch (j) {
                        case 0:
                            hp_dmg += val;
                            MsSubHP(id, chr, val, hit->value[1], st, b2, 0x81);
                            chr->overkillRemaining -= val;
                            break;
                        case 1:
                            MsSubMP(id, chr, val, hit->value[0], st, b2, 0x81);
                            break;
                        case 2:
                            MsSubCTB(id, chr, val, st, b2, 0x81);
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
                old_dead = chr->params.statusFlags & 1;
                old_regen = chr->params.statusTurns[BTL_REGEN];
                old_blow = (chr->params.statusFlags2 >> BTL_ST2_EJECT) & 1;
                old_stone = (chr->params.statusFlags >> BTL_ST_STONE) & 1;
                old_sleep = (chr->params.statusFlags >> BTL_ST_POISON) & 1;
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
                if ((chr->params.statusFlags & 1) != old_dead) {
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
                    MsAutoCureProcess(id, chr, sourceId, old_sleep, old_zombie, old_darkness, old_silence);
                }
                if (hp_dmg > 0 && ((chr->params.abilityFlags[0] >> BTL_AB0_AUTO_POTION) & 1)) {
                    MsAutoPotionProcess(id, chr, sourceId);
                }
                MsSetChrWeak(id, -1);
                ret |= 2;
                slot->first++;
            }
            if (chr->params.counterPending != 0) {
                MsCounterCommandProcess(sourceId, src_chr, id, chr);
            }
            if (!(flags & 2)) {
                if (hit->result != 1 || !(slot->processingFlags & 4)) {
                    lastHit = hit;
                    slot->processingFlags |= 4;
                }
            }
            if (!(flags & 0x10)) {
                MsStatusEffectCheck(id);
                if (MsSetHitFlagEffect(sourceId, id, hit->hitFlags) != 0) {
                    *out = id;
                }
            }
            if (slot->first < slot->count) {
                ret |= 1;
                continue;
            }
        }
        if ((slot->processingFlags & 1) && !(slot->processingFlags & 2)) {
            chr->params.f39D = 0;
            slot->processingFlags |= 2;
            MsActionRequest(id, sourceId, 3, 0, 1, 0);
        }
        if (flags & 0x400) {
            slot->id = 0xFF;
        } else {
            MsPopBtlPos(chr);
        }
    }

    if (!(ret & 1)) {
        if (MsDamageCheckDeath(sourceId, id, 0, diff_chr) != 0) {
            lastHit = 0;
        }
    }
    if (lastHit != 0) {
        int kind = lastHit->result;
        if (flags & 0x20) {
            switch (kind) {
            case 5:
            case 8:
                kind = (brnd(9) & 3) + 0xD;
                break;
            case 6:
                kind = (brnd(9) & 1) + 0xF;
                break;
            }
        }
        MsDamageSetMotion(id, kind, diff_chr);
    }
    return ret;
}

int MsCheckHitPending(int a, int b, int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);
    BtlDamageSlot *p = c->damage;
    int i;
    for (i = 1; i >= 0; i--, p++) {
        if (p->id == a && p->sub == b) {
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
        if (c->linkParent == 0xFF && c->adjustPosFlag == 0 && !(c->flags & 0x8000)) {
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

void MsSetChrMovePos(int id, BtlChr *c);

void MsDamageSetMotion(int a, int kind, int arg)
{
    int mot = -1;
    BtlChr *c = MsGetChr((u8)a);
    int id = c->damageChr;
    int loop;
    int reset_pos;

    c = MsGetChr(id);
    MsEffectResetMotionDisable(c);
    msResetHeadTarget(c);
    c->sleepRecoverFlag = c->sleepRecoverNext;
    c->sleepRecoverNext = 0;
    c->damageDirection = 0;
    if (c->dying != 0) {
#ifdef FFX_TARGET_JP
        goto attach_weapon;
#else
        return;
#endif
    }
    if (c->condition.bytes.stone == 0) {
        loop = 1;
        reset_pos = 1;
        switch (kind) {
        case 1:
            if (!(c->flags & 0x4000)) {
                c->hitTerminateFlag = 1;
                c->fAAF = c->actionSourceId;
                MsSetChrMovePos(id, c);
                mot = 0xC;
            }
            break;
        case 2:
        case 7:
            if (c->liveMotion != 0) {
                reset_pos = 0;
            }
            c->hitTerminateFlag = 1;
            mot = 0x10;
            break;
        case 3:
            c->hitTerminateFlag = 1;
            mot = 0xE;
            break;
        case 4:
            c->hitTerminateFlag = 1;
            mot = 0xF;
            break;
        case 12:
            reset_pos = 0;
            c->hitTerminateFlag = 1;
            mot = 0x1B;
            break;
        case 5:
        case 8:
            c->hitTerminateFlag = 1;
            mot = 9;
            break;
        case 6:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            break;
        case 13:
            c->hitTerminateFlag = 1;
            mot = 9;
            c->damageDirection = 1;
            break;
        case 14:
            c->hitTerminateFlag = 1;
            mot = 9;
            c->damageDirection = -1;
            break;
        case 15:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            c->damageDirection = 1;
            break;
        case 16:
            c->hitTerminateFlag = 1;
            mot = 0x30;
            c->damageDirection = -1;
            break;
        case 11:
            mot = 0;
            loop = 0;
            break;
        default:
            if (c->fDA != 0) {
                mot = 0;
                loop = 0;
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
            MsSetMotion(id, mot, loop, 0, arg, 0, 0);
        }
        c->fDA = 0;
    } else {
        c->directionChangeFlag = 0;
        c->fDA = 1;
        MsResetChrPos(id, c);
#ifdef FFX_TARGET_JP
        mot = 0x38;
#elif !defined(FFX_BTL_LEGACY)
        if (c->actionSourceId == id) {
            if (id == 5) {
                MsSetMotion(0x1D, 0, 1, 0, arg, 0, 0);
            }
            MsAttachWeapon(id, 0);
        }
#endif
        MsSetMotion(id, 0x38, 1, 0, arg, 0, 0);
        c->adjustPos = 0;
    }
#ifdef FFX_TARGET_JP
attach_weapon:
    if (mot < 0) {
        return;
    }
    MsAttachWeapon(id, 0);
#endif
}

void MsSetDamageMotion(int a, int kind, int arg) {
    u8 id = a;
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
        mask = MsGetChrBit(id, kind, 1, 1);
        for (; i < 31; i++) {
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
                    MsDamageSetMotion(i, arg, 1);
                }
            }
        }
    }
}

void MsSetDeathProcess(int id, BtlChr *c);
void MsDeathTerminate(int a, BtlChr *c);
void MsProvOff(int a);
int MsAutoRelifeProcess(int a, BtlChr *c, int d, u32 flags);
int MsAutoPhenixProcess(int id, BtlChr *b, int c);
int MsSetDeath(int id, int arg1);

int MsDamageCheckDeath(int a, int b, int c, int d) {
    int ret = 0;
    BtlChr *ca = MsGetChr(a);
    BtlChr *cb = MsGetChr(b);
    int mode = ((cb->params.statusFlags2 >> BTL_ST2_EJECT) & 1) ? 2 : (cb->params.currentHp <= 0);

    if (cb->inUse != 0 && mode != 0 && cb->condition.bytes.death == 0) {
        cb->params.deathStatus = cb->params.deathCause ? cb->params.deathCause : (mode == 2);
        cb->params.deathMode = mode;
        cb->deathSourceId = a;
        ca->params.f39D = 0;
        if (cb->condition.bytes.escaped != 0 && cb->condition.bytes.stone != 0) {
            cb->condition.bytes.fA8F = 1;
        }
        if (MsGetRamChrMonster(b) != 0 && c == 0) {
            u16 cap;
            MsSetMonsterCheck(cb->chrNum, MsGetSaveMonsterDefeat());
            cap = cb->params.captureId;
            if (cb->captureOnDeath != 0) {
                cb->captureOnDeath = MsMonsterCapture(b, cap);
            }
#ifndef FFX_BTL_LEGACY
            cb->captureResult = cb->captureOnDeath;
#endif
            btl.defeatedMonsters++;
            MsSaveAddInfoData(a, 1);
            if (cb->overkillRemaining <= 0 && btl.noOverkill == 0) {
                cb->overkillAchieved = 1;
                MsNumberRegist(b, 5, -1, -1, 0, 0, 0x81);
            }
        } else {
            cb->captureOnDeath = 0;
        }
        MsSaveAddInfoData(b, 2);
        {
            u16 d6 = cb->params.statusFlags2;
            cb->condition.bytes.death = 1;
            MsProvOff(b);
            MsThreatOff(b, cb);
            MsClearStatus(b, 0);
            if (MsGetRamChrSummon(b) != 0) {
                cb->params.overdrive = 0;
            }
            cb->params.statusFlags |= 1;
            if (cb->params.doublecast != 0) {
                BattleCommand *cmd = MsGetChrCommand2(b);
                if (cmd != 0) {
                    cmd->actionCount = cmd->actionIndex + 1;
                }
            }
            MsCleanInputCue(b, 1);
            MsCleanCommandCue(b, 1);
            if (cb->deathPattern != 0) {
                cb->participation.bytes.active = 0;
            }
            MsActionRequest(b, a, 4, 0, 1, 0);
            if (c == 0) {
                MsGetItem(a, cb, cb->items, cb->overkillAchieved, d6);
            }
            if (mode == 1) {
                if (MsAutoRelifeProcess(b, cb, a, d6) != 0) {
                    MsAutoPhenixProcess(b, cb, a);
                }
            }
            MsLimitTypeDeathCheck(a, ca, b, cb);
            ret = MsSetDeath(b, d);
            MsSetChrWeak(b, -1);
        }
    }
    return ret;
}

int MsSetDeath(int id, int arg1) {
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
            switch (c->f109) {
            case 1:
                if (c->condition.bytes.escaped) {
                    MsSetMotion(id, 0x39, 1, 0, arg1, 0, 0);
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
                    MsSetMotion(id, 0x3A, 1, 0, arg1, 0, 0);
                } else if (c->condition.bytes.escaped) {
                    MsSetMotion(id, 0x39, 1, 0, arg1, 0, 0);
                } else if (c->captureOnDeath) {
                    MsDeathEffectStart(id, 2);
                    MsSetMotion(id, 0x40, 1, 0, arg1, 0, 0);
                } else {
                    MsDeathEffectStart(id, c->deathPattern);
                    MsSetMotion(id, 8, 1, 0, arg1, 0, 0);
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

    if (c->damageFlags & 2) {
        r = 0;
    }
    if (c->damageFlags & 4) {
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

void MsDeathTerminate(int a, BtlChr *c) {
#ifdef FFX_TARGET_SEP28
    if (g_BtlDebugTrace != 0) {
        printf(g_MsDeathTerminateFmt, a);
    }
#endif
    if (c->deathEffectActive == 0) {
        c->dying = 0;
    }
    c->deathLevel = 1;
    MsStatusEffectCheck(a);
    MsResetBindEffect(a);
}

void MsSetEternalRelife(BtlChr *c) {
    if (c->eternalRelife != 0) {
        c->params.statusFlags2 |= 0x200;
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
    c->condition.bytes.fA8F = 0;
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
    c->f109 = 0;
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

void MsSetEscapeFlag(int a, BtlChr *chr, int on) {
    if (on == 0) {
        chr->condition.bytes.escaped = 0;
        chr->participation.bytes.active = 1;
        MsSetChrVisibleAppear(a, 1);
    } else {
        chr->condition.bytes.escaped = 1;
        chr->participation.bytes.active = 0;
    }
}

void MsSetEscapeFlagAll(int a) {
    int i;
    for (i = 0; i < 0x12; i++) {
        MsSetEscapeFlag(i, MsGetChr(i), a);
    }
}

int MsLimitStatusProcess(int a, BtlChr *c, int b) {
    int old_hp = c->params.specialBuffs & 1;
    int old_mp = (c->params.specialBuffs >> 1) & 1;
    int force;
    int chg;

    if (b < 0) {
        force = 1;
        b = c->params.specialBuffs;
    } else {
        c->params.specialBuffs = b;
        force = 0;
    }
    chg = 0;
    if ((b & 1) && (old_hp == 0 || force != 0)) {
        c->params.maxHp = MsCheckRange(c->params.baseMaxHp * 2, 0, ((c->params.abilityFlags[1] >> BTL_AB1_BREAK_HP_LIMIT) & 1) ? 0x1869F : 0x270F);
        chg = 1;
    } else if ((old_hp != 0 || force != 0) && !(b & 1)) {
        c->params.maxHp = c->params.baseMaxHp;
        chg = 1;
    }
    if (chg != 0) {
        c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
    }
    chg = 0;
    if (((b >> 1) & 1) && (old_mp == 0 || force != 0)) {
        chg = 1;
        c->params.maxMp = MsCheckRange(c->params.baseMaxMp * 2, 0, ((c->params.abilityFlags[1] >> BTL_AB1_BREAK_MP_LIMIT) & 1) ? 0x270F : 0x3E7);
    } else if ((old_mp != 0 || force != 0) && !((b >> 1) & 1)) {
        c->params.maxMp = c->params.baseMaxMp;
        chg = 1;
    }
    if (chg != 0) {
        c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
    }
    return 0;
}

int MsBlowProcess(int a, BtlChr *c) {
    int r;
    if ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) {
        r = 1;
        MsSetEscapeFlag(a, c, 1);
    } else {
        r = 0;
        MsRelife(a, c, 1);
    }
    return r;
}

int MsAliveProcess(int a, BtlChr *c, int unused) {
    int r;
    if ((c->params.statusFlags & 1) != 0) {
        c->params.currentHp = 0;
        r = 1;
    } else {
        MsRelife(a, c, 1);
        r = 0;
        MsSetVoiceCheck(a, 10, 1, 0, 0);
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
            if (chr->params.currentHp <= 0) chr->params.statusFlags2 |= 0x100;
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

void MsProvOff(int a) {
    int i;
    BtlChr *c;
    for (i = 0; i < 31; i++) {
        c = MsGetChr(i);
        if ((c->params.statusFlags >> BTL_ST_PROVOKE) & 1) {
            if (c->params.provokerId == a) {
                c->params.statusFlags &= ~0x400;
            }
        }
    }
}

void MsThreatOff(int id, BtlChr *c) {
    int t;
    BtlChr *d;

    if ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) {
        t = c->params.threatTargetId;
        if (t != 0xFF) {
            d = MsGetChr(t);
        } else {
            t = id;
            d = c;
        }
        d->params.statusFlags &= ~0x800;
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
        if (t != 0xFF) {
            MsGetChrBtlPos(t, pos2);
            MsVectorRect2Polar(pos1, pos2, &d->battleDirections[2], 0, 0);
            d->params.threatTargetId = id;
            d->params.statusFlags |= 0x800;
            MsSetDirThetaMode(d);
        }
    } else {
        t = c->params.threatenedBy;
        ret = 0;
        if (t == 0xFF) {
            t = c->params.threatTargetId;
        }
        d = MsGetChr(t);
        c->params.threatenedBy = 0xFF;
        c->params.threatTargetId = 0xFF;
        MsSetDirThetaMode(c);
        MsThreatEndMotion(id, c);
        if (t != 0xFF) {
            d->params.threatenedBy = 0xFF;
            d->params.threatTargetId = 0xFF;
            d->params.statusFlags &= ~0x800;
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
        if (id != 0xFF) {
            BtlChr *c = MsGetChr(id);
            c->params.currentHp = 0;
            c->params.recoveryBattles = c->params.recoveryDuration + 1;
        }
    }
}

void MsOrderInit(void) {
    g_BtlOrderCount = 0;
}

void MsOrderRegist(int v) {
    if (g_BtlOrderCount < 31) {
        g_BtlOrders[g_BtlOrderCount++] = v;
    }
}

int MsOrderKey(int id) {
    if (MsGetRamChrMonster(id) == 0) {
        return ((0xFF - MsGetChr(id)->params.agility) << 8) + id;
    }
    return id + 0x10000;
}

u8 *MsOrderCalc(int *out) {
    int i;
    int j;
    int best;
    int m;
    int v;
    u8 t;

    if (out != 0) {
        *out = g_BtlOrderCount;
    }
    for (i = 0; i < g_BtlOrderCount - 1; i++) {
        best = i;
        m = MsOrderKey(g_BtlOrders[i]);
        for (j = i + 1; j < g_BtlOrderCount; j++) {
            v = MsOrderKey(g_BtlOrders[j]);
            if (v < m) {
                m = v;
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

void MsSubHP(int a, BtlChr *c, int n, int x, int y, int flags, int z) {
    if ((flags & 1) != 0) {
        MsNumberRegist(a, 0, n, x, y, flags, z);
    }
    if (DebugCanTakeDamage(a) != 0) {
        c->params.currentHp -= n;
        c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
    }
}

void MsSubMP(int a, BtlChr *c, int n, int x, int y, int flags, int z) {
    if ((flags & 2) != 0) {
        MsNumberRegist(a, 1, n, x, y, flags, z);
    }
    if (DebugCanTakeDamage(a) != 0) {
        c->params.currentMp -= n;
        c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
    }
}

void MsSubCTB(int a, BtlChr *c, int n, int x, int y, int z) {
    if ((y & 4) != 0) {
        MsNumberRegist(a, 2, n, n, x, y, z);
    }
#ifdef FFX_BTL_EARLY
    c->params.ctb += n;
    c->params.ctb = MsCheckRange(c->params.ctb, 0, 0xFF);
#else
    c->params.ctb = MsCheckRange(c->params.ctb + n, 0, 0xFF);
#endif
}

int MsCalcCostCTB(BattleCommand *e) {
    BattleAction sp0;
    BattleActionData *t = 0;

    if (e != 0) {
        BattleAction *p = e->actions;
        int id = e->id;
        BtlChr *c;
        u16 *cmd_p;
        int done;
        int i;

        sp0.commandIds[1] = 0xFF;
        sp0.targets = p->targets;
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
                    cmd = 0x3028;
                }
#else
            if (cmd != 0xFF) {
                BattleActionData *res;
                if (c->params.mimicPending != 0) {
                    cmd = 0x3028;
                }
#endif
                sp0.commandIds[0] = cmd;
                res = MsGetCommand(id, 0, -1, &sp0, 0);
                switch (cmd) {
                case 0x3029:
                    done = 1;
                    break;
#ifndef FFX_BTL_LEGACY
                case 0x305F:
                    done = 1;
                    break;
#endif
                case 0x311E:
                    done = 1;
                    break;
                }
                if (res != 0) {
                    t = res;
                }
                if (done != 0) {
                    break;
                }
            }
        }
    }
    if (t != 0 && t->ctbRank != 0) {
        return t->ctbRank;
    }
    return 3;
}

void MsCalcDamageCTB(BattleCommand *e, int *ctb, int arg2, u8 *p3, u8 *p4) {
    int i = 0;
    int j;
    int id = e->id;
    BtlChr *ca = MsGetChr(id);

    for (; i < e->actionCount; i++) {
        BattleActionData *cmd = MsGetCommand(id, 0, -1, &e->actions[i], 0);
        if (cmd != 0) {
            int flg;
            int v40;
            int v44;
            int targets;

            if ((cmd->flags >> 18) & 1) {
                v40 = ca->params.damageFormula;
                flg = 1;
                v44 = ca->params.attackPower;
            } else {
                flg = 0;
                v40 = cmd->damageFormula;
                v44 = cmd->power;
            }
            targets = e->actions[i].targets;
            for (j = 0; j < 31; j++) {
                if (((targets >> j) & 1) && ctb[j] >= 0) {
                    int v_s7 = 0;
                    int v_fp;
                    int mul;
                    int old_ctb;
                    BtlChr *cb = MsGetChr(j);

                    cb->params.hpBeforeDamage = cb->params.currentHp;
                    cb->params.mpBeforeDamage = cb->params.currentMp;
                    cb->params.ctbBeforeDamage = cb->params.ctb;
                    if (cmd->status.rate[23] != 0 || (ca->params.attackStatus.rate[23] != 0 && flg != 0)) {
                        int c2 = ca->params.attackStatus.turns[BTL_HASTE];
                        v_s7 = cmd->status.turns[BTL_HASTE];
                        if (v_s7 < c2) {
                            v_s7 = flg ? c2 : v_s7;
                        }
                    }
                    v_fp = 0;
                    if (cmd->status.rate[24] != 0 || (ca->params.attackStatus.rate[24] != 0 && flg != 0)) {
                        int c3 = ca->params.attackStatus.turns[BTL_SLOW];
                        v_fp = cmd->status.turns[BTL_SLOW];
                        if (v_fp < c3) {
                            v_fp = flg ? c3 : v_fp;
                        }
                    }
                    mul = ((cmd->flags >> 14) & 1) ? 2 : ((cmd->flags >> 13) & 1);
                    if (mul != 0) {
                        int rom = MsGetRomCTBcount(cb->params.agility) * 3;
                        ctb[j] += (rom * mul) / 2;
                    }
                    if (cmd->status.rate[BTL_ST_THREATEN] != 0 || (ca->params.attackStatus.rate[BTL_ST_THREATEN] != 0 && flg != 0)) {
                        ctb[j] = ca->params.ctb + MsGetNextCTB(ca, arg2, ca->params.statusTurns[BTL_HASTE], ca->params.statusTurns[BTL_SLOW]);
                        p3[j] = 0;
                        p4[j] = 0;
                    }
                    old_ctb = ctb[j];
                    if (cmd->damageFlags & 4) {
                        ctb[j] += MsCalcDamageCommand(ca, cb, cmd, v40, v44, cb->params.statusFlags, 4, 0, 0, 0, 0);
                        if (ctb[j] < 0) {
                            ctb[j] = 0;
                        }
                    }
                    if (v_s7 != 0) {
                        if ((cmd->attackFlags >> 5) & 1) {
                            if (p3[j] < 0xFF) {
                                p3[j] = MsCheckRange(p3[j] - v_s7, 0, 0xFF);
                            } else {
                                ctb[j] = old_ctb;
                            }
                        } else if (p3[j] == 0) {
                            p3[j] = v_s7;
                            p4[j] = 0;
                        } else {
                            ctb[j] = old_ctb;
                        }
                    }
                    if (v_fp != 0) {
                        if ((cmd->attackFlags >> 5) & 1) {
                            if (p4[j] < 0xFF) {
                                p4[j] = MsCheckRange(p4[j] - v_fp, 0, 0xFF);
                            } else {
                                ctb[j] = old_ctb;
                            }
                        } else if (p4[j] == 0) {
                            p4[j] = v_fp;
                            p3[j] = 0;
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
    } else if (((c->params.statusFlags >> BTL_ST_THREATEN) & 1) && c->params.threatTargetId == 0xFF) {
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
        spd = *(u16 *)&c->effectMotionSpeed;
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
    s8 k = btl.escapeRule;
    int v = (u8)brnd(MsGetRndChr(id, 0));
#ifdef FFX_TARGET_SEP28
    printf(g_MsCalcEscapeFmt, v, k);
#endif
    if (k != 1 && btl.f4F == 0 && (v < 0xBF || k == 2)) return 1;
    return 0;
}

int MsAutoCommandStatusCheck(BtlChr *c, int a, int b, int d) {
    int r = 0;
    if (c->condition.bytes.stone == 0 && ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) == 0 && ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) == 0 && c->params.statusTurns[BTL_SLEEP] == 0 && ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) == 0) {
        if (a == 0 || c->participation.bytes.active != 0) {
            if (b == 0 || ((c->params.statusFlags >> BTL_ST_PROVOKE) & 1) == 0) {
                if (d == 0 || ((c->params.statusFlags >> BTL_ST_THREATEN) & 1) == 0) {
                    r = 1;
                }
            }
        }
    }
    return r;
}

void MsAutoInsertCommand(int id, int bit, int c, int h, int a) {
    BattleCommand e;
    BattleAction *p;
    MsStructClear(&e, 0x48);
    p = e.actions;
    e.id = id;
    e.actionCount = 1;
    p->commandIds[0] = 0x3001;
    p->commandIds[1] = h;
    p->targets = 1 << bit;
    MsInsertBtlCommand(&e, a, 1, c);
}

void MsAutoInsertAbility(int id, int bit, int c, int h, int a) {
    BattleCommand e;
    BattleAction *p;
    MsStructClear(&e, 0x48);
    p = e.actions;
    e.id = id;
    e.actionCount = 1;
    p->commandIds[0] = h;
    p->commandIds[1] = 0xFF;
    p->targets = 1 << bit;
    MsInsertBtlCommand(&e, a, 1, c);
}

int MsAutoPotionProcess(int id, BtlChr *c, int arg2) {
    int sub = 0;
    int item = 0;

    if ((u32)c->params.currentHp <= (u32)c->params.maxHp / 2 && MsCheckCommandCue2(id, 0x20) != 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
        if (MsGetSaveItemNum(0x2000) > 0) {
            sub = 1;
            item = 0x2000;
        } else if (MsGetSaveItemNum(0x2001) > 0) {
            sub = 2;
            item = 0x2001;
        } else if (MsGetSaveItemNum(0x2002) > 0) {
            sub = 3;
            item = 0x2002;
        }
        if (item > 0) {
            MsAutoInsertCommand(id, id, arg2, item, sub | 0x20);
        }
    }
    return item;
}

int MsAutoCureProcess(int id, BtlChr *c, int arg2, int arg3, int arg4, int arg5, int arg6) {
    int sub = 0;
    int item = 0;
    int cnt;

    if (MsCheckCommandCue2(id, 0x10) != 0) {
        int f0 = 0;
        int f1 = 0;
        int f2 = 0;
        int f3 = 0;
        cnt = 0;

        if (((c->params.statusFlags >> BTL_ST_POISON) & 1) && arg3 == 0 && !((c->params.autoStatus.flags >> BTL_ST_POISON) & 1)) {
            cnt = 1;
            f0 = 1;
        }
        if (((c->params.statusFlags >> BTL_ST_ZOMBIE) & 1) && arg4 == 0 && !((c->params.autoStatus.flags >> BTL_ST_ZOMBIE) & 1)) {
            cnt++;
            f1 = 1;
        }
        if (c->params.statusTurns[BTL_DARKNESS] != 0 && arg5 == 0 && !((c->params.autoStatus.timed >> BTL_DARKNESS) & 1)) {
            cnt++;
            f2 = 1;
        }
        if (c->params.statusTurns[BTL_SILENCE] != 0 && arg6 == 0 && !((c->params.autoStatus.timed >> BTL_SILENCE) & 1)) {
            cnt++;
            f3 = 1;
        }
        if (cnt > 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
            if (cnt >= 2 && MsGetSaveItemNum(0x200F) > 0) {
                sub = 5;
                item = 0x200F;
            } else if (f0 != 0 && MsGetSaveItemNum(0x200A) > 0) {
                sub = 1;
                item = 0x200A;
            } else if (f1 != 0 && MsGetSaveItemNum(0x200E) > 0) {
                sub = 2;
                item = 0x200E;
            } else if (f2 != 0 && MsGetSaveItemNum(0x200C) > 0) {
                sub = 3;
                item = 0x200C;
            } else if (f3 != 0 && MsGetSaveItemNum(0x200D) > 0) {
                sub = 4;
                item = 0x200D;
            } else if (MsGetSaveItemNum(0x200F) > 0) {
                sub = 5;
                item = 0x200F;
            }
        }
        if (item > 0) {
            MsAutoInsertCommand(id, id, arg2, item, sub | 0x10);
        }
    }
    return item;
}

int MsAutoPhenixProcess(int id, BtlChr *b, int c) {
    int r = 0;
    int i;
    int end;
    int ok;
    if (MsGetRamChrMonster(id) == 0) {
        ok = MsGetSaveItemNum(0x2006);
        i = 0;
        end = 0x14;
    } else {
        i = 0x14;
        end = 0x1C;
        ok = 1;
    }
    if (ok > 0) {
        for (; i < end; i++) {
            BtlChr *chr = MsGetChr(i);
            if (chr->condition.bytes.death == 0 && ((chr->params.abilityFlags[0] >> BTL_AB0_AUTO_PHOENIX) & 1) &&
                MsAutoCommandStatusCheck(chr, 1, 1, 1) != 0) {
                r = 0x2006;
                MsAutoInsertCommand(i, id, c, 0x2006, 0x30);
                break;
            }
        }
    }
    return r;
}

int MsAutoRelifeProcess(int a, BtlChr *c, int d, u32 flags) {
    int r = -1;
    if ((flags >> BTL_ST2_AUTO_LIFE) & 1) {
        MsAutoInsertAbility(a, a, d, 0x311F, 0x40);
        r = 0;
    } else {
        c->params.autoLifeBoosted = 0;
    }
    return r;
}
