/* tu_213 0x1e4cd0-0x1e7af0: low; ~Ms (config/tu_map.tsv) */
/* Two groups of battle code. The first is helpers: target lists of a command (linked, per hit, sorted by side), the
 * queue of death effects for petrified characters, characters leaving and returning for an effect, and the special
 * actions of Yojimbo and the Magus Sisters. The second is script functions 0x70xx and 0x71xx of battle scripts:
 * messages, camera requests, waiting, battle rules, and ending a character's action, effect or motion. */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_ids.h"
#include "ffx/effect_overlay.h"
#include "ms_move.h"

enum {
    PARTY_ORDER_SLOTS = 7,
    EFFECT_EXIT_MOTION = 0x12,
    EFFECT_RETURN_MOTION = 0x32,
    STONE_MOTION = 0x4F,
    STONE_DEATH_EFFECT = 7,
    RNG_HIT_ORDER = 16,
    RNG_YOJIMBO = 17
};

/* When the script cannot continue, the debugger reports the wait reason
 * in the effect ID slot and the actor responsible, if any. */
enum BattleWaitReason {
    WAIT_DEATH_OR_ACTION = 0xDD,
    WAIT_BATTLE_QUEUE = 0xDE,
    WAIT_MOTION_OR_EFFECT = 0xDF
};

void MsEffectChrMotionOut(u8 id)
{
    BtlChr *c = MsGetChr(id);

    if (c->effectMotionOut == 0) {
        g_BtlChrMotionOutStarted = 1;
        c->effectMotionOut = 1;
        c->dying = 0;
        c->battlePosition.kind += BTL_POS_ESCAPE_DELTA;
        c->movePosition.kind = c->battlePosition.kind;
        MsSetMotion(id, EFFECT_EXIT_MOTION, 1, 0, 1, 0, 0);
    }
}

void MsEffectChrMotionIn(u8 id)
{
    float pos[4];
    BtlChr *c = MsGetChr(id);

    if (c->effectMotionOut != 0) {
        c->effectMotionOut = 0;
        c->battlePosition.kind -= BTL_POS_ESCAPE_DELTA;
        c->movePosition.kind = c->battlePosition.kind;
        c->currentMotion = 0xFF;
        c->directionChangeFlag = 1;
        MsSetChrMoveFlag(id, 0);
        MsGetChrEscapePos(id, pos);
        MsSetChrPosReset(id, pos);
        MsStatusEffectCheck(id);
        MsSetWeaponEffectAttribute(id, c);
        MsSetMotion(id, EFFECT_RETURN_MOTION, 1, 0, 1, 0, 0);
    }
}

int MsEffectChrMotionSync(u8 id) {
    return MsGetChr(id)->motionPlaying != 0;
}

#ifdef FFX_TARGET_SEP28
extern char g_MsLoveDebugFmt[];
extern char g_MsTargetCasterFmt[];
extern char g_MsTargetEntryFmt[];
#endif

int MsEffectChrGetLoveLoveMax(void) {
    int best_id = -1;
    int best_val = -1;
    int i;
    for (i = 0; i <= BTL_RIKKU; i++) {
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsLoveDebugFmt, i, MsGetRamChrFemale(i), MsGetSavePlyJoin(i),
                   MsGetChrStatDeath(i), MsGetChrStatStone(i), g_SaveData.loveParams[i]);
        }
#endif
        if (MsGetRamChrFemale(i) != 0 && MsGetSavePlyJoin(i) != 0 &&
            MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
            (btl.underwater == 0 || i == BTL_RIKKU)) {
            int val = g_SaveData.loveParams[i];
            if (best_val < val) {
                best_val = val;
                best_id = i;
            }
        }
    }
    return best_id;
}

void *MsGetEffectMemory(int *out)
{
    if (out != 0) {
        *out = btl.effectMemorySize;
    }
    return btl.effectMemory;
}

int MsGetBtlGilAmount(int unused)
{
    return g_BtlGilAmount;
}

/* Target list diagnostic. JP retains the traversal with the prints stripped. */
void MsDebugPrintTargets(int id) {
#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_SEP28)
    if (g_FFXPcFlag == 1) {
        int count;
        int i;
        u8 *list;
#ifdef FFX_TARGET_SEP28
        printf(g_MsTargetCasterFmt, id, (u8)id, MsGetChrHandle(id));
#endif
        list = MsGetTargetList(id, &count);
        for (i = 0; i < count; i++) {
            u8 target = *list++;
#ifdef FFX_TARGET_SEP28
            printf(g_MsTargetEntryFmt, i, count, target, MsGetChrHandle(target));
#endif
        }
    }
#endif
}

extern u8 g_BtlBattleList[];

/* An inline function here increases the MsGetBattleList stack frame. */
#define LIST_PARTICIPANT(c) ((c)->inUse != 0 && (c)->condition.bytes.escaped == 0 && \
                             ((c)->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0)

u8 *MsGetBattleList(int mode, int *out) {
    int count = 0;
    int total;
    int i;
    int j;
    u8 id;
    u8 *res = g_BtlBattleList;

    switch (mode) {
    case LIST_AEONS:
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            if (MsGetChr(i)->inUse != 0 && MsGetRamChrSummon(i) != 0) {
                res[count++] = i;
            }
        }
        break;
    case LIST_PLAYERS:
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            if (MsGetChr(i)->inUse != 0) {
                res[count++] = i;
            }
        }
        break;
    case LIST_PARTICIPATING_PLAYERS:
    case LIST_BOTH_SIDES:
        /* Preserve party order, then append missing players by actor ID. */
        for (i = 0; i < PARTY_ORDER_SLOTS; i++) {
            BtlChr *c;
            id = g_BtlParty[i];
            c = MsGetChr(id);
            if (id != BTL_NO_ACTOR && LIST_PARTICIPANT(c)) {
                res[count++] = id;
            }
        }
        for (i = 0; i < BTL_PLAYER_SLOTS; i++) {
            BtlChr *c = MsGetChr(i);
            if (LIST_PARTICIPANT(c) || btl.exchangedForSummonId == i) {
                int add = 1;
                for (j = 0; j < count; j++) {
                    if (res[j] == i) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[count++] = i;
                }
            }
        }
        if (mode == LIST_PARTICIPATING_PLAYERS) {
            break;
        }
        /* fall through */
    case LIST_PARTICIPATING_MONSTERS:
        for (i = 0; i < BTL_MON_COUNT; i++) {
            BtlChr *c = MsGetMon(i);
            if (LIST_PARTICIPANT(c)) {
                res[count++] = i + BTL_MON_TOP;
            }
        }
        break;
    case LIST_MONSTERS_WITH_CURSOR:
        for (i = 0; i < BTL_MON_COUNT; i++) {
            BtlChr *c = MsGetMon(i);
            if (c->chrNum != 0xFFFF && c->cursorOn != 0) {
                res[count++] = i + BTL_MON_TOP;
            }
        }
        break;
    case LIST_SWITCH_CANDIDATES:
        for (i = 0; i < (int)sizeof(btl.reserves); i++) {
            BtlChr *c;
            id = btl.reserves[i];
            c = MsGetChr(id);
            if (id != BTL_NO_ACTOR && LIST_PARTICIPANT(c) && btl.exchangedForSummonId != i) {
                res[count++] = id;
            }
        }
        for (i = 0; i < BTL_VALEFOR; i++) {
            BtlChr *c = MsGetChr(i);
            if (LIST_PARTICIPANT(c) && btl.exchangedForSummonId != i) {
                int add = 1;
                for (j = 0; j < count; j++) {
                    if (res[j] == i) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[count++] = i;
                }
            }
        }
        break;
    }
    for (total = count; count < BTL_CHR_MAX; count++) {
        res[count] = BTL_NO_ACTOR;
    }
    if (out != 0) {
        *out = total;
    }
    return res;
}

#undef LIST_PARTICIPANT

u8 *MsGetTargetList(int characterId, int *out) {
    u8 id = (u8)characterId;
    u8 *res = 0;
    int total = 0;

    if (MsBtlChrNumCheck(id) != 0) {
        int count = 0;
        BtlChr *c = MsGetChr(id);
        BattleCommand *cmd = MsGetChrCommand2(id);
        int mask;
        int seen;
        int i;

        res = c->targetList;
        if (cmd != 0) {
            mask = cmd->actions[cmd->actionIndex].targets;
        } else {
            mask = c->targets;
        }
        seen = 0;
        for (i = 0; i < PARTY_ORDER_SLOTS; i++) {
            u8 chr_id = g_BtlParty[i];
            if (chr_id != BTL_NO_ACTOR && ((mask >> chr_id) & 1)) {
                res[count] = chr_id;
                seen |= 1 << chr_id;
                count++;
            }
        }
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if ((mask >> i) & 1) {
                if (!((seen >> i) & 1)) {
                    res[count] = i;
                    count++;
                }
            }
        }
        for (total = count; count < BTL_CHR_MAX; count++) {
            res[count] = BTL_NO_ACTOR;
        }
    }
    if (out != 0) {
        *out = total;
    }
    return res;
}

