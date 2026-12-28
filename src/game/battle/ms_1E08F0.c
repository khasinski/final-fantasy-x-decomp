/* tu_209 0x1e08f0-0x1e1f40: low; ~Ms (config/tu_map.tsv) */
/* A collection of battle services. The largest parts are: changing a weapon or armor during battle (free the old
 * model, load the new one), the reaction to signals in an attack motion (hit sound, hit effect, damage, miss), and
 * the queue of message windows such as stolen item, capture or learned command. Smaller ones count captured monsters,
 * keep the battle memory reserve, load the common motions and start voice streams. */
#include "common.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/battle_menu_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsWeaponDisposeFmt[];
extern char g_MsWeaponExchangeFmt[];
extern char g_MsMemCheckSumFmt[];
extern char g_MsEffectSignalFmt[];
extern char g_MsRegMotionSetupFmt[];
extern char g_MsRegMotionReadFmt[];
extern char g_MsRegMotionDisposeFmt[];
extern char g_MsMotBinHeaderFmt[];
extern char g_MsMotBinEntryFmt[];
extern char g_MsMotBinFrameFmt[];
extern char g_MsMotBinIndent[];
extern char g_MsMotBinValueFmt[];
extern char g_MsMotBinRemoveSep[];
extern char g_MsMotBinNewline[];
#endif

