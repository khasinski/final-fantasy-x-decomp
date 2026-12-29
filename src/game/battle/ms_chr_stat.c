/* tu_201 0x1d48d0-0x1d8078: low; ~Ms (config/tu_map.tsv) */
/* Link between the battle scripts and the character data. MsActionRequest runs a character's script for an event such
 * as its turn, and queues the commands the script chose. The two large functions read and write a character property
 * by number (HP, statuses, stats, drops, ...); the script natives in ms_native_action.c call them. Target search picks
 * the characters whose property is set, lowest or highest. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_ids.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_core_ext.h"
#include "ms_move.h"

enum {
    ACTION_TAG_YOJIMBO = 0x25,
    ACTION_TAG_CINDY = 0x26,
    ACTION_TAG_SANDY = 0x27,
    ACTION_TAG_MINDY = 0x28,
    ACTION_TAG_PLAYER_BASE = 0x29,
    ACTION_TAG_MONSTER = 0x3D
};

enum {
    SEARCH_ALL = 0,
    SEARCH_HIGHEST = 1,
    SEARCH_LOWEST = 2,
    SEARCH_INVERT = 0x80
};

enum {
    EXTRA_COMMAND_SLOTS = 4,
    LEFT_MENU_SLOTS = 8
};

void msMoveReset(BtlChr *c)
{
    c->effectMotionSpeedOn = 1;
    c->effectMotionSpeed = 0x100;
}

void MsMotionSpeedSetNormal(BtlChr *c)
{
    c->effectMotionSpeedOn = 0;
    c->effectMotionSpeed = 0x100;
}

/* Turn toward the actor's own battle position even while guarding another actor. */
void MsTurnMoveVector(int id, BtlChr *c, float *pos, float angle) {
    float currentPos[4];
    float battlePos[4];
    float moveYaw;
    float returnYaw;
    u8 guardedId;
    float x, z;
    float s, cs;

    MsGetChrPos(id, currentPos);
    MsVectorRect2Polar(pos, 0, &moveYaw, 0, 0);
    guardedId = c->params.guardedId;
    c->params.guardedId = BTL_NO_ACTOR;
    MsGetChrBtlPos(id, battlePos);
    c->params.guardedId = guardedId;
    MsVectorRect2Polar(battlePos, pos, &returnYaw, 0, 0);
    returnYaw = MsNearRag(moveYaw, returnYaw);
    if (dpcmp(fptodp(returnYaw - moveYaw), 0) < 0) {
        angle = -angle;
    }
    x = pos[0];
    z = pos[2];
    s = sinf(angle);
    cs = cosf(angle);
    pos[0] = cs * x - s * z;
    pos[2] = s * x + cs * z;
}

void MsActionInit(void) {
    ZanmatoSep = BTL_REQUEST_IDLE;
}

extern int MsAtelParseSysTag(int, int, int);

/* The script builds a command through MsActCommandAdd. A caller can take
 * the command back in place instead of adding it to the battle queue. */
int MsActionRequest(int actorId, int sourceId, int event, int useAeonTag, int mode, BattleCommand *command)
{
    u8 id = actorId;
    BtlChr *c = MsGetChr(id);
    int ret;

    if (sourceId != BTL_NO_ACTOR) {
        c->actionSourceId = sourceId;
    }
    ZanmatoSep = mode;
    MsActionRequestSet(id);

    if (MsGetRamChrMonster(id) != 0) {
        MsAtelRequestInit();
        MsAtelRequestAdd(BTL_SCRIPT_MONSTER, id, ACTION_TAG_MONSTER, event);
        ret = MsAtelRequestExe(BTL_SCRIPT_MONSTER, id, ACTION_TAG_MONSTER, 1, 0, 0);
        if (ret >= 0) {
            MsAtelParseSysTag(BTL_SCRIPT_MONSTER, id, ACTION_TAG_MONSTER);
        }
    } else {
        int tag = -1;
        if (useAeonTag != 0) {
            switch (id) {
                case BTL_YOJIMBO:
                    tag = ACTION_TAG_YOJIMBO;
                    break;
                case BTL_CINDY:
                    tag = ACTION_TAG_CINDY;
                    break;
                case BTL_SANDY:
                    tag = ACTION_TAG_SANDY;
                    break;
                case BTL_MINDY:
                    tag = ACTION_TAG_MINDY;
                    break;
            }
        }
        MsAtelRequestInit();
        if (tag < 0) {
            tag = id + ACTION_TAG_PLAYER_BASE;
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, tag, event);
            ret = MsAtelRequestExe(BTL_SCRIPT_SCENE, 1, tag, 1, 0, 0);
            if (ret >= 0) {
                MsAtelParseSysTag(BTL_SCRIPT_SCENE, 1, tag);
            }
        } else {
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, tag, event);
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 0, tag, event);
            ret = MsAtelRequestExe(BTL_SCRIPT_SCENE, 0, tag, 1, 0, 0);
            if (ret >= 0) {
                MsAtelParseSysTag(BTL_SCRIPT_SCENE, 0, tag);
            }
        }
    }

    if (g_MsActionRequestCommand.actionCount != 0 && (u32)mode < BTL_REQUEST_SCRIPT_ONLY) {
        if (command != 0) {
            g_MsActionRequestCommand.cueState = command->cueState;
            *command = g_MsActionRequestCommand;
        } else if (mode == BTL_REQUEST_QUEUE) {
            MsSetBtlCommand(&g_MsActionRequestCommand, 0, 0);
        } else {
            BtlChr *chr = 0;
            if (sourceId != BTL_NO_ACTOR && g_MsActionRequestForceInsert == 0) {
                chr = MsGetChr(sourceId);
                if (chr != 0 && chr->activeCommandSub == 0) {
                    if (MsCheckCommandCue(id, 1) != 0) {
                        chr = 0;
                    }
                }
            }
            if (chr == 0) {
                MsInsertBtlCommand(&g_MsActionRequestCommand, g_MsActionRequestSlot, mode, sourceId);
            }
        }
    }

    if (event < 9) {
        MsSetVoiceCheck(id, event, 1, 0, 0);
    }
    ZanmatoSep = BTL_REQUEST_IDLE;
    return ret;
}

int MsActionTarget(int mask, int sourceId, BattleCommand *command, int sub, int event, int mode) {
    int n = 0;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            MsGetChr(i)->actionSourceId = sourceId;
            if (mode != BTL_REQUEST_INSERT || MsCheckCommandCue(i, 1) != 0) {
                if (MsActionRequest(i, sourceId, event, 0, mode, 0) == 0) n++;
            }
        }
    }
    return n;
}

int MsActionRequestSet(int actorId) {
    if (ZanmatoSep != BTL_REQUEST_IDLE) {
        MsStructClear(&g_MsActionRequestCommand, sizeof(g_MsActionRequestCommand));
        g_MsActionRequestCommand.id = actorId;
        g_MsActionRequestSlot = 0;
        g_MsActionRequestForceInsert = 0;
        return 0;
    }
    return -1;
}

#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
extern char g_MsInvalidTargetsFmt[];
#endif

int MsActCommandAdd(int id, int cmd, int mask, int forceInsert, int slot) {
    int res = -1;
    if (ZanmatoSep != BTL_REQUEST_IDLE) {
        if (id == g_MsActionRequestCommand.id && g_MsActionRequestCommand.actionCount < 4) {
            BattleAction *sub = &g_MsActionRequestCommand.actions[g_MsActionRequestCommand.actionCount];
            BattleActionData *cmd_obj;
            int valid_mask;
            int i;
            int allow_dead;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
            int invalid_mask;
            int last_invalid;
#endif

            sub->commandIds[0] = cmd;
            sub->commandIds[1] = 0;
            cmd_obj = MsGetCommand(id, 0, -1, sub, 0);
            if (cmd_obj != 0) {
                if (slot >= 0) {
                    g_MsActionRequestSlot = slot;
                }
                valid_mask = 0;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
                invalid_mask = 0;
                last_invalid = BTL_NO_ACTOR;
#endif
                allow_dead = (cmd_obj->targeting >> 6) & 1;
                for (i = 0; i < BTL_CHR_MAX; i++) {
                    BtlChr *c = MsGetChr(i);
                    if ((mask >> i) & 1) {
                        if ((c->condition.bytes.death == 0) ? (c->participation.bytes.active != 0) : (allow_dead != 0)) {
                            valid_mask |= 1 << i;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
                        } else {
                            last_invalid = i;
                            invalid_mask |= 1 << last_invalid;
#endif
                        }
                    }
                }
                sub->targets = valid_mask;
                if (valid_mask != 0) {
                    MsSetChrTarget(id, valid_mask);
                    res = 0;
                    g_MsActionRequestForceInsert = forceInsert;
                    g_MsActionRequestCommand.actionCount++;
#if defined(FFX_TARGET_OPM) || defined(FFX_TARGET_SEP28)
                } else if (invalid_mask != 0) {
                    printf(g_MsInvalidTargetsFmt, id, invalid_mask, last_invalid);
#endif
                }
            }
        }
    }
    return res;
}

/* A reaction to Wakka's reels sees the rolled attack when a result is available. */
int MsActReCommand(int id) {
    int commandId = 0;
    if (ZanmatoSep != BTL_REQUEST_IDLE) {
        BattleCommand *command = MsGetChrCommand(MsGetChr(MsGetChr(id)->actionSourceId)->id);
        int idx;
        MsGetCommand(id, 0, -1, &command->actions[command->actionIndex], &commandId);
        idx = -1;
        switch (commandId) {
        case BTL_CMD_ELEMENT_REELS:
            idx = 0;
            break;
        case BTL_CMD_ATTACK_REELS:
            idx = 1;
            break;
        case BTL_CMD_STATUS_REELS:
            idx = 2;
            break;
        case BTL_CMD_AUROCHS_REELS:
            idx = 3;
            break;
        }
        if (idx >= 0) {
            BattleReelEntry *reel = MsGetReelEntry(idx);
            if (reel != 0 && reel->commandId != 0) {
                commandId = reel->commandId;
            }
        }
    }
    return commandId;
}