int MsGetChrLinkSet(int id, int mask) {
    if (!((mask >> id) & 1)) {
        BtlChr *c = MsGetChr(id);
        int parent = c->linkParent;
        mask |= 1 << id;
        if (parent != BTL_NO_ACTOR) {
            mask = MsGetChrLinkSet(parent, mask);
        }
        if (c->linkCount != 0) {
            int i;
            for (i = 0; i < BTL_CHR_MAX; i++) {
                parent = MsGetChr(i)->linkParent;
                if (parent == id) {
                    mask = MsGetChrLinkSet(i, mask);
                }
            }
        }
    }
    return mask;
}

u8 *MsGetTargetLinkList(u8 id, int *out) {
    u8 *res = 0;
    int count = 0;

    if (MsBtlChrNumCheck(id) != 0) {
        u8 *list = MsGetTargetList(id, &count);
        int direct = 0;
        BtlChr *c = MsGetChr(id);
        int i;
        int linked;

        res = c->linkedTargets;
        linked = 0;
        for (i = 0; i < BTL_CHR_MAX; i++) {
            id = list[i];
            if (id != BTL_NO_ACTOR) {
                direct |= 1 << id;
                linked = MsGetChrLinkSet(id, linked);
            }
            res[i] = id;
        }
        for (i = 0; i < BTL_CHR_MAX; i++) {
            if (!((direct >> i) & 1)) {
                if ((linked >> i) & 1) {
                    res[count] = i;
                    count++;
                }
            }
        }
    }
    if (out != 0) {
        *out = count;
    }
    return res;
}

extern char g_MsTargetListOverErrMsg[];

u8 *MsGetTargetRandomList(int characterId, int *out, int shuffle) {
    u8 id = (u8)characterId;
    u8 *res = 0;
    int count = 0;
    int targetCount;

    if (MsBtlChrNumCheck(id) != 0) {
        int i;
        u8 *list;

        res = MsGetChr(id)->hitTargets;
        list = MsGetTargetList(id, &targetCount);
        for (i = 0; i < targetCount; i++) {
            u8 target = list[i];
            int j;
            int hitCount = MsGetDamageInfo(id, target, 0, 0, 0);

            for (j = 0; j < hitCount; j++) {
                if (count < (int)sizeof(MsGetChr(id)->hitTargets)) {
                    res[count] = target;
                    count++;
                } else {
                    MsBattleError(g_MsTargetListOverErrMsg);
                }
            }
        }
        if (shuffle != 0) {
            for (i = 0; i < count; i++) {
                int idx1 = brnd(RNG_HIT_ORDER) % count;
                int off = count >= 3 ? brnd(RNG_HIT_ORDER) % (count - 2) : 0;
                int idx2 = (idx1 + off + 1) % count;
                u8 tmp = res[idx1];

                res[idx1] = res[idx2];
                res[idx2] = tmp;
            }
        }
    }
    if (out != 0) {
        *out = count;
    }
    return res;
}

u8 *MsGetTargetRandomList2(int characterId, int *out)
{
    u8 id = characterId;
    u8 *r = 0;

    if (MsBtlChrNumCheck(id)) {
        r = MsGetChr(id)->hitTargets;
    }
    if (out != 0) {
        *out = g_BtlRandomTargetCount;
    }
    return r;
}

float MsLineSideDist(int mode, float *origin, float *end, float *point);

u8 *MsGetTargetSortList(int chr_id, int *out_cnt, int mode) {
    u8 id = chr_id;
    float partyCenter[4];
    float monsterCenter[4];
    float targetPos[4];
    int cnt = 0;
    u8 *list = 0;
    BtlChr *chr;
    int i, j;

    if (MsBtlChrNumCheck(id) != 0) {
        list = MsGetTargetList(id, &cnt);
        MsGetChrInfo(BTL_INFO_POSITION, MsGetChrBit(id, BTL_SELECT_PARTY, 0, 1), 0, partyCenter);
        MsGetChrInfo(BTL_INFO_POSITION, MsGetChrBit(id, BTL_SELECT_MONSTERS, 0, 1), 0, monsterCenter);
        for (i = 0; i < cnt; i++) {
            u8 t = list[i];
            chr = MsGetChr(t);
            MsGetChrPos(t, targetPos);
            chr->selectionScore = MsLineSideDist(mode, monsterCenter, partyCenter, targetPos);
        }
        for (i = 0; i < cnt - 1; i++) {
            int best = -1;
            float best_v = 0.0f;
            for (j = i; j < cnt; j++) {
                chr = MsGetChr(list[j]);
                if (best < 0 || chr->selectionScore < best_v) {
                    best_v = chr->selectionScore;
                    best = j;
                }
            }
            if (i != best) {
                u8 tmp = list[best];
                list[best] = list[i];
                list[i] = tmp;
            }
        }
    }
    if (out_cnt != 0) {
        *out_cnt = cnt;
    }
    return list;
}

float sqrtf(float x);

/* Signed projection in the XZ plane, along the line in nonzero modes
 * and perpendicular to it in mode zero. */
float MsLineSideDist(int mode, float *origin, float *end, float *point) {
    float dx, dz, d, len;

    if (mode != 0) {
        dz = origin[2] - end[2];
        dx = end[0] - origin[0];
    } else {
        dz = origin[0] - end[0];
        dx = origin[2] - end[2];
    }
    d = -dx * origin[0] + dz * origin[2];
    len = sqrtf(dz * dz + dx * dx);
    if (dpcmp(fptodp(len), 0) != 0) {
        return (dx * point[0] - dz * point[2] + d) / len;
    }
    return 0.0f;
}

int MsGetYoujinbouCom(void)
{
    return g_SaveYoujinbouCom;
}

void MsAddYoujinbouCom(int delta)
{
    g_SaveData.party.yojimboCompatibility = MsCheckRange(g_SaveData.party.yojimboCompatibility + delta, 0, 0xFF);
}

int MsGetYoujinbouType(void)
{
    return g_MsYoujinbouType;
}

void MsSetYoujinbouType(int v)
{
    g_MsYoujinbouType = v;
}

int MsGetSummonEnergy(int id) {
    return MsGetChr(id)->params.energy;
}

int MsCheckSummon(int id, BtlChr *c, int mode, BattleCommand *command) {
    int ret = -1;

    if (mode == 0) {
        int actionIndex = command->actionIndex;
        int i;
        u16 commandId;
        switch (id) {
        case BTL_YOJIMBO:
            for (i = 0; i < 2; i++) {
                commandId = command->actions[actionIndex].commandIds[i];
                switch (commandId) {
                case BTL_CMD_PAY:
                    c->scriptedCommand = 1;
                    ret = 0;
                    MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_YOJIMBO_PAY, 1, mode, command);
                    break;
                case BTL_CMD_DISMISS_ALT:
                    ret = 0;
                    MsActionRequest(id, BTL_NO_ACTOR, BTL_EVENT_YOJIMBO_DISMISS, 1, BTL_REQUEST_SCRIPT_ONLY, 0);
                    break;
                }
                if (ret == 0) {
                    break;
                }
            }
            break;
        case BTL_CINDY:
        case BTL_SANDY:
        case BTL_MINDY:
            for (i = 0; i < 2; i++) {
                int act = 0;
                commandId = command->actions[actionIndex].commandIds[i];
                switch (commandId) {
                case BTL_CMD_DO_AS_YOU_WILL:
                    act = BTL_EVENT_DO_AS_YOU_WILL;
                    break;
                case BTL_CMD_ONE_MORE_TIME:
                    act = BTL_EVENT_ONE_MORE_TIME;
                    break;
                case BTL_CMD_FIGHT:
                    act = BTL_EVENT_FIGHT;
                    break;
                case BTL_CMD_GO_GO:
                    act = BTL_EVENT_GO_GO;
                    break;
                case BTL_CMD_HELP_EACH_OTHER:
                    act = BTL_EVENT_HELP_EACH_OTHER;
                    break;
                case BTL_CMD_COMBINE_POWERS:
                    act = BTL_EVENT_COMBINE_POWERS;
                    break;
                case BTL_CMD_DEFENSE:
                    act = BTL_EVENT_DEFENSE;
                    break;
                case BTL_CMD_ARE_YOU_ALL_RIGHT:
                    act = BTL_EVENT_ARE_YOU_ALL_RIGHT;
                    break;
                }
                if (act != 0) {
                    c->scriptedCommand = 1;
                    ret = 0;
                    MsActionRequest(id, BTL_NO_ACTOR, act, 1, mode, command);
                    break;
                }
            }
            break;
        }
    }
    return ret;
}

int MsDeathYoujinbou(int id) {
    int r = -1;
    if (id == BTL_YOJIMBO) {
        r = MsActionRequest(BTL_YOJIMBO, BTL_NO_ACTOR, BTL_EVENT_YOJIMBO_DEATH, 1, BTL_REQUEST_SCRIPT_ONLY, 0);
    }
    return r;
}

void MsStoneInit(void)
{
    btl.effects.bytes.stoneEnabled = 0;
    btl.effects.bytes.stoneCount = 0;
    btl.effects.bytes.stoneActive = 0;
    btl.stoneStartedMask = 0;
    btl.effects.bytes.stoneMoves = 0;
}

