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

void MsWeaponDispose(int owner, int slot, int flags, BtlChr *weapon) {
    BtlChr *special;
    Chr *chr;

    if (weapon == 0) {
        return;
    }
    chr = weapon->chr;
#ifdef FFX_TARGET_SEP28
    printf(g_MsWeaponDisposeFmt, chr, weapon->modelId, weapon->motionGroupId, weapon->systemMotionType, weapon->ownsResources, flags);
#endif
    if (chr != 0) {
        if (flags & 8) {
            Ch_ModelPurgePacket(chr, 1);
            weapon->packetPending = 1;
        }
        if (flags & 1) {
            Ch_Dispose(chr);
            weapon->chr = 0;
        }
    }
#ifdef FFX_BTL_EARLY
    if (weapon->modelId != 0 && (flags & 2)) {
        ChN_DataDispose(weapon->modelId, 0);
        weapon->modelId = 0;
    }
    if (weapon->motionGroupId != 0 && (flags & 4)) {
        ChN_DisposeSystemMGRP(weapon->motionGroupId, weapon->systemMotionType);
        weapon->motionGroupId = 0;
        weapon->motionReady = 0;
    }
#else
    if (weapon->motionGroupId != 0 && (flags & 4) && weapon->noDispose == 0) {
        ChN_DisposeSystemMGRP(weapon->motionGroupId, weapon->systemMotionType);
        weapon->motionGroupId = 0;
        weapon->motionReady = 0;
    }
    if (weapon->modelId != 0 && (flags & 2) && weapon->noDispose == 0) {
        ChN_DataDispose(weapon->modelId, 0);
        weapon->modelId = 0;
    }
#endif
    special = MsGetWeaponSpecial(owner, slot);
    if (special != 0) {
        MsBtlChrInfoFree(special);
        /* DEBT(CAST): retail loads chr before modelId, as if chr were an integer like BtlChr.effectOverlay; with pointers 4 off in
           all 24 orders. Everything else uses chr as a pointer, so this one function does not decide the type. */
        *(sptr *)&special->chr = *(sptr *)&weapon->chr;
        special->modelId = weapon->modelId;
        special->motionGroupId = weapon->motionGroupId;
        special->motionReady = weapon->motionReady;
    }
}

void MsWeaponReadSet(BtlChr *c, int slot, int item) {
    if (c->effectState == 0) {
        c->effectState = 8;
        c->weaponReadSlot = slot;
        c->weaponReadItem = item & 0xFFF;
    }
}

void MsWeaponFadeIn(int id, int slot, int frames);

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

void MsWeaponSetTransparent(int id, int slot, int frames) {
    BtlChr *c = MsGetWeapon(id, slot);
    if (c->chr != 0) {
        Ch_SetTransparent(c->chr, 0.0f, frames);
    }
}

