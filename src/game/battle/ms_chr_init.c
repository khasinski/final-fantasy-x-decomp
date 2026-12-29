/* tu_187 0x1b89d8-0x1ba7d0: low; ~Ms (config/tu_map.tsv) */
/* Fills the battle records of all characters when a battle is loaded. Party members and aeons get their values from
 * the save data, monsters from their monster file. For each of them it also builds the lists of commands, and for the
 * party the lists of weapons and armor. Other functions read and set the known and disabled commands of a character.
 * The record lookup by id for the data tables is here too; battle and menu code use it. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/battle_party_stats.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_misc_ext.h"
#include "ffx/battle_ids.h"

enum {
    MODEL_AL_BHED_RIKKU = 0x29,
    MODEL_MONSTER_BASE = 0x1000,
    PRIMARY_WEAPON_BASE = 0x5000,
    SECONDARY_WEAPON_BASE = 0x5100,
    MOTION_GROUND = 1,
    MOTION_SWIM = 3,
    MOTION_NORMAL_SPEED = 0x100,
    PARTY_ACTIVE_SLOTS = 3,
    /* Both copy loops compare signed counters on EE. */
    PARTY_RESERVE_SLOTS = (int)sizeof(g_MsPartyReserveList),
    SAVED_NAME_BYTES = (int)sizeof(SaveCharacterName),
    SPECIAL_NO_ZANMATO = 1 << 9
};

enum {
    COMMAND_KNOWN = 1,
    COMMAND_DISABLED = 2,
    COMMAND_ROWS = 320,
    COMMAND_PERSONAL_WORDS = 6,
    COMMAND_SHARED_WORDS = 16,
    COMMAND_WINDOW_SLOTS = 20,
    COMMAND_SIDE_SLOTS = 8,
    MENU_SUBMENU = 8,
    MENU_WEAPON = 7,
    MENU_ARMOR = 15
};

float MsGetChrBetweenDist(int a, int b) {
    float va[4];
    float vb[4];
    float ra, rb;

    MsGetChrPos(a, va);
    ra = MsGetChrWidth(a);
    MsGetChrPos(b, vb);
    rb = MsGetChrWidth(b);
    return MsPointLen2D(va, vb) - ra - rb;
}

void *MsGetExcelData(int id, ExcelTable *table, u8 **stringsOut) {
    ExcelRange *first = table->ranges;
    ExcelRange *range = first;
    int i;

    for (i = 0; i < table->rangeCount; i++, range++) {
        if (id >= range->firstId && id <= range->lastId) {
            if (stringsOut != 0) {
                *stringsOut = (u8 *)table + range->dataOffset + range->recordBytes;
            }
            return (u8 *)table + range->dataOffset + (id - range->firstId) * range->stride;
        }
    }
    /* Unknown IDs use the first record and its string pool. */
    if (stringsOut != 0) {
        *stringsOut = (u8 *)table + first->dataOffset + first->recordBytes;
    }
    return (u8 *)table + first->dataOffset;
}

int MsGetExcelDataNum(ExcelTable *table, int i) {
    ExcelRange *range = table->ranges;
    range += i;
    return range->lastId - range->firstId + 1;
}

void MsBtlInitItemMem(void) {
    g_BtlItemMem = 0;
    btl_ply_win = 0;
}

void MsBtlGetItemMem(void) {
    g_BtlItemMem = user_malloc(BTL_CHR_MAX * sizeof(*g_BtlItemMem), MEM_OWNER_MASA, g_MsBtlItemGetMemLabel, -1);
    if (g_BtlItemMem) {
        MsStructClear(g_BtlItemMem, BTL_CHR_MAX * sizeof(*g_BtlItemMem));
    }
    btl_ply_win = user_malloc(BTL_CHR_MAX * sizeof(*btl_ply_win), MEM_OWNER_MASA, g_MsBtlPlyWinMemLabel, -1);
    if (btl_ply_win) {
        MsStructFill((u16 *)btl_ply_win, BTL_CHR_MAX * sizeof(*btl_ply_win), SLOT_EMPTY);
    }
}

void MsBtlFreeItemMem(void) {
    if (g_BtlItemMem != 0) {
        user_free(g_BtlItemMem, MEM_OWNER_MASA);
        g_BtlItemMem = 0;
    }
    if (btl_ply_win != 0) {
        user_free(btl_ply_win, MEM_OWNER_MASA);
        btl_ply_win = 0;
    }
}