int MsStoneRegist(int id) {
    int r = 1;
    int i;
    for (i = 0; i < btl.effects.bytes.stoneCount; i++) {
        if (btl.stoneQueue[i] == id) {
            r = 0;
            break;
        }
    }
    if ((btl.stoneStartedMask >> id) & 1) {
        r = 0;
    }
    if (r != 0 && btl.effects.bytes.stoneCount < BATTLE_STONE_CAPACITY) {
        btl.stoneQueue[btl.effects.bytes.stoneCount] = id;
        btl.effects.bytes.stoneCount++;
    }
    return r;
}

int MsStoneEffectProcess(void) {
    int r = 0;
    int i;
    int k;

    if (btl.effects.bytes.stoneCount > 0 && btl.effects.bytes.stoneEnabled != 0) {
        r = 1;
        while (btl.effects.bytes.stoneCount > 0 && btl.effects.bytes.stoneActive < BATTLE_STONE_CONCURRENT) {
            i = btl.stoneQueue[0];
            btl.stoneStartedMask |= 1 << i;
            btl.effects.bytes.stoneCount--;
            for (k = 0; k < btl.effects.bytes.stoneCount; k++) {
                btl.stoneQueue[k] = btl.stoneQueue[k + 1];
            }
            if (MsDeathEffectStart(i, STONE_DEATH_EFFECT)) {
                btl.effects.bytes.stoneActive++;
            }
        }
    }
    return r;
}

int MsStoneEffectCheck(void)
{
    return btl.effects.bytes.stoneCount + btl.effects.bytes.stoneActive;
}

void MsStoneMove(int id, BtlChr *c)
{
    btl.effects.bytes.stoneMoves++;
    MsSetMotion(id, STONE_MOTION, 1, 0, 1, 0, 0);
}

int MsGetNativePollResult(int *sameActor)
{
    if (*sameActor != 0) {
        return ATEL_POLL_DONE;
    }
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

/* OPM keeps the script print commands but omits the battle trace. */
#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_SEP28)
#define BTL_NATIVE_TRACE
#endif

void Native_7002_btlExe(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    int encounterKind = AtelPopStackInteger(actor, ctx);
    int sceneId = AtelPopStackInteger(actor, ctx);
#ifdef BTL_NATIVE_TRACE
    printf(g_MsBtlExeDebugFmt, sceneId, encounterKind);
#endif
    MsBattleLabelExe(sceneId, 1, encounterKind);
}

int Native_7002_btlExe_Poll(void) {
    return ATEL_POLL_DONE;
}

int Native_708a_btlInitEncount(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    Enc_ResetSceneWeights(AtelPopStackInteger(ctx, arg));
    return 0;
}

int Native_708b_btlGetEncount(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    return MsFldGetSceneHigh(AtelPopStackInteger(ctx, arg));
}

int Native_708c_btlSetEncount(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int weight = AtelPopStackInteger(ctx, arg);
    int group = AtelPopStackInteger(ctx, arg);

    return Enc_SetGroupWeight(group, weight);
}

int Native_7001_btlSetRandPosFlag(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    g_BtlRandPosFlag = v & 1;
    return 0;
}

int Native_7004_btlSetDirRate(Actor *a, AtelOpState *u, ScriptCtx *c) {
    g_MsBtlCenterScale = AtelPopStackFloat(a, c);
    return 0;
}

int Native_7009_ChrSetGravMode(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id);
        if (flag) {
            MsSetChrGravity(id, 0);
        } else {
            MsSetChrGravity(id, 1);
        }
    }
    return 0;
}

int Native_7033_btlSetEnMapID(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->enMapId = flag;
    }
    return 0;
}

int Native_7055_btlSetBodyHit(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        msSetChrBodyHit(MsGetChr(id), 0, flag);
    }
    return 0;
}

int Native_7029_btlSetFlying(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->flying = flag;
    }
    return 0;
}

int Native_700a_btlSetHeight(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float offset = AtelPopStackFloat(a, ctx);
    int mode = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        BtlChr *c = MsGetChr(id);
        c->heightMode = mode;
        c->battleHeightOffset = offset;
        MsSetChrHeight(id);
    }
    return 0;
}

int Native_7011_btlCameraMode(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    g_BtlDebugCameraSleepOn = v & 1;
    return 0;
}

int Native_70d0_btlSetCameraSelectMode(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    g_BtlRetargetDuringCommand = v & 1;
    return 0;
}

int Native_7014_btlGetComNum(void)
{
    return g_BtlParsedCommand;
}

s8 Native_7005_btlGetWater(void)
{
    return g_BtlUnderwater;
}

int Native_7015_btlPrint(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
#if defined(BTL_NATIVE_TRACE) || defined(FFX_TARGET_OPM)
    printf(g_MsScriptPrintStarFmt, v, v, id);
#endif
    return 0;
}

int Native_70b1_btlPrintSp(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
#if defined(BTL_NATIVE_TRACE) || defined(FFX_TARGET_OPM)
    printf(g_MsScriptPrintHashFmt, v, v, id);
#endif
    return 0;
}

int Native_705f_btlPrintF(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    float f = AtelPopStackFloat(a, ctx);
#if defined(BTL_NATIVE_TRACE) || defined(FFX_TARGET_OPM)
    printf(g_MsScriptPrintFloatFmt, f, id);
#endif
    return 0;
}

int Native_7022_btlSetFirstAttack(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    g_BtlFirstAttack = AtelPopStackInteger(ctx, arg);
    return 0;
}

s8 Native_70da_btlGetFirstAttack(void)
{
    return g_BtlFirstAttack;
}

int Native_7024_btlGetBtlScene(void)
{
    return MsGetBattleScene();
}

int Native_70df_btlCheckBtlScene(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int r = 0;
    int v = AtelPopStackInteger(ctx, arg);

    if (btl.battlePhase != 0) {
        if (btl.currentField != 0) {
            if (btl.currentField->id == v >> 16) {
                r = 1;
            }
        }
    }
    return r;
}

int Native_702f_btlOut(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        BtlChr *c = MsGetChr(id);
        Chr *chr;
        c->adjustPos = 0;
        MsStatusEffectClear(id);
        MsResetWeaponEffectAttribute(id, c);
        chr = c->chr;
        if (chr != 0 && c->condition.bytes.stone == 0) {
            s8 s;
            Ch_ResetMotion(chr);
            s = c->systemMotionType;
            Ch_SetSysMotion(chr, s, ms_motion_trans(c, 1));
        }
        MsSetChrVisibleAppear(id, 0);
        if (v != 0) {
            c->participation.bytes.active = 0;
        }
    }
    return 0;
}

int Native_7034_btlComplete(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    btl.ending.bytes.result = v;
    if (btl.battlePhase == 1) {
        btl.battlePhase = 2;
    }
    return v;
}

u8 Native_7035_btlGetCompInfo(void)
{
    return g_BtlEndForced;
}

int Native_703c_btlOff(Actor *actor, int *out, ScriptCtx *ctx) {
    int sameActor = 0;
    int request = AtelPopStackInteger(actor, ctx);
    if (btl.cameraState == 0) {
        btl.cameraState = 2;
        if (MsAtelRequestSystem(request, 2, actor, &sameActor) < 0) {
            btl.cameraState = 0;
        }
    }
    *out = sameActor;
#ifdef BTL_NATIVE_TRACE
    return printf(g_MsBtlOffInitFmt, sameActor, btl.cameraState);
#else
    return sameActor;
#endif
}

int Native_703c_btlOff_Poll(int unused, int *sameActor) {
    return MsGetNativePollResult(sameActor);
}

int Native_7097_btlOff2(Actor *actor, int *out, ScriptCtx *ctx) {
    int sameActor = 0;
    int request = AtelPopStackInteger(actor, ctx);
    if (btl.cameraState == 0) {
        btl.cameraState = 1;
        if (MsAtelRequestSystem(request, 2, actor, &sameActor) < 0) {
            btl.cameraState = 0;
        }
    }
    *out = sameActor;
#ifdef BTL_NATIVE_TRACE
    return printf(g_MsBtlOff2InitFmt, sameActor, btl.cameraState);
#else
    return sameActor;
#endif
}

int Native_7097_btlOff2_Poll(int unused, int *sameActor) {
    return MsGetNativePollResult(sameActor);
}

int Native_703d_btlOn(void)
{
    g_BtlCameraState = 0;
    return 0;
}

extern char g_MsWaitIdleChrMotionFmt[];
extern char g_MsWaitIdleChrDeathFmt[];
extern char g_MsWaitIdleCountsFmt[];