int MsActChangeCommand(int id, int commandId, int targets) {
    if (ZanmatoSep != BTL_REQUEST_IDLE) {
        BtlChr *c = MsGetChr(MsGetChr(id)->actionSourceId);
        if (c->actionState != 3) {
            BattleCommand *command = MsGetChrCommand2(c->id);
            if (command != 0) {
                command->actions[command->actionIndex].commandIds[0] = commandId;
                command->actions[command->actionIndex].commandIds[1] = SLOT_EMPTY;
                command->actions[command->actionIndex].targets = targets;
            }
        }
    }
    return 0;
}

int MsChrAddExtraCommand(int id, int commandId, int selector, int position) {
    int count = 0;
    int i, j;
    int mask = MsGetChrBit(id, selector, 0, 1);

    if (position < 0) {
        position = 0;
    }
    if (position >= LEFT_MENU_SLOTS) {
        position = LEFT_MENU_SLOTS - 1;
    }
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *chr = MsGetChr(i);
            int idx = chr->params.extraCommandCount;
            if (idx < EXTRA_COMMAND_SLOTS) {
                chr->params.extraCommands[idx] = commandId;
                chr->params.extraCommandPositions[idx] = position;
                chr->params.extraCommandCount++;
                for (j = LEFT_MENU_SLOTS - 1; position < j; j--) {
                    btl_ply_win[i].left[j] = btl_ply_win[i].left[j - 1];
                }
                btl_ply_win[i].left[position] = commandId;
                count++;
            }
        }
    }
    return count;
}

int MsChrDelExtraCommand(int id, int commandId, int selector) {
    int count = 0;
    int i, j, k, m;
    int mask = MsGetChrBit(id, selector, 0, 1);

    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *chr = MsGetChr(i);
            for (j = 0; j < EXTRA_COMMAND_SLOTS; j++) {
                if (chr->params.extraCommands[j] == commandId) {
                    for (k = j; k < EXTRA_COMMAND_SLOTS - 1; k++) {
                        chr->params.extraCommands[k] = chr->params.extraCommands[k + 1];
                    }
                    chr->params.extraCommands[k] = SLOT_EMPTY;
                    chr->params.extraCommandCount--;
                    for (m = 0; m < LEFT_MENU_SLOTS; m++) {
                        if (btl_ply_win[i].left[m] == commandId) {
                            for (k = m; k < LEFT_MENU_SLOTS - 1; k++) {
                                btl_ply_win[i].left[k] = btl_ply_win[i].left[k + 1];
                            }
                            btl_ply_win[i].left[k] = SLOT_EMPTY;
                            break;
                        }
                    }
                    break;
                }
            }
            count++;
        }
    }
    return count;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsTargetSearchMaskFmt[];
extern char g_MsTargetSearchStatFmt[];
extern char g_MsTargetSearchRandomFmt[];
extern char g_MsTargetSearchResultFmt[];
#endif

/* Return all tied targets. Consume a random draw only if the caller asks
 * for a single actor in out and more than one candidate remains. */
int MsActTargetSearch(int id, int selector, int stat, int unused, int rng, int mode, int useMask, int *out) {
    int value;
    int mask;
    int inv;
    int res_mask;
    int count;
    int best_chr;
    int best_val;
    int i;

    if (useMask != 0) {
        mask = selector;
    } else {
        mask = MsGetChrBit(id, selector, 0, 1);
    }
#ifdef FFX_TARGET_SEP28
    if (out != 0) {
        printf(g_MsTargetSearchMaskFmt, mask, selector);
    }
#endif
    inv = mode & SEARCH_INVERT;
    res_mask = 0;
    count = 0;
    best_chr = BTL_NO_ACTOR;
    best_val = 0;
    mode &= SEARCH_INVERT - 1;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            int hit = MsGetChrStatInfo(id, stat, i, &value);

#ifdef FFX_TARGET_SEP28
            if (out != 0) {
                printf(g_MsTargetSearchStatFmt, i, hit, value);
            }
#endif
            if (!((hit != 0 && inv == 0) || (hit == 0 && inv != 0))) {
                continue;
            }
            if (best_chr == BTL_NO_ACTOR || mode == SEARCH_ALL) {
                best_chr = i;
                best_val = value;
                res_mask |= 1 << best_chr;
                count++;
            } else if (best_val == value) {
                res_mask |= 1 << i;
                count++;
            } else if ((mode == SEARCH_LOWEST && value < best_val) ||
                       (mode == SEARCH_HIGHEST && best_val < value)) {
                best_chr = i;
                best_val = value;
                res_mask = 1 << best_chr;
                count = 1;
            }
        }
    }
    if (count >= 2) {
        if (out != 0) {
            value = brnd(rng) % count;
#ifdef FFX_TARGET_SEP28
            printf(g_MsTargetSearchRandomFmt, res_mask, value, count);
#endif
            count = 0;
            for (i = 0; i < BTL_CHR_MAX; i++) {
                if ((res_mask >> i) & 1) {
                    if (value == count) {
                        best_chr = i;
                        break;
                    }
                    count++;
                }
            }
        }
    }
    if (out != 0) {
        *out = best_chr;
#ifdef FFX_TARGET_SEP28
        printf(g_MsTargetSearchResultFmt, best_chr, res_mask);
#endif
    }
    return res_mask;
}

#ifdef FFX_TARGET_JP
/* The original release reads the movement flags directly. */
#define STAT_MOVE_FLAGS(c) ((c)->flags)
#else
#define STAT_MOVE_FLAGS(c) Battle_ChrMoveFlags(c)

u32 Battle_ChrMoveFlags(BtlChr *c)
{
    u32 flags = c->flags;

    if (c->doubleAttackDistance != 0) {
#ifdef FFX_TARGET_OPM
        flags &= ~3;
#endif
        flags |= 8;
    }
    return flags;
}

float Battle_ChrAttackDistance(BtlChr *c) {
    float f = c->attackDistance;
    if (c->doubleAttackDistance != 0) {
        f += f;
    }
    return f;
}
#endif

extern s8 g_BtlStatInvert1B;
extern s8 g_BtlDebugNoCost;
extern int MsGetChrVigor(int);

/* Numeric properties that increment cnt return the number of actors and
 * write the mean to out. For other properties the result doubles as a
 * predicate for MsActTargetSearch. The case numbers are script property IDs.
 * The script reads selected byte fields as signed values. Without the s8 casts
 * the EE uses lbu instead of lb, even for the willDie test. */
