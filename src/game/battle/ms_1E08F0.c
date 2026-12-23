/* tu_209 0x1e08f0-0x1e1f40: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_menu_ext.h"

void MsWeaponDispose(int kind, int i, int flags, BtlChr *p) {
    BtlChr *q;
    Chr *chr;

    if (p == 0) {
        return;
    }
    chr = p->chr;
    if (chr != 0) {
        if (flags & 8) {
            Ch_ModelPurgePacket(chr, 1);
            p->packetPending = 1;
        }
        if (flags & 1) {
            Ch_Dispose(chr);
            p->chr = 0;
        }
    }
    if (p->motionGroupId != 0 && (flags & 4) && p->noDispose == 0) {
        ChN_DisposeSystemMGRP(p->motionGroupId, p->systemMotionType);
        p->motionGroupId = 0;
        p->motionReady = 0;
    }
    if (p->modelId != 0 && (flags & 2) && p->noDispose == 0) {
        ChN_DataDispose(p->modelId, 0);
        p->modelId = 0;
    }
    q = MsGetWeaponSpecial(kind, i);
    if (q != 0) {
        MsBtlChrInfoFree(q);
        *(sptr *)&q->chr = *(sptr *)&p->chr; /* DEBT(CAST): preserve the load of chr before f04. */
        q->modelId = p->modelId;
        q->motionGroupId = p->motionGroupId;
        q->motionReady = p->motionReady;
    }
}

void MsWeaponReadSet(BtlChr *c, int a, int b) {
    if (c->effectState == 0) {
        c->effectState = 8;
        c->weaponReadSlot = a;
        c->weaponReadItem = b & 0xFFF;
    }
}

void MsWeaponFadeIn(int a, int b, int c);

void MsWeaponRead(int id, int slot, int item) {
    BtlChr *c;

    id &= 0xFF;
    c = MsGetChr(id);
    item &= 0xFFF;
    if (c->effectState == 9) {
        u8 *wp = c->params.equipmentIds;
        int old_mdl;
        int new_mdl;
        BtlChr *w;

        wp += slot;
        old_mdl = MsGetSaveWeaponModel(*wp);
        new_mdl = MsGetSaveWeaponModel(item);

        MsEquipSaveWeapon(id, slot, item);
        *wp = item;
        w = MsGetWeapon(id, slot);
        c->effectOverlay = 0;
        c->effectState = 10;
        MsSetSaveParam(id);
        if (old_mdl != new_mdl) {
            *((s8 *)c + 0xABD) = 1;
            MsWeaponDispose(id, slot, 7, w);
            if (slot == 0) {
                MsEffectWeaponFree(id);
                MsSEPchrClear(c, 1);
                if (c->file.buffer != 0) {
                    user_free(c->file.buffer, 5);
                    c->file.buffer = 0;
                }
            }
            w->modelId = new_mdl;
            MsBtlReadCueRegistChrWeapon(id, 1 << slot);
            if (slot == 0) {
                MsBtlReadCueRegist(3, id, id, 0, 9);
            }
        } else {
            *((s8 *)c + 0xABD) = 0;
            MsWeaponFadeIn(id, slot, 8);
        }
    }
}

void MsWeaponSetTransparent(int id, int a, int b) {
    BtlChr *c = MsGetWeapon(id, a);
    if (c->chr != 0) {
        Ch_SetTransparent(c->chr, 0.0f, b);
    }
}

void MsWeaponFadeIn(int a, int b, int c) {
    Chr *w = MsGetWeapon(a, b)->chr;
    if (w != 0) {
        Ch_SetTransparent(w, 0.0f, 0);
        Ch_SetTransparent(w, 1.0f, c);
    }
}

int MsEquipmentHasUnmarked(void)
{
    SaveEquipment *p;
    int i;

    for (i = 0; i < 200; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> 3) & 1) && !((p->flags >> 1) & 1)) {
            return 1;
        }
    }
    return 0;
}

int MsEquipmentMarkFirst(int clear)
{
    SaveEquipment *p;
    int i;

    for (i = 0; i < 200; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> 3) & 1)) {
            if (clear != 0) {
                p->flags &= 0xFD;
            } else {
                p->flags |= 2;
            }
            return 1;
        }
    }
    return 0;
}