/* Al Bhed Rikku keeps her usual motion group with a different model. */
int MsGetChrID(BtlChr *actor)
{
    int model = 0;
    int motionGroup = 0;
    int index = 0;
    int character = actor->chrNum;
    int row = character & TABLE_ROW_MASK;

    switch (character >> 12) {
    case 0:
        motionGroup = g_MsChrModelIds[row];
        if (row == BTL_RIKKU && AtelGetAlbhedRikku(BTL_RIKKU) != 0) {
            model = MODEL_AL_BHED_RIKKU;
            actor->weaponVisible = 0;
        } else {
            model = motionGroup;
        }
        index = row;
        break;
    case 1:
        motionGroup = row + MODEL_MONSTER_BASE;
        index = row;
        model = motionGroup;
        break;
    }
    actor->motionGroupId = motionGroup;
    actor->modelId = model;
    return index;
}

/* clamp(val, lo, hi) */
int MsCheckRange(int val, int lo, int hi) {
    if (val < lo) {
        val = lo;
    }
    if (val > hi) {
        val = hi;
    }
    return val;
}

void MsCheckStatus(void) {
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->inUse != 0) {
            c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
            c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
        }
    }
}

extern PlayerCommandData g_MsPlayerCommandData;
void MsSetRamChrParam(int id);
int MsSetChrImageDamageAttack(void *c);
void MsBuildGearList(int id);