int MsGetChrStatInfo(int id, int stat, int selector, int *out) {
    int sum = 0;
    int cnt = 0;
    int mask = MsGetChrBit(id, selector, 0, 1);
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            BtlItemSlot *sub = c->items;
            switch (stat) {
            case 0:
                sum += MsGetRamChrHP(i); cnt++;
                break;
            case 1:
                sum += MsGetRamChrMP(i); cnt++;
                break;
            case 2:
                sum += MsGetRamChrHPmax(i); cnt++;
                break;
            case 3:
                sum += MsGetRamChrMPmax(i); cnt++;
                break;
            case 4:
                if (MsGetChrStatDeath(i) == 0) sum++;
                break;
            case 5:
                if (MsGetChrStatPoison(i) == 1) sum++;
                break;
            case 6:
                if (MsGetChrStatStone(i) == 1) sum++;
                break;
            case 7:
                if (MsGetChrStatZombie(i) == 1) sum++;
                break;
            case 8:
                sum += MsGetChrStatWeak(i); cnt++;
                break;
            case 21:
                if (c->participation.bytes.active != 0) sum++;
                break;
            case 22:
                if (c->params.flags250 & 1) sum++;
                break;
            case 23:
                if ((c->params.flags250 >> 1) & 1) sum++;
                break;
            case 24:
                if ((c->params.flags250 >> 2) & 1) sum++;
                break;
            case 25:
                if (MsGetRamChrMonster(i) != 0) sum++;
                break;
            case 26:
                if (c->flying != 0) sum++;
                break;
            case 27:
                if (g_BtlStatInvert1B == 0) {
                    if ((s8)c->willDie != 0) sum++;
                } else {
                    if ((s8)c->willDie == 0) sum++;
                }
                break;
            case 9:
                sum += c->params.strength; cnt++;
                break;
            case 10:
                sum += c->params.defense; cnt++;
                break;
            case 11:
                sum += c->params.magic; cnt++;
                break;
            case 12:
                sum += c->params.magicDefense; cnt++;
                break;
            case 13:
                sum += c->params.agility; cnt++;
                break;
            case 14:
                sum += c->params.luck; cnt++;
                break;
            case 15:
                sum += c->params.evasion; cnt++;
                break;
            case 16:
                sum += c->params.accuracy; cnt++;
                break;
            case 17:
                sum += c->params.poisonPercent; cnt++;
                break;
            case 18:
                sum += c->params.overdriveMode; cnt++;
                break;
            case 19:
                sum += c->params.overdrive; cnt++;
                break;
            case 20:
                sum += c->params.maxOverdrive; cnt++;
                break;
            case 28:
                sum += c->battlePosition.formation; cnt++;
                break;
            case 29:
                sum += c->battlePosition.index; cnt++;
                break;
            case 30:
                sum += c->distance;
                break;
            case 31:
                sum += (s8)c->group; cnt++;
                break;
            case 32:
                sum += c->params.specialFlags & (1 << BTL_SPECIAL_ARMORED);
                break;
            case 33:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_FRACTIONAL_DAMAGE) & 1;
                break;
            case 34:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_LIFE) & 1;
                break;
            case 35:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_SENSOR) & 1;
                break;
            case 36:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_SCAN) & 1;
                break;
            case 37:
                sum += (c->params.statusFlags >> BTL_ST_POWER_BREAK) & 1;
                break;
            case 38:
                sum += (c->params.statusFlags >> BTL_ST_MAGIC_BREAK) & 1;
                break;
            case 39:
                sum += (c->params.statusFlags >> BTL_ST_ARMOR_BREAK) & 1;
                break;
            case 40:
                sum += (c->params.statusFlags >> BTL_ST_MENTAL_BREAK) & 1;
                break;
            case 41:
                sum += (c->params.statusFlags >> BTL_ST_CONFUSE) & 1;
                break;
            case 42:
                sum += (c->params.statusFlags >> BTL_ST_BERSERK) & 1;
                break;
            case 43:
                sum += (c->params.statusFlags >> BTL_ST_PROVOKE) & 1;
                break;
            case 44:
                sum += (c->params.statusFlags >> BTL_ST_THREATEN) & 1;
                break;
            case 45:
                if (c->params.statusTurns[BTL_SLEEP] != 0) sum++;
                break;
            case 46:
                if (c->params.statusTurns[BTL_SILENCE] != 0) sum++;
                break;
            case 47:
                if (c->params.statusTurns[BTL_DARKNESS] != 0) sum++;
                break;
            case 48:
                if (c->params.statusTurns[BTL_SHELL] != 0) sum++;
                break;
            case 49:
                if (c->params.statusTurns[BTL_PROTECT] != 0) sum++;
                break;
            case 50:
                if (c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 51:
                if (c->params.statusTurns[BTL_NUL_TIDE] != 0) sum++;
                break;
            case 52:
                if (c->params.statusTurns[BTL_NUL_BLAZE] != 0) sum++;
                break;
            case 53:
                if (c->params.statusTurns[BTL_NUL_SHOCK] != 0) sum++;
                break;
            case 54:
                if (c->params.statusTurns[BTL_NUL_FROST] != 0) sum++;
                break;
            case 55:
                if (c->params.statusTurns[BTL_REGEN] != 0) sum++;
                break;
            case 56:
                if (c->params.statusTurns[BTL_HASTE] != 0) sum++;
                break;
            case 57:
                if (c->params.statusTurns[BTL_SLOW] != 0) sum++;
                break;
            case 58:
                sum += c->params.abilityFlags[0] & 1;
                break;
            case 59:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_FIRST_STRIKE) & 1;
                break;
            case 60:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_INITIATIVE) & 1;
                break;
            case 61:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_COUNTER) & 1;
                break;
            case 62:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_EVADE_COUNTER) & 1;
                break;
            case 63:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_DARK) & 1;
                break;
            case 66:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_MAGIC_BOOSTER) & 1;
                break;
            case 67:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_MAGIC_COUNTER) & 1;
                break;
            case 68:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_ALCHEMY) & 1;
                break;
            case 69:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_AUTO_POTION) & 1;
                break;
            case 70:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_AUTO_MED) & 1;
                break;
            case 71:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_AUTO_PHOENIX) & 1;
                break;
            case 74:
                sum += (c->params.abilityFlags[0] >> BTL_AB0_PIERCING) & 1;
                break;
            case 76:
                sum += c->params.abilityFlags[1] >> BTL_AB1_HP_STROLL;
                break;
            case 77:
                sum += c->params.abilityFlags[2] & 1;
                break;
            case 78:
                sum += (c->params.abilityFlags[2] >> BTL_AB2_NO_ENCOUNTERS) & 1;
                break;
            case 79:
                sum += c->deathPattern; cnt++;
                break;
            case 80:
                sum += c->eventChr;
                break;
            case 81:
                sum += c->actionOn;
                break;
            case 82:
                sum += c->cursorOn;
                break;
            case 83:
                sum += c->ctbListOn;
                break;
            case 84:
                sum += c->visible[0];
                break;
            case 85:
                sum += c->movePosition.formation;
                break;
            case 86:
                sum += c->movePosition.index;
                break;
            case 87:
                if (c->chr != 0) sum += Ch_EffectGetEffectLevel(c->chr);
                break;
            case 88:
                sum += c->modelOn;
                break;
            case 89:
                sum += c->damageChr;
                break;
            case 90:
                sum += c->moveTargetId;
                break;
            case 91:
                sum += c->motionLevel;
                break;
            case 93:
                sum += c->moveFlag;
                break;
            case 94:
                sum += c->liveMotion;
                break;
            case 95:
                sum += c->adjustPos;
                break;
            case 96:
                sum += c->heightOn;
                break;
            case 97:
                sum += (s8)c->sleepRecoverFlag;
                break;
            case 98:
                sum += c->params.elementAbsorb & BTL_ELEM_FIRE;
                break;
            case 99:
                sum += (c->params.elementAbsorb >> 1) & 1;
                break;
            case 100:
                sum += (c->params.elementAbsorb >> 2) & 1;
                break;
            case 101:
                sum += (c->params.elementAbsorb >> 3) & 1;
                break;
            case 102:
                sum += (c->params.elementAbsorb >> 4) & 1;
                break;
            case 103:
                sum += c->params.elementNull & BTL_ELEM_FIRE;
                break;
            case 104:
                sum += (c->params.elementNull >> 1) & 1;
                break;
            case 105:
                sum += (c->params.elementNull >> 2) & 1;
                break;
            case 106:
                sum += (c->params.elementNull >> 3) & 1;
                break;
            case 107:
                sum += (c->params.elementNull >> 4) & 1;
                break;
            case 108:
                sum += c->params.elementResist & BTL_ELEM_FIRE;
                break;
            case 109:
                sum += (c->params.elementResist >> 1) & 1;
                break;
            case 110:
                sum += (c->params.elementResist >> 2) & 1;
                break;
            case 111:
                sum += (c->params.elementResist >> 3) & 1;
                break;
            case 112:
                sum += (c->params.elementResist >> 4) & 1;
                break;
            case 113:
                sum += c->params.elementWeak & BTL_ELEM_FIRE;
                break;
            case 114:
                sum += (c->params.elementWeak >> 1) & 1;
                break;
            case 115:
                sum += (c->params.elementWeak >> 2) & 1;
                break;
            case 116:
                sum += (c->params.elementWeak >> 3) & 1;
                break;
            case 117:
                sum += (c->params.elementWeak >> 4) & 1;
                break;
            case 118:
                sum += c->adjustPosFlag;
                break;
            case 119:
                sum += c->hitReactionFlags & 0x1;
                break;
            case 120:
                sum += c->hitReactionFlags & 0x2;
                break;
            case 121:
                sum += c->stealCount;
                break;
            case 122:
                sum += c->waitMotionFlag;
                break;
            case 123:
                sum += c->attackReturnFlag;
                break;
            case 124:
                sum += c->attackNormalFrame; cnt++;
                break;
            case 125:
                sum += c->disableMoveFlag;
                break;
            case 126:
                sum += c->disableJumpFlag;
                break;
            case 127:
                sum += c->bodyHitFlag;
                break;
            case 128:
                sum += c->effectVar;
                break;
            case 129:
                if (sub != 0) sum += sub->stealItems[0];
                break;
            case 130:
                if (sub != 0) sum += sub->stealQuantities[0];
                break;
            case 131:
                if (sub != 0) sum += sub->stealItems[1];
                break;
            case 132:
                if (sub != 0) sum += sub->stealQuantities[1];
                break;
            case 133:
                sum += (s8)c->magicLevel;
                break;
            case 134:
                sum += c->appearMotionFlag;
                break;
            case 135:
                sum += c->cursorElement;
                break;
            case 136:
                sum += c->params.limitBarFlagCam;
                break;
            case 137:
                sum += c->params.limitBarFlag;
                break;
            case 138:
                if (sub != 0) sum += sub->dropRates[0];
                break;
            case 139:
                if (sub != 0) sum += sub->dropRates[1];
                break;
            case 140:
                if (sub != 0) sum += sub->equipmentRate;
                break;
            case 141:
                if (sub != 0) sum += sub->stealRate;
                break;
            case 142:
                sum += c->existFlag;
                break;
            case 143:
                sum += c->params.statusFlags2 & 1;
                break;
            case 144:
                sum += (c->params.statusFlags2 >> BTL_ST2_DISTILL_POWER) & 1;
                break;
            case 145:
                sum += (c->params.statusFlags2 >> BTL_ST2_DISTILL_MANA) & 1;
                break;
            case 146:
                sum += (c->params.statusFlags2 >> BTL_ST2_DISTILL_SPEED) & 1;
                break;
            case 147:
                sum += (c->params.statusFlags2 >> BTL_ST2_DISTILL_MOVE) & 1;
                break;
            case 148:
                sum += (c->params.statusFlags2 >> BTL_ST2_DISTILL_ABILITY) & 1;
                break;
            case 149:
                sum += (c->params.statusFlags2 >> BTL_ST2_SHIELD) & 1;
                break;
            case 150:
                sum += (c->params.statusFlags2 >> BTL_ST2_BOOST) & 1;
                break;
            case 151:
                sum += (c->params.statusFlags2 >> BTL_ST2_EJECT) & 1;
                break;
            case 152:
                sum += (c->params.statusFlags2 >> BTL_ST2_AUTO_LIFE) & 1;
                break;
            case 153:
                sum += (c->params.statusFlags2 >> BTL_ST2_CURSE) & 1;
                break;
            case 154:
                sum += (c->params.statusFlags2 >> BTL_ST2_DEFEND) & 1;
                break;
            case 155:
                sum += (c->params.statusFlags2 >> BTL_ST2_GUARD) & 1;
                break;
            case 156:
                sum += (c->params.statusFlags2 >> BTL_ST2_SENTINEL) & 1;
                break;
            case 157:
                sum += (c->params.statusFlags2 >> BTL_ST2_DOOM) & 1;
                break;
            case 158:
                sum += STAT_MOVE_FLAGS(c);
                break;
            case 159:
                sum += c->params.doomDuration;
                break;
            case 160:
                sum += c->params.doomCount;
                break;
            case 161:
                sum += c->damageDirection;
                break;
            case 162:
                sum += c->directionChangeFlag;
                break;
            case 163:
                sum += c->directionChangeEffect;
                break;
            case 164:
                sum += c->directionFixFlag;
                break;
            case 165:
                sum += c->hitTerminateFlag;
                break;
            case 166:
                sum += c->damageHp;
                break;
            case 167:
                sum += c->damageMp;
                break;
            case 168:
                sum += c->damageCtb;
                break;
            case 169:
                sum += c->appearInvisibleFlag;
                break;
            case 170:
                sum += c->effectHitCount;
                break;
            case 171:
                sum += c->avoidFlag;
                break;
            case 172:
                sum += c->blowExistFlag;
                break;
            case 173:
                sum += c->condition.bytes.escaped;
                break;
            case 174:
                sum += c->visible[1] ^ 1;
                break;
            case 175:
                sum += c->params.statusResist[BTL_ST_DEATH];
                break;
            case 178:
                sum += c->params.statusResist[BTL_ST_POISON];
                break;
            case 177:
                sum += c->params.statusResist[BTL_ST_STONE];
                break;
            case 176:
                sum += c->params.statusResist[BTL_ST_ZOMBIE];
                break;
            case 179:
                sum += c->params.statusResist[BTL_ST_POWER_BREAK];
                break;
            case 180:
                sum += c->params.statusResist[BTL_ST_MAGIC_BREAK];
                break;
            case 181:
                sum += c->params.statusResist[BTL_ST_ARMOR_BREAK];
                break;
            case 182:
                sum += c->params.statusResist[BTL_ST_MENTAL_BREAK];
                break;
            case 183:
                sum += c->params.statusResist[BTL_ST_CONFUSE];
                break;
            case 184:
                sum += c->params.statusResist[BTL_ST_BERSERK];
                break;
            case 185:
                sum += c->params.statusResist[BTL_ST_PROVOKE];
                break;
            case 186:
                sum += c->params.statusResist[BTL_ST_THREATEN];
                break;
            case 187:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_SLEEP];
                break;
            case 188:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_SILENCE];
                break;
            case 189:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_DARKNESS];
                break;
            case 190:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_SHELL];
                break;
            case 191:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_PROTECT];
                break;
            case 192:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_REFLECT];
                break;
            case 193:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_TIDE];
                break;
            case 194:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_BLAZE];
                break;
            case 195:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_SHOCK];
                break;
            case 196:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_FROST];
                break;
            case 197:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_REGEN];
                break;
            case 198:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_HASTE];
                break;
            case 199:
                sum += c->params.statusResist[BTL_TIMED_FIRST + BTL_SLOW];
                break;
            case 200:
                sum += c->params.extraStatusResist & 1;
                break;
            case 201:
                sum += (c->params.extraStatusResist >> BTL_ST2_DISTILL_POWER) & 1;
                break;
            case 202:
                sum += (c->params.extraStatusResist >> BTL_ST2_DISTILL_MANA) & 1;
                break;
            case 203:
                sum += (c->params.extraStatusResist >> BTL_ST2_DISTILL_SPEED) & 1;
                break;
            case 204:
                sum += (c->params.extraStatusResist >> BTL_ST2_DISTILL_MOVE) & 1;
                break;
            case 205:
                sum += (c->params.extraStatusResist >> BTL_ST2_DISTILL_ABILITY) & 1;
                break;
            case 206:
                sum += (c->params.extraStatusResist >> BTL_ST2_SHIELD) & 1;
                break;
            case 207:
                sum += (c->params.extraStatusResist >> BTL_ST2_BOOST) & 1;
                break;
            case 208:
                sum += (c->params.extraStatusResist >> BTL_ST2_AUTO_LIFE) & 1;
                break;
            case 209:
                sum += (c->params.extraStatusResist >> BTL_ST2_EJECT) & 1;
                break;
            case 210:
                sum += (c->params.extraStatusResist >> BTL_ST2_CURSE) & 1;
                break;
            case 211:
                sum += (c->params.extraStatusResist >> BTL_ST2_DEFEND) & 1;
                break;
            case 212:
                sum += (c->params.extraStatusResist >> BTL_ST2_GUARD) & 1;
                break;
            case 213:
                sum += (c->params.extraStatusResist >> BTL_ST2_SENTINEL) & 1;
                break;
            case 214:
                sum += (c->params.extraStatusResist >> BTL_ST2_DOOM) & 1;
                break;
            case 215:
                sum += c->hpListOn;
                break;
            case 216:
                sum += c->visible[3];
                break;
            case 217:
                sum += (s8)c->visibleOut;
                break;
            case 218: {
                int frames = c->turnFrames;
                if (c->motionSpeedNormal != 0) frames = (frames << 8) / c->motionSpeedNormal;
                sum += frames;
                break;
            }
            case 219: {
                int frames = c->returnTurnFrames;
                if (c->motionSpeedNormal != 0) frames = (frames << 8) / c->motionSpeedNormal;
                sum += frames;
                break;
            }
            case 220:
                sum += c->winPose;
                break;
            case 221:
                sum += MsGetChrVigor(i);
                break;
            case 222:
                sum += c->fastModelFlag;
                break;
            case 223:
                if (MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0) sum++;
                break;
            case 224:
                sum += c->commandType;
                break;
            case 225:
                sum += c->effectTargetFlag;
                break;
            case 226:
                sum += c->magicEffectGround;
                break;
            case 227:
                sum += c->magicEffectWater;
                break;
            case 228:
                sum += c->idle2Probability;
                break;
            case 229:
                sum += c->attackMotionType;
                break;
            case 230:
                sum += c->attackIncSpeed;
                break;
            case 231:
                sum += c->attackDecSpeed;
                break;
            case 232:
                sum += c->params.ctb;
                break;
            case 233:
                sum += c->appearCount;
                break;
            case 234:
                sum += c->motionNumber;
                break;
            case 235:
                sum += c->infoIndex;
                break;
            case 236:
                sum += c->detailIndex;
                break;
            case 237:
                sum += c->visible[2];
                break;
            case 238:
                sum += c->motionDisposeFlag;
                break;
            case 239:
                sum += c->modelDisposeFlag;
                break;
            case 240:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_DELAY) & 1;
                break;
            case 241:
                sum += c->shadowRequests[0];
                break;
            case 242:
                if (MsGetChrStatDeath(i) == 1) sum++;
                break;
            case 243:
                if (MsGetChrStatDeath(i) == 1 || MsGetChrStatStone(i) == 1) sum++;
                break;
            case 244:
                if (MsCheckBtlPos(i, c, c->gravityMode) != 0) sum++;
                break;
            case 245:
                sum += (s8)c->winSe;
                break;
            case 246:
                sum += c->params.attackCount;
                break;
            case 247:
                sum += c->nearMotion;
                break;
            case 248:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
                    c->params.statusTurns[BTL_SLEEP] == 0 && c->params.statusTurns[BTL_SILENCE] == 0) sum++;
                break;
            case 249:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
                    c->params.statusTurns[BTL_SLEEP] == 0 && c->params.statusTurns[BTL_SILENCE] == 0 &&
                    ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) == 0 &&
                    ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) == 0) sum++;
                break;
            case 250:
                sum += c->nearMotionSet;
                break;
            case 251:
                sum += c->motionSpeedNormal;
                break;
            case 252:
                sum += c->motionSpeedNormalStart;
                break;
            case 253:
                sum += c->ownAttackNear;
                break;
            case 254:
                if (c->participation.bytes.active != 0 && MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
                    c->params.statusTurns[BTL_SLEEP] == 0 && c->params.statusTurns[BTL_SILENCE] == 0 &&
                    ((c->params.statusFlags >> BTL_ST_CONFUSE) & 1) == 0 &&
                    ((c->params.statusFlags >> BTL_ST_BERSERK) & 1) == 0 && MsGetChrVigor(i) != 0) sum++;
                break;
            case 255:
                sum += MsAutoCommandStatusCheck(c, 0, 0, 1);
                break;
            case 256:
                sum += c->params.provokeCommandFlag;
                break;
            case 257:
                sum += c->params.provokerId;
                break;
            case 258:
                sum += c->params.useMp0;
                break;
            case 259:
                sum += c->params.iconNumber;
                break;
            case 260:
                sum += c->soundHitCount;
                break;
            case 261:
                sum += (int)(c->damageNumberPos * 100.0f);
                break;
            case 262:
                sum += c->params.summonerId;
                break;
            case 263:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_DAMAGE) & 1;
                break;
            case 264:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_MAGIC) & 1;
                break;
            case 265:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_PHYSICAL) & 1;
                break;
            case 266:
                if (sub != 0) sum += sub->learnCommand;
                break;
            case 267:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_ZANMATO) & 1;
                break;
            case 268:
                sum += c->params.overkillThreshold;
                break;
            case 269:
                sum += c->returnMotionType;
                break;
            /* The script gets whole units converted to hundredths here, unlike
             * property 261, which preserves the fractional part before scaling. */
            case 270:
                sum += (int)MsGetChrCamWidth(i) * 100;
                break;
            case 271:
                sum += (int)MsGetChrCamHeight(i) * 100;
                break;
            case 272:
                sum += (int)MsGetChrHeight(i) * 100;
                break;
            case 273:
                sum += MsGetYoujinbouCom();
                break;
            case 274:
                sum += g_BtlGilAmount;
                break;
            case 275:
                if (sub != 0 && sum < sub->zanmatoLevel) sum = sub->zanmatoLevel;
                break;
            case 276:
                sum += c->params.actionsTaken;
                break;
            case 277:
                sum += c->params.consent;
                break;
            case 278:
                sum += c->attackNearFrame;
                break;
            case 279:
                sum += c->params.energy;
                break;
            case 280:
                sum += c->params.overdrive; cnt++;
                break;
            case 281:
                if ((u32)c->params.currentHp < ((u32)c->params.maxHp >> 1)) sum++;
                break;
            case 282:
                if ((u32)(i - BTL_MAGUS_FIRST) <= BTL_MAGUS_LAST - BTL_MAGUS_FIRST &&
                    (c->params.overdrive >= c->params.maxOverdrive || g_BtlDebugNoCost != 0) &&
                    c->condition.bytes.death == 0 &&
#ifndef FFX_TARGET_JP
                    ((c->params.statusFlags2 >> BTL_ST2_CURSE) & 1) == 0 &&
#endif
                    MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) sum++;
                break;
            case 283:
                if ((u32)c->params.currentHp >= (u32)c->params.maxHp) sum++;
                break;
            case 284:
                if ((u32)c->params.currentMp >= (u32)c->params.maxMp) sum++;
                break;
            case 285:
                if (c->params.statusTurns[BTL_NUL_TIDE] != 0 && c->params.statusTurns[BTL_NUL_BLAZE] != 0 && c->params.statusTurns[BTL_NUL_SHOCK] != 0 && c->params.statusTurns[BTL_NUL_FROST] != 0) sum++;
                break;
            case 286:
                if (c->params.statusTurns[BTL_SHELL] != 0 || c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 287:
                if (c->params.statusTurns[BTL_PROTECT] != 0 || c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case 288:
                if (c->params.statusTurns[BTL_HASTE] != 0 || c->params.statusTurns[BTL_REFLECT] != 0) sum++;
                break;
            case BTL_STAT_ANY:
                sum++;
                break;
            case 289:
                sum += c->weakMotion;
                break;
            case 290:
                sum += (c->params.specialFlags >> BTL_SPECIAL_NO_BRIBE) & 1;
                break;
            case 291:
                sum += c->attackMotionFrame;
                break;
            case 292:
                sum += STAT_MOVE_FLAGS(c);
                break;
            case 293:
                sum += STAT_MOVE_FLAGS(c);
                break;
            case 294:
                sum += c->params.deathStatus;
                break;
            case 295:
                sum += (s8)c->participation.bytes.scriptFlag295;
                break;
            case 296:
                sum += (int)c->limitBarPos * 100;
                break;
            case 297:
                sum += c->centerChrFlag;
                break;
            case 298:
                if (msCheckSameTarget(i, c, c->targets) == 0) sum++;
                break;
            case 299:
                if (sub != 0) sum = sub->ap[0];
                break;
            case 300:
                if (sub != 0) sum = sub->ap[1];
                break;
            case 301:
                if (sub != 0) sum = sub->gil;
                break;
            case 302:
                sum += c->params.statBonuses[0];
                break;
            case 303:
                sum += c->params.statBonuses[1];
                break;
            case 304:
                sum += c->params.statBonuses[2];
                break;
            case 305:
                sum += c->params.statBonuses[3];
                break;
            case 306:
                sum += c->params.statBonuses[4];
                break;
            case 307:
                sum += c->params.statBonuses[5];
                break;
            case 308:
                sum += c->params.statBonuses[6];
                break;
            case 309:
                sum += c->params.statBonuses[7];
                break;
            case 310:
                sum += c->params.useMp;
                break;
            case 311:
                sum += c->params.useOverdrive;
                break;
            case 312:
                sum += c->params.useOverdriveAll;
                break;
            case 313:
                sum += c->params.doublecast;
                break;
            case 314:
                if (sub != 0) sum += sub->drops[0].itemIds[0];
                break;
            case 315:
                if (sub != 0) sum += sub->drops[0].itemIds[1];
                break;
            case 316:
                if (sub != 0) sum += sub->drops[0].itemIds[2];
                break;
            case 317:
                if (sub != 0) sum += sub->drops[0].itemIds[3];
                break;
            case 318:
                if (sub != 0) sum += sub->drops[1].itemIds[0];
                break;
            case 319:
                if (sub != 0) sum += sub->drops[1].itemIds[1];
                break;
            case 320:
                if (sub != 0) sum += sub->drops[1].itemIds[2];
                break;
            case 321:
                if (sub != 0) sum += sub->drops[1].itemIds[3];
                break;
            case 322:
                if (sub != 0) sum += sub->drops[0].quantities[0];
                break;
            case 323:
                if (sub != 0) sum += sub->drops[0].quantities[1];
                break;
            case 324:
                if (sub != 0) sum += sub->drops[0].quantities[2];
                break;
            case 325:
                if (sub != 0) sum += sub->drops[0].quantities[3];
                break;
            case 326:
                if (sub != 0) sum += sub->drops[1].quantities[0];
                break;
            case 327:
                if (sub != 0) sum += sub->drops[1].quantities[1];
                break;
            case 328:
                if (sub != 0) sum += sub->drops[1].quantities[2];
                break;
            case 329:
                if (sub != 0) sum += sub->drops[1].quantities[3];
                break;
            case 330:
                sum += c->deathReturn;
                break;
            case 332:
                sum += c->bodyHitFlag;
                break;
            case 333:
                sum += MsGetSavePlyJoin(i);
                break;
            case 334:
                sum += c->eternalRelife;
                break;
            case 335:
                sum += c->neckTargetFlag;
                break;
            case 336:
                sum += c->visibleOutOn;
                break;
            case 337:
                sum += BTL_REGEN_DAMAGE_FLAG(c);
                break;
            case 338:
                sum += c->numberPrintElement;
                break;
#ifndef FFX_TARGET_JP
            case 339:
                sum += c->motionRequestOn;
                break;
            case 340:
                sum += c->doubleAttackDistance;
                break;
            case 341:
                if (c->participation.bytes.active != 0 && MsGetChrStatStone(i) == 0 && ((c->params.statusFlags2 >> BTL_ST2_EJECT) & 1) == 0) sum++;
                break;
#endif
#ifndef FFX_BTL_LEGACY
            case 342:
                sum += c->captureResult;
                break;
            case 343:
                sum += c->placeOnRead;
                break;
            case 344:
                sum += c->nameConvertOn;
                break;
            case 345:
                sum += c->eventFlag;
                break;
#endif
            }
        }
    }
    if (cnt > 0) {
        sum /= cnt;
    } else {
        cnt = sum;
    }
    if (out != 0) {
        *out = sum;
    }
    return cnt;
}