void MsChangeWeaponInvisible(int arg, int flag) {
    int slot = (u8)arg;
    if (slot < 7) {
        PartySlot *p = &g_SavePartySlots[slot];
        int i;
        for (i = 0; i < 2; i++) {
            u8 id = i == 0 ? p->weapon : p->armor;
            if (id != 0xFF) {
                SaveEquipment *e = MsGetSaveWeapon(id, 0);
                e->flags = (e->flags & ~2) | ((flag & 1) << 1);
            }
        }
    }
}

int MsChangeWeaponWakka(int a) {
    SaveEquipment *p;
    int i;
    u16 h0;
    u8 b2;
    u8 b6;

    for (i = 0; i < 200; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> 3) & 1) && !((p->flags >> 1) & 1)) {
            MsFieldItemGetMes(a);
            if (btlgetdata_mes.equipmentCount > 0) {
                h0 = p->nameId;
                b2 = p->occupied;
                b6 = p->equippedBy;
                *p = btlgetdata_mes.equipment[0];
                p->nameId = h0;
                p->occupied = b2;
                p->equippedBy = b6;
            }
            return 1;
        }
    }
    return 0;
}

void MsMemCheckInit(void) {
    g_BtlMemCheck = 0x40;
    g_BtlMemCheckBuf = 0;
}

void MsMemCheckRegist(void *handle, int size) {
    size += 0x10;
    g_BtlMemCheck += ((size + 0x3F) / 64) * 64;
}

void MsMemCheckSum(int n) {
    int sz = n - g_BtlMemCheck - 0x10;
    if (sz > 0) {
        /* DEBT(TYPE): storing the address as a word preserves the original allocation sequence. */
        g_BtlMemCheckBuf = (sptr)user_malloc(sz / 64 * 64, 5, g_MsMemReserveLabel, -1);
    }
    if (n < g_BtlMemCheck) {
        MsBattleError(g_MsMemOverErrMsg);
    }
}

void MsMemCheckFree(void) {
    if (g_BtlMemCheckBuf != 0) {
        user_free((void *)g_BtlMemCheckBuf, 5);
        g_BtlMemCheckBuf = 0;
    }
}

void MsSetChrCommandType(u8 id, int v)
{
    MsGetChr(id)->commandType = v;
}

int MsEffectSignal(int id, int a, int b) {
    int ch = id & 0xFF;
    BtlChr *c;

    if (MsBtlChrNumCheck(ch) != 0 && MsGetChrTop() != 0) {
        c = MsGetChr(ch);
        if (c->isSpecialWeapon != 0) {
            ch = c->ownerId;
            c = MsGetChr(ch);
        }
        c->motionSignals |= 1 << a;
        switch (a) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            MsEffectSignalMotion(ch, c, a);
            break;
        case 0:
            c->motionSignalCount++;
        case 9:
            MsEffectSignalDamage(ch, c, a);
            break;
        case 1:
            MsEffectSignalHit(ch, c);
            break;
        case 2:
            MsEffectSignalAvoid(ch, c);
            break;
        }
    }
    return 0;
}

void MsEffectSignalDamage(int id, BtlChr *c, int a) {
    int t = c->commandType;
    int fl;
    int x4;
    int has;
    int r;
    int k;
    u8 s;

    switch (t) {
    case 1:
    case 4:
        r = MsGetDamageResult(id, Battle_FirstSelectedActor(id, -16, 0, 1), &fl, &x4, &has);
        if (has != 0) {
            k = 0xFF;
            switch (r) {
            case 6:
                k = 0;
                break;
            case 4:
                k = 2;
                break;
            case 0:
            case 1:
            case 17:
                break;
            default:
                k = 1;
                break;
            }
            if (k != 0xFF && c->hitSoundOn != 0) {
                if (c->soundHitCount >= 0) {
                    k = c->soundHitCount;
                }
                if (k != 0xFF) {
                    MsChrSePlay(id, k);
                }
            }
            if ((fl & 7) != 0 && c->hitEffectOn != 0) {
                s = c->effectHitCount;
                if (s != 0) {
                    if (fl & 0x100) {
                        MsEtCriticalEffect(id, 0);
                    }
                    MsSetChrEffect8(id, 0, s, 1);
                }
            }
        }
        if (a != 0) {
            if (a == 9) {
                c->hitSoundOn = 0;
                c->hitEffectOn = 0;
            }
        } else if (t == 1) {
            MsSetDamage(id, -5, 0);
        }
        break;
    case 2:
        break;
    }
}

