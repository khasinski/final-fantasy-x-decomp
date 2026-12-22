/* tu_187 0x1b89d8-0x1ba7d0: low; ~Ms (config/tu_map.tsv) */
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

    func_001B6790(a, va);
    ra = MsGetChrWidth(a);
    func_001B6790(b, vb);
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

int MsGetChrID(BtlChr *o)
{
    int a = 0;
    int b = 0;
    int r = 0;
    int cmd = o->fE;
    int i = cmd & 0xFFF;

    switch (cmd >> 12) {
    case 0:
        b = g_MsChrModelIds[i];
        if (i == 6 && AtelGetAlbhedRikku(6) != 0) {
            a = 0x29;
            o->weaponVisible = 0;
        } else {
            a = b;
        }
        r = i;
        break;
    case 1:
        b = i + 0x1000;
        r = i;
        a = b;
        break;
    }
    o->f08 = b;
    o->f04 = a;
    return r;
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
        if (c->f10 != 0) {
            c->params.currentHp = MsCheckRange(c->params.currentHp, 0, c->params.maxHp);
            c->params.currentMp = MsCheckRange(c->params.currentMp, 0, c->params.maxMp);
        }
    }
}

extern PlayerCommandData g_MsPlayerCommandData;
void MsSetRamChrParam(int id);
int MsSetChrImageDamageAttack(void *c);
void MsSetRamChrAbility(int id, BtlChr *chr);
void MsBuildGearList(int id);

extern u8 _ram_g_SaveData[] __asm__("g_SaveData");

