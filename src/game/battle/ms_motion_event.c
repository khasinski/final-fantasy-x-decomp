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
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ffx/op_pad.h"

enum WeaponDisposeFlags {
    WEAPON_DISPOSE_CHARACTER = 1,
    WEAPON_DISPOSE_MODEL = 2,
    WEAPON_DISPOSE_MOTION = 4,
    WEAPON_PURGE_PACKET = 8
};

/* Character animation signals select the reaction independently of its result ID. */
enum MotionSignal {
    SIGNAL_DAMAGE = 0,
    SIGNAL_HIT = 1,
    SIGNAL_AVOID = 2,
    SIGNAL_DAMAGE_MOTION = 3,
    SIGNAL_CRITICAL_MOTION = 4,
    SIGNAL_DAMAGE_POSITIVE = 5,
    SIGNAL_DAMAGE_NEGATIVE = 6,
    SIGNAL_CRITICAL_POSITIVE = 7,
    SIGNAL_CRITICAL_NEGATIVE = 8,
    SIGNAL_END_HIT = 9
};

enum {
    BATTLE_ALLOC_HEADER = 16,
    REACTION_ALT_EVADE = 17,
    BATTLE_ALLOC_ALIGN = 64,
    COMMON_MOTION_GROUP = 0x2E,
    CAPTURE_LIMIT = 10,
    CAPTURE_SUCCESS_MESSAGE = 0x300A,
    CAPTURE_LIMIT_MESSAGE = 0x300B,
    CAPTURE_UNAVAILABLE_MESSAGE = 0x300C,
    LEARN_MESSAGE_SOUND = 0x39,
    SYSTEM_MESSAGE_WINDOW = 7
};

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
        if (flags & WEAPON_PURGE_PACKET) {
            Ch_ModelPurgePacket(chr, 1);
            weapon->packetPending = 1;
        }
        if (flags & WEAPON_DISPOSE_CHARACTER) {
            Ch_Dispose(chr);
            weapon->chr = 0;
        }
    }
#ifdef FFX_BTL_EARLY
    if (weapon->modelId != 0 && (flags & WEAPON_DISPOSE_MODEL)) {
        ChN_DataDispose(weapon->modelId, 0);
        weapon->modelId = 0;
    }
    if (weapon->motionGroupId != 0 && (flags & WEAPON_DISPOSE_MOTION)) {
        ChN_DisposeSystemMGRP(weapon->motionGroupId, weapon->systemMotionType);
        weapon->motionGroupId = 0;
        weapon->motionReady = 0;
    }
#else
    if (weapon->motionGroupId != 0 && (flags & WEAPON_DISPOSE_MOTION) && weapon->noDispose == 0) {
        ChN_DisposeSystemMGRP(weapon->motionGroupId, weapon->systemMotionType);
        weapon->motionGroupId = 0;
        weapon->motionReady = 0;
    }
    if (weapon->modelId != 0 && (flags & WEAPON_DISPOSE_MODEL) && weapon->noDispose == 0) {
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
    if (c->effectState == EFFECT_STATE_IDLE) {
        c->effectState = EFFECT_STATE_WEAPON_MOTION;
        c->weaponReadSlot = slot;
        c->weaponReadItem = item & TABLE_ROW_MASK;
    }
}

void MsWeaponFadeIn(int id, int slot, int frames);

void MsWeaponRead(int id, int slot, int item) {
    BtlChr *c;

    id &= 0xFF;
    c = MsGetChr(id);
    item &= TABLE_ROW_MASK;
    if (c->effectState == EFFECT_STATE_WEAPON_FADE) {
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
        c->effectState = EFFECT_STATE_WEAPON_READ;
        MsSetSaveParam(id);
#ifdef FFX_TARGET_SEP28
        printf(g_MsWeaponExchangeFmt, old_item, old_mdl, item, new_mdl, w->id, w->chr, w->modelId);
#endif
        if (old_mdl != new_mdl) {
            c->readPending = 1;
            MsWeaponDispose(id, slot, WEAPON_DISPOSE_CHARACTER | WEAPON_DISPOSE_MODEL | WEAPON_DISPOSE_MOTION, w);
            if (slot == 0) {
                MsEffectWeaponFree(id);
                MsSEPchrClear(c, 1);
                if (c->file.buffer != 0) {
                    user_free(c->file.buffer, MEM_OWNER_MASA);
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

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> EQUIPMENT_STORY) & 1) && !((p->flags >> EQUIPMENT_HIDDEN) & 1)) {
            return 1;
        }
    }
    return 0;
}