void MsWeaponFadeIn(int id, int slot, int frames) {
    Chr *w = MsGetWeapon(id, slot)->chr;
    if (w != 0) {
        Ch_SetTransparent(w, 0.0f, 0);
        Ch_SetTransparent(w, 1.0f, frames);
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

void MsChangeWeaponInvisible(int id, int hide) {
    int slot = (u8)id;
    if (slot < 7) {
        PartySlot *p = &g_SavePartySlots[slot];
        int i;
        for (i = 0; i < 2; i++) {
            u8 id = i == 0 ? p->weapon : p->armor;
            if (id != 0xFF) {
                SaveEquipment *e = MsGetSaveWeapon(id, 0);
                e->flags = (e->flags & ~2) | ((hide & 1) << 1);
            }
        }
    }
}

int MsChangeWeaponWakka(int reward) {
    SaveEquipment *p;
    int i;
    u16 nameId;
    u8 occupied;
    u8 equippedBy;

    for (i = 0; i < 200; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> 3) & 1) && !((p->flags >> 1) & 1)) {
            MsFieldItemGetMes(reward);
            if (btlgetdata_mes.equipmentCount > 0) {
                nameId = p->nameId;
                occupied = p->occupied;
                equippedBy = p->equippedBy;
                *p = btlgetdata_mes.equipment[0];
                p->nameId = nameId;
                p->occupied = occupied;
                p->equippedBy = equippedBy;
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

void MsMemCheckSum(int budget) {
    int reserve;
#ifdef FFX_TARGET_JP
    if (budget < g_BtlMemCheck) {
        MsBattleError(g_MsMemOverErrMsg);
    }
#endif
    reserve = budget - g_BtlMemCheck - 0x10;
    if (reserve > 0) {
        reserve = reserve / 64 * 64;
        g_BtlMemCheckBuf = (sptr)user_malloc(reserve, 5, g_MsMemReserveLabel, -1);
    }
#ifdef FFX_TARGET_SEP28
    printf(g_MsMemCheckSumFmt, g_BtlMemCheck, budget, reserve);
#endif
#ifndef FFX_TARGET_JP
    if (budget < g_BtlMemCheck) {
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

int MsEffectSignal(int id, int signal, int parameter) {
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
            printf(g_MsEffectSignalFmt, ch, signal, parameter, c->commandType);
        }
#endif
        c->motionSignals |= 1 << signal;
        switch (signal) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            MsEffectSignalMotion(ch, c, signal);
            break;
        case 0:
            c->motionSignalCount++;
        case 9:
            MsEffectSignalDamage(ch, c, signal);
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

void MsEffectSignalDamage(int id, BtlChr *c, int signal) {
    int type = c->commandType;
    int hitFlags;
    int effectFlags;
    int pending;
    int reaction;
    int sound;
    u8 hitCount;

    switch (type) {
    case 1:
    case 4:
        reaction = MsGetDamageResult(id, Battle_FirstSelectedActor(id, -16, 0, 1), &hitFlags, &effectFlags, &pending);
        if (pending != 0) {
            sound = 0xFF;
            switch (reaction) {
            case 6:
                sound = 0;
                break;
            case 4:
                sound = 2;
                break;
            case 0:
            case 1:
            case 17:
                break;
            default:
                sound = 1;
                break;
            }
            if (sound != 0xFF && c->hitSoundOn != 0) {
                if (c->soundHitCount >= 0) {
                    sound = c->soundHitCount;
                }
                if (sound != 0xFF) {
                    MsChrSePlay(id, sound);
                }
            }
            if ((hitFlags & 7) != 0 && c->hitEffectOn != 0) {
                hitCount = c->effectHitCount;
                if (hitCount != 0) {
#ifdef FFX_BTL_LEGACY
                    if (reaction == 6) {
#else
                    if (hitFlags & 0x100) {
#endif
                        MsEtCriticalEffect(id, 0);
                    }
                    MsSetChrEffect8(id, 0, hitCount, 1);
                }
            }
        }
        if (signal != 0) {
            if (signal == 9) {
                c->hitSoundOn = 0;
                c->hitEffectOn = 0;
            }
        } else if (type == 1) {
            MsSetDamage(id, -5, 0);
        }
        break;
    case 2:
        break;
    }
}

void MsEffectSignalHit(int id, BtlChr *c) {
    int target;
    int reaction;
    int clearBodyHit;
    int out[2];

    switch (c->commandType) {
    case 1:
    case 4:
        target = Battle_FirstSelectedActor(id, -16, 0, 1);
        clearBodyHit = 1;
        reaction = MsGetDamageResult(id, target, 0, &out[0], &out[1]);
        if (out[1] != 0 && (reaction == 1 || reaction == 0x11)) {
            clearBodyHit = 0;
            if (c->nearMotion != 0) {
                MsChrSePlay(id, 0x1F);
            } else {
                MsChrSePlay(id, 3);
            }
            MsSetDamage(id, -5, -3);
        }
        if (clearBodyHit) {
            MsClearBodyHitBits(c->targets);
        }
        break;
    case 2:
        break;
    }
}

void MsEffectSignalAvoid(int id, BtlChr *c) {
    switch (c->commandType) {
    case 1:
    case 4:
        MsResetAvoidFlag(id, -5);
        break;
    case 2:
        break;
    }
}

void MsEffectSignalMotion(int id, BtlChr *c, int signal) {
    int type = c->commandType;
    int pending;
    int reaction;
    int motion;

    switch (type) {
    case 1:
    case 4:
        reaction = MsGetDamageResult(id, Battle_FirstSelectedActor(id, -16, 0, 1), 0, 0, &pending);
        motion = -1;
        if (reaction < 0 || (reaction > 1 && reaction != 17)) {
            switch (signal) {
            case 3:
                motion = 5;
                break;
            case 4:
                motion = 6;
                break;
            case 5:
                motion = 13;
                break;
            case 6:
                motion = 14;
                break;
            case 7:
                motion = 15;
                break;
            case 8:
                motion = 16;
                break;
            }
        }
        if (motion >= 0) {
            MsSetDamageMotion(id, -5, motion);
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

int MsMessageCueRegist(int op, int subject, int detail, int skipBelow, int duration) {
    int r = 0;
    if (btl.messages.count < BTL_MESSAGE_CAPACITY) {
        BattleMessage *c;
        MsMenuCloseTitleWindow(0);
        r = 1;
        c = &btl.messages.entries[(btl.messages.head + btl.messages.count) % BTL_MESSAGE_CAPACITY];
        c->op = op;
        c->arg0 = subject;
        c->arg1 = detail;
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
int MsSystemMessageOpen(int message) {
    BattleTextOffset *p = btl.sceneBanks[0].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = message;
#endif
#ifdef FFX_BTL_EARLY
    if (p != 0) {
#else
    if (p != 0 && MsGetBattleMessageFlag() != 0) {
#endif
        TODrawAMES_CENTERMES(7, (u8 *)p + p[message * 2 + MsGetSaveConfigHiragana()].offset);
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

int MsMonsterCapture(int actor, int id) {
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
    MsMessageCueRegist(BTL_MSG_CAPTURE, actor, msg, 0x1B, 0x23);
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

int MsMotBinFrame(int unusedId, BtlChr *chr, int motion, int previousMotion)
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

            if (id == motion) {
                found = &entries[mid];
                break;
            }
            if (motion < id) {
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
                    if (v == 0xFFFF || v == previousMotion) {
                        ret = rec[0];
                        break;
                    }
                }
                for (j = 0; j < rec[2]; j++) {
                    u16 v = *values++;
                    if (v == 0xFFFF || v == previousMotion) {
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

int msVoiceCheckStanby(int checkSoundRead)
{
    if (GetCD()->f8(1) != 0 ||
        TkSndReportStatus() == 1 ||
        (SndIsReadStatus() != 0 && checkSoundRead != 0) ||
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