void MsWeaponDispose(int kind, int i, int flags, BtlChr *p) {
    BtlChr *q;
    Chr *chr;

    if (p == 0) {
        return;
    }
    chr = p->chr;
#ifdef FFX_TARGET_SEP28
    printf(g_MsWeaponDisposeFmt, chr, p->modelId, p->motionGroupId, p->systemMotionType, p->ownsResources, flags);
#endif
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
#ifdef FFX_BTL_EARLY
    if (p->modelId != 0 && (flags & 2)) {
        ChN_DataDispose(p->modelId, 0);
        p->modelId = 0;
    }
    if (p->motionGroupId != 0 && (flags & 4)) {
        ChN_DisposeSystemMGRP(p->motionGroupId, p->systemMotionType);
        p->motionGroupId = 0;
        p->motionReady = 0;
    }
#else
    if (p->motionGroupId != 0 && (flags & 4) && p->noDispose == 0) {
        ChN_DisposeSystemMGRP(p->motionGroupId, p->systemMotionType);
        p->motionGroupId = 0;
        p->motionReady = 0;
    }
    if (p->modelId != 0 && (flags & 2) && p->noDispose == 0) {
        ChN_DataDispose(p->modelId, 0);
        p->modelId = 0;
    }
#endif
    q = MsGetWeaponSpecial(kind, i);
    if (q != 0) {
        MsBtlChrInfoFree(q);
        /* DEBT(CAST): retail loads chr before modelId, as if chr were an integer like BtlChr.effectOverlay; with pointers 4 off in
           all 24 orders. Everything else uses chr as a pointer, so this one function does not decide the type. */
        *(sptr *)&q->chr = *(sptr *)&p->chr;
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
        int old_item;
        int old_mdl;
        int new_mdl;
        BtlChr *w;

        wp += slot;
        old_item = *wp;
        old_mdl = MsGetSaveWeaponModel(old_item);
        new_mdl = MsGetSaveWeaponModel(item);

        MsEquipSaveWeapon(id, slot, item);
        *wp = item;
        w = MsGetWeapon(id, slot);
        c->effectOverlay = 0;
        c->effectState = 10;
        MsSetSaveParam(id);
#ifdef FFX_TARGET_SEP28
        printf(g_MsWeaponExchangeFmt, old_item, old_mdl, item, new_mdl, w->id, w->chr, w->modelId);
#endif
        if (old_mdl != new_mdl) {
            c->readPending = 1;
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
            c->readPending = 0;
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
    int sz;
#ifdef FFX_TARGET_JP
    if (n < g_BtlMemCheck) {
        MsBattleError(g_MsMemOverErrMsg);
    }
#endif
    sz = n - g_BtlMemCheck - 0x10;
    if (sz > 0) {
        sz = sz / 64 * 64;
        g_BtlMemCheckBuf = (sptr)user_malloc(sz, 5, g_MsMemReserveLabel, -1);
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsMemCheckSumFmt, g_BtlMemCheck, n, sz);
#endif
#ifndef FFX_TARGET_JP
    if (n < g_BtlMemCheck) {
        MsBattleError(g_MsMemOverErrMsg);
    }
#endif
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
#ifdef FFX_TARGET_SEP28
        if (g_BtlDebugTrace != 0) {
            printf(g_MsEffectSignalFmt, ch, a, b, c->commandType);
        }
#endif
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
#ifdef FFX_BTL_LEGACY
                    if (r == 6) {
#else
                    if (fl & 0x100) {
#endif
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
    btl.messages.drawResult = 0;
    btl.messages.count = 0;
    btl.messages.head = 0;
    btl.messages.remaining = 0;
    btl.messages.skipBelow = 0;
}

int MsMessageCueRegist(int op, int arg0, int arg1, int skipBelow, int duration) {
    int r = 0;
    if (btl.messages.count < BTL_MESSAGE_CAPACITY) {
        BattleMessage *c;
        MsMenuCloseTitleWindow(0);
        r = 1;
        c = &btl.messages.entries[(btl.messages.head + btl.messages.count) % BTL_MESSAGE_CAPACITY];
        c->op = op;
        c->arg0 = arg0;
        c->arg1 = arg1;
        c->skipBelow = skipBelow;
        c->duration = duration;
        btl.messages.count++;
    }
    return r;
}

int MsMessageCueProcess(void) {
#ifdef FFX_TARGET_JP
    int t;
#endif
    if (btl.messages.remaining != 0) {
        btl.messages.remaining--;
    }
    while (btl.messages.count != 0) {
        int r = btl.messages.drawResult;
        if (r == 0) {
            BattleMessage *c = &btl.messages.entries[btl.messages.head & (BTL_MESSAGE_CAPACITY - 1)];
            r = -1;
            switch (c->op) {
            case BTL_MSG_COMMAND:
                r = TOBtlDrawStdChrNameMessageWindow(c->arg0, c->arg1);
                break;
            case BTL_MSG_STOLEN_ITEM:
                r = TOBtlDrawGetItemMessageWindow(c->arg0, c->arg1);
                break;
#ifndef FFX_BTL_EARLY
            case BTL_MSG_STOLEN_GIL:
                r = TOBtlDrawGetMoneyMessageWindow(c->arg0);
                break;
#endif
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
            btl.messages.drawResult = r;
            btl.messages.remaining = c->duration;
            btl.messages.skipBelow = c->skipBelow;
        } else {
            GameState *g = &btl;
            int done = 0;
            if (r < 0) {
                done = 1;
            } else {
#ifdef FFX_TARGET_JP
                t = g->messages.remaining;
#else
                int t = g->messages.remaining;
#endif
                if (((g->padButtons & 0x20) && !(g->previousPadButtons & 0x20) && t < g->messages.skipBelow) || t == 0) {
                    done = 1;
                }
            }
            if (done != 0) {
                if (r >= 0) {
                    TOBtlCloseSimpleHelpMes();
                }
                btl.messages.head = (btl.messages.head + 1) % BTL_MESSAGE_CAPACITY;
                btl.messages.count--;
                btl.messages.remaining = 0;
                btl.messages.skipBelow = 0;
                btl.messages.drawResult = 0;
            } else {
                break;
            }
        }
    }
    return btl.messages.count;
}

#ifndef FFX_TARGET_JP
int MsSystemMessageOpen(int a) {
    BattleTextOffset *p = btl.sceneBanks[0].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = a;
#endif
#ifdef FFX_BTL_EARLY
    if (p != 0) {
#else
    if (p != 0 && MsGetBattleMessageFlag() != 0) {
#endif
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
#endif

int MsGetMonsterCapture(int i)
{
    return saveCaptureCounts(&g_SaveData)[i & 0xFFF];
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
        saveCaptureCounts(&g_SaveData)[i] = v;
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
#ifdef FFX_TARGET_SEP28
    printf(g_MsRegMotionSetupFmt);
#endif
}

void MsRegMotionInit(void) {
    g_BtlRegMotion = 0;
    g_BtlRegMotionFlag = 0;
}

int MsRegMotionRead(int a) {
    int size;

#ifdef FFX_TARGET_SEP28
    printf(g_MsRegMotionReadFmt, a, ChN_SystemMgrpLoaded());
#endif
    if (ChN_SystemMgrpLoaded()) {
        btl.regMotionFlag = 1;
    } else if (Ch_RegMotionGetExistMem() == 0) {
        btl.regMotionFlag = 0;
        GetCD()->f10(0x2E);
        size = ((GetCD()->f14(0) + 0x8F) & 0xFFFFFF80) - 0x10;
        Sg_MemSetAlign(0x40);
        g_BtlRegMotion = user_malloc(size, 5, g_MsRegMotionMemLabel, -1);
        Ch_RegMotionEntryCache(g_BtlRegMotion);
        GetCD()->readFile(0, g_BtlRegMotion, MsRegMotionReadDone, 0);
    }
    return btl.regMotionFlag;
}

void MsRegMotionDispose(void) {
    g_BtlRegMotionFlag = 0;
#ifdef FFX_TARGET_SEP28
    printf(g_MsRegMotionDisposeFmt, g_BtlRegMotion, ChN_SystemMgrpLoaded());
#endif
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

/* Motion table of a character: sorted entries, each with the offset of a list of offsets to records. */
typedef struct MotBinEntry {
    u16 id;
    u16 offset;
} MotBinEntry;

/* Dump the motion table. JP retains the traversal without the print calls. */
void func_001E1C68(BtlChr *chr, int id) {
#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_SEP28)
    int count;
    u8 *base;
    int i;
    u16 *p;
    MotBinEntry *entry;

    p = chr->motionBinEntry;
    if (p != 0) {
        base = (u8 *)p;
        count = *p++;
        entry = (MotBinEntry *)p;
#ifdef FFX_TARGET_SEP28
        printf(g_MsMotBinHeaderFmt, chr->id, count, id);
#endif
        for (i = 0; i < count; i++, entry++) {
            u8 *frames;
            int n, j;
#ifdef FFX_TARGET_SEP28
            printf(g_MsMotBinEntryFmt, i, count, (u8)entry->id, entry->offset);
#endif
            frames = base + entry->offset;
            p = (u16 *)frames;
            n = *p++;
            for (j = 0; j < n; j++, p++) {
                u8 *rec = frames + *p;
                u16 *values = (u16 *)(rec + 4);
                int k;
#ifdef FFX_TARGET_SEP28
                printf(g_MsMotBinFrameFmt, j, n, rec[0], rec[1], rec[2], *p);
                printf(g_MsMotBinIndent);
#endif
                for (k = 0; k < rec[1]; k++) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMotBinValueFmt, (u8)*values++);
#endif
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsMotBinRemoveSep);
#endif
                for (k = 0; k < rec[2]; k++) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMotBinValueFmt, (u8)*values++);
#endif
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsMotBinNewline);
#endif
            }
        }
    }
#endif
}

int MsMotBinFrame(int arg0, BtlChr *chr, int key, int val)
{
    int ret = 0;
    u16 *p = chr->motionBinEntry;

    if (p != 0) {
        u8 *base = (u8 *)p;
        int lo = 0;
        int hi = *p++ - 1;
        MotBinEntry *entries = (MotBinEntry *)p;
        MotBinEntry *found = 0;

        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int id = entries[mid].id;

            if (id == key) {
                found = &entries[mid];
                break;
            }
            if (key < id) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        if (found != 0) {
            u16 *offsets;
            int i;

            base += found->offset;
            offsets = (u16 *)base;
            hi = *offsets++;
            for (i = 0; i < hi; i++, offsets++) {
                u8 *rec = base + *offsets;
                u16 *values = (u16 *)(rec + 4);
                int j;
                for (j = 0; j < rec[1]; j++) {
                    u16 v = *values++;
                    if (v == 0xFFFF || v == val) {
                        ret = rec[0];
                        break;
                    }
                }
                for (j = 0; j < rec[2]; j++) {
                    u16 v = *values++;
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
    if (btl.voiceStreamId == 0) {
        return 0;
    }
    if (msVoiceCheckStanby(1) != 0) {
        return -1;
    }
    SndStandbyStream(btl.voiceStreamId);
    return 0;
}

int MsVoiceStart(void)
{
    if (btl.voiceStreamId != 0) {
        if (msVoiceCheckStanby(0) != 0) {
            return -1;
        }
        SndStartStream();
#ifndef FFX_TARGET_JP
        if (btl.pendingSystemMessage >= 0) {
            MsSystemMessageOpen(btl.pendingSystemMessage);
            btl.pendingSystemMessage = -1;
        }
#endif
    }
    return 0;
}

int MsVoiceStop(void)
{
    SndStopStream();
    return 0;
}

int MsVoiceStatus(void) {
#ifdef FFX_TARGET_JP
    return SndGetStreamState();
#else
    if (SndGetStreamState() != 0) {
        return 1;
    }
    return MsSystemMessageCheck() != 0;
#endif
}

int MsSetVoiceWait(int v)
{
    return g_BtlVoiceStreamId = v;
}

#ifndef FFX_TARGET_JP
int MsSetVoiceId(int v)
{
    return g_MsVoiceSystemMessage = v;
}
#endif