void MsSetRamChrData(void)
{
    int i;
    int j;
    BtlChr *c;
    BtlChr *w;

    MsStructClear(&g_MsPlayerCommandData, sizeof(g_MsPlayerCommandData));
    /* Actor records and both weapon banks share this prefix. */
    for (i = 0; i < BTL_CHR_MAX + BTL_WEAPON_MAX; i++) {
        int motionType;
        int shadow;

        c = MsGetChr(i);
        c->id = i;
        c->ownerId = i;
        c->specialWeaponId = 0xFF;
        c->ownsResources = 1;
        c->modelOn = 1;
        c->hideCalc = 1;
        if (btl.underwater != 0) {
            motionType = (i < BTL_PLAYER_SLOTS) ? MOTION_SWIM : MOTION_GROUND;
            shadow = 0;
        } else {
            motionType = MOTION_GROUND;
            shadow = 1;
        }
        c->shadowModes[2] = 3;
        c->motionDisposeFlag = 1;
        c->modelDisposeFlag = 1;
        c->shadowEntry = shadow;
        c->shadowRequests[1] = -1;
        c->shadowRequests[2] = -1;
        c->shadowModes[0] = 0;
        c->shadowModes[1] = 1;
        c->shadowRequests[0] = shadow;
        c->systemMotionType = motionType;
    }
    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        MsClearDamageSlots(c);
        c->existFlag = 1;
        c->blowExistFlag = 1;
        c->commandUseOn = 1;
#ifndef FFX_BTL_LEGACY
        c->eventFlag = 0xFF;
#endif
        c->opacity = 1.0f;
        c->specular = 1.0f;
        c->shown = 1;
        c->visibleOut = 1;
        c->visibleOutOn = 0;
        c->weaponVisible = 1;
        for (j = 0; j < 4; j++) {
            c->visible[j] = 1;
        }
        c->bodyHitFlag = 1;
        for (j = 0; j < 4; j++) {
            c->bodyHitRequests[j] = 1;
        }
        c->fastModelFlag = 1;
        c->damageChr = i;
        c->cursorElement = 1;
        c->inputCueIndex = 0xFF;
        c->commandCueIndex = 0xFF;
        c->effectHitCount = 8;
        c->castEffectOn = 1;
        c->effectLevel = 1;
        c->afterimageAllowed = 1;
        c->waitMotion = 0x10;
        MsMagicEffectSet(i, c);
        c->motionSpeed = MOTION_NORMAL_SPEED;
        c->motionSpeedNormal = MOTION_NORMAL_SPEED;
        c->scaleMultiplier = 8;
        c->attackDistance = 40.0f;
        c->winPose = 1;
        c->directionChangeEffect = 1;
        c->linkParent = BTL_NO_ACTOR;
        c->numberPrintElement = 0xFF;
        c->nextMotion = 0xFF;
        c->weakMotion = 0;
        c->attackMotionType = 0;
        c->returnMotionType = 0;
        c->footSoundOn = 1;
        c->headTargetId = BTL_NO_ACTOR;
        c->infoIndex = 0xFF;
        c->detailIndex = 0xFF;
        c->scaleX = 1.0f;
        c->scaleY = 1.0f;
        c->scaleZ = 1.0f;
        c->bindScale = 1.0f;
        c->currentMotion = 0xFF;
        c->motionInfo1 = 0;
        c->motionInfo8 = 0;
        c->cueMoveSpeed = 3.0f;
        c->motionInfo4 = 3.0f;
        c->cueMoveAccel = 0.4f;
        c->turnFrames = 6;
        c->returnTurnFrames = 6;
        c->idle2Probability = 4;
        c->attackIncSpeed = 0x20;
        c->attackDecSpeed = 0x20;
        c->weight = 50.0f;
        c->battlePosTolerance = 0.2f;
        c->enMapId = 1;
        c->battleHeight = 0;
        c->heightMode = 1;
        c->params.guardedId = BTL_NO_ACTOR;
        if (btl.underwater != 0) {
            c->gravityMode = 0;
        } else {
            c->gravityMode = 1;
        }
        w = MsGetWeapon(i, 0);
        w->chrNum = i + PRIMARY_WEAPON_BASE;
        w->bindElement = 0xE;
        w = MsGetWeapon(i, 1);
        w->chrNum = i + SECONDARY_WEAPON_BASE;
        w->bindElement = 0xF;
    }
    for (i = 0; i < PARTY_ACTIVE_SLOTS; i++) {
        u8 id = g_SaveInParty[i];
        if (id != BTL_NO_ACTOR) {
            c = MsGetChr(id);
            c->battlePosition.index = i;
            c->inUse = 1;
            c->participation.bytes.active = 1;
            if (i == 1) {
                c->centerChrFlag = i;
            }
        }
        g_BtlParty[i] = id;
    }
    for (; i < BTL_MAIN_PARTY; i++) {
        g_BtlParty[i] = BTL_NO_ACTOR;
    }
    for (i = 0; i < PARTY_RESERVE_SLOTS; i++) {
        g_MsPartyReserveList[i] = g_SaveData.party.members[i + PARTY_ACTIVE_SLOTS];
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        c = MsGetChr(i);
        if (MsGetSavePlyJoin(i) == 1 || c->inUse != 0) {
            c->inUse = 1;
            c->actionOn = 1;
            c->effectTargetFlag = 1;
            c->ctbListOn = 1;
            c->hpListOn = 1;
            c->cursorOn = 1;
        }
    }
    for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
        c = MsGetChr(i);
#ifndef FFX_BTL_LEGACY
        c->nameConvertOn = 1;
#endif
        c->chrNum = i;
        MsGetChrID(c);
        MsSetRamChr(0, i);
        for (j = 0; j < 2; j++) {
            w = MsGetWeapon(i, j);
            w->modelId = MsGetSaveWeaponModel(c->params.equipmentIds[j]);
        }
    }
    for (i = 0; i < BTL_CHR_MAX; i++) {
        c = MsGetChr(i);
        if (MsGetRamChrMonster(i) != 0) {
            c->deathPattern = 3;
            c->defaultDeathPattern = 3;
            c->appearMotionFlag = 3;
            c->battlePosition.kind = BTL_POS_MONSTER;
        } else {
            c->deathPattern = 0;
            c->defaultDeathPattern = 0;
            if (MsGetRamChrSummon(i) != 0) {
                c->battlePosition.index = i - BTL_VALEFOR;
                c->battlePosition.kind = BTL_POS_SUMMON;
                c->bindEffectPending = 1;
                c->appearMotionFlag = 8;
                c->deathReturn = 1;
                c->afterimageAllowed = 0;
                if (i == BTL_SANDY) {
                    c->centerChrFlag = 1;
                }
            } else {
                c->battlePosition.kind = BTL_POS_PARTY;
                c->appearMotionFlag = 8;
                c->neckTargetFlag = 1;
            }
        }
    }
    j = 0;
    for (i = 0; i < BTL_MON_COUNT; i++) {
        c = MsGetMon(i);
        c->chrNum = btl.sceneBanks[1].scene->monsterIds[i];
        MsGetChrID(c);
        if (c->chrNum != 0xFFFF) {
            MsSetMonsterCheck(c->chrNum, MsGetSaveMonsterMeet());
            c->battlePosition.index = j++;
            c->autoInput = 1;
            c->inUse = 1;
#ifndef FFX_TARGET_JP
            c->motionRequestOn = 1;
#endif
            c->actionOn = 1;
            c->effectTargetFlag = 1;
            c->ctbListOn = 1;
            c->hpListOn = 1;
            c->cursorOn = 1;
            c->participation.bytes.active = 1;
            c->hitReactionFlags = 3;
        }
    }
}

