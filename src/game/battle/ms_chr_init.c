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
    g_BtlItemMem = user_malloc(31 * sizeof(*g_BtlItemMem), 5, g_MsBtlItemGetMemLabel, -1);
    if (g_BtlItemMem) {
        MsStructClear(g_BtlItemMem, 31 * sizeof(*g_BtlItemMem));
    }
    btl_ply_win = user_malloc(31 * sizeof(*btl_ply_win), 5, g_MsBtlPlyWinMemLabel, -1);
    if (btl_ply_win) {
        MsStructFill((u16 *)btl_ply_win, 31 * sizeof(*btl_ply_win), 0xFF);
    }
}

void MsBtlFreeItemMem(void) {
    if (g_BtlItemMem != 0) {
        user_free(g_BtlItemMem, 5);
        g_BtlItemMem = 0;
    }
    if (btl_ply_win != 0) {
        user_free(btl_ply_win, 5);
        btl_ply_win = 0;
    }
}

int MsGetChrID(BtlChr *actor)
{
    int model = 0;
    int motionGroup = 0;
    int index = 0;
    int character = actor->chrNum;
    int row = character & 0xFFF;

    switch (character >> 12) {
    case 0:
        motionGroup = g_MsChrModelIds[row];
        if (row == 6 && AtelGetAlbhedRikku(6) != 0) {
            model = 0x29;
            actor->weaponVisible = 0;
        } else {
            model = motionGroup;
        }
        index = row;
        break;
    case 1:
        motionGroup = row + 0x1000;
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
    for (i = 0; i < 0x1F; i++) {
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
    for (i = 0; i < 0x5D; i++) {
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
            motionType = (i <= 0x11) ? 3 : 1;
            shadow = 0;
        } else {
            motionType = 1;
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
    for (i = 0; i < 0x1F; i++) {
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
#ifdef FFX_BTL_LEGACY
        /* DEBT(ORDER): keep the visibility stores before the body-hit
         * requests in builds without the eventFlag store above. */
        __asm__("" : "+m"(c->weaponVisible));
#endif
        for (j = 0; j < 4; j++) {
            c->bodyHitRequests[j] = 1;
        }
        c->fastModelFlag = 1;
        c->damageChr = i;
        c->cursorElement = 1;
        c->inputCueIndex = 0xFF;
        c->commandCueIndex = 0xFF;
        c->effectHitCount = 8;
        c->fACF = 1;
        c->effectLevel = 1;
        c->afterimageAllowed = 1;
        c->waitMotion = 0x10;
        MsMagicEffectSet(i, c);
        c->motionSpeed = 0x100;
        c->motionSpeedNormal = 0x100;
        c->scaleMultiplier = 8;
        c->attackDistance = 40.0f;
        c->winPose = 1;
        c->directionChangeEffect = 1;
        c->linkParent = 0xFF;
        c->numberPrintElement = 0xFF;
        c->nextMotion = 0xFF;
        c->weakMotion = 0;
        c->attackMotionType = 0;
        c->returnMotionType = 0;
        c->footSoundOn = 1;
        c->headTargetId = 0xFF;
        c->infoIndex = 0xFF;
        c->detailIndex = 0xFF;
        c->scaleX = 1.0f;
        c->scaleY = 1.0f;
        c->scaleZ = 1.0f;
        c->bindScale = 1.0f;
        c->currentMotion = 0xFF;
        c->f180 = 0;
        c->f184 = 0;
        c->cueMoveSpeed = 3.0f;
        c->f198 = 3.0f;
        c->cueMoveAccel = 0.4f;
        c->turnFrames = 6;
        c->returnTurnFrames = 6;
        c->idle2Probability = j;
        c->attackIncSpeed = 0x20;
        c->attackDecSpeed = 0x20;
        c->weight = 50.0f;
        c->battlePosTolerance = 0.2f;
        c->enMapId = 1;
        c->battleHeight = 0;
        c->heightMode = 1;
        c->params.guardedId = 0xFF;
        if (btl.underwater != 0) {
            c->gravityMode = 0;
        } else {
            c->gravityMode = 1;
        }
        w = MsGetWeapon(i, 0);
        w->chrNum = i + 0x5000;
        w->bindElement = 0xE;
        w = MsGetWeapon(i, 1);
        w->chrNum = i + 0x5100;
        w->bindElement = 0xF;
    }
    for (i = 0; i < 3; i++) {
        u8 id = g_SaveInParty[i];
        if (id != 0xFF) {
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
    for (; i < 7; i++) {
        g_BtlParty[i] = 0xFF;
    }
    for (i = 0; i < 0x11; i++) {
        g_MsPartyReserveList[i] = g_SaveData.party.members[i + 3];
    }
    for (i = 0; i < 0x12; i++) {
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
    for (i = 0; i < 0x12; i++) {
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
    for (i = 0; i < 0x1F; i++) {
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
                c->battlePosition.index = i - 8;
                c->battlePosition.kind = BTL_POS_SUMMON;
                c->bindEffectPending = 1;
                c->appearMotionFlag = 8;
                c->deathReturn = 1;
                c->afterimageAllowed = 0;
                if (i == 0x10) {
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
    for (i = 0; i < 8; i++) {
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

    for (i = 0; i < 8; i++) {
        if (S2_MsGetMon(i)->inUse != 0) {
            MsSetRamChr(0, i + 0x14);
        }
    }
}

int MsGetChrCommandFlag(int id, int command) {
    BtlChr *c = MsGetChr(id);
    int flags = 0;
    int word;
    int mask;

    command &= 0xFFF;
    mask = 1 << (command & 15);
    word = command / 16;
    if (c->params.knownCommands[word] & mask) {
        flags = 1;
    }
    if (c->params.commandUseFlags[word] & mask) {
        flags |= 2;
    }
    return flags;
}

void MsSetRamChrCommand(int id, int command, int known) {
    BtlChr *c = MsGetChr(id);
    int word;
    int mask;

    command &= 0xFFF;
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

    command &= 0xFFF;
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

int MsGetCommandUse(int id, int cmd)
{
    int i = cmd & 0xFFF;
    int r = 0;
    BtlChr *c;
    int w;
    int m;

    switch (cmd >> 12) {
    case 3:
        c = MsGetChr(id);
        w = i / 16;
        m = 1 << (cmd & 0xF);
        if (c->params.commandUseFlags[w] & m) {
            r = 1;
        }
        if (cmd == 0x30FF) {
            for (i = 15; i < 18; i++) {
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
    case 2:
        if (cmd == *(u16 *)&g_BtlPendingUseItem && MsGetSaveItemNum(cmd) <= 0) {
            r = 1;
        }
        break;
    }
    return r;
}

void MsSetCommandUse(int id, int cmd, int on)
{
    BtlChr *c;
    int i = cmd & 0xFFF;
    int w;
    int m;

    switch (cmd >> 12) {
    case 0:
        MsGetChr(i)->commandUseOn = on;
        break;
    case 3:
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
    n &= 0xFFF;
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
    chr->params.statusFlags = (chr->params.statusFlags & 0xFFFE) | (dead & 1);
}

void MsClearDamageSlots(BtlChr *p) {
    int i;
    for (i = 0; i < 2; i++) {
        p->damage[i].id = 0xFF;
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

        for (j = 0; j < 0x14; j++) {
            params->name[j] = *name++;
        }
        params->flags250 = ex->flags;
        params->partyFlags = ps->partyFlags;
        params->poisonPercent = MsCheckRange(ps->poisonPercent, 0, 0xFF);
        params->threatenedBy = 0xFF;
        params->threatTargetId = 0xFF;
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
        params->summonerId = 0xFF;
        params->energy = 0x32;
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
        params->forcedCommand = 0x3000;
        items = &g_BtlItemMem[id];
        c->items = items;
        if (MsGetRamChrSummon(id) != 0) {
            params->skipCommand = 0;
        } else {
            params->skipCommand = 0x3021;
        }
        params->specialFlags |= 0x200;
        params->guardAttackerId = 0xFF;
        params->guardedId = 0xFF;
        for (j = 0; j < 0x16; j++) {
            params->commandUseFlags[j] = 0;
        }
        MsSetChrImageDamageAttack(c);
        MsSetRamChrAbility(id, c);
        MsBuildGearList(id);
        if (btl.underwater != 0 || btl.battleType == 2) {
            MsSetCommandUse(id, 0x3002, 1);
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
                params->equipmentIds[j] = 0xFF;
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
            params->damageFormula = 1;
            params->threatenedBy = 0xFF;
            params->threatTargetId = 0xFF;
            params->attackPower = 0x10;
            params->maxOverdrive = 0x64;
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
            params->summonerId = 0xFF;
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
            for (i = 0; i < 0x19; i++) {
                params->statusResist[i] = MsCheckRange(params->statusResist[i] + m->statusResist[i], 0, 0xFF);
            }
            params->extraStatusResist = m->extraStatusResist;
            params->forcedCommand = m->forcedCommand;
            params->guardedId = params->guardAttackerId = params->skipCommand = 0xFF;
            params->iconType = m->iconType;
            params->iconNumber = 0;
        }
#ifndef FFX_BTL_EARLY
        params->gilStealRate = 0xFF;
        params->apMultiplier = 1.0f;
#endif
        MsSetChrImageDamageAttack(c);
        commandCount = 0;
        btl_ply_win[id].commands[commandCount++] = 0x3001;
        for (k = 0; k < 16; k++) {
            if (commandCount < 0x14 && m->commands[k] != 0) {
                btl_ply_win[id].commands[commandCount++] = m->commands[k];
            }
        }
        for (; commandCount < 0x14; commandCount++) {
            btl_ply_win[id].commands[commandCount] = 0xFF;
        }
        if (btl.forceMonsterHpOne != 0) {
            params->currentHp = 1;
        }
    }
    MsSetEternalRelife(c);
    MsSetChrWeak(id, -1);
    MsSetAutoStatus(c);
    if (params->currentHp <= 0 || (c->params.statusFlags & 1)) {
        c->condition.bytes.death = 2;
        c->params.statusFlags |= 1;
    }
}

u8 *MsGetBattleList(int mode, int *out);

void MsSetRamChrAbility(int id, BtlChr *chr) {
    u16 *dst = chr->params.knownCommands;
    PartySlot *ps = &g_SavePartySlots[id];
    PlayerCommandData *cmd;
    int is_yojimbo;
    int is_magus;
    int cmd_id;
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        dst[i] = ps->commandBits[i];
    }
    for (i = 0; i < 16; i++) {
        dst[6 + i] = g_SaveData.party.sharedCommandBits[i];
    }
    is_yojimbo = 0;
    is_magus = 0;
    if (id == 0xE) {
        is_yojimbo = 1;
    }
    if (id >= 0xF && id <= 0x11) {
        is_magus = 1;
    }
    for (i = 0; i < 0x140; i++) {
        int kind;
        cmd = MsGetRomPlyCommand(i, 0);
        kind = cmd->action.menuFlags & 0xF8;
        if (kind == 8) {
            int has = 0;
            int sub = cmd->action.submenu;
            for (j = 0; j < 0x140; j++) {
                PlayerCommandData *c2 = MsGetRomPlyCommand(j, 0);
                if ((c2->action.menuFlags & 7) == 0 && c2->action.commandGroup == sub) {
                    if (MsGetChrCommandFlag(id, j) & 1) {
                        has = 1;
                        break;
                    }
                }
            }
            switch (sub) {
            case 6:
            case 17:
                for (j = 0; j < 0x70; j++) {
                    if (g_SaveData.itemIds[j] != 0 && g_SaveData.itemCounts[j] != 0) {
                        has = 1;
                    }
                }
                break;
            case 5:
                for (j = 8; j < 0x12; j++) {
                    if (g_SavePartySlots[j].partyFlags & 1) {
                        has = 1;
                        break;
                    }
                }
                break;
            case 7:
                for (j = 0; j < 200; j++) {
                    if (g_SaveData.equipment[j].occupied != 0 &&
                        g_SaveData.equipment[j].kind == 0 &&
                        g_SaveData.equipment[j].owner == id &&
                        !((g_SaveData.equipment[j].flags >> 1) & 1)) {
                        has = 1;
                        break;
                    }
                }
                break;
            case 15:
                for (j = 0; j < 200; j++) {
                    if (g_SaveData.equipment[j].occupied != 0 &&
                        g_SaveData.equipment[j].kind == 1 &&
                        g_SaveData.equipment[j].owner == id &&
                        !((g_SaveData.equipment[j].flags >> 1) & 1)) {
                        has = 1;
                        break;
                    }
                }
                break;
            case 10:
                MsGetBattleList(sub, &has);
                if (has != 0) {
                    has = 1;
                }
                break;
            }
            if (kind == 8) {
                MsSetRamChrCommand(id, i, has);
            } else if (has == 0) {
                MsSetRamChrCommandUse(id, i, 1);
            }
        }
        {
            u8 owner = cmd->action.commandOwner;
            if (owner == 0xFF) {
                if (is_yojimbo != 0 || is_magus != 0) {
                    MsSetRamChrCommand(id, i, 0);
                }
            } else if (owner != id) {
                MsSetRamChrCommand(id, i, 0);
            }
        }
    }
    for (i = 0; i < 0x140; i++) {
        u16 *list;
        int max;
        int on;
        int empty;

        cmd = MsGetRomPlyCommand(i, 0);
        cmd_id = i + 0x3000;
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
                max = 8;
            } else if ((cmd->action.flags >> 11) & 1) {
                list = btl_ply_win[id].right;
                max = 8;
            } else {
                list = btl_ply_win[id].commands;
                max = 0x14;
            }
        }
        on = MsGetChrCommandFlag(id, i) & 1;
        empty = -1;
        if (list != 0) {
            for (j = 0; j < max; j++) {
                if (list[j] == 0xFF && empty < 0) {
                    empty = j;
                }
                if (list[j] == cmd_id) {
                    if (on == 0) {
                        list[j] = 0xFF;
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
        for (j = 7; j > pos; j--) {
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
        for (i = 0; i < 200; i++) {
            if (g_SaveEquipment[i].occupied != 0 && g_SaveEquipment[i].kind == kind && g_SaveEquipment[i].owner == id && !((g_SaveEquipment[i].flags >> 1) & 1)) {
                dst[n++] = i + 0x5000;
            }
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* MsGetChrID maps the first eight party slots and ten summon slots
 * to their base character models before any event-specific override. */
int g_MsChrModelIds[18] PAL_DATA("ms_chr_models") = {
    1, 2, 3, 4, 5, 6, 7, 8,
    0x3001, 0x3002, 0x3003, 0x3004, 0x3006,
    0x3007, 0x3008, 0x3009, 0x300a, 0x300b,
};

/* MsBtlGetItemMem allocates the 31 window records on the heap. */
BtlPlyWin *btl_ply_win PAL_DATA("ms_player_windows") = 0;
#endif