void MsSetRamChrData(void)
{
    int i;
    int j;
    BtlChr *c;
    BtlChr *w;

    MsStructClear(&g_MsPlayerCommandData, sizeof(g_MsPlayerCommandData));
    for (i = 0; i < 0x5D; i++) {
        int a;
        int b;

        c = MsGetChr(i);
        c->f0C = i;
        c->f14 = i;
        c->specialWeaponId = 0xFF;
        c->f11 = 1;
        c->f24 = 1;
        c->f37 = 1;
        if (D_003172F0.f20FE != 0) {
            a = (i <= 0x11) ? 3 : 1;
            b = 0;
        } else {
            a = 1;
            b = 1;
        }
        c->f2A[2] = 3;
        c->f21 = 1;
        c->f22 = 1;
        c->f25 = b;
        c->f26[1] = -1;
        c->f26[2] = -1;
        c->f2A[0] = 0;
        c->f2A[1] = 1;
        c->f26[0] = b;
        c->f20 = a;
    }
    for (i = 0; i < 0x1F; i++) {
        c = MsGetChr(i);
        MsClearDamageSlots(c);
        c->fA92 = 1;
        c->fA93 = 1;
        c->fA94 = 1;
        c->fA9E = 0xFF;
        c->f40 = 1.0f;
        c->f44 = 1.0f;
        c->f15 = 1;
        c->f1B = 1;
        c->f1C = 0;
        c->weaponVisible = 1;
        for (j = 0; j < 4; j++) {
            c->f16[j] = 1;
        }
        c->f2D = 1;
        for (j = 0; j < 4; j++) {
            c->f2E[j] = 1;
        }
        c->f23 = 1;
        c->fE2 = i;
        c->fAB9 = 1;
        c->fAA4 = 0xFF;
        c->fAA5 = 0xFF;
        c->fACE = 8;
        c->fACF = 1;
        c->fAEC = 1;
        c->fAD5 = 1;
        c->fB1 = 0x10;
        MsMagicEffectSet(i, c);
        c->fBC = 0x100;
        c->fC0 = 0x100;
        c->scaleMultiplier = 8;
        c->f17C = 40.0f;
        c->fFB = 1;
        c->fDD = 1;
        c->fFF = 0xFF;
        c->f102 = 0xFF;
        c->fB2 = 0xFF;
        c->f10F = 0;
        c->fC8 = 0;
        c->fC9 = 0;
        c->fCF = 1;
        c->fF8 = 0xFF;
        c->infoIndex = 0xFF;
        c->detailIndex = 0xFF;
        c->f60 = 1.0f;
        c->f64 = 1.0f;
        c->f68 = 1.0f;
        c->f6C = 1.0f;
        c->fB0 = 0xFF;
        c->f180 = 0;
        c->f184 = 0;
        c->f194 = 3.0f;
        c->f198 = 3.0f;
        c->f190 = 0.4f;
        c->f170 = 6;
        c->f172 = 6;
        c->f178 = j;
        c->f179 = 0x20;
        c->f17A = 0x20;
        c->f19C = 50.0f;
        c->f1B0 = 0.2f;
        c->f32 = 1;
        c->f1F4 = 0;
        c->f1CC = 1;
        c->params.f394 = 0xFF;
        if (D_003172F0.f20FE != 0) {
            c->f34 = 0;
        } else {
            c->f34 = 1;
        }
        w = MsGetWeapon(i, 0);
        w->fE = i + 0x5000;
        w->fD = 0xE;
        w = MsGetWeapon(i, 1);
        w->fE = i + 0x5100;
        w->fD = 0xF;
    }
    for (i = 0; i < 3; i++) {
        u8 id = g_SaveInParty[i];
        if (id != 0xFF) {
            c = MsGetChr(id);
            c->battlePosition.index = i;
            c->f10 = 1;
            c->participation.bytes.active = 1;
            if (i == 1) {
                c->fB8 = i;
            }
        }
        g_BtlParty[i] = id;
    }
    for (; i < 7; i++) {
        g_BtlParty[i] = 0xFF;
    }
    for (i = 0; i < 0x11; i++) {
        g_MsPartyReserveList[i] = _ram_g_SaveData[offsetof(SaveData, party.reserve) + i];
    }
    for (i = 0; i < 0x12; i++) {
        c = MsGetChr(i);
        if (MsGetSavePlyJoin(i) == 1 || c->f10 != 0) {
            c->f10 = 1;
            c->fA96 = 1;
            c->fA9A = 1;
            c->fA97 = 1;
            c->fA98 = 1;
            c->fA99 = 1;
        }
    }
    for (i = 0; i < 0x12; i++) {
        c = MsGetChr(i);
        c->fA95 = 1;
        c->fE = i;
        MsGetChrID(c);
        MsSetRamChr(0, i);
        for (j = 0; j < 2; j++) {
            w = MsGetWeapon(i, j);
            w->f04 = MsGetSaveWeaponModel(c->params.equipmentIds[j]);
        }
    }
    for (i = 0; i < 0x1F; i++) {
        c = MsGetChr(i);
        if (MsGetRamChrMonster(i) != 0) {
            c->fB5 = 3;
            c->fB6 = 3;
            c->fFD = 3;
            c->battlePosition.kind = BTL_POS_MONSTER;
        } else {
            c->fB5 = 0;
            c->fB6 = 0;
            if (MsGetRamChrSummon(i) != 0) {
                c->battlePosition.index = i - 8;
                c->battlePosition.kind = BTL_POS_SUMMON;
                c->f1E = 1;
                c->fFD = 8;
                c->fB9 = 1;
                c->fAD5 = 0;
                if (i == 0x10) {
                    c->fB8 = 1;
                }
            } else {
                c->battlePosition.kind = BTL_POS_PARTY;
                c->fFD = 8;
                c->fF7 = 1;
            }
        }
    }
    j = 0;
    for (i = 0; i < 8; i++) {
        c = MsGetMon(i);
        c->fE = D_003172F0.sceneBanks[1].scene->monsterIds[i];
        MsGetChrID(c);
        if (c->fE != 0xFFFF) {
            MsSetMonsterCheck(c->fE, MsGetSaveMonsterMeet());
            c->battlePosition.index = j++;
            c->fAB3 = 1;
            c->f10 = 1;
            c->f39 = 1;
            c->fA96 = 1;
            c->fA9A = 1;
            c->fA97 = 1;
            c->fA98 = 1;
            c->fA99 = 1;
            c->participation.bytes.active = 1;
            c->hitReactionFlags = 3;
        }
    }
}

void MsSetRamMonData(void) {
    int i;

    for (i = 0; i < 8; i++) {
        if (S2_MsGetMon(i)->f10 != 0) {
            MsSetRamChr(0, i + 0x14);
        }
    }
}

int MsGetChrCommandFlag(int id, int n) {
    BtlChr *c = MsGetChr(id);
    int r = 0;
    int i;
    int m;

    n &= 0xFFF;
    m = 1 << (n & 15);
    i = n / 16;
    if (c->params.knownCommands[i] & m) {
        r = 1;
    }
    if (c->params.commandUseFlags[i] & m) {
        r |= 2;
    }
    return r;
}

void MsSetRamChrCommand(int id, int n, int on) {
    BtlChr *c = MsGetChr(id);
    int i;
    int m;

    n &= 0xFFF;
    i = n / 16;
    m = 1 << (n & 15);
    if (on) {
        c->params.knownCommands[i] |= m;
    } else {
        c->params.knownCommands[i] &= ~m;
    }
}

void MsSetRamChrCommandUse(int id, int n, int on) {
    BtlChr *c = MsGetChr(id);
    int i;
    int m;

    n &= 0xFFF;
    i = n / 16;
    m = 1 << (n & 15);
    if (on) {
        c->params.commandUseFlags[i] |= m;
    } else {
        c->params.commandUseFlags[i] &= ~m;
    }
}