void MsSetRamMonData(void) {
    int i;

    for (i = 0; i < BTL_MON_COUNT; i++) {
        if (S2_MsGetMon(i)->inUse != 0) {
            MsSetRamChr(0, i + BTL_MON_TOP);
        }
    }
}

int MsGetChrCommandFlag(int id, int command) {
    BtlChr *c = MsGetChr(id);
    int flags = 0;
    int word;
    int mask;

    command &= TABLE_ROW_MASK;
    mask = 1 << (command & 15);
    word = command / 16;
    if (c->params.knownCommands[word] & mask) {
        flags = COMMAND_KNOWN;
    }
    if (c->params.commandUseFlags[word] & mask) {
        flags |= COMMAND_DISABLED;
    }
    return flags;
}

void MsSetRamChrCommand(int id, int command, int known) {
    BtlChr *c = MsGetChr(id);
    int word;
    int mask;

    command &= TABLE_ROW_MASK;
    word = command / 16;
    mask = 1 << (command & 15);
    if (known) {
        c->params.knownCommands[word] |= mask;
    } else {
        c->params.knownCommands[word] &= ~mask;
    }
}

void MsSetRamChrCommandUse(int id, int command, int disabled) {
    BtlChr *c = MsGetChr(id);
    int word;
    int mask;

    command &= TABLE_ROW_MASK;
    word = command / 16;
    mask = 1 << (command & 15);
    if (disabled) {
        c->params.commandUseFlags[word] |= mask;
    } else {
        c->params.commandUseFlags[word] &= ~mask;
    }
}

int MsChrUnableToAct(int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);

    if (c->params.currentHp <= 0 || c->commandUseOn == 0 || c->condition.bytes.escaped != 0 || c->params.recoveryBattles != 0) {
        r = 1;
    }
    return r;
}

int MsGetSaveItemNum(int);

/* A set bit blocks a command. Summoning the Sisters requires all three. */
int MsGetCommandUse(int id, int cmd)
{
    int i = cmd & TABLE_ROW_MASK;
    int r = 0;
    BtlChr *c;
    int w;
    int m;

    switch (cmd >> 12) {
    case TABLE_COMMAND:
        c = MsGetChr(id);
        w = i / 16;
        m = 1 << (cmd & 0xF);
        if (c->params.commandUseFlags[w] & m) {
            r = 1;
        }
        if (cmd == BTL_CMD_MAGUS_SISTERS) {
            for (i = BTL_MAGUS_FIRST; i <= BTL_MAGUS_LAST; i++) {
                if (MsChrUnableToAct(i) != 0) {
                    r = 1;
                    break;
                }
            }
        }
        break;
    case 0:
        if (MsChrUnableToAct(i) != 0) {
            r = 1;
        }
        break;
    case TABLE_ITEM:
        if (cmd == (u16)g_BtlPendingUseItem && MsGetSaveItemNum(cmd) <= 0) {
            r = 1;
        }
        break;
    }
    return r;
}

void MsSetCommandUse(int id, int cmd, int on)
{
    BtlChr *c;
    int i = cmd & TABLE_ROW_MASK;
    int w;
    int m;

    switch (cmd >> 12) {
    case 0:
        MsGetChr(i)->commandUseOn = on;
        break;
    case TABLE_COMMAND:
        c = MsGetChr(id);
        w = i / 16;
        m = 1 << (cmd & 0xF);
        if (on != 0) {
            c->params.commandUseFlags[w] |= m;
        } else {
            c->params.commandUseFlags[w] &= ~m;
        }
        break;
    }
}