void MsEffectSignalHit(int id, BtlChr *c) {
    int k;
    int t;
    int r;
    int out[2];

    switch (c->commandType) {
    case 1:
    case 4:
        k = Battle_FirstSelectedActor(id, -16, 0, 1);
        r = 1;
        t = MsGetDamageResult(id, k, 0, &out[0], &out[1]);
        if (out[1] != 0 && (t == 1 || t == 0x11)) {
            r = 0;
            if (c->nearMotion != 0) {
                MsChrSePlay(id, 0x1F);
            } else {
                MsChrSePlay(id, 3);
            }
            MsSetDamage(id, -5, -3);
        }
        if (r) {
            MsClearBodyHitBits(c->targets);
        }
        break;
    case 2:
        break;
    }
}

void MsEffectSignalAvoid(int a, BtlChr *c) {
    switch (c->commandType) {
    case 1:
    case 4:
        MsResetAvoidFlag(a, -5);
        break;
    case 2:
        break;
    }
}

void MsEffectSignalMotion(int id, BtlChr *c, int a) {
    int t = c->commandType;
    int x;
    int r;
    int v;

    switch (t) {
    case 1:
    case 4:
        r = MsGetDamageResult(id, Battle_FirstSelectedActor(id, -16, 0, 1), 0, 0, &x);
        v = -1;
        if (r < 0 || (r > 1 && r != 17)) {
            switch (a) {
            case 3:
                v = 5;
                break;
            case 4:
                v = 6;
                break;
            case 5:
                v = 13;
                break;
            case 6:
                v = 14;
                break;
            case 7:
                v = 15;
                break;
            case 8:
                v = 16;
                break;
            }
        }
        if (v >= 0) {
            MsSetDamageMotion(id, -5, v);
        }
        break;
    case 2:
        break;
    }
}

void MsMessageCueInit(void)
{
    D_003172F0.messages.drawResult = 0;
    D_003172F0.messages.count = 0;
    D_003172F0.messages.head = 0;
    D_003172F0.messages.remaining = 0;
    D_003172F0.messages.skipBelow = 0;
}

int MsMessageCueRegist(int op, int arg0, int arg1, int skipBelow, int duration) {
    int r = 0;
    if (D_003172F0.messages.count < BTL_MESSAGE_CAPACITY) {
        BattleMessage *c;
        MsMenuCloseTitleWindow(0);
        r = 1;
        c = &D_003172F0.messages.entries[(D_003172F0.messages.head + D_003172F0.messages.count) % BTL_MESSAGE_CAPACITY];
        c->op = op;
        c->arg0 = arg0;
        c->arg1 = arg1;
        c->skipBelow = skipBelow;
        c->duration = duration;
        D_003172F0.messages.count++;
    }
    return r;
}

int MsMessageCueProcess(void) {
    if (D_003172F0.messages.remaining != 0) {
        D_003172F0.messages.remaining--;
    }
    while (D_003172F0.messages.count != 0) {
        int r = D_003172F0.messages.drawResult;
        if (r == 0) {
            BattleMessage *c = &D_003172F0.messages.entries[D_003172F0.messages.head & (BTL_MESSAGE_CAPACITY - 1)];
            r = -1;
            switch (c->op) {
            case BTL_MSG_COMMAND:
                r = TOBtlDrawStdChrNameMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_STOLEN_ITEM:
                r = TOBtlDrawGetItemMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_STOLEN_GIL:
                r = TOBtlDrawGetMoneyMessageWindow(c->arg0);
                break;
            case BTL_MSG_CAPTURE:
                r = TOBtlDrawCaptureMonsterMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_LEARN_COMMAND:
                MsRegSEplay(0xFF, 0x39);
                r = TOBtlDrawLearningMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_LEARN_MODE:
                MsRegSEplay(0xFF, 0x39);
                r = TOBtlDrawGetLimitTypeMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_PREEMPTIVE:
                r = TOBtlDrawFirstStrikePlayerMessageWindow();
                break;
            case BTL_MSG_AMBUSH:
                r = TOBtlDrawFirstStrikeEnemyMessageWindow();
                break;
            }
            D_003172F0.messages.drawResult = r;
            D_003172F0.messages.remaining = c->duration;
            D_003172F0.messages.skipBelow = c->skipBelow;
        } else {
            GameState *g = &D_003172F0;
            int done = 0;
            if (r < 0) {
                done = 1;
            } else {
                int t = g->messages.remaining;
                if (((g->padButtons & 0x20) && !(g->previousPadButtons & 0x20) && t < g->messages.skipBelow) || t == 0) {
                    done = 1;
                }
            }
            if (done != 0) {
                if (r >= 0) {
                    TOBtlCloseSimpleHelpMes();
                }
                D_003172F0.messages.head = (D_003172F0.messages.head + 1) % BTL_MESSAGE_CAPACITY;
                D_003172F0.messages.count--;
                D_003172F0.messages.remaining = 0;
                D_003172F0.messages.skipBelow = 0;
                D_003172F0.messages.drawResult = 0;
            } else {
                break;
            }
        }
    }
    return D_003172F0.messages.count;
}