extern int MsAliveProcess(int, BtlChr *, int);
extern int MsBlowProcess(int, BtlChr *);
extern void Ch_SetThicknessBtlCam(Chr *, float);
extern void Ch_SetCamHeight(Chr *, float);
extern void Ch_SetFixHeight(Chr *, float);
extern int MsSetChrImageDamageAttack(BtlChr *);

/* Apply one script property to each selected actor, then refresh just the
 * affected status effects, HP state or derived stats for that actor. */
int MsSetChrStatInfo(int id, int stat, int selector, int val) {
    int mask;
    int count = 0;
    /* Case 332 can change bit for later actors. Using the cached bit for
     * the low flags or delay immunity loses the EE's individual masks. */
    int bit = val & 1;
    int r1_255 = MsCheckRange(val, 1, 255);
    int r0_255 = MsCheckRange(val, 0, 255);
    int r1_100 = MsCheckRange(val, 1, 100);
    int i;
    mask = MsGetChrBit(id, selector, 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        int recalc = 0;
        int weak = 0;
        int eff = 0;
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            Chr *chr = c->chr;
            BtlItemSlot *sub = c->items;
            switch (stat) {
            case 0:
                c->params.currentHp = val;
                weak = 1;
                if ((c->params.statusFlags & (1 << BTL_ST_DEATH)) && val > 0) {
                    c->params.statusFlags &= ~(1 << BTL_ST_DEATH);
                }
                break;
            case 1:
                c->params.currentMp = val;
                break;
            case 2:
                c->params.maxHp = val;
                break;
            case 3:
                c->params.maxMp = val;
                break;
            case 4:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_DEATH)) | ((val & 1) << BTL_ST_DEATH);
                weak = 1;
                eff = 1;
                MsAliveProcess(i, c, i);
                break;
            case 5:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_POISON)) | ((val & 1) << BTL_ST_POISON);
                eff = 1;
                break;
            case 6:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_STONE)) | ((val & 1) << BTL_ST_STONE);
                eff = 1;
                break;
            case 7:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_ZOMBIE)) | ((val & 1) << BTL_ST_ZOMBIE);
                eff = 1;
                break;
            case 8:
                c->params.weakState = val;
                break;
            case 9:
                c->params.strength = r1_255; MsSetChrImageDamageAttack(c);
                break;
            case 10:
                c->params.defense = r1_255;
                break;
            case 11:
                c->params.magic = r1_255;
                break;
            case 12:
                c->params.magicDefense = r1_255;
                break;
            case 13:
                c->params.agility = r1_255;
                break;
            case 14:
                c->params.luck = r1_255;
                break;
            case 15:
                c->params.evasion = r0_255;
                break;
            case 16:
                c->params.accuracy = r1_255;
                break;
            case 17:
                c->params.poisonPercent = r0_255;
                break;
            case 18:
                c->params.overdriveMode = r1_100;
                break;
            case 19:
                c->params.overdrive = r1_100;
                break;
            case 20:
                c->params.maxOverdrive = r1_100;
                break;
            case 21:
                c->participation.bytes.active = bit;
                break;
            case 22:
                c->params.flags250 = (c->params.flags250 & ~1) | (val & 1);
                break;
            case 23:
                c->params.flags250 = (c->params.flags250 & ~(1 << 1)) | ((val & 1) << 1);
                break;
            case 24:
                c->params.flags250 = (c->params.flags250 & ~(1 << 2)) | ((val & 1) << 2);
                break;
            case 26:
                c->flying = bit;
                break;
            case 27:
                c->willDie = bit;
                break;
            case 28:
                c->battlePosition.formation = val;
                c->movePosition.formation = val;
                c->returnPosition.formation = val;
                break;
            case 29:
                c->battlePosition.index = val;
                c->movePosition.index = val;
                c->returnPosition.index = val;
                break;
            case 30:
                c->distance = val;
                break;
            case 31:
                c->group = val & 7;
                break;
            case 32:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_ARMORED)) | bit;
                break;
            case 33:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_FRACTIONAL_DAMAGE)) | (bit << BTL_SPECIAL_NO_FRACTIONAL_DAMAGE);
                break;
            case 34:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_LIFE)) | (bit << BTL_SPECIAL_NO_LIFE);
                break;
            case 35:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_SENSOR)) | (bit << BTL_SPECIAL_NO_SENSOR);
                break;
            case 36:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_SCAN)) | (bit << BTL_SPECIAL_NO_SCAN);
                break;
            case 37:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_POWER_BREAK)) | (bit << BTL_ST_POWER_BREAK);
                break;
            case 38:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_MAGIC_BREAK)) | (bit << BTL_ST_MAGIC_BREAK);
                break;
            case 39:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_ARMOR_BREAK)) | (bit << BTL_ST_ARMOR_BREAK);
                break;
            case 40:
                c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_MENTAL_BREAK)) | (bit << BTL_ST_MENTAL_BREAK);
                break;
            case 41:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_CONFUSE)) | (bit << BTL_ST_CONFUSE);
                break;
            case 42:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_BERSERK)) | (bit << BTL_ST_BERSERK);
                break;
            case 43:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_PROVOKE)) | (bit << BTL_ST_PROVOKE);
                break;
            case 44:
                eff = 1; c->params.statusFlags = (c->params.statusFlags & ~(1 << BTL_ST_THREATEN)) | (bit << BTL_ST_THREATEN);
                break;
            case 45:
                eff = 1; c->params.statusTurns[BTL_SLEEP] = val;
                break;
            case 46:
                eff = 1; c->params.statusTurns[BTL_SILENCE] = val;
                break;
            case 47:
                eff = 1; c->params.statusTurns[BTL_DARKNESS] = val;
                break;
            case 48:
                eff = 1; c->params.statusTurns[BTL_SHELL] = val;
                break;
            case 49:
                eff = 1; c->params.statusTurns[BTL_PROTECT] = val;
                break;
            case 50:
                eff = 1; c->params.statusTurns[BTL_REFLECT] = val;
                break;
            case 51:
                eff = 1; c->params.statusTurns[BTL_NUL_TIDE] = val;
                break;
            case 52:
                eff = 1; c->params.statusTurns[BTL_NUL_BLAZE] = val;
                break;
            case 53:
                eff = 1; c->params.statusTurns[BTL_NUL_SHOCK] = val;
                break;
            case 54:
                eff = 1; c->params.statusTurns[BTL_NUL_FROST] = val;
                break;
            case 55: {
                u8 prev = c->params.statusTurns[BTL_REGEN];
                c->params.statusTurns[BTL_REGEN] = val;
                eff = 1;
                if (val != 0 && prev == 0) c->params.regenCounter = 0;
                break;
            }
            case 56:
                eff = 1; c->params.statusTurns[BTL_HASTE] = val;
                break;
            case 57:
                eff = 1; c->params.statusTurns[BTL_SLOW] = val;
                break;
            case 58:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~1) | bit;
                break;
            case 59:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_FIRST_STRIKE)) | (bit << BTL_AB0_FIRST_STRIKE);
                break;
            case 60:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_INITIATIVE)) | (bit << BTL_AB0_INITIATIVE);
                break;
            case 61:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_COUNTER)) | (bit << BTL_AB0_COUNTER);
                break;
            case 62:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_EVADE_COUNTER)) | (bit << BTL_AB0_EVADE_COUNTER);
                break;
            case 63:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_DARK)) | (bit << BTL_AB0_DARK);
                break;
            case 66:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_MAGIC_BOOSTER)) | (bit << BTL_AB0_MAGIC_BOOSTER);
                break;
            case 67:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_MAGIC_COUNTER)) | (bit << BTL_AB0_MAGIC_COUNTER);
                break;
            case 68:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_ALCHEMY)) | (bit << BTL_AB0_ALCHEMY);
                break;
            case 69:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_AUTO_POTION)) | (bit << BTL_AB0_AUTO_POTION);
                break;
            case 70:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_AUTO_MED)) | (bit << BTL_AB0_AUTO_MED);
                break;
            case 71:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_AUTO_PHOENIX)) | (bit << BTL_AB0_AUTO_PHOENIX);
                break;
            case 74:
                c->params.abilityFlags[0] = (c->params.abilityFlags[0] & ~(1 << BTL_AB0_PIERCING)) | (bit << BTL_AB0_PIERCING);
                break;
            case 76:
                c->params.abilityFlags[1] = (c->params.abilityFlags[1] & ~(1 << BTL_AB1_HP_STROLL)) | (bit << BTL_AB1_HP_STROLL);
                break;
            case 77:
                c->params.abilityFlags[2] = (c->params.abilityFlags[2] & ~1) | bit;
                break;
            case 78:
                c->params.abilityFlags[2] = (c->params.abilityFlags[2] & ~(1 << BTL_AB2_NO_ENCOUNTERS)) | (bit << BTL_AB2_NO_ENCOUNTERS);
                break;
            case 79:
                c->deathPattern = val; c->defaultDeathPattern = val;
                break;
            case 80:
                c->eventChr = bit;
                break;
            case 81:
                c->actionOn = bit;
                break;
            case 82:
                c->cursorOn = bit;
                break;
            case 83:
                c->ctbListOn = bit;
                break;
            case 84:
                MsSetChrVisibleMain(i, bit);
                break;
            case 85:
                c->movePosition.formation = val; c->returnPosition.formation = val;
                break;
            case 86:
                c->movePosition.index = val; c->returnPosition.index = val;
                break;
            case 87:
                c->effectLevel = val;
                if (chr != 0) Ch_EffectSetEffectLevel(chr, val);
                break;
            case 88:
                c->modelOn = bit;
                break;
            case 89:
                c->damageChr = Battle_FirstSelectedActor(i, val, 0, 1);
                break;
            case 90:
                c->moveTargetId = Battle_FirstSelectedActor(i, val, 0, 1);
                break;
            case 91:
                c->motionLevel = val;
                break;
            case 93:
                c->moveFlag = bit;
                break;
            case 94:
                c->liveMotion = bit;
                break;
            case 95:
                c->adjustPos = bit;
                break;
            case 96:
                c->heightOn = bit;
                break;
            case 97:
                c->sleepRecoverFlag = bit; c->sleepRecoverNext = 0;
                break;
            case 98:
                c->params.elementAbsorb = (c->params.elementAbsorb & ~BTL_ELEM_FIRE) | bit;
                break;
            case 99:
                c->params.elementAbsorb = (c->params.elementAbsorb & ~(1 << 1)) | (bit << 1);
                break;
            case 100:
                c->params.elementAbsorb = (c->params.elementAbsorb & ~(1 << 2)) | (bit << 2);
                break;
            case 101:
                c->params.elementAbsorb = (c->params.elementAbsorb & ~(1 << 3)) | (bit << 3);
                break;
            case 102:
                c->params.elementAbsorb = (c->params.elementAbsorb & ~(1 << 4)) | (bit << 4);
                break;
            case 103:
                c->params.elementNull = (c->params.elementNull & ~BTL_ELEM_FIRE) | bit;
                break;
            case 104:
                c->params.elementNull = (c->params.elementNull & ~(1 << 1)) | (bit << 1);
                break;
            case 105:
                c->params.elementNull = (c->params.elementNull & ~(1 << 2)) | (bit << 2);
                break;
            case 106:
                c->params.elementNull = (c->params.elementNull & ~(1 << 3)) | (bit << 3);
                break;
            case 107:
                c->params.elementNull = (c->params.elementNull & ~(1 << 4)) | (bit << 4);
                break;
            case 108:
                c->params.elementResist = (c->params.elementResist & ~BTL_ELEM_FIRE) | bit;
                break;
            case 109:
                c->params.elementResist = (c->params.elementResist & ~(1 << 1)) | (bit << 1);
                break;
            case 110:
                c->params.elementResist = (c->params.elementResist & ~(1 << 2)) | (bit << 2);
                break;
            case 111:
                c->params.elementResist = (c->params.elementResist & ~(1 << 3)) | (bit << 3);
                break;
            case 112:
                c->params.elementResist = (c->params.elementResist & ~(1 << 4)) | (bit << 4);
                break;
            case 113:
                c->params.elementWeak = (c->params.elementWeak & ~BTL_ELEM_FIRE) | bit;
                break;
            case 114:
                c->params.elementWeak = (c->params.elementWeak & ~(1 << 1)) | (bit << 1);
                break;
            case 115:
                c->params.elementWeak = (c->params.elementWeak & ~(1 << 2)) | (bit << 2);
                break;
            case 116:
                c->params.elementWeak = (c->params.elementWeak & ~(1 << 3)) | (bit << 3);
                break;
            case 117:
                c->params.elementWeak = (c->params.elementWeak & ~(1 << 4)) | (bit << 4);
                break;
            case 118:
                c->adjustPosFlag = bit;
                break;
            case 119:
                if (bit != 0) c->hitReactionFlags |= 1; else c->hitReactionFlags &= ~1;
                break;
            case 120:
                if (bit != 0) c->hitReactionFlags |= 2; else c->hitReactionFlags &= ~2;
                break;
            case 121:
                c->stealCount = val;
                break;
            case 122:
                c->waitMotionFlag = bit;
                break;
            case 123:
                c->attackReturnFlag = bit;
                break;
            case 124:
                c->attackNormalFrame = val;
                break;
            case 125:
                c->disableMoveFlag = bit;
                break;
            case 126:
                c->disableJumpFlag = bit;
                break;
            case 127:
                msSetChrBodyHit(c, 0, bit);
                break;
            case 128:
                c->effectVar = val;
                break;
            case 129:
                if (sub != 0) sub->stealItems[0] = val;
                break;
            case 130:
                if (sub != 0) sub->stealQuantities[0] = val;
                break;
            case 131:
                if (sub != 0) sub->stealItems[1] = val;
                break;
            case 132:
                if (sub != 0) sub->stealQuantities[1] = val;
                break;
            case 133:
                c->magicLevel = val;
                break;
            case 134:
                c->appearMotionFlag = val;
                break;
            case 135:
                c->cursorElement = val;
                break;
            case 136:
                c->params.limitBarFlagCam = bit;
                break;
            case 137:
                c->params.limitBarFlag = bit;
                break;
            case 138:
                if (sub != 0) sub->dropRates[0] = val;
                break;
            case 139:
                if (sub != 0) sub->dropRates[1] = val;
                break;
            case 140:
                if (sub != 0) sub->equipmentRate = val;
                break;
            case 141:
                if (sub != 0) sub->stealRate = val;
                break;
            case 142:
                c->existFlag = bit;
                break;
            case 143:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~1) | bit;
                break;
            case 144:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DISTILL_POWER)) | (bit << BTL_ST2_DISTILL_POWER);
                break;
            case 145:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DISTILL_MANA)) | (bit << BTL_ST2_DISTILL_MANA);
                break;
            case 146:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DISTILL_SPEED)) | (bit << BTL_ST2_DISTILL_SPEED);
                break;
            case 147:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DISTILL_MOVE)) | (bit << BTL_ST2_DISTILL_MOVE);
                break;
            case 148:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DISTILL_ABILITY)) | (bit << BTL_ST2_DISTILL_ABILITY);
                break;
            case 149:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_SHIELD)) | (bit << BTL_ST2_SHIELD);
                break;
            case 150:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_BOOST)) | (bit << BTL_ST2_BOOST);
                break;
            case 151:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_EJECT)) | (bit << BTL_ST2_EJECT);
                MsBlowProcess(i, c);
                break;
            case 152:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_AUTO_LIFE)) | (bit << BTL_ST2_AUTO_LIFE);
                break;
            case 153:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_CURSE)) | (bit << BTL_ST2_CURSE);
                break;
            case 154:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DEFEND)) | (bit << BTL_ST2_DEFEND);
                break;
            case 155:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_GUARD)) | (bit << BTL_ST2_GUARD);
                break;
            case 156:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_SENTINEL)) | (bit << BTL_ST2_SENTINEL);
                break;
            case 157:
                c->params.statusFlags2 = (c->params.statusFlags2 & ~(1 << BTL_ST2_DOOM)) | (bit << BTL_ST2_DOOM);
                break;
            case 158:
                c->flags = val;
                break;
            case 159:
                c->params.doomDuration = val;
                break;
            case 160:
                c->params.doomCount = val;
                break;
            case 161:
                c->damageDirection = val;
                break;
            case 162:
                c->directionChangeFlag = val;
                break;
            case 163:
                c->directionChangeEffect = val;
                break;
            case 164:
                c->directionFixFlag = val;
                break;
            case 165:
                c->hitTerminateFlag = val;
                break;
            case 166:
                c->damageHp = val;
                break;
            case 167:
                c->damageMp = val;
                break;
            case 168:
                c->damageCtb = val;
                break;
            case 169:
                c->appearInvisibleFlag = val;
                break;
            case 170:
                c->effectHitCount = val;
                break;
            case 171:
                c->avoidFlag = val;
                break;
            case 172:
                c->blowExistFlag = bit;
                break;
            case 173:
                c->condition.bytes.escaped = bit;
                break;
            case 174:
                MsSetChrVisibleAppear(i, bit ^ 1);
                break;
            case 175:
                c->params.statusResist[BTL_ST_DEATH] = val;
                break;
            case 178:
                c->params.statusResist[BTL_ST_POISON] = val;
                break;
            case 177:
                c->params.statusResist[BTL_ST_STONE] = val;
                break;
            case 176:
                c->params.statusResist[BTL_ST_ZOMBIE] = val;
                break;
            case 179:
                c->params.statusResist[BTL_ST_POWER_BREAK] = val;
                break;
            case 180:
                c->params.statusResist[BTL_ST_MAGIC_BREAK] = val;
                break;
            case 181:
                c->params.statusResist[BTL_ST_ARMOR_BREAK] = val;
                break;
            case 182:
                c->params.statusResist[BTL_ST_MENTAL_BREAK] = val;
                break;
            case 183:
                c->params.statusResist[BTL_ST_CONFUSE] = val;
                break;
            case 184:
                c->params.statusResist[BTL_ST_BERSERK] = val;
                break;
            case 185:
                c->params.statusResist[BTL_ST_PROVOKE] = val;
                break;
            case 186:
                c->params.statusResist[BTL_ST_THREATEN] = val;
                break;
            case 187:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_SLEEP] = val;
                break;
            case 188:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_SILENCE] = val;
                break;
            case 189:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_DARKNESS] = val;
                break;
            case 190:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_SHELL] = val;
                break;
            case 191:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_PROTECT] = val;
                break;
            case 192:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_REFLECT] = val;
                break;
            case 193:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_TIDE] = val;
                break;
            case 194:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_BLAZE] = val;
                break;
            case 195:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_SHOCK] = val;
                break;
            case 196:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_NUL_FROST] = val;
                break;
            case 197:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_REGEN] = val;
                break;
            case 198:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_HASTE] = val;
                break;
            case 199:
                c->params.statusResist[BTL_TIMED_FIRST + BTL_SLOW] = val;
                break;
            case 200:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~1) | bit;
                break;
            case 201:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DISTILL_POWER)) | (bit << BTL_ST2_DISTILL_POWER);
                break;
            case 202:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DISTILL_MANA)) | (bit << BTL_ST2_DISTILL_MANA);
                break;
            case 203:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DISTILL_SPEED)) | (bit << BTL_ST2_DISTILL_SPEED);
                break;
            case 204:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DISTILL_MOVE)) | (bit << BTL_ST2_DISTILL_MOVE);
                break;
            case 205:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DISTILL_ABILITY)) | (bit << BTL_ST2_DISTILL_ABILITY);
                break;
            case 206:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_SHIELD)) | (bit << BTL_ST2_SHIELD);
                break;
            case 207:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_BOOST)) | (bit << BTL_ST2_BOOST);
                break;
            case 208:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_AUTO_LIFE)) | (bit << BTL_ST2_AUTO_LIFE);
                break;
            case 209:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_EJECT)) | (bit << BTL_ST2_EJECT);
                break;
            case 210:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_CURSE)) | (bit << BTL_ST2_CURSE);
                break;
            case 211:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DEFEND)) | (bit << BTL_ST2_DEFEND);
                break;
            case 212:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_GUARD)) | (bit << BTL_ST2_GUARD);
                break;
            case 213:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_SENTINEL)) | (bit << BTL_ST2_SENTINEL);
                break;
            case 214:
                c->params.extraStatusResist = (c->params.extraStatusResist & ~(1 << BTL_ST2_DOOM)) | (bit << BTL_ST2_DOOM);
                break;
            case 215:
                c->hpListOn = bit;
                break;
            case 216:
                MsSetChrVisibleCamera(i, bit);
                break;
            case 217:
                c->visibleOut = bit;
                break;
            case 218:
                c->turnFrames = val;
                break;
            case 219:
                c->returnTurnFrames = val;
                break;
            case 220:
                c->winPose = val;
                break;
            case 222:
                c->fastModelFlag = bit;
                break;
            case 224:
                c->commandType = val;
                break;
            case 225:
                c->effectTargetFlag = bit;
                break;
            case 226:
                c->magicEffectGround = val;
                break;
            case 227:
                c->magicEffectWater = val;
                break;
            case 228:
                c->idle2Probability = val;
                break;
            case 229:
                c->attackMotionType = val;
                break;
            case 230:
                c->attackIncSpeed = val;
                break;
            case 231:
                c->attackDecSpeed = val;
                break;
            case 232:
                c->params.ctb = val;
                break;
            case 233:
                c->appearCount = val;
                break;
            case 234:
                c->motionNumber = val;
                break;
            case 235:
                c->infoIndex = val;
                break;
            case 236:
                c->detailIndex = val;
                break;
            case 237:
                MsSetChrVisible(i, bit);
                break;
            case 238:
                c->motionDisposeFlag = bit;
                break;
            case 239:
                c->modelDisposeFlag = bit;
                break;
            case 240:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_DELAY)) | ((val & 1) << BTL_SPECIAL_NO_DELAY);
                break;
            case 241:
                MsSetChrShadowMode(i, 0, val);
                break;
            case 242:
                if (bit != 0) {
                    weak = 2;
                    c->params.currentHp = 0;
                }
                break;
            case 245:
                c->winSe = val;
                break;
            case 246:
                c->params.attackCount = val;
                break;
            case 247:
                c->nearMotion = val;
                break;
            case 250:
                c->nearMotionSet = val;
                break;
            case 251:
                if (bit != 0) msMoveReset(c); else MsMotionSpeedSetNormal(c);
                break;
            case 252:
                c->motionSpeedNormalStart = bit;
                break;
            case 253:
                c->ownAttackNear = bit;
                break;
            case 256:
                c->params.provokeCommandFlag = bit;
                break;
            case 257:
                c->params.provokerId = val;
                break;
            case 258:
                c->params.useMp0 = bit;
                break;
            case 259:
                c->params.iconNumber = val;
                break;
            case 260:
                c->soundHitCount = val;
                break;
            case 261:
                c->damageNumberPos = val / 100.0f;
                c->damageNumberPosSet = 1;
                break;
            case 262:
                c->params.summonerId = val;
                break;
            case 263:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_DAMAGE)) | (bit << BTL_SPECIAL_NO_DAMAGE);
                break;
            case 264:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_MAGIC)) | (bit << BTL_SPECIAL_NO_MAGIC);
                break;
            case 265:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_PHYSICAL)) | (bit << BTL_SPECIAL_NO_PHYSICAL);
                break;
            case 266:
                if (sub != 0) sub->learnCommand = val;
                break;
            case 267:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_ZANMATO)) | (bit << BTL_SPECIAL_NO_ZANMATO);
                break;
            case 268:
                c->params.overkillThreshold = val;
                break;
            case 269:
                c->returnMotionType = val;
                break;
            case 270:
                if (chr != 0) Ch_SetThicknessBtlCam(chr, (val / 100.0f) / c->scaleZ);
                break;
            case 271:
                if (chr != 0) Ch_SetCamHeight(chr, (val / 100.0f) / c->scaleY);
                break;
            case 272:
                if (chr != 0) Ch_SetFixHeight(chr, (val / 100.0f) / c->scaleY);
                break;
            case 273:
                MsAddYoujinbouCom(val);
                break;
            case 274:
                g_BtlGilAmount = val;
                break;
            case 275:
                if (sub != 0) sub->zanmatoLevel = val;
                break;
            case 276:
                c->params.actionsTaken = val;
                break;
            case 277:
                c->params.consent = val;
                break;
            case 278:
                c->attackNearFrame = val;
                break;
            case 279:
                c->params.energy = MsCheckRange(c->params.energy + val, 0, 100);
                break;
            case 280:
                c->params.overdrive = MsCheckRange(c->params.overdrive + val, 0, c->params.maxOverdrive);
                break;
            case 289:
                c->weakMotion = val;
                break;
            case 290:
                c->params.specialFlags = (c->params.specialFlags & ~(1 << BTL_SPECIAL_NO_BRIBE)) | (bit << BTL_SPECIAL_NO_BRIBE);
                break;
            case 291:
                c->attackMotionFrame = val;
                break;
            case 292:
                c->flags &= ~val;
                break;
            case 293:
                c->flags |= val;
                break;
            case 294:
                c->params.deathStatus = val;
                break;
            case 295:
                c->participation.bytes.scriptFlag295 = bit;
                break;
            case 296:
                c->limitBarPos = val / 100.0f;
                break;
            case 297:
                c->centerChrFlag = bit;
                break;
            case 299:
                if (sub != 0) sub->ap[0] = val;
                break;
            case 300:
                if (sub != 0) sub->ap[1] = val;
                break;
            case 301:
                if (sub != 0) sub->gil = val;
                break;
            case 302:
                recalc = 1; c->params.statBonuses[0] = val;
                break;
            case 303:
                recalc = 1; c->params.statBonuses[1] = val;
                break;
            case 304:
                recalc = 1; c->params.statBonuses[2] = val;
                break;
            case 305:
                recalc = 1; c->params.statBonuses[3] = val;
                break;
            case 306:
                recalc = 1; c->params.statBonuses[4] = val;
                break;
            case 307:
                recalc = 1; c->params.statBonuses[5] = val;
                break;
            case 308:
                recalc = 1; c->params.statBonuses[6] = val;
                break;
            case 309:
                recalc = 1; c->params.statBonuses[7] = val;
                break;
            case 310:
                c->params.useMp = val;
                break;
            case 311:
                c->params.useOverdrive = val;
                break;
            case 312:
                c->params.useOverdriveAll = bit;
                break;
            case 313:
                c->params.doublecast = bit;
                break;
            case 314:
                if (sub != 0) sub->drops[0].itemIds[0] = val;
                break;
            case 315:
                if (sub != 0) sub->drops[0].itemIds[1] = val;
                break;
            case 316:
                if (sub != 0) sub->drops[0].itemIds[2] = val;
                break;
            case 317:
                if (sub != 0) sub->drops[0].itemIds[3] = val;
                break;
            case 318:
                if (sub != 0) sub->drops[1].itemIds[0] = val;
                break;
            case 319:
                if (sub != 0) sub->drops[1].itemIds[1] = val;
                break;
            case 320:
                if (sub != 0) sub->drops[1].itemIds[2] = val;
                break;
            case 321:
                if (sub != 0) sub->drops[1].itemIds[3] = val;
                break;
            case 322:
                if (sub != 0) sub->drops[0].quantities[0] = val;
                break;
            case 323:
                if (sub != 0) sub->drops[0].quantities[1] = val;
                break;
            case 324:
                if (sub != 0) sub->drops[0].quantities[2] = val;
                break;
            case 325:
                if (sub != 0) sub->drops[0].quantities[3] = val;
                break;
            case 326:
                if (sub != 0) sub->drops[1].quantities[0] = val;
                break;
            case 327:
                if (sub != 0) sub->drops[1].quantities[1] = val;
                break;
            case 328:
                if (sub != 0) sub->drops[1].quantities[2] = val;
                break;
            case 329:
                if (sub != 0) sub->drops[1].quantities[3] = val;
                break;
            case 330:
                c->deathReturn = bit;
                break;
            case 331:
                if (bit != 0) {
                    u8 move = c->moveMode;
                    val = move & BTL_MOVE_WITHOUT_HOMING;
                    if (val != BTL_MOVE_SPLINE && val != BTL_MOVE_VELOCITY && !(move & BTL_MOVE_HOMING)) {
                        MsMotionSpeedReset(c);
                    }
                }
                break;
            case 332:
                if (bit == 0) bit = c->condition.bytes.death == 0;
                msSetChrBodyHit(c, 3, bit);
                break;
            case 333:
                MsSetSavePlyJoin(i, bit);
                break;
            case 334:
                c->eternalRelife = bit; MsSetEternalRelife(c);
                break;
            case 335:
                c->neckTargetFlag = bit;
                break;
            case 336:
                c->visibleOutOn = bit;
                break;
            case 337:
                BTL_REGEN_DAMAGE_FLAG(c) = bit;
                break;
            case 338:
                c->numberPrintElement = val;
                break;