int MsCheckIdBit(s16 *bits, int n) {
    int mask;
    n &= TABLE_ROW_MASK;
    mask = 1 << (n & 15);
    if (bits[n / 16] & mask) {
        return -1;
    }
    return 0;
}

void MsClearStatus(s32 id, s32 dead) {
    BtlChr *chr = MsGetChr(id);
    BattleChrParams *p = &chr->params;
    int i;

    p->statusFlags = 0;
    for (i = 0; i < BTL_TIMED_COUNT; i++) {
        p->statusTurns[i] = 0;
    }
    p->statusFlags2 = 0;
    for (i = 0; i < 6; i++) {
        p->statLevels[i] = 0;
    }
    MsLimitStatusProcess(id, chr, 0);
    chr->params.statusFlags = (chr->params.statusFlags & ~(1 << BTL_ST_DEATH)) | (dead & 1);
}

void MsClearDamageSlots(BtlChr *p) {
    int i;
    for (i = 0; i < 2; i++) {
        p->damage[i].id = BTL_NO_ACTOR;
    }
}

void MsSetRamChr(int unused, int id)
{
    BtlChr *c = MsGetChr(id);
    BattleChrParams *params = &c->params;
    BtlItemSlot *items;
    int j;

    MsStructClear(params, sizeof(*params));
    if (MsGetRamChrMonster(id) == 0) {
        BattlePlayerData *ex = MsGetExcelData(id, btl.playerTable, 0);
        PartySlot *ps = &g_SaveData.slot[id];
        char *name = g_SaveData.names[id];

        for (j = 0; j < SAVED_NAME_BYTES; j++) {
            params->name[j] = *name++;
        }
        params->flags250 = ex->flags;
        params->partyFlags = ps->partyFlags;
        params->poisonPercent = MsCheckRange(ps->poisonPercent, 0, 0xFF);
        params->threatenedBy = BTL_NO_ACTOR;
        params->threatTargetId = BTL_NO_ACTOR;
        params->specialFlags = 0;
        params->overdriveMode = ps->overdriveMode;
        params->overdrive = ps->overdrive;
        params->maxOverdrive = ps->overdriveMax;
        params->doomCount = 0;
        params->doomDuration = ex->doomDuration;
        params->captureId = 0;
        params->recoveryBattles = ps->recoveryBattles;
        params->recoveryDuration = ex->recoveryDuration;
        params->ap = ps->ap;
        params->currentHp = ps->hp;
        params->currentMp = ps->mp;
        params->overkillThreshold = ps->maxHp;
        params->hpBeforeDamage = params->currentHp;
        params->mpBeforeDamage = params->currentMp;
        params->shownStatusColor = -1;
        params->summonerId = BTL_NO_ACTOR;
        params->energy = 50;
        params->limitBarFlagCam = 0;
        c->overkillRemaining = params->overkillThreshold;
        params->iconType = id;
        params->iconNumber = 0;
#ifndef FFX_BTL_EARLY
        params->apMultiplier = 1.0f;
        params->gilStealRate = 0xFF;
#endif
        MsSetRamChrParam(id);
        params->statusFlags = 0;
        params->statusFlags2 = 0;
        params->forcedCommand = BTL_CMD_ATTACK;
        items = &g_BtlItemMem[id];
        c->items = items;
        if (MsGetRamChrSummon(id) != 0) {
            params->skipCommand = 0;
        } else {
            params->skipCommand = BTL_CMD_DEFEND;
        }
        params->specialFlags |= SPECIAL_NO_ZANMATO;
        params->guardAttackerId = BTL_NO_ACTOR;
        params->guardedId = BTL_NO_ACTOR;
        for (j = 0; j < COMMAND_PERSONAL_WORDS + COMMAND_SHARED_WORDS; j++) {
            params->commandUseFlags[j] = 0;
        }
        MsSetChrImageDamageAttack(c);
        MsSetRamChrAbility(id, c);
        MsBuildGearList(id);
        if (btl.underwater != 0 || btl.battleType == 2) {
            MsSetCommandUse(id, BTL_CMD_SWITCH, 1);
        }
        if (btl.forcePartyHpOne != 0) {
            params->currentHp = 1;
        }
    } else {
        MonsterData *m = c->monsterData[0];
#ifdef FFX_BTL_EARLY
        MonsterData *lang = m;
#else
        MonsterData *lang = c->monsterData[MsGetSaveConfigEnglish()];
#endif
        BattleMonsterFile *file = c->file.monsterFile;
        int commandCount;
        int i;
        int k;

        if (file != 0) {
            u8 *name;

            c->motionGroupId = m->motionGroupId;
            name = lang->text + (u16)lang->name;
            for (j = 0; j < BTL_NAME_SIZE; j++) {
                params->name[j] = name[j];
            }
            for (j = 0; j < 2; j++) {
                params->equipmentIds[j] = SLOT_EMPTY;
            }
            params->maxHp = m->hp;
            params->maxMp = m->mp;
            params->baseMaxHp = m->hp;
            params->baseMaxMp = m->mp;
            params->strength = MsCheckRange(m->stats[0], 1, 0xFF);
            params->defense = MsCheckRange(m->stats[1], 1, 0xFF);
            params->magic = MsCheckRange(m->stats[2], 1, 0xFF);
            params->magicDefense = MsCheckRange(m->stats[3], 1, 0xFF);
            params->agility = MsCheckRange(m->stats[4], 1, 0xFF);
            params->luck = MsCheckRange(m->stats[5], 1, 0xFF);
            params->evasion = MsCheckRange(m->stats[6], 0, 0xFF);
            params->accuracy = MsCheckRange(m->stats[7], 1, 0xFF);
            params->poisonPercent = MsCheckRange(m->poisonPercent, 0, 0xFF);
            params->specialFlags = m->specialFlags;
            params->damageFormula = BTL_FORMULA_PHYSICAL;
            params->threatenedBy = BTL_NO_ACTOR;
            params->threatTargetId = BTL_NO_ACTOR;
            params->attackPower = 16;
            params->maxOverdrive = 100;
            params->overdriveMode = 0;
            params->overdrive = 0;
            params->doomCount = 0;
            params->doomDuration = m->doomDuration;
            params->captureId = m->captureId;
            params->recoveryBattles = 0;
            params->recoveryDuration = 0;
            params->currentHp = m->hp;
            params->currentMp = m->mp;
            params->overkillThreshold = m->overkill;
            c->overkillRemaining = params->overkillThreshold;
            params->summonerId = BTL_NO_ACTOR;
            params->limitBarFlagCam = 1;
            params->shownStatusColor = -1;
            params->hpBeforeDamage = params->currentHp;
            params->mpBeforeDamage = params->currentMp;
            params->energy = 0;
            params->attackElements = 0;
            params->elementAbsorb = m->elements[0];
            params->elementNull = m->elements[1];
            params->elementResist = m->elements[2];
            params->elementWeak = m->elements[3];
            params->hasConditionalAuto = 0;
            params->autoStatus.flags = 0;
            params->autoStatus.flags2 = 0;
            params->baseAutoStatus.flags = m->autoStatusFlags;
            params->baseAutoStatus.timed = m->autoStatusTimed;
            params->baseAutoStatus.flags2 = m->autoStatusFlags2;
            params->extraAutoStatus.flags = 0;
            params->extraAutoStatus.timed = 0;
            params->extraAutoStatus.flags2 = 0;
            items = &g_BtlItemMem[id];
            *items = *(BtlItemSlot *)((u8 *)file + file->itemsOffset);
            c->items = items;
            for (i = 0; i < BTL_STATUS_RATE_COUNT; i++) {
                params->statusResist[i] = MsCheckRange(params->statusResist[i] + m->statusResist[i], 0, 0xFF);
            }
            params->extraStatusResist = m->extraStatusResist;
            params->forcedCommand = m->forcedCommand;
            params->guardedId = params->guardAttackerId = params->skipCommand = SLOT_EMPTY;
            params->iconType = m->iconType;
            params->iconNumber = 0;
        }
#ifndef FFX_BTL_EARLY
        params->gilStealRate = 0xFF;
        params->apMultiplier = 1.0f;
#endif
        MsSetChrImageDamageAttack(c);
        commandCount = 0;
        btl_ply_win[id].commands[commandCount++] = BTL_CMD_ITEM;
        for (k = 0; k < 16; k++) {
            if (commandCount < COMMAND_WINDOW_SLOTS && m->commands[k] != 0) {
                btl_ply_win[id].commands[commandCount++] = m->commands[k];
            }
        }
        for (; commandCount < COMMAND_WINDOW_SLOTS; commandCount++) {
            btl_ply_win[id].commands[commandCount] = SLOT_EMPTY;
        }
        if (btl.forceMonsterHpOne != 0) {
            params->currentHp = 1;
        }
    }
    MsSetEternalRelife(c);
    MsSetChrWeak(id, -1);
    MsSetAutoStatus(c);
    if (params->currentHp <= 0 || (c->params.statusFlags & (1 << BTL_ST_DEATH))) {
        c->condition.bytes.death = 2;
        c->params.statusFlags |= 1 << BTL_ST_DEATH;
    }
}