int MsSystemMessageOpen(int a) {
    BattleTextOffset *p = D_003172F0.sceneBanks[0].messages;
    D_003172F0.lastMessage = a;
    if (p != 0 && MsGetBattleMessageFlag() != 0) {
        TODrawAMES_CENTERMES(7, (u8 *)p + p[a * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

int MsSystemMessageCheck(void) {
    int r = 0;
    int a = TOGetMessageStatus(7);
    if (a != 0) {
        int b = TOGetWindowStatus(7);
        if (a == 3 && b == 2) {
            TOCloseMessageWindow(7);
        } else {
            r = -1;
        }
    }
    return r;
}

int MsGetMonsterCapture(int i)
{
    return g_SaveData.history.monsterCaptures[i & 0xFFF];
}

void MsSetMonsterCheck(int i, u16 *bits)
{
    i &= 0xFFF;
    bits[i / 16] |= 1 << (i & 0xF);
}

u16 *MsGetSaveMonsterMeet(void)
{
    return g_SaveMonsterMeet;
}

u16 *MsGetSaveMonsterDefeat(void)
{
    return g_SaveMonsterDefeat;
}

int AddMonsterCapture(int idx, int delta)
{
    int i = idx & 0xFFF;
    int v = 0;

    if (i != 0xFF) {
        v = MsGetMonsterCapture(i) + delta;
        if (v < 0) {
            v = 0;
        }
        if (v > 10) {
            v = 10;
        }
        g_SaveData.history.monsterCaptures[i] = v;
    }
    return v;
}

int MsMonsterCapture(int a, int id) {
    int r = 0;
    int msg;
    if (id == 0xFF) {
        msg = 0x300C;
    } else if (MsGetMonsterCapture(id) >= 10) {
        msg = 0x300B;
    } else {
        r = 1;
        msg = 0x300A;
        AddMonsterCapture(id, 1);
    }
    MsMessageCueRegist(BTL_MSG_CAPTURE, a, msg, 0x1B, 0x23);
    return r;
}

void MsRegMotionReadDone(CdReadRequest *req) {
    g_BtlRegMotionFlag = 1;
    Ch_RegMotionSetup(g_BtlRegMotion);
}

void MsRegMotionInit(void) {
    g_BtlRegMotion = 0;
    g_BtlRegMotionFlag = 0;
}

int MsRegMotionRead(int a) {
    int size;

    if (ChN_SystemMgrpLoaded()) {
        D_003172F0.regMotionFlag = 1;
    } else if (Ch_RegMotionGetExistMem() == 0) {
        D_003172F0.regMotionFlag = 0;
        GetCD()->f10(0x2E);
        size = ((GetCD()->f14(0) + 0x8F) & 0xFFFFFF80) - 0x10;
        Sg_MemSetAlign(0x40);
        g_BtlRegMotion = user_malloc(size, 5, g_MsRegMotionMemLabel, -1);
        Ch_RegMotionEntryCache(g_BtlRegMotion);
        GetCD()->readFile(0, g_BtlRegMotion, MsRegMotionReadDone, 0);
    }
    return D_003172F0.regMotionFlag;
}

void MsRegMotionDispose(void) {
    g_BtlRegMotionFlag = 0;
    if (g_BtlRegMotion != 0) {
        if (ChN_SystemMgrpLoaded() != 0) {
            g_BtlRegMotion = 0;
            Ch_RegMotionDispose();
        }
    }
}

W5OffTbl *MsSetMotBinAddress(BtlChr *c, int idx)
{
    u16 *t = (u16 *)g_BtlMotBin;
    void *p = 0;

    if (t != 0 && idx >= 0 && idx < t[0]) {
        p = (u8 *)t + t[1 + idx];
    }
    c->motionBinEntry = p;
    return (W5OffTbl *)t;
}

void func_001E1C68(void) {
}

int MsMotBinFrame(int arg0, BtlChr *chr, int key, int val)
{
    int ret = 0;
    register u8 *p0 __asm__("$2") = (u8 *)chr->motionBinEntry; /* DEBT(REG): this and the pins of the binary search below; the plain search is 62 away */
    if (p0 != 0) {
        u8 *base = p0;
        int lo = 0;
        register u16 *tbl __asm__("$5") = (u16 *)(base + 2);
        register int cnt __asm__("$2") = *(u16 *)base;
        register int hi __asm__("$10") = cnt - 1;
        u16 *found = 0;
        if (hi >= 0) {
            register int s __asm__("$2") = hi + ((u32)hi >> 31);
            int mid;
            u16 *ent;
            goto loop_mid; /* DEBT(GOTO): preserve ee-gcc CFG */
            for (;;) {
                if (key < ent[0]) {
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
                if (lo > hi) {
                    break;
                }
                s = lo + hi;
                s = s + ((u32)s >> 31);
            loop_mid:
                mid = s >> 1;
                {
                    register uptr off __asm__("$3") = (u32)mid * 4;
                    ent = (u16 *)(off + (uptr)tbl);
                }
                if (ent[0] == key) {
                    found = ent;
                    break;
                }
            }
        }
        if (found != 0) {
            int i;
            found = (u16 *)(base + found[1]);
            base = (u8 *)found;
            hi = *(u16 *)base;
            found++;
            for (i = 0; i < hi; i++, found++) {
                u8 *rec = base + *found;
                u16 *p = (u16 *)(rec + 4);
                int j;
                for (j = 0; j < rec[1]; j++) {
                    u16 v = *p++;
                    if (v == 0xFFFF || v == val) {
                        ret = rec[0];
                        break;
                    }
                }
                for (j = 0; j < rec[2]; j++) {
                    u16 v = *p++;
                    if (v == 0xFFFF || v == val) {
                        ret = 0;
                        break;
                    }
                }
                if (ret != 0) {
                    break;
                }
            }
        }
    }
    return ret;
}

int msVoiceCheckStanby(int a)
{
    if (GetCD()->f8(1) != 0 ||
        TkSndReportStatus() == 1 ||
        (SndIsReadStatus() != 0 && a != 0) ||
        SndGetStreamState() != 0 ||
        SndIsReadShoutVoiceStatus() != 0) {
        return -1;
    }
    return 0;
}

int MsVoiceStandby(void) {
    if (D_003172F0.voiceStreamId == 0) {
        return 0;
    }
    if (msVoiceCheckStanby(1) != 0) {
        return -1;
    }
    SndStandbyStream(D_003172F0.voiceStreamId);
    return 0;
}

int MsVoiceStart(void)
{
    if (D_003172F0.voiceStreamId != 0) {
        if (msVoiceCheckStanby(0) != 0) {
            return -1;
        }
        SndStartStream();
        if (D_003172F0.pendingSystemMessage >= 0) {
            MsSystemMessageOpen(D_003172F0.pendingSystemMessage);
            D_003172F0.pendingSystemMessage = -1;
        }
    }
    return 0;
}

int MsVoiceStop(void)
{
    SndStopStream();
    return 0;
}

int MsVoiceStatus(void) {
    if (SndGetStreamState() != 0) {
        return 1;
    }
    return MsSystemMessageCheck() != 0;
}

int MsSetVoiceWait(int v)
{
    return g_BtlVoiceStreamId = v;
}

int MsSetVoiceId(int v)
{
    return g_MsVoiceSystemMessage = v;
}