#ifndef FFX_TARGET_JP
            case 339:
                c->motionRequestOn = val;
                break;
            case 340:
                c->doubleAttackDistance = val;
                break;
#ifdef FFX_BTL_LEGACY
            case 341: /* read-only */
                break;
#endif
#endif
#ifndef FFX_BTL_LEGACY
            case 343:
                c->placeOnRead = bit;
                break;
            case 344:
                c->nameConvertOn = bit;
                break;
            case 345:
                c->eventFlag = val;
                break;
#endif
            }
            count++;
            if (eff != 0) {
                MsStatusEffectCheck(i);
            }
            if (weak != 0) {
                MsSetChrWeak(i, -1);
                MsCheckAutoStatus(i, c);
                if (weak == 2) {
                    MsDamageCheckDeath(i, i, 0, 1);
                }
            }
            if (recalc != 0) {
                MsResetAutoStatus(c);
                MsSetRamChrParam(i);
                MsSetAutoStatus(c);
            }
        }
    }
    return count;
}

float MsGetChrMotionInfo(int id, int property) {
    int adjustOnEvade = 0;
    float v = 0.0f;
    BtlChr *c = MsGetChr(id);

    switch (property) {
    case 0:
        v = c->attackDistance;
        adjustOnEvade = 1;
        break;
    case 1:
        v = c->motionInfo1;
        adjustOnEvade = 1;
        break;
    case 2:
        v = c->motionInfo2;
        break;
    case 3:
        v = c->cueMoveSpeed;
        break;
    case 4:
        v = c->motionInfo4;
        break;
    case 5:
        v = c->cueMoveInitialSpeed;
        break;
    case 6:
        v = c->cueMoveAccel;
        break;
    case 7:
        v = c->weight;
        break;
    case 8:
        v = c->motionInfo8;
        break;
    case 9:
        v = c->thickness;
        break;
    }
    if (adjustOnEvade) {
        if (MsGetDamageResult(id, Battle_FirstSelectedActor(id, BTL_SELECT_TARGETS, 0, 1), 0, 0, 0) == BTL_REACT_EVADE) {
            v += 10.0;
        }
    }
    return v;
}

void MsSetChrMotionInfo(int id, int property, float value) {
    BtlChr *c = MsGetChr(id);
    Chr *chr = c->chr;

    switch (property) {
    case 0:
        c->attackDistance = value;
        break;
    case 1:
        c->motionInfo1 = value;
        break;
    case 2:
        c->motionInfo2 = value;
        break;
    case 3:
        c->cueMoveSpeed = value;
        break;
    case 4:
        c->motionInfo4 = value;
        break;
    case 5:
        c->cueMoveInitialSpeed = value;
        break;
    case 6:
        c->cueMoveAccel = value;
        break;
    case 7:
        c->weight = value;
        break;
    case 8:
        c->motionInfo8 = value;
        break;
    case 9:
        c->thickness = value;
        c->thicknessSet = 1;
        if (chr != 0) {
            Ch_SetThickness(chr, value);
        }
        break;
    }
}