int MsChrUnableToAct(int id) {
    int r = 0;
    BtlChr *c = MsGetChr(id);

    if (c->params.currentHp <= 0 || c->fA94 == 0 || c->condition.bytes.escaped != 0 || c->params.f398 != 0) {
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
        MsGetChr(i)->fA94 = on;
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

int func_001B97B0(s16 *bits, int n) {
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
    register int r_6_1 __asm__("$6");
    register u32 r5 __asm__("$5"); /* DEBT(REG): hold the item array base in the player branch and the item section offset in the monster branch. */
    register u8 *r7 __asm__("$7"); /* DEBT(REG): hold the item pointer in the player branch and the equipment base in the monster branch. */
    BtlChr *c = MsGetChr(id);
    BattleChrParams *params = &c->params;

    MsStructClear(params, sizeof(*params));
    if (MsGetRamChrMonster(id) == 0) {
        BattlePlayerData *ex = MsGetExcelData(id, D_003172F0.playerTable, 0);
        PartySlot *ps = &g_SavePartySlots[id];
        u8 *name = ((u8 *)g_SavePartySlots) + 0xD80 + id * 0x14;
        int j;

        for (j = 0; j < 0x14; j++) {
            params->name[j] = *name++;
        }
        params->flags250 = ex->flags;
        params->partyFlags = ps->partyFlags;
        params->f27A = MsCheckRange(ps->b37, 0, 0xFF);
        params->f285 = 0xFF;
        params->f286 = 0xFF;
        params->flags278 = 0;
        params->f27B = ps->overdriveMode;
        params->overdrive = ps->overdrive;
        params->maxOverdrive = ps->overdriveMax;
        params->doomCount = 0;
        params->doomDuration = ex->b2A;
        params->captureId = 0;
        params->f398 = ps->recoveryBattles;
        params->f399 = ex->b2B;
        params->f28C = ps->ap;
        params->currentHp = ps->hp;
        params->currentMp = ps->mp;
        params->overkillThreshold = ps->maxHp;
        params->f3A4 = params->currentHp;
        params->f3A8 = params->currentMp;
        params->f3BC = -1;
        params->f391 = 0xFF;
        params->f3A1 = 0x32;
        params->f3D9 = 0;
        c->overkillRemaining = params->overkillThreshold;
        params->f282 = id;
        params->f283 = 0;
        params->apMultiplier = 1.0f;
        params->gilStealRate = 0xFF;
        MsSetRamChrParam(id);
        {
            register s32 off __asm__("$2") = id * sizeof(BtlItemSlot); /* DEBT(REG): compute the item offset in v0 before loading the slot. */
            u16 c3000 = 0x3000;
            r5 = (u32)g_BtlItemMem;
            params->statusFlags = 0;
            params->statusFlags2 = 0;
            params->f386 = c3000;
            r7 = (u8 *)r5 + off;
            c->items = (BtlItemSlot *)r7;
        }
        if (MsGetRamChrSummon(id) != 0) {
            params->f388 = 0;
        } else {
            params->f388 = 0x3021;
        }
        params->flags278 |= 0x200;
        params->f393 = 0xFF;
        params->f394 = 0xFF;
        for (j = 0; j < 0x16; j++) {
            params->commandUseFlags[j] = 0;
        }
        MsSetChrImageDamageAttack(c);
        MsSetRamChrAbility(id, c);
        MsBuildGearList(id);
        if (D_003172F0.f20FE != 0 || D_003172F0.f2115 == 2) {
            MsSetCommandUse(id, 0x3002, 1);
        }
        if (D_003172F0.forcePartyHpOne != 0) {
            params->currentHp = 1;
        }
    } else {
        MonsterData *m = c->monsterData[0];
        MonsterData *lang = c->monsterData[func_001BD360()];
        BattleMonsterFile *m48 = c->file.monsterFile;
        int cnt;
        int i;

        if (m48 != 0) {
            u8 *mname;
            BtlItemSlot *dst;
            u8 *m2F;

            {
                u16 w08 = m->h74;
                c->f08 = w08;
                __asm__("" : "+r"(m) : "m"(c->f08)); /* DEBT(ORDER): commit the model ID before reading status resistance. */
            }
            m2F = m->statusResist;
            __asm__("" : "+r"(lang) : "r"(m2F)); /* DEBT(ORDER): keep the name lookup after the resistance pointer is formed. */
            {
                int loff = lang->name.offset;
                mname = lang->text + loff;
            }
            {
                for (r_6_1 = 0; r_6_1 < 0x28; r_6_1++) {
                    params->name[r_6_1] = mname[r_6_1];
                }
            }
            {
                u8 *p52;
                u8 ff;
                r7 = params->equipmentIds;
                p52 = r7 + 1;
                ff = 0xFF;
                for (r_6_1 = 1; r_6_1 >= 0; r_6_1--) {
                    *p52-- = ff;
                }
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
            params->f27A = MsCheckRange(m->b2A, 0, 0xFF);
            params->flags278 = m->flags;
            params->damageFormula = 1;
            params->f285 = 0xFF;
            params->f286 = 0xFF;
            params->attackPower = 0x10;
            params->maxOverdrive = 0x64;
            params->f27B = 0;
            params->overdrive = 0;
            params->doomCount = 0;
            params->doomDuration = m->b77;
            params->captureId = m->captureId;
            params->f398 = 0;
            params->f399 = 0;
            params->currentHp = m->hp;
            params->currentMp = m->mp;
            params->overkillThreshold = m->overkill;
            c->overkillRemaining = params->overkillThreshold;
            params->f391 = 0xFF;
            params->f3D9 = 1;
            params->f3BC = -1;
            params->f3A4 = params->currentHp;
            params->f3A8 = params->currentMp;
            params->f3A1 = 0;
            params->f299 = 0;
            params->f29A = m->elements[0];
            params->f29B = m->elements[1];
            params->f29C = m->elements[2];
            params->f29D = m->elements[3];
            params->f2FC = 0;
            params->autoStatus.flags = 0;
            params->autoStatus.flags2 = 0;
            params->baseAutoStatus.flags = m->h48;
            {
                u16 h4A = m->h4A;
                params->baseAutoStatus.timed = h4A;
            }
            params->baseAutoStatus.flags2 = m->h4C;
            params->extraAutoStatus.flags = 0;
            params->extraAutoStatus.timed = 0;
            params->extraAutoStatus.flags2 = 0;
            {
                BtlItemSlot *src;
                r5 = m48->itemsOffset;
                src = (BtlItemSlot *)((u8 *)m48 + (s32)r5);
                dst = &g_BtlItemMem[id];
                *dst = *src;
                c->items = dst;
            }
            for (i = 0; i < 0x19; i++) {
                params->statusResist[i] = MsCheckRange(params->statusResist[i] + m2F[i], 0, 0xFF);
            }
            params->f31A = m->h4E;
            params->f386 = m->h70;
            params->f394 = params->f393 = params->f388 = 0xFF;
            params->f282 = m->b76;
            params->f283 = 0;
        }
        params->gilStealRate = 0xFF;
        params->apMultiplier = 1.0f;
        MsSetChrImageDamageAttack(c);
        cnt = 0;
        {
            u16 cmd0 = 0x3001;
            btl_ply_win[id].commands[cnt++] = cmd0;
        }
        {
            int j;
            for (j = 0; j < 16; j++) {
                if (cnt < 0x14 && m->commands[j] != 0) {
                    btl_ply_win[id].commands[cnt++] = m->commands[j];
                }
            }
        }
        for (; cnt < 0x14; cnt++) {
            btl_ply_win[id].commands[cnt] = 0xFF;
        }
        if (D_003172F0.forceMonsterHpOne != 0) {
            params->currentHp = 1;
        }
    }
    MsSetEternalRelife(c);
    MsSetChrWeak(id, -1);
    MsSetAutoStatus(c);
    if (params->currentHp <= 0 || (c->params.statusFlags & 1)) {
        u16 f = c->params.statusFlags | 1;
        s8 v2 = 2;
        c->condition.bytes.death = v2;
        c->params.statusFlags = f;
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
                list = btl_ply_win[id].f78;
                max = 0x18;
                break;
            case 2:
                list = btl_ply_win[id].f48;
                max = 0x18;
                break;
            case 3:
                list = btl_ply_win[id].fA8;
                max = 0x20;
                break;
            case 14:
                list = btl_ply_win[id].fE8;
                max = 0x20;
                break;
            case 4:
                list = btl_ply_win[id].f128;
                max = 0x18;
                break;
            }
        } else {
            if ((cmd->action.flags >> 12) & 1) {
                list = btl_ply_win[id].left;
                max = 8;
            } else if ((cmd->action.flags >> 11) & 1) {
                list = btl_ply_win[id].f38;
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
    register BtlPlyWin *win __asm__("$5") = btl_ply_win; /* DEBT(REG): keep the window in a1 across both equipment passes. */
    int k;

    win = &win[id];
    for (k = 0; k < 2; k++) {
        u16 *h2 = win->armor;
        u16 *dst = win->weapons;
        int i;

        if (k != 0) {
            dst = h2;
        }

        for (i = 0; i < 0xC8; i++) {
            SaveEquipment *p = &g_SaveEquipment[i];
            if (p->occupied != 0 && p->kind == k && p->owner == id && !((p->flags >> 1) & 1)) {
                *dst++ = i + 0x5000;
            }
        }
        __asm__("" : "+r"(win)); /* DEBT(ORDER): recompute the destination for the armor pass. */
    }
}