u8 *MsGetBattleList(int mode, int *out);

/* The save keeps the first 96 command bits per actor and the rest in
 * the party record. Submenus depend on their children or inventory. */
void MsSetRamChrAbility(int id, BtlChr *chr) {
    u16 *dst = chr->params.knownCommands;
    PartySlot *ps = &g_SavePartySlots[id];
    PlayerCommandData *cmd;
    int is_yojimbo;
    int is_magus;
    int cmd_id;
    int i;
    int j;

    for (i = 0; i < COMMAND_PERSONAL_WORDS; i++) {
        dst[i] = ps->commandBits[i];
    }
    for (i = 0; i < COMMAND_SHARED_WORDS; i++) {
        dst[COMMAND_PERSONAL_WORDS + i] = g_SaveData.party.sharedCommandBits[i];
    }
    is_yojimbo = 0;
    is_magus = 0;
    if (id == BTL_YOJIMBO) {
        is_yojimbo = 1;
    }
    if (id >= BTL_MAGUS_FIRST && id <= BTL_MAGUS_LAST) {
        is_magus = 1;
    }
    for (i = 0; i < COMMAND_ROWS; i++) {
        int kind;
        cmd = MsGetRomPlyCommand(i, 0);
        kind = cmd->action.menuFlags & 0xF8;
        if (kind == MENU_SUBMENU) {
            int has = 0;
            int sub = cmd->action.submenu;
            for (j = 0; j < COMMAND_ROWS; j++) {
                PlayerCommandData *c2 = MsGetRomPlyCommand(j, 0);
                if ((c2->action.menuFlags & 7) == 0 && c2->action.commandGroup == sub) {
                    if (MsGetChrCommandFlag(id, j) & COMMAND_KNOWN) {
                        has = 1;
                        break;
                    }
                }
            }
            switch (sub) {
            case 6:
            case 17:
                for (j = 0; j < ITEM_SLOTS; j++) {
                    if (g_SaveData.itemIds[j] != 0 && g_SaveData.itemCounts[j] != 0) {
                        has = 1;
                    }
                }
                break;
            case LIST_AEONS:
                for (j = BTL_VALEFOR; j < BTL_PLAYER_SLOTS; j++) {
                    if (g_SavePartySlots[j].partyFlags & 1) {
                        has = 1;
                        break;
                    }
                }
                break;
            case MENU_WEAPON:
                for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                    if (g_SaveData.equipment[j].occupied != 0 &&
                        g_SaveData.equipment[j].kind == 0 &&
                        g_SaveData.equipment[j].owner == id &&
                        !((g_SaveData.equipment[j].flags >> 1) & 1)) {
                        has = 1;
                        break;
                    }
                }
                break;
            case MENU_ARMOR:
                for (j = 0; j < EQUIPMENT_SLOTS; j++) {
                    if (g_SaveData.equipment[j].occupied != 0 &&
                        g_SaveData.equipment[j].kind == 1 &&
                        g_SaveData.equipment[j].owner == id &&
                        !((g_SaveData.equipment[j].flags >> 1) & 1)) {
                        has = 1;
                        break;
                    }
                }
                break;
            case LIST_SWITCH_CANDIDATES:
                MsGetBattleList(sub, &has);
                if (has != 0) {
                    has = 1;
                }
                break;
            }
            /* The EE code rechecks the menu kind after the child scan,
             * retaining the fallback even though the outer test implies it. */
            if (kind == MENU_SUBMENU) {
                MsSetRamChrCommand(id, i, has);
            } else if (has == 0) {
                MsSetRamChrCommandUse(id, i, 1);
            }
        }
        {
            u8 owner = cmd->action.commandOwner;
            if (owner == BTL_NO_ACTOR) {
                if (is_yojimbo != 0 || is_magus != 0) {
                    MsSetRamChrCommand(id, i, 0);
                }
            } else if (owner != id) {
                MsSetRamChrCommand(id, i, 0);
            }
        }
    }
    for (i = 0; i < COMMAND_ROWS; i++) {
        u16 *list;
        int max;
        int on;
        int empty;

        cmd = MsGetRomPlyCommand(i, 0);
        cmd_id = i + (TABLE_COMMAND << 12);
        list = 0;
        max = 0;
        if ((cmd->action.menuFlags & 7) == 0) {
            switch (cmd->action.commandGroup) {
            case 1:
                list = btl_ply_win[id].group1;
                max = 0x18;
                break;
            case 2:
                list = btl_ply_win[id].group2;
                max = 0x18;
                break;
            case 3:
                list = btl_ply_win[id].group3;
                max = 0x20;
                break;
            case 14:
                list = btl_ply_win[id].group14;
                max = 0x20;
                break;
            case 4:
                list = btl_ply_win[id].group4;
                max = 0x18;
                break;
            }
        } else {
            if ((cmd->action.flags >> 12) & 1) {
                list = btl_ply_win[id].left;
                max = COMMAND_SIDE_SLOTS;
            } else if ((cmd->action.flags >> 11) & 1) {
                list = btl_ply_win[id].right;
                max = COMMAND_SIDE_SLOTS;
            } else {
                list = btl_ply_win[id].commands;
                max = COMMAND_WINDOW_SLOTS;
            }
        }
        on = MsGetChrCommandFlag(id, i) & COMMAND_KNOWN;
        empty = -1;
        if (list != 0) {
            for (j = 0; j < max; j++) {
                if (list[j] == SLOT_EMPTY && empty < 0) {
                    empty = j;
                }
                if (list[j] == cmd_id) {
                    if (on == 0) {
                        list[j] = SLOT_EMPTY;
                    } else {
                        on = -1;
                    }
                }
            }
            if (on > 0 && empty >= 0) {
                list[empty] = cmd_id;
            }
        }
    }
    MsSortCommand(&btl_ply_win[id]);
    for (i = 0; i < chr->params.extraCommandCount; i++) {
        int pos;
        cmd_id = chr->params.extraCommands[i];
        pos = chr->params.extraCommandPositions[i];
        for (j = COMMAND_SIDE_SLOTS - 1; j > pos; j--) {
            btl_ply_win[id].left[j] = btl_ply_win[id].left[j - 1];
        }
        btl_ply_win[id].left[pos] = cmd_id;
    }
}