int Native_703e_btlWait_Poll(void) {
    int ret = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    int i;

    if (btl.cameraState != 0 && btl.systemRequestIsVoice == 1) {
        btl.systemRequestIsVoice = 0;
    }
    if (btl.turnEndActor >= 0 || btl.pauseCount != 0 || btl.effectOverlayBusy != 0 || btl.commandQueue.count != 0 || btl.messages.count != 0) {
        btl.effects.bytes.actorId = -1;
        ret = 0;
        btl.effects.bytes.effectId = WAIT_BATTLE_QUEUE;
#ifdef BTL_NATIVE_TRACE
        if (btl.debugTrace != 0) {
            printf(g_MsWaitIdleCountsFmt, btl.turnEndActor, btl.pauseCount, btl.effectOverlayBusy, btl.commandQueue.count);
        }
#endif
    } else {
        for (i = 0; i < BTL_CHR_MAX; i++) {
            BtlChr *c = MsGetChr(i);
            int hit = 0;

            if (c->participation.bytes.active != 0 &&
                (c->adjustPos != 0 || c->motionPlaying != 0 || c->effectState != EFFECT_STATE_IDLE)) {
                btl.effects.bytes.actorId = i;
                btl.effects.bytes.effectId = WAIT_MOTION_OR_EFFECT;
#ifdef BTL_NATIVE_TRACE
                if (btl.debugTrace != 0) {
                    printf(g_MsWaitIdleChrMotionFmt, i, c->adjustPos, c->motionPlaying, c->effectState);
                }
#endif
                hit = 1;
            } else if (c->inUse != 0 && (c->dying != 0 || c->actionState != 0)) {
                btl.effects.bytes.actorId = i;
                btl.effects.bytes.effectId = WAIT_DEATH_OR_ACTION;
#ifdef BTL_NATIVE_TRACE
                if (btl.debugTrace != 0) {
                    printf(g_MsWaitIdleChrDeathFmt, i, c->dying, c->actionState);
                }
#endif
                hit = 1;
            }
            if (hit != 0) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}

int Native_7081_btlWaitExe_Poll(void)
{
    if (g_BtlMainPhaseStarted == 1) {
        return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    }
    return 0;
}

int Native_703f_camReq(Actor *actor, int *out, ScriptCtx *ctx) {
    int r;
    int sameActor = 0;
    int request = AtelPopStackInteger(actor, ctx);
    int tag = AtelPopStackInteger(actor, ctx) - 1;
    if (tag < 0) {
        tag = 0;
    }
#ifdef BTL_NATIVE_TRACE
    if (g_BtlDebugTrace != 0) {
        printf(g_MsScriptCallFmt, request);
    }
#endif
    r = MsAtelRequestCamera(tag, BTL_NO_ACTOR, request, 0xFFFF, 1, 2, actor, &sameActor);
    *out = sameActor;
    return r;
}

int Native_703f_camReq_Poll(int unused, int *sameActor) {
    return MsGetNativePollResult(sameActor);
}

/* JP masks the window number and accepts 7. Later builds clamp to 0..6. */
#ifdef FFX_TARGET_JP
#define MS_MESSAGE_WINDOW(v) ((v) & 7)
#else
int Clamp0To6(int v) {
    if (v < 0) {
        v = 0;
    }
    if (v >= 7) {
        v = 6;
    }
    return v;
}
#define MS_MESSAGE_WINDOW(v) Clamp0To6(v)
#endif

s32 Native_7042_btlMes(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    BattleTextOffset *messages;
    s32 window;
    s32 message;
    s32 x;
    s32 y;
    s32 align;

    align = AtelPopStackInteger(actor, ctx);
    y = AtelPopStackInteger(actor, ctx);
    x = AtelPopStackInteger(actor, ctx);
    message = AtelPopStackInteger(actor, ctx);
    window = MS_MESSAGE_WINDOW(AtelPopStackInteger(actor, ctx));
    messages = btl.sceneBanks[1].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = message;
#endif
    if (messages != 0) {
        TODrawAMES(window, (u8 *)messages + messages[message * 2 + MsGetSaveConfigHiragana()].offset, x, y, align);
    }
    return 0;
}

#ifdef FFX_BTL_EARLY
#define MS_BATTLE_MESSAGES_ENABLED() 1
#else
#define MS_BATTLE_MESSAGES_ENABLED() (MsGetBattleMessageFlag() != 0)
#endif

#ifndef FFX_TARGET_JP
s32 Native_711f_BtlMsgDrawAmes(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    BattleTextOffset *messages;
    s32 window;
    s32 message;
    s32 x;
    s32 y;
    s32 align;

    align = AtelPopStackInteger(actor, ctx);
    y = AtelPopStackInteger(actor, ctx);
    x = AtelPopStackInteger(actor, ctx);
    message = AtelPopStackInteger(actor, ctx);
    window = MS_MESSAGE_WINDOW(AtelPopStackInteger(actor, ctx));
    messages = btl.sceneBanks[0].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = message;
#endif
    if (messages != 0 && MS_BATTLE_MESSAGES_ENABLED()) {
        TODrawAMES(window, (u8 *)messages + messages[message * 2 + MsGetSaveConfigHiragana()].offset, x, y, align);
    }
    return 0;
}
#endif

int Native_7072_btlmes2(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int message = AtelPopStackInteger(a, ctx);
    int window = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;

#ifndef FFX_BTL_LEGACY
    g->lastMessage = message;
#endif
    p = g->sceneBanks[1].messages;
    if (p != 0) {
        TODrawAMES_EVJIMAKU(window, (u8 *)p + p[message * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

#ifndef FFX_TARGET_JP
int Native_7120_BtlMsgShow(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int message = AtelPopStackInteger(ctx, arg);
    int window = AtelPopStackInteger(ctx, arg);

    MS_MESSAGE_WINDOW(window);
#ifdef FFX_BTL_EARLY
    return MsSystemMessageOpen(message);
#else
    MsSystemMessageOpen(message);
    return 0;
#endif
}
#endif

int Native_70b7_btlmesa(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int message = AtelPopStackInteger(a, ctx);
    int window = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;

#ifndef FFX_BTL_LEGACY
    g->lastMessage = message;
#endif
    p = g->sceneBanks[1].messages;
    if (p != 0) {
        TODrawAMES_EVJIMAKU_ALBHED(window, (u8 *)p + p[message * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

#ifndef FFX_TARGET_JP
int Native_7121_BtlMsgDrawAlbhed(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int message = AtelPopStackInteger(a, ctx);
    int window = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;
#ifndef FFX_BTL_LEGACY
    g->lastMessage = message;
#endif
    p = g->sceneBanks[0].messages;
    if (p != 0 && MS_BATTLE_MESSAGES_ENABLED()) {
        TODrawAMES_EVJIMAKU_ALBHED(window, (u8 *)p + p[message * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}
#endif

int Native_7043_btlMesWait(Actor *ctx, int *out, ScriptCtx *arg)
{
    return *out = MS_MESSAGE_WINDOW(AtelPopStackInteger(ctx, arg));
}

int Native_7043_btlMesWait_Poll(Actor *ctx, int *p)
{
    int id = *p;
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (TOGetMessageStatus(id) != 0) {
        if (TOIsMessageStatus3Pressed(id) == 0) {
            r = 0;
        } else {
            TOCloseMessageWindow(id);
        }
    }
    return r;
}

int Native_70a9_btlmeswait_voice(Actor *ctx, int *out, ScriptCtx *arg)
{
    return *out = MS_MESSAGE_WINDOW(AtelPopStackInteger(ctx, arg));
}

int Native_70a9_btlmeswait_voice_Poll(int unused, int *p) {
    int h = *p;
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    int v = TOGetMessageStatus(h);
    if (v != 0) {
        if (TOIsMessageStatus3Pressed(h) == 1 || (SndGetStreamState() == 0 && v == 3)) {
            TOCloseMessageWindow(h);
        } else {
            r = 0;
        }
    }
    return r;
}

int Native_7044_btlMesClose(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    TOCloseMessageWindow(MS_MESSAGE_WINDOW(AtelPopStackInteger(ctx, arg)));
    return 0;
}

int Native_7056_btlSetSpecialBattle(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    MsBattleSpecialInit(AtelPopStackInteger(ctx, arg));
    return 0;
}

int Native_7070_btlStatusOn(void) {
    TOBtlSetStatusWinDisp(1);
    return 0;
}

int Native_7071_btlStatusOff(void) {
    TOBtlSetStatusWinDisp(0);
    return 0;
}

int Native_70b4_btlFadeOutWeapon(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    BtlChr *c;

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        c->weaponFadeFrames = 8;
        MsResetWeaponEffectAttribute(id, c);
        MsWeaponSetTransparent(id, c->weaponReadSlot, c->weaponFadeFrames);
    }
    return 0;
}

int Native_7079_btlResetWeapon(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        BtlChr *c;
#ifdef BTL_NATIVE_TRACE
        printf(g_MsResetWeaponFmt, id);
#endif
        c = MsGetChr(id);
        MsResetAutoStatus(c);
        MsSetRamChrParam(id);
        MsSetChrWeak(id, -1);
        MsSetAutoStatus(c);
        MsStatusEffectCheck(id);
        MsSetWeaponEffectAttribute(id, c);
    }
    return 0;
}

void Native_7099_btlSetCursorType(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    g_MsBattleCursorType = v & 3;
}

int Native_70a0_btlSetUpVectorFlag(Actor *a, AtelOpState *u, ScriptCtx *c) {
    s8 old = btl.summonCameraOn;
    btl.summonCameraOn = AtelPopStackInteger(a, c) & 1;
    return old;
}

void Native_70a2_btlMotionRead(Actor *ctx, int *out, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    *out = v;
    MsRegMotionRead(v);
}

int Native_70a2_btlMotionRead_Poll(void) {
    return g_BtlRegMotionFlag != 0 ? ATEL_POLL_DONE | ATEL_POLL_CONTINUE : 0;
}

int Native_70a4_btlMotionDispose(void) {
    MsRegMotionDispose();
    return 0;
}

extern char g_MsSetMapCenterFmt[];

int Native_70a5_btlSetMapCenter(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    btl.mapCenter[3] = 1.0f;
    btl.mapCenter[2] = AtelPopStackFloat(a, ctx);
    btl.mapCenter[1] = AtelPopStackFloat(a, ctx);
    btl.mapCenter[0] = AtelPopStackFloat(a, ctx);
    btl.mapCenterOn = 1;
#ifdef BTL_NATIVE_TRACE
    printf(g_MsSetMapCenterFmt, btl.mapCenter[0], btl.mapCenter[1], btl.mapCenter[2]);
#endif
    return 0;
}

void Native_70a6_btlSetEscape(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlEscapeRule = AtelPopStackInteger(ctx, arg);
}

void Native_70b8_btlSetSkipMode(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlMenuSkipOn = AtelPopStackInteger(ctx, arg);
}

int Native_70af_btlGetVoiceFlag(void) {
    return MsGetVoiceEventFlag();
}

int Native_70de_btlGetSubTitle(void) {
    return MsGetSaveConfigSubTitle();
}

int Native_70e8_btlGetGold(void) {
    return MsGetGIL();
}

int Native_70e9_btlGetYoujinboType(void) {
    return MsGetYoujinbouType();
}

int Native_70ea_btlSetYoujinboType(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    MsSetYoujinbouType(v);
    return v;
}

int Native_70ee_btlGetYoujinboCommand(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int sum = y + x;
    int command = BTL_CMD_ZANMATO;
    if (sum < 32) {
        command = BTL_CMD_DAIGORO;
    } else if (sum < 48) {
        command = BTL_CMD_KOZUKA;
    } else if (sum < 63) {
        command = BTL_CMD_WAKIZASHI;
    } else if (sum <= 79) {
        command = BTL_CMD_WAKIZASHI_ALT;
    }
#ifdef BTL_NATIVE_TRACE
    printf(g_MsSetCommandFmt, command, y, x);
#endif
    return command;
}

int Native_70eb_btlGetYoujinboRandom(void) {
    return brnd(RNG_YOJIMBO);
}

int Native_70e3_btlGetEffectMemory(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int size = AtelPopStackInteger(a, ctx);
    GameState *g = &btl;
    if (g->effectMemory == 0) {
        g->effectMemorySize = size;
        Sg_MemSetAlign(0x40);
        g->effectMemory = user_malloc(size, MEM_OWNER_MASA, g_MsScriptAllocMemLabel, -1);
        MsMemCheckRegist(g->effectMemory, size);
    }
    return 0;
}

s8 Native_7101_btlGetFullCommand(void) {
    return g_BtlDebugFull;
}

void Native_70dd_btlSetDebugCount(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlDebugFrameCounter = AtelPopStackInteger(ctx, arg);
}

int Native_7113_btlMonsterFarm(void) {
    g_BtlBattleType = 1;
    return 0;
}

int Native_7114_btlSphereMonitor(void) {
    g_BtlBattleType = 2;
    return 0;
}

void Native_7118_btlSetSummonGameOver(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlNoSummonReturn = AtelPopStackInteger(ctx, arg);
}

void Native_7119_btlSetCounterFlag(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlCounterOn = AtelPopStackInteger(ctx, arg);
}

void Native_711c_btlSetGameOverEffNum(Actor *ctx, void *unused, ScriptCtx *arg)
{
    g_BtlGameOverEffect = AtelPopStackInteger(ctx, arg);
}

#ifndef FFX_BTL_EARLY
int Native_7126_btlSetChrNoDispose(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int id = AtelPopStackInteger(ctx, arg);
    int i;

    if (id < 0) {
        id = BTL_NO_ACTOR;
    } else {
        MsGetChr(id)->noDispose = 1;
        for (i = 0; i < 2; i++) {
            MsGetWeapon(id, i)->noDispose = 1;
        }
    }
    return id;
}
#endif

int Native_7000_btlTerminateAction(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->actionPending = 0;
    }
    return 0;
}

int Native_7012_btlTerminateEffect(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    BtlChr *c;

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        c->mixMotion = 0;
        switch (c->effectState) {
        case EFFECT_STATE_WAIT_MOTION:
            c->effectState = EFFECT_STATE_WAIT_READY;
            break;
        case EFFECT_STATE_WEAPON_FADE:
            c->motionPlaying = 0;
            break;
        default:
            c->motionPlaying = 0;
            break;
        }
    }
    return 0;
}

int Native_7016_btlTerminateMotion(Actor *a, void *op, ScriptCtx *ctx) {
    u8 *idp = AtelGetBattleIdAdrs2(a);
    int motion = AtelPopStackInteger(a, ctx);
    u32 id = *idp;
    BtlChr *c = MsGetChr(id);

    if (id != BTL_NO_ACTOR && c->motionDisabled == 0) {
        MsTerminateMotion(c);
        c->nextMotion = motion;
#ifdef BTL_NATIVE_TRACE
        if (g_BtlDebugTrace != 0) {
            printf(g_MsMotionTerminateFmt, id, motion, c->motionPlaying, c->hitTerminateFlag);
        }
#endif
    }
    return 0;
}

#ifndef FFX_PARTIAL_EE
#include "../atel/native_table.h"

extern AtelIntHandler Native_7006_btlDirBasic, Native_7007_btlSetMotion, Native_700b_btlSetDirectCommand;
extern AtelIntHandler Native_700c_btlMove, Native_700d_btlDirPos;
extern AtelIntHandler Native_7010_btlSearchChr, Native_7013_btlChrSp, Native_7017_btlSetNormalEffect;
extern AtelIntHandler Native_7018_SetActorsProperty, Native_701a_GetComInfo, Native_701b_btlChangeReCom;
extern int Native_701d_btlGetMotionLevel(Actor *);
extern AtelIntHandler Native_701e_btlCountChr;
extern int Native_7020_btlCheckStartEffect(Actor *), Native_7027_btlGetWeak(Actor *), Native_702a_btlCheckBtlPos(Actor *);
extern AtelIntHandler Native_7021_btlGetChrNum, Native_7023_btlDistTarget, Native_7025_btlSearchChr2;
extern AtelIntHandler Native_7028_btlSetScale, Native_702c_btlSetHoming;
extern AtelFloatHandler Native_702e_btlMoveTargetDist;
extern int Native_7031_btlStartMotion(Actor *), Native_7039_btlTerminateDeath(Actor *);
extern AtelIntHandler Native_7032_btlSetChrBtlDir, Native_7036_btlSetTrans, Native_7037_btlAddCom, Native_7038_btlDelCom;
extern AtelIntHandler Native_703a_btlSetSpeed, Native_703b_btlSetCommandUse;
extern AtelIntHandler Native_7040_btlMagicStart, Native_7045_btlDistTargetFrame;
extern int Native_7041_btlMagicEnd(Actor *);
extern AtelIntHandler Native_7046_btlSplineStart, Native_7047_btlSplineRegist, Native_7048_btlSplineRegistPos;
extern AtelIntHandler Native_7049_btlSplineMove, Native_704a_btlCheckMove;
extern void Native_704b_btlReqMotion(Actor *, int *, ScriptCtx *);
extern int Native_704b_btlReqMotion_Poll(int, int *);
extern int Native_704d_btlSetDeathLevel(void);
extern AtelIntHandler Native_704f_btlSetEventChrFlag;
extern int Native_7050_btlResetParam(Actor *, int *, ScriptCtx *);
extern int Native_7050_btlResetParam_Poll(int, int *);
extern AtelIntHandler Native_7052_btlChrLink, Native_7053_btlMoveJump, Native_7054_btlSetChrPosElem;
extern AtelIntHandler Native_7057_btlDirMove, Native_7058_btlCheckMotionNum, Native_705a_btlSetAbsCommand;
extern AtelFloatHandler Native_7059_btlMoveTargetDist2D, Native_705b_btlGetCamWidth, Native_705c_btlGetCamHeight;
extern AtelIntHandler Native_705d_btlSetBindEffect, Native_7062_btlSetHitEffect;
extern int Native_705e_btlResetBindEffect(Actor *);
extern int Native_7064_btlVoiceStandby_Poll(void), Native_7064_btlVoiceStandby_Result(Actor *, int *);
extern int Native_7065_btlVoiceStart_Poll(void), Native_7065_btlVoiceStart_Result(void);
extern int Native_7066_btlVoiceStop(void), Native_7067_btlGetVoiceStatus(void), Native_7068_btlVoiceSync_Poll(void);
extern AtelIntHandler Native_7069_btlSearchChrCamera, Native_706a_btlCheckTargetOwn, Native_706b_btlSetModelHide;
extern AtelIntHandler Native_706c_btlSoundEffectNormal;
extern int Native_706d_btlSoundStreamNormal(Actor *, int *, ScriptCtx *);
extern int Native_706d_btlSoundStreamNormal_Poll(void), Native_706d_btlSoundStreamNormal_Result(Actor *, int *);
extern void Native_706e_btlReqVoice(Actor *, int *, ScriptCtx *);
extern int Native_706e_btlReqVoice_Poll(int, int *);
extern AtelIntHandler Native_706f_btlSetMotion2, Native_7073_btlAttachWeapon, Native_7074_btlDetachWeapon;
extern void Native_7075_btlReqWeaponMotion(Actor *, int *, ScriptCtx *);
extern int Native_7075_btlReqWeaponMotion_Poll(int, int *);
extern AtelIntHandler Native_7076_btlBallSplineMove, Native_7077_btlDistTargetFrameBall, Native_7078_ChrGetComInfo;
extern AtelIntHandler Native_707b_btlSoundEffect, Native_707d_btlSetDebug, Native_707e_btlGetDebug, Native_707f_btlSetBtlPos;
extern int Native_707c_btlWaitSound(Actor *);
extern AtelIntHandler Native_7080_btlChangeAuron, Native_7082_btlSetFreeEffect, Native_7083_btlSetAfterImage;
extern AtelIntHandler Native_7085_btlMoveAttack, Native_7087_btlSoundEffectFade;
extern int Native_7086_btlUseChrMpLimit(Actor *);
extern AtelIntHandler Native_7088_btlRegSoundEffect, Native_7089_btlRegSoundEffectFade, Native_708f_btlDirPosBasic;
extern s8 Native_708d_btlGetLastActionChr(void), Native_708e_btlCheckBtlPos2(Actor *);
extern AtelIntHandler Native_7090_btlSetCriticalEffect, Native_7091_btlChangeChrName, Native_7092_btlGetGroundDist;
extern AtelIntHandler Native_7094_btlSetTransVisible, Native_709e_btlSetMotionSignal;
extern int Native_7093_btlCheckDirFlag(Actor *), Native_7098_btlCheckDefenseMotion(Actor *);
extern s8 Native_7096_btlGetReflect(void);
extern int Native_709a_btlCheckPoison(Actor *), Native_709d_btlWaitMotion_avoid(Actor *);
extern AtelFloatHandler Native_709b_btlGetChrPosY, Native_709c_btlGetTargetDir, Native_709f_btlGetChrTargetDir;
extern AtelIntHandler Native_70a1_btlGetChrNum2, Native_70a3_btlSetMotionAbs, Native_70a8_ChrSetMotionInfo;
extern float Native_70ac_ChrGetMotionInfo(Actor *, int, ScriptCtx *);
extern int Native_70ad_btlCheckWakkaWeapon(void);
extern s8 Native_70ae_btlGetLastDeathChr(void);
extern AtelIntHandler Native_70b0_btlDistTargetFrame2, Native_70b2_SetSelfFloatProperty, Native_70b3_btlVoiceSet;
extern AtelIntHandler Native_70b6_btlDistTargetFrameSpd, Native_70bb_btlMoveLeave, Native_70bf_btlSetBindScale;
extern AtelFloatHandler Native_70b9_btlGetCamWidth2, Native_70ba_btlGetCamHeight2, Native_70be_btlGetChrDir;
extern int Native_70bc_btlWaitNomEff(Actor *, int *, ScriptCtx *);
extern int Native_70bd_btlWaitHitEff(Actor *, int *, ScriptCtx *);
extern AtelIntHandler Native_70c1_btlDistTarget2, Native_70c4_btlEquipWakkaWeapon, Native_70c6_btlGetCameraBuffer;
extern AtelFloatHandler Native_70c2_btlGetTargetDirH, Native_70c3_btlGetChrTargetDir2, Native_70c7_btlGetCameraBufferFloat;
extern int Native_70c5_btlCheckRetBtlPos(void);
extern AtelIntHandler Native_70c8_btlSoundEffect2, Native_70c9_btlSoundEffect3;
extern AtelIntHandler Native_70ca_btlRegSoundEffect2, Native_70cb_btlRegSoundEffect3;
extern AtelIntHandler Native_70cc_btlSetOwnTarget, Native_70cd_btlAddOwnTarget, Native_70ce_btlSubOwnTarget;
extern s8 Native_70cf_btlGetReverbe(void);
extern AtelIntHandler Native_70d1_btlGetNomEff, Native_70d2_btlGetHitEff, Native_70d3_btlSetNomEff, Native_70d4_btlSetHitEff;
extern AtelIntHandler Native_70d5_btlSetSummoner, Native_70d7_btlSetDamageMotion, Native_70d8_btlSetAnimaChainOff;
extern void Native_70d6_btlGetAssumeDamage(Actor *, void *, ScriptCtx *);
extern int Native_70d9_btlExeAnimaChainOff(void);
extern s8 Native_70db_btlGetAnimaChainOff(void);
extern AtelIntHandler Native_70dc_btlChangeChrNameID;
extern int Native_70e0_btlGetReaction(Actor *), Native_70e1_btlGetNormalAttack(Actor *);
extern AtelIntHandler Native_70e2_btlSetTexAnime, Native_70e4_btlGetCalcResultLimit;
extern AtelIntHandler Native_70e5_btlSetNomEffReg, Native_70e6_btlSetHitEffReg;
extern void Native_70e7_btlSetRandomTarget(Actor *, void *, ScriptCtx *);
extern AtelIntHandler Native_70ed_btlGetItem, Native_70ef_btlSetEffSignal;
extern float Native_70f0_btlGetCameraCount(void);
extern int Native_70f1_btlCommandClear(Actor *);
extern AtelIntHandler Native_70f2_btlCommandSet, Native_70f3_btlCheckMegasRandom;
extern AtelIntHandler Native_70f4_btlGetCommandTarget, Native_70f5_btlCheckUseCommand;
extern int Native_70f6_btlInitCommandBuffer(void), Native_70f8_btlGetCommandBuffer(void);
extern AtelIntHandler Native_70f7_btlSetCommandBuffer, Native_70f9_btlSearchChr3, Native_70fa_btlSetMegasRandomCommand;
extern AtelIntHandler Native_70fb_btlGetCommandTargetSearch, Native_70fd_btlSetUpLimit, Native_70fe_btlSetUpLimit2;
extern u16 Native_70fc_btlGetMegasRandomCommand(void);
extern int Native_70ff_btlSetDeltaTarget(Actor *);
extern AtelIntHandler Native_7102_btlFaseTarget, Native_7103_btlFaseTargetXYZ, Native_7104_btlSetCommandEffect;
extern AtelIntHandler Native_7106_btlCheckGetCommand, Native_7107_btlDirPosBasic2, Native_7108_btlDirBasic2;
extern AtelIntHandler Native_7109_btlSetAppear;
extern s8 Native_710a_btlSetSummonTiming(void);
extern int Native_710b_btlWaitSummonTiming(Actor *), Native_710c_btlTerminateStone(Actor *);
extern int Native_710e_btlGetWakkaLimitSkill(void), Native_710f_btlGetWakkaLimitNum(void);
extern AtelIntHandler Native_7112_btlDirMove2, Native_7117_btlSetDeathCommand;
extern int Native_7115_btlDirResetLeave(Actor *), Native_7116_btlSetSummonDefenseEffect(Actor *);
extern AtelIntHandler Native_711a_btlSetWind, Native_711d_btlSetShadowHeight;
extern void Native_711b_btlSetCameraStandard(Actor *, AtelOpState *, ScriptCtx *);
extern s8 Native_711e_BtlGetCommand3029Count(void);
extern AtelIntHandler Native_7124_SetVoiceId;

AtelOperation g_AtelNativeTableId7[295] PAL_DATA("atel7") = {
    ATEL_INT(Native_7000_btlTerminateAction),
    ATEL_INT(Native_7001_btlSetRandPosFlag),
    ATEL_WAIT(Native_7002_btlExe),
    ATEL_INT(Native_7003_btlDirTarget),
    ATEL_INT(Native_7004_btlSetDirRate),
    ATEL_INT(Native_7005_btlGetWater),
    ATEL_INT(Native_7006_btlDirBasic),
    ATEL_INT(Native_7007_btlSetMotion),
    { 0, (AtelPoll)Native_7008_btlWaitMotion, 0, 0 },
    ATEL_INT(Native_7009_ChrSetGravMode),
    ATEL_INT(Native_700a_btlSetHeight),
    ATEL_INT(Native_700b_btlSetDirectCommand),
    ATEL_INT(Native_700c_btlMove),
    ATEL_INT(Native_700d_btlDirPos),
    ATEL_INT(Native_700e_btlSetDamage),
    ATEL_INT(Native_700f_GetActorProperty),
    ATEL_INT(Native_7010_btlSearchChr),
    ATEL_INT(Native_7011_btlCameraMode),
    ATEL_INT(Native_7012_btlTerminateEffect),
    ATEL_INT(Native_7013_btlChrSp),
    ATEL_INT(Native_7014_btlGetComNum),
    ATEL_INT(Native_7015_btlPrint),
    ATEL_INT(Native_7016_btlTerminateMotion),
    ATEL_INT(Native_7017_btlSetNormalEffect),
    ATEL_INT(Native_7018_SetActorsProperty),
    ATEL_INT(Native_7019_btlGetReCom),
    ATEL_INT(Native_701a_GetComInfo),
    ATEL_INT(Native_701b_btlChangeReCom),
    ATEL_INT(Native_701c_btlSetMotionLevel),
    ATEL_INT(Native_701d_btlGetMotionLevel),
    ATEL_INT(Native_701e_btlCountChr),
    ATEL_INT(Native_701f_btlChgWaitMotion),
    ATEL_INT(Native_7020_btlCheckStartEffect),
    ATEL_INT(Native_7021_btlGetChrNum),
    ATEL_INT(Native_7022_btlSetFirstAttack),
    ATEL_INT(Native_7023_btlDistTarget),
    ATEL_INT(Native_7024_btlGetBtlScene),
    ATEL_INT(Native_7025_btlSearchChr2),
    ATEL_INT(Native_7026_btlSetWeak),
    ATEL_INT(Native_7027_btlGetWeak),
    ATEL_INT(Native_7028_btlSetScale),
    ATEL_INT(Native_7029_btlSetFlying),
    ATEL_INT(Native_702a_btlCheckBtlPos),
    ATEL_INT(Native_702b_btlCheckMotion),
    ATEL_INT(Native_702c_btlSetHoming),
    ATEL_INT(Native_702d_btlResetMove),
    ATEL_FLOAT(Native_702e_btlMoveTargetDist),
    ATEL_INT(Native_702f_btlOut),
    ATEL_INT(Native_7030_btlGetMoveFlag),
    ATEL_INT(Native_7031_btlStartMotion),
    ATEL_INT(Native_7032_btlSetChrBtlDir),
    ATEL_INT(Native_7033_btlSetEnMapID),
    ATEL_INT(Native_7034_btlComplete),
    ATEL_INT(Native_7035_btlGetCompInfo),
    ATEL_INT(Native_7036_btlSetTrans),
    ATEL_INT(Native_7037_btlAddCom),
    ATEL_INT(Native_7038_btlDelCom),
    ATEL_INT(Native_7039_btlTerminateDeath),
    ATEL_INT(Native_703a_btlSetSpeed),
    ATEL_INT(Native_703b_btlSetCommandUse),
    ATEL_WAIT(Native_703c_btlOff),
    ATEL_INT(Native_703d_btlOn),
    { 0, (AtelPoll)Native_703e_btlWait_Poll, 0, 0 },
    ATEL_WAIT(Native_703f_camReq),
    ATEL_INT(Native_7040_btlMagicStart),
    ATEL_INT(Native_7041_btlMagicEnd),
    ATEL_INT(Native_7042_btlMes),
    ATEL_WAIT(Native_7043_btlMesWait),
    ATEL_INT(Native_7044_btlMesClose),
    ATEL_INT(Native_7045_btlDistTargetFrame),
    ATEL_INT(Native_7046_btlSplineStart),
    ATEL_INT(Native_7047_btlSplineRegist),
    ATEL_INT(Native_7048_btlSplineRegistPos),
    ATEL_INT(Native_7049_btlSplineMove),
    ATEL_INT(Native_704a_btlCheckMove),
    ATEL_WAIT(Native_704b_btlReqMotion),
    ATEL_WAIT(Native_704c_btlWaitReqMotion),
    ATEL_INT(Native_704d_btlSetDeathLevel),
    ATEL_INT(Native_704e_btlSetDeathPattern),
    ATEL_INT(Native_704f_btlSetEventChrFlag),
    ATEL_WAIT(Native_7050_btlResetParam),
    { 0, (AtelPoll)Native_7051_btlWaitNormalEffect, 0, 0 },
    ATEL_INT(Native_7052_btlChrLink),
    ATEL_INT(Native_7053_btlMoveJump),
    ATEL_INT(Native_7054_btlSetChrPosElem),
    ATEL_INT(Native_7055_btlSetBodyHit),
    ATEL_INT(Native_7056_btlSetSpecialBattle),
    ATEL_INT(Native_7057_btlDirMove),
    ATEL_INT(Native_7058_btlCheckMotionNum),
    ATEL_FLOAT(Native_7059_btlMoveTargetDist2D),
    ATEL_INT(Native_705a_btlSetAbsCommand),
    ATEL_FLOAT(Native_705b_btlGetCamWidth),
    ATEL_FLOAT(Native_705c_btlGetCamHeight),
    ATEL_INT(Native_705d_btlSetBindEffect),
    ATEL_INT(Native_705e_btlResetBindEffect),
    ATEL_INT(Native_705f_btlPrintF),
    ATEL_INT(Native_7060_btlSetStatEff),
    ATEL_INT(Native_7061_btlClearStatEff),
    ATEL_INT(Native_7062_btlSetHitEffect),
    { 0, (AtelPoll)Native_7063_btlWaitHitEffect, 0, 0 },
    ATEL_WAIT_RESULT(Native_7064_btlVoiceStandby),
    { 0, (AtelPoll)Native_7065_btlVoiceStart_Poll, 0, (AtelIntResult)Native_7065_btlVoiceStart_Result },
    ATEL_INT(Native_7066_btlVoiceStop),
    ATEL_INT(Native_7067_btlGetVoiceStatus),
    { 0, (AtelPoll)Native_7068_btlVoiceSync_Poll, 0, 0 },
    ATEL_INT(Native_7069_btlSearchChrCamera),
    ATEL_INT(Native_706a_btlCheckTargetOwn),
    ATEL_INT(Native_706b_btlSetModelHide),
    ATEL_INT(Native_706c_btlSoundEffectNormal),
    ATEL_WAIT_RESULT(Native_706d_btlSoundStreamNormal),
    ATEL_WAIT(Native_706e_btlReqVoice),
    ATEL_INT(Native_706f_btlSetMotion2),
    ATEL_INT(Native_7070_btlStatusOn),
    ATEL_INT(Native_7071_btlStatusOff),
    ATEL_INT(Native_7072_btlmes2),
    ATEL_INT(Native_7073_btlAttachWeapon),
    ATEL_INT(Native_7074_btlDetachWeapon),
    ATEL_WAIT(Native_7075_btlReqWeaponMotion),
    ATEL_INT(Native_7076_btlBallSplineMove),
    ATEL_INT(Native_7077_btlDistTargetFrameBall),
    ATEL_INT(Native_7078_ChrGetComInfo),
    ATEL_INT(Native_7079_btlResetWeapon),
    ATEL_INT(Native_707a_btlGetCalcResult),
    ATEL_INT(Native_707b_btlSoundEffect),
    { 0, (AtelPoll)Native_707c_btlWaitSound, 0, 0 },
    ATEL_INT(Native_707d_btlSetDebug),
    ATEL_INT(Native_707e_btlGetDebug),
    ATEL_INT(Native_707f_btlSetBtlPos),
    ATEL_INT(Native_7080_btlChangeAuron),
    { 0, (AtelPoll)Native_7081_btlWaitExe_Poll, 0, 0 },
    ATEL_INT(Native_7082_btlSetFreeEffect),
    ATEL_INT(Native_7083_btlSetAfterImage),
    ATEL_INT(Native_7084_btlResetAfterImage),
    ATEL_INT(Native_7085_btlMoveAttack),
    ATEL_INT(Native_7086_btlUseChrMpLimit),
    ATEL_INT(Native_7087_btlSoundEffectFade),
    ATEL_INT(Native_7088_btlRegSoundEffect),
    ATEL_INT(Native_7089_btlRegSoundEffectFade),
    ATEL_INT(Native_708a_btlInitEncount),
    ATEL_INT(Native_708b_btlGetEncount),
    ATEL_INT(Native_708c_btlSetEncount),
    ATEL_INT(Native_708d_btlGetLastActionChr),
    ATEL_INT(Native_708e_btlCheckBtlPos2),
    ATEL_INT(Native_708f_btlDirPosBasic),
    ATEL_INT(Native_7090_btlSetCriticalEffect),
    ATEL_INT(Native_7091_btlChangeChrName),
    ATEL_INT(Native_7092_btlGetGroundDist),
    ATEL_INT(Native_7093_btlCheckDirFlag),
    ATEL_INT(Native_7094_btlSetTransVisible),
    ATEL_INT(Native_7095_btlGetMoveFrameRest),
    ATEL_INT(Native_7096_btlGetReflect),
    ATEL_WAIT(Native_7097_btlOff2),
    ATEL_INT(Native_7098_btlCheckDefenseMotion),
    ATEL_INT(Native_7099_btlSetCursorType),
    ATEL_INT(Native_709a_btlCheckPoison),
    ATEL_FLOAT(Native_709b_btlGetChrPosY),
    ATEL_FLOAT(Native_709c_btlGetTargetDir),
    { 0, (AtelPoll)Native_709d_btlWaitMotion_avoid, 0, 0 },
    ATEL_INT(Native_709e_btlSetMotionSignal),
    ATEL_FLOAT(Native_709f_btlGetChrTargetDir),
    ATEL_INT(Native_70a0_btlSetUpVectorFlag),
    ATEL_INT(Native_70a1_btlGetChrNum2),
    ATEL_WAIT(Native_70a2_btlMotionRead),
    ATEL_INT(Native_70a3_btlSetMotionAbs),
    ATEL_INT(Native_70a4_btlMotionDispose),
    ATEL_INT(Native_70a5_btlSetMapCenter),
    ATEL_INT(Native_70a6_btlSetEscape),
    ATEL_FLOAT(Native_70a7_btlGetMotionData),
    ATEL_INT(Native_70a8_ChrSetMotionInfo),
    ATEL_WAIT(Native_70a9_btlmeswait_voice),
    ATEL_INT(Native_70aa_GetSelfProperty),
    ATEL_INT(Native_SetActorProperty),
    ATEL_FLOAT(Native_70ac_ChrGetMotionInfo),
    ATEL_INT(Native_70ad_btlCheckWakkaWeapon),
    ATEL_INT(Native_70ae_btlGetLastDeathChr),
    ATEL_INT(Native_70af_btlGetVoiceFlag),
    ATEL_INT(Native_70b0_btlDistTargetFrame2),
    ATEL_INT(Native_70b1_btlPrintSp),
    ATEL_INT(Native_70b2_SetSelfFloatProperty),
    ATEL_INT(Native_70b3_btlVoiceSet),
    ATEL_INT(Native_70b4_btlFadeOutWeapon),
    ATEL_INT(Native_70b5_btlResetMotionSpeed),
    ATEL_INT(Native_70b6_btlDistTargetFrameSpd),
    ATEL_INT(Native_70b7_btlmesa),
    ATEL_INT(Native_70b8_btlSetSkipMode),
    ATEL_FLOAT(Native_70b9_btlGetCamWidth2),
    ATEL_FLOAT(Native_70ba_btlGetCamHeight2),
    ATEL_INT(Native_70bb_btlMoveLeave),
    ATEL_WAIT(Native_70bc_btlWaitNomEff),
    ATEL_WAIT(Native_70bd_btlWaitHitEff),
    ATEL_FLOAT(Native_70be_btlGetChrDir),
    ATEL_INT(Native_70bf_btlSetBindScale),
    ATEL_FLOAT(Native_70c0_btlGetHeight),
    ATEL_INT(Native_70c1_btlDistTarget2),
    ATEL_FLOAT(Native_70c2_btlGetTargetDirH),
    ATEL_FLOAT(Native_70c3_btlGetChrTargetDir2),
    ATEL_INT(Native_70c4_btlEquipWakkaWeapon),
    ATEL_INT(Native_70c5_btlCheckRetBtlPos),
    ATEL_INT(Native_70c6_btlGetCameraBuffer),
    ATEL_FLOAT(Native_70c7_btlGetCameraBufferFloat),
    ATEL_INT(Native_70c8_btlSoundEffect2),
    ATEL_INT(Native_70c9_btlSoundEffect3),
    ATEL_INT(Native_70ca_btlRegSoundEffect2),
    ATEL_INT(Native_70cb_btlRegSoundEffect3),
    ATEL_INT(Native_70cc_btlSetOwnTarget),
    ATEL_INT(Native_70cd_btlAddOwnTarget),
    ATEL_INT(Native_70ce_btlSubOwnTarget),
    ATEL_INT(Native_70cf_btlGetReverbe),
    ATEL_INT(Native_70d0_btlSetCameraSelectMode),
    ATEL_INT(Native_70d1_btlGetNomEff),
    ATEL_INT(Native_70d2_btlGetHitEff),
    ATEL_INT(Native_70d3_btlSetNomEff),
    ATEL_INT(Native_70d4_btlSetHitEff),
    ATEL_INT(Native_70d5_btlSetSummoner),
    ATEL_INT(Native_70d6_btlGetAssumeDamage),
    ATEL_INT(Native_70d7_btlSetDamageMotion),
    ATEL_INT(Native_70d8_btlSetAnimaChainOff),
    ATEL_INT(Native_70d9_btlExeAnimaChainOff),
    ATEL_INT(Native_70da_btlGetFirstAttack),
    ATEL_INT(Native_70db_btlGetAnimaChainOff),
    ATEL_INT(Native_70dc_btlChangeChrNameID),
    ATEL_INT(Native_70dd_btlSetDebugCount),
    ATEL_INT(Native_70de_btlGetSubTitle),
    ATEL_INT(Native_70df_btlCheckBtlScene),
    ATEL_INT(Native_70e0_btlGetReaction),
    ATEL_INT(Native_70e1_btlGetNormalAttack),
    ATEL_INT(Native_70e2_btlSetTexAnime),
    ATEL_INT(Native_70e3_btlGetEffectMemory),
    ATEL_INT(Native_70e4_btlGetCalcResultLimit),
    ATEL_INT(Native_70e5_btlSetNomEffReg),
    ATEL_INT(Native_70e6_btlSetHitEffReg),
    ATEL_INT(Native_70e7_btlSetRandomTarget),
    ATEL_INT(Native_70e8_btlGetGold),
    ATEL_INT(Native_70e9_btlGetYoujinboType),
    ATEL_INT(Native_70ea_btlSetYoujinboType),
    ATEL_INT(Native_70eb_btlGetYoujinboRandom),
    ATEL_INT(Native_70ec_btlGetItemNum),
    ATEL_INT(Native_70ed_btlGetItem),
    ATEL_INT(Native_70ee_btlGetYoujinboCommand),
    ATEL_INT(Native_70ef_btlSetEffSignal),
    ATEL_FLOAT(Native_70f0_btlGetCameraCount),
    ATEL_INT(Native_70f1_btlCommandClear),
    ATEL_INT(Native_70f2_btlCommandSet),
    ATEL_INT(Native_70f3_btlCheckMegasRandom),
    ATEL_INT(Native_70f4_btlGetCommandTarget),
    ATEL_INT(Native_70f5_btlCheckUseCommand),
    ATEL_INT(Native_70f6_btlInitCommandBuffer),
    ATEL_INT(Native_70f7_btlSetCommandBuffer),
    ATEL_INT(Native_70f8_btlGetCommandBuffer),
    ATEL_INT(Native_70f9_btlSearchChr3),
    ATEL_INT(Native_70fa_btlSetMegasRandomCommand),
    ATEL_INT(Native_70fb_btlGetCommandTargetSearch),
    ATEL_INT(Native_70fc_btlGetMegasRandomCommand),
    ATEL_INT(Native_70fd_btlSetUpLimit),
    ATEL_INT(Native_70fe_btlSetUpLimit2),
    ATEL_INT(Native_70ff_btlSetDeltaTarget),
    ATEL_INT(Native_7100_btlCheckReqMotion),
    ATEL_INT(Native_7101_btlGetFullCommand),
    ATEL_INT(Native_7102_btlFaseTarget),
    ATEL_INT(Native_7103_btlFaseTargetXYZ),
    ATEL_INT(Native_7104_btlSetCommandEffect),
    { 0, (AtelPoll)Native_7105_btlWaitStone, 0, 0 },
    ATEL_INT(Native_7106_btlCheckGetCommand),
    ATEL_INT(Native_7107_btlDirPosBasic2),
    ATEL_INT(Native_7108_btlDirBasic2),
    ATEL_INT(Native_7109_btlSetAppear),
    ATEL_INT(Native_710a_btlSetSummonTiming),
    { 0, (AtelPoll)Native_710b_btlWaitSummonTiming, 0, 0 },
    ATEL_INT(Native_710c_btlTerminateStone),
    ATEL_INT(Native_710d_btlDefensePosOff),
    ATEL_INT(Native_710e_btlGetWakkaLimitSkill),
    ATEL_INT(Native_710f_btlGetWakkaLimitNum),
    ATEL_INT(Native_7110_btlMouseOn),
    ATEL_INT(Native_7111_btlMouseOff),
    ATEL_INT(Native_7112_btlDirMove2),
    ATEL_INT(Native_7113_btlMonsterFarm),
    ATEL_INT(Native_7114_btlSphereMonitor),
    ATEL_INT(Native_7115_btlDirResetLeave),
    ATEL_INT(Native_7116_btlSetSummonDefenseEffect),
    ATEL_INT(Native_7117_btlSetDeathCommand),
    ATEL_INT(Native_7118_btlSetSummonGameOver),
    ATEL_INT(Native_7119_btlSetCounterFlag),
    ATEL_INT(Native_711a_btlSetWind),
    ATEL_INT(Native_711b_btlSetCameraStandard),
    ATEL_INT(Native_711c_btlSetGameOverEffNum),
    ATEL_INT(Native_711d_btlSetShadowHeight),
    ATEL_INT(Native_711e_BtlGetCommand3029Count),
    ATEL_INT(Native_711f_BtlMsgDrawAmes),
    ATEL_INT(Native_7120_BtlMsgShow),
    ATEL_INT(Native_7121_BtlMsgDrawAlbhed),
    ATEL_INT(Native_7122_ChrSetAutoTalk),
    ATEL_INT(Native_7123_ChrAttachWeapon),
    ATEL_INT(Native_7124_SetVoiceId),
    ATEL_INT(Native_7125_ChrAttachWeapon),
    ATEL_INT(Native_7126_btlSetChrNoDispose),
};
#endif