int MsEquipmentMarkFirst(int clear)
{
    SaveEquipment *p;
    int i;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> EQUIPMENT_STORY) & 1)) {
            if (clear != 0) {
                p->flags &= (u8)~(1 << EQUIPMENT_HIDDEN);
            } else {
                p->flags |= 1 << EQUIPMENT_HIDDEN;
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
            if (id != SLOT_EMPTY) {
                SaveEquipment *e = MsGetSaveWeapon(id, 0);
                e->flags = (e->flags & ~(1 << EQUIPMENT_HIDDEN)) | ((hide & 1) << EQUIPMENT_HIDDEN);
            }
        }
    }
}

/* Apply the reward to Wakka's existing equipment slot while preserving its name and wearer. */
int MsChangeWeaponWakka(int reward) {
    SaveEquipment *p;
    int i;
    u16 nameId;
    u8 occupied;
    u8 equippedBy;

    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
        p = &g_SaveEquipment[i];
        if (p->occupied != 0 && ((p->flags >> EQUIPMENT_STORY) & 1) && !((p->flags >> EQUIPMENT_HIDDEN) & 1)) {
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
    g_BtlMemCheck = BATTLE_ALLOC_ALIGN;
    g_BtlMemCheckBuf = 0;
}

void MsMemCheckRegist(void *handle, int size) {
    size += BATTLE_ALLOC_HEADER;
    g_BtlMemCheck += ((size + (BATTLE_ALLOC_ALIGN - 1)) / BATTLE_ALLOC_ALIGN) * BATTLE_ALLOC_ALIGN;
}

void MsMemCheckSum(int budget) {
    int reserve;
#ifdef FFX_TARGET_JP
    if (budget < g_BtlMemCheck) {
        MsBattleError(g_MsMemOverErrMsg);
    }
#endif
    reserve = budget - g_BtlMemCheck - BATTLE_ALLOC_HEADER;
    if (reserve > 0) {
        reserve = reserve / BATTLE_ALLOC_ALIGN * BATTLE_ALLOC_ALIGN;
        g_BtlMemCheckBuf = (sptr)user_malloc(reserve, MEM_OWNER_MASA, g_MsMemReserveLabel, -1);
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
        user_free((void *)g_BtlMemCheckBuf, MEM_OWNER_MASA);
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
        case SIGNAL_DAMAGE_MOTION:
        case SIGNAL_CRITICAL_MOTION:
        case SIGNAL_DAMAGE_POSITIVE:
        case SIGNAL_DAMAGE_NEGATIVE:
        case SIGNAL_CRITICAL_POSITIVE:
        case SIGNAL_CRITICAL_NEGATIVE:
            MsEffectSignalMotion(ch, c, signal);
            break;
        case SIGNAL_DAMAGE:
            c->motionSignalCount++;
            /* fall through */
        case SIGNAL_END_HIT:
            MsEffectSignalDamage(ch, c, signal);
            break;
        case SIGNAL_HIT:
            MsEffectSignalHit(ch, c);
            break;
        case SIGNAL_AVOID:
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
        reaction = MsGetDamageResult(id, Battle_FirstSelectedActor(id, BTL_SELECT_TARGETS, 0, 1),
                                     &hitFlags, &effectFlags, &pending);
        if (pending != 0) {
            sound = 0xFF;
            switch (reaction) {
            case BTL_REACT_CRITICAL:
                sound = 0;
                break;
            case BTL_REACT_PHYSICAL_GUARD:
                sound = 2;
                break;
            case BTL_REACT_NONE:
            case BTL_REACT_EVADE:
            case REACTION_ALT_EVADE:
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
            if ((hitFlags & (BTL_DAMAGE_HP | BTL_DAMAGE_MP | BTL_DAMAGE_CTB)) != 0 && c->hitEffectOn != 0) {
                hitCount = c->effectHitCount;
                if (hitCount != 0) {
#ifdef FFX_BTL_LEGACY
                    if (reaction == BTL_REACT_CRITICAL) {
#else
                    if (hitFlags & BTL_HIT_CRITICAL) {
#endif
                        MsEtCriticalEffect(id, 0);
                    }
                    MsSetChrEffect8(id, 0, hitCount, 1);
                }
            }
        }
        if (signal != SIGNAL_DAMAGE) {
            if (signal == SIGNAL_END_HIT) {
                c->hitSoundOn = 0;
                c->hitEffectOn = 0;
            }
        } else if (type == 1) {
            MsSetDamage(id, BTL_SELECT_ACTIVE, 0);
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
        target = Battle_FirstSelectedActor(id, BTL_SELECT_TARGETS, 0, 1);
        clearBodyHit = 1;
        reaction = MsGetDamageResult(id, target, 0, &out[0], &out[1]);
        if (out[1] != 0 && (reaction == BTL_REACT_EVADE || reaction == REACTION_ALT_EVADE)) {
            clearBodyHit = 0;
            if (c->nearMotion != 0) {
                MsChrSePlay(id, 0x1F);
            } else {
                MsChrSePlay(id, 3);
            }
            MsSetDamage(id, BTL_SELECT_ACTIVE, -3);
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
        MsResetAvoidFlag(id, BTL_SELECT_ACTIVE);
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
        reaction = MsGetDamageResult(id, Battle_FirstSelectedActor(id, BTL_SELECT_TARGETS, 0, 1), 0, 0, &pending);
        motion = -1;
        if (reaction < 0 || (reaction > BTL_REACT_EVADE && reaction != REACTION_ALT_EVADE)) {
            switch (signal) {
            case SIGNAL_DAMAGE_MOTION:
                motion = BTL_REACT_DAMAGE;
                break;
            case SIGNAL_CRITICAL_MOTION:
                motion = BTL_REACT_CRITICAL;
                break;
            case SIGNAL_DAMAGE_POSITIVE:
                motion = BTL_REACT_DAMAGE_POSITIVE;
                break;
            case SIGNAL_DAMAGE_NEGATIVE:
                motion = BTL_REACT_DAMAGE_NEGATIVE;
                break;
            case SIGNAL_CRITICAL_POSITIVE:
                motion = BTL_REACT_CRITICAL_POSITIVE;
                break;
            case SIGNAL_CRITICAL_NEGATIVE:
                motion = BTL_REACT_CRITICAL_NEGATIVE;
                break;
            }
        }
        if (motion >= 0) {
            MsSetDamageMotion(id, BTL_SELECT_ACTIVE, motion);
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
        c->subject = subject;
        c->detail = detail;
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
                r = TOBtlDrawStdChrNameMessageWindow(c->subject, c->detail);
                break;
            case BTL_MSG_STOLEN_ITEM:
                r = TOBtlDrawGetItemMessageWindow(c->subject, c->detail);
                break;
#ifndef FFX_BTL_EARLY
            case BTL_MSG_STOLEN_GIL:
                r = TOBtlDrawGetMoneyMessageWindow(c->subject);
                break;
#endif
            case BTL_MSG_CAPTURE:
                r = TOBtlDrawCaptureMonsterMessageWindow(c->subject, c->detail);
                break;
            case BTL_MSG_LEARN_COMMAND:
                MsRegSEplay(BTL_NO_ACTOR, LEARN_MESSAGE_SOUND);
                r = TOBtlDrawLearningMessageWindow(c->subject, c->detail);
                break;
            case BTL_MSG_LEARN_MODE:
                MsRegSEplay(BTL_NO_ACTOR, LEARN_MESSAGE_SOUND);
                r = TOBtlDrawGetLimitTypeMessageWindow(c->subject, c->detail);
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
                if (((g->padButtons & OP_PAD_CIRCLE) && !(g->previousPadButtons & OP_PAD_CIRCLE)
                     && t < g->messages.skipBelow) || t == 0) {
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
        TODrawAMES_CENTERMES(SYSTEM_MESSAGE_WINDOW, (u8 *)p + p[message * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

int MsSystemMessageCheck(void) {
    int r = 0;
    int a = TOGetMessageStatus(SYSTEM_MESSAGE_WINDOW);
    if (a != 0) {
        int b = TOGetWindowStatus(SYSTEM_MESSAGE_WINDOW);
        if (a == 3 && b == 2) {
            TOCloseMessageWindow(SYSTEM_MESSAGE_WINDOW);
        } else {
            r = -1;
        }
    }
    return r;
}
#endif

int MsGetMonsterCapture(int i)
{
    return saveCaptureCounts(&g_SaveData)[i & TABLE_ROW_MASK];
}

void MsSetMonsterCheck(int i, u16 *bits)
{
    i &= TABLE_ROW_MASK;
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
    int i = idx & TABLE_ROW_MASK;
    int v = 0;

    if (i != SLOT_EMPTY) {
        v = MsGetMonsterCapture(i) + delta;
        if (v < 0) {
            v = 0;
        }
        if (v > CAPTURE_LIMIT) {
            v = CAPTURE_LIMIT;
        }
        saveCaptureCounts(&g_SaveData)[i] = v;
    }
    return v;
}

int MsMonsterCapture(int actor, int id) {
    int r = 0;
    int msg;
    if (id == SLOT_EMPTY) {
        msg = CAPTURE_UNAVAILABLE_MESSAGE;
    } else if (MsGetMonsterCapture(id) >= CAPTURE_LIMIT) {
        msg = CAPTURE_LIMIT_MESSAGE;
    } else {
        r = 1;
        msg = CAPTURE_SUCCESS_MESSAGE;
        AddMonsterCapture(id, 1);
    }
    MsMessageCueRegist(BTL_MSG_CAPTURE, actor, msg, BTL_MSG_SKIP_BELOW, BTL_MSG_DURATION);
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
        GetCD()->selectGroup(COMMON_MOTION_GROUP);
        /* Round the allocation including its header to a multiple of 128 bytes. */
        size = ((GetCD()->fileSize(0) + (BATTLE_ALLOC_HEADER + 127)) & ~127U) - BATTLE_ALLOC_HEADER;
        Sg_MemSetAlign(BATTLE_ALLOC_ALIGN);
        g_BtlRegMotion = user_malloc(size, MEM_OWNER_MASA, g_MsRegMotionMemLabel, -1);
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
    W5OffTbl *t = g_BtlMotBin;
    void *p = 0;

    if (t != 0 && idx >= 0 && idx < t->count) {
        p = (u8 *)t + *(idx + t->off);
    }
    c->motionBinEntry = p;
    return t;
}

/* Motion table of a character: sorted entries, each with the offset of a list of offsets to records. */
typedef struct MotBinEntry {
    u16 id;
    u16 offset;
} MotBinEntry;

/* A blend rule lists allowed previous motions first, then exceptions.
 * The wildcard applies in either list. The first nonzero match wins. */
typedef struct MotBlendRule {
    u8 frames;
    u8 includeCount;
    u8 excludeCount;
    u8 pad03;
    u16 previous[0];
} MotBlendRule;

enum { MOTION_WILDCARD = 0xFFFF };

/* Dump the motion table. JP retains the traversal without the print calls. */
void MsMotBinPrint(BtlChr *chr, int id) {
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
                MotBlendRule *rule = (MotBlendRule *)(frames + *p);
                u16 *values = rule->previous;
                int k;
#ifdef FFX_TARGET_SEP28
                printf(g_MsMotBinFrameFmt, j, n, rule->frames, rule->includeCount, rule->excludeCount, *p);
                printf(g_MsMotBinIndent);
#endif
                for (k = 0; k < rule->includeCount; k++) {
#ifdef FFX_TARGET_SEP28
                    printf(g_MsMotBinValueFmt, (u8)*values++);
#endif
                }
#ifdef FFX_TARGET_SEP28
                printf(g_MsMotBinRemoveSep);
#endif
                for (k = 0; k < rule->excludeCount; k++) {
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
                MotBlendRule *rule = (MotBlendRule *)(base + *offsets);
                u16 *values = rule->previous;
                int j;
                for (j = 0; j < rule->includeCount; j++) {
                    u16 v = *values++;
                    if (v == MOTION_WILDCARD || v == previousMotion) {
                        ret = rule->frames;
                        break;
                    }
                }
                /* The retail reader resumes immediately after a match, even
                 * if the include list still has entries left. */
                for (j = 0; j < rule->excludeCount; j++) {
                    u16 v = *values++;
                    if (v == MOTION_WILDCARD || v == previousMotion) {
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
    if (GetCD()->sync(1) != 0 ||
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