void MsBuildGearList(int id) {
    BtlPlyWin *win = btl_ply_win;
    int kind;
    int i;
    int n;
    u16 *dst;

    for (kind = 0; kind < 2; kind++) {
        n = 0;
        if (kind == 0) {
            dst = win[id].weapons;
        } else {
            dst = win[id].armor;
        }
        for (i = 0; i < EQUIPMENT_SLOTS; i++) {
            if (g_SaveEquipment[i].occupied != 0 && g_SaveEquipment[i].kind == kind && g_SaveEquipment[i].owner == id && !((g_SaveEquipment[i].flags >> EQUIPMENT_HIDDEN) & 1)) {
                dst[n++] = i + EQUIPMENT_BASE;
            }
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* MsGetChrID maps the first eight party slots and ten summon slots
 * to their base character models before any event-specific override. */
int g_MsChrModelIds[BTL_PLAYER_SLOTS] PAL_DATA("ms_chr_models") = {
    1, 2, 3, 4, 5, 6, 7, 8,
    0x3001, 0x3002, 0x3003, 0x3004, 0x3006,
    0x3007, 0x3008, 0x3009, 0x300a, 0x300b,
};

/* MsBtlGetItemMem allocates the 31 window records on the heap. */
BtlPlyWin *btl_ply_win PAL_DATA("ms_player_windows") = 0;
#endif
