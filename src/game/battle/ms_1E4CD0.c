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

void MsEffectChrMotionOut(u8 id)
{
    BtlChr *c = MsGetChr(id);

    if (c->effectMotionOut == 0) {
        g_BtlChrMotionOutStarted = 1;
        c->effectMotionOut = 1;
        c->dying = 0;
        c->battlePosition.kind += BTL_POS_ESCAPE_DELTA;
        c->movePosition.kind = c->battlePosition.kind;
        MsSetMotion(id, 0x12, 1, 0, 1, 0, 0);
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
        MsSetMotion(id, 0x32, 1, 0, 1, 0, 0);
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
    for (i = 0; i < 7; i++) {
#ifdef FFX_TARGET_SEP28
        if (btl.debugTrace != 0) {
            printf(g_MsLoveDebugFmt, i, MsGetRamChrFemale(i), MsGetSavePlyJoin(i),
                   MsGetChrStatDeath(i), MsGetChrStatStone(i), g_SaveData.loveParams[i]);
        }
#endif
        if (MsGetRamChrFemale(i) != 0 && MsGetSavePlyJoin(i) != 0 &&
            MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
            (btl.underwater == 0 || i == 6)) {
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
void func_001E4F50(int id) {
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

u8 *MsGetBattleList(int mode, int *out) {
    int count = 0;
    int total;
    int i;
    int j;
    u8 id;
    u8 *res = g_BtlBattleList;

    switch (mode) {
    case 5:
        for (i = 0; i < 0x12; i++) {
            if (MsGetChr(i)->inUse != 0 && MsGetRamChrSummon(i) != 0) {
                res[count++] = i;
            }
        }
        break;
    case 8:
        for (i = 0; i < 0x12; i++) {
            if (MsGetChr(i)->inUse != 0) {
                res[count++] = i;
            }
        }
        break;
    case 9:
    case 16:
        for (i = 0; i < 7; i++) {
            BtlChr *c;
            id = g_BtlParty[i];
            c = MsGetChr(id);
            if (id != 0xFF && c->inUse != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                res[count++] = id;
            }
        }
        for (i = 0; i < 0x12; i++) {
            BtlChr *c = MsGetChr(i);
            if ((c->inUse != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) || btl.exchangedForSummonId == i) {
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
        if (mode == 9) {
            break;
        }
    case 11:
        for (i = 0; i < 8; i++) {
            BtlChr *c = MsGetMon(i);
            if (c->inUse != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0) {
                res[count++] = i + 0x14;
            }
        }
        break;
    case 19:
        for (i = 0; i < 8; i++) {
            BtlChr *c = MsGetMon(i);
            if (c->chrNum != 0xFFFF && c->cursorOn != 0) {
                res[count++] = i + 0x14;
            }
        }
        break;
    case 10:
        for (i = 0; i < 0x11; i++) {
            BtlChr *c;
            id = btl.reserves[i];
            c = MsGetChr(id);
            if (id != 0xFF && c->inUse != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0 && btl.exchangedForSummonId != i) {
                res[count++] = id;
            }
        }
        for (i = 0; i < 8; i++) {
            BtlChr *c = MsGetChr(i);
            if (c->inUse != 0 && c->condition.bytes.escaped == 0 && (c->participation.packed & BATTLE_ACTIVE_OR_SCRIPT_MASK) != 0 && btl.exchangedForSummonId != i) {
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
    for (total = count; count < 0x1F; count++) {
        res[count] = 0xFF;
    }
    if (out != 0) {
        *out = total;
    }
    return res;
}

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
        for (i = 0; i < 7; i++) {
            u8 chr_id = g_BtlParty[i];
            if (chr_id != 0xFF && ((mask >> chr_id) & 1)) {
                res[count] = chr_id;
                seen |= 1 << chr_id;
                count++;
            }
        }
        for (i = 0; i < 0x1F; i++) {
            if ((mask >> i) & 1) {
                if (!((seen >> i) & 1)) {
                    res[count] = i;
                    count++;
                }
            }
        }
        for (total = count; count < 0x1F; count++) {
            res[count] = 0xFF;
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
        if (parent != 0xFF) {
            mask = MsGetChrLinkSet(parent, mask);
        }
        if (c->linkCount != 0) {
            int i;
            for (i = 0; i < 31; i++) {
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
    int sp0 = 0;

    if (MsBtlChrNumCheck(id) != 0) {
        u8 *list = MsGetTargetList(id, &sp0);
        int mask1 = 0;
        BtlChr *c = MsGetChr(id);
        int i;
        int mask2;

        res = c->linkedTargets;
        mask2 = 0;
        for (i = 0; i < 0x1F; i++) {
            id = list[i];
            if (id != 0xFF) {
                mask1 |= 1 << id;
                mask2 = MsGetChrLinkSet(id, mask2);
            }
            res[i] = id;
        }
        for (i = 0; i < 0x1F; i++) {
            if (!((mask1 >> i) & 1)) {
                if ((mask2 >> i) & 1) {
                    res[sp0] = i;
                    sp0++;
                }
            }
        }
    }
    if (out != 0) {
        *out = sp0;
    }
    return res;
}

int MsGetDamageInfo(int a, int b, int *x, int *y, int *z);
extern char g_MsTargetListOverErrMsg[];

u8 *MsGetTargetRandomList(int characterId, int *out, int shuffle) {
    u8 id = (u8)characterId;
    u8 *res = 0;
    int count = 0;
    int sp0;

    if (MsBtlChrNumCheck(id) != 0) {
        int i;
        u8 *list;

        res = MsGetChr(id)->hitTargets;
        list = MsGetTargetList(id, &sp0);
        for (i = 0; i < sp0; i++) {
            u8 target = list[i];
            int j;
            int n = MsGetDamageInfo(id, target, 0, 0, 0);

            for (j = 0; j < n; j++) {
                if (count < 0x40) {
                    res[count] = target;
                    count++;
                } else {
                    MsBattleError(g_MsTargetListOverErrMsg);
                }
            }
        }
        if (shuffle != 0) {
            for (i = 0; i < count; i++) {
                int idx1 = brnd(0x10) % count;
                int off = count >= 3 ? brnd(0x10) % (count - 2) : 0;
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

u8 *MsGetTargetRandomList2(int arg, int *out)
{
    u8 id = arg;
    u8 *r = 0;

    if (MsBtlChrNumCheck(id)) {
        r = MsGetChr(id)->hitTargets;
    }
    if (out != 0) {
        *out = g_BtlRandomTargetCount;
    }
    return r;
}

float MsLineSideDist(int mode, float *a, float *b, float *c);

u8 *MsGetTargetSortList(int chr_id, int *out_cnt, int mode) {
    u8 id = chr_id;
    float v0[4];
    float v1[4];
    float v2[4];
    int cnt = 0;
    u8 *list = 0;
    BtlChr *chr;
    int i, j;

    if (MsBtlChrNumCheck(id) != 0) {
        list = MsGetTargetList(id, &cnt);
        MsGetChrInfo(1, MsGetChrBit(id, -14, 0, 1), 0, v0);
        MsGetChrInfo(1, MsGetChrBit(id, -15, 0, 1), 0, v1);
        for (i = 0; i < cnt; i++) {
            u8 t = list[i];
            chr = MsGetChr(t);
            MsGetChrPos(t, v2);
            chr->selectionScore = MsLineSideDist(mode, v1, v0, v2);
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

float MsLineSideDist(int mode, float *a, float *b, float *c) {
    float dx, dz, d, len;

    if (mode != 0) {
        dz = a[2] - b[2];
        dx = b[0] - a[0];
    } else {
        dz = a[0] - b[0];
        dx = a[2] - b[2];
    }
    d = -dx * a[0] + dz * a[2];
    len = sqrtf(dz * dz + dx * dx);
    if (dpcmp(fptodp(len), 0) != 0) {
        return (dx * c[0] - dz * c[2] + d) / len;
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

int MsCheckSummon(int id, BtlChr *c, int a, BattleCommand *e) {
    int ret = -1;

    if (a == 0) {
        int actionIndex = e->actionIndex;
        int i;
        u16 ev;
        switch (id) {
        case 14:
            for (i = 0; i < 2; i++) {
                ev = e->actions[actionIndex].commandIds[i];
                switch (ev) {
                case 0x3123:
                    c->fAB4 = 1;
                    ret = 0;
                    MsActionRequest(id, 0xFF, 9, 1, a, e);
                    break;
                case 0x3057:
                    ret = 0;
                    MsActionRequest(id, 0xFF, 0xA, 1, 2, 0);
                    break;
                }
                if (ret == 0) {
                    break;
                }
            }
            break;
        case 15:
        case 16:
        case 17:
            for (i = 0; i < 2; i++) {
                int act = 0;
                ev = e->actions[actionIndex].commandIds[i];
                switch (ev) {
                case 0x3124:
                    act = 0xD;
                    break;
                case 0x3125:
                    act = 0xE;
                    break;
                case 0x3126:
                    act = 0xF;
                    break;
                case 0x3127:
                    act = 0x10;
                    break;
                case 0x3128:
                    act = 0x11;
                    break;
                case 0x3129:
                    act = 0x12;
                    break;
                case 0x312A:
                    act = 0x13;
                    break;
                case 0x312B:
                    act = 0x14;
                    break;
                }
                if (act != 0) {
                    c->fAB4 = 1;
                    ret = 0;
                    MsActionRequest(id, 0xFF, act, 1, a, e);
                    break;
                }
            }
            break;
        }
    }
    return ret;
}

int MsDeathYoujinbou(int a) {
    int r = -1;
    if (a == 0xE) {
        r = MsActionRequest(0xE, 0xFF, 0xB, 1, 2, 0);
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
            if (MsDeathEffectStart(i, 7)) {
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

void MsStoneMove(int a, BtlChr *c)
{
    btl.effects.bytes.stoneMoves++;
    MsSetMotion(a, 0x4F, 1, 0, 1, 0, 0);
}

int MsGetNativePollResult(int *p)
{
    if (*p != 0) {
        return ATEL_POLL_DONE;
    }
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

/* OPM keeps the script print commands but omits the battle trace. */
#if !defined(FFX_BTL_LEGACY) || defined(FFX_TARGET_SEP28)
#define BTL_NATIVE_TRACE
#endif

void Native_7002_btlExe(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
#ifdef BTL_NATIVE_TRACE
    printf(g_MsBtlExeDebugFmt, y, x);
#endif
    MsBattleLabelExe(y, 1, x);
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
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);

    return Enc_SetGroupWeight(b, a);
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

    if (id != 0xFF) {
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

    if (id != 0xFF) {
        MsGetChr(id)->enMapId = flag;
    }
    return 0;
}

int Native_7055_btlSetBodyHit(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        msSetChrBodyHit(MsGetChr(id), 0, flag);
    }
    return 0;
}

int Native_7029_btlSetFlying(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->flying = flag;
    }
    return 0;
}

int Native_700a_btlSetHeight(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        c->heightMode = v;
        c->battleHeightOffset = f;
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
    if (id != 0xFF) {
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

int Native_703c_btlOff(Actor *a, int *out, ScriptCtx *ctx) {
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    if (btl.cameraState == 0) {
        btl.cameraState = 2;
        if (MsAtelRequestSystem(x, 2, a, &v) < 0) {
            btl.cameraState = 0;
        }
    }
    *out = v;
#ifdef BTL_NATIVE_TRACE
    return printf(g_MsBtlOffInitFmt, v, btl.cameraState);
#else
    return v;
#endif
}

int Native_703c_btlOff_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
}

int Native_7097_btlOff2(Actor *a, int *out, ScriptCtx *ctx) {
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    if (btl.cameraState == 0) {
        btl.cameraState = 1;
        if (MsAtelRequestSystem(x, 2, a, &v) < 0) {
            btl.cameraState = 0;
        }
    }
    *out = v;
#ifdef BTL_NATIVE_TRACE
    return printf(g_MsBtlOff2InitFmt, v, btl.cameraState);
#else
    return v;
#endif
}

int Native_7097_btlOff2_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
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
        btl.effects.bytes.effectId = 0xDE;
#ifdef BTL_NATIVE_TRACE
        if (btl.debugTrace != 0) {
            printf(g_MsWaitIdleCountsFmt, btl.turnEndActor, btl.pauseCount, btl.effectOverlayBusy, btl.commandQueue.count);
        }
#endif
    } else {
        for (i = 0; i < 0x1F; i++) {
            BtlChr *c = MsGetChr(i);
            int hit = 0;

            if (c->participation.bytes.active != 0 && (c->adjustPos != 0 || c->motionPlaying != 0 || c->effectState != 0)) {
                btl.effects.bytes.actorId = i;
                btl.effects.bytes.effectId = 0xDF;
#ifdef BTL_NATIVE_TRACE
                if (btl.debugTrace != 0) {
                    printf(g_MsWaitIdleChrMotionFmt, i, c->adjustPos, c->motionPlaying, c->effectState);
                }
#endif
                hit = 1;
            } else if (c->inUse != 0 && (c->dying != 0 || c->actionState != 0)) {
                btl.effects.bytes.actorId = i;
                btl.effects.bytes.effectId = 0xDD;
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

int Native_703f_camReq(Actor *a, int *out, ScriptCtx *ctx) {
    int r;
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx) - 1;
    if (y < 0) {
        y = 0;
    }
#ifdef BTL_NATIVE_TRACE
    if (g_BtlDebugTrace != 0) {
        printf(g_MsScriptCallFmt, x);
    }
#endif
    r = MsAtelRequestCamera(y, 0xFF, x, 0xFFFF, 1, 2, a, &v);
    *out = v;
    return r;
}

int Native_703f_camReq_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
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

s32 Native_7042_btlMes(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    BattleTextOffset *temp_16;
    s32 temp_17;
    s32 temp_18;
    s32 temp_19;
    s32 temp_20;
    s32 temp_21;

    temp_21 = AtelPopStackInteger(arg0, arg2);
    temp_20 = AtelPopStackInteger(arg0, arg2);
    temp_19 = AtelPopStackInteger(arg0, arg2);
    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_17 = MS_MESSAGE_WINDOW(AtelPopStackInteger(arg0, arg2));
    temp_16 = btl.sceneBanks[1].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = temp_18;
#endif
    if (temp_16 != 0) {
        TODrawAMES(temp_17, (u8 *)temp_16 + temp_16[temp_18 * 2 + MsGetSaveConfigHiragana()].offset, temp_19, temp_20, temp_21);
    }
    return 0;
}

#ifdef FFX_BTL_EARLY
#define MS_BATTLE_MESSAGES_ENABLED() 1
#else
#define MS_BATTLE_MESSAGES_ENABLED() (MsGetBattleMessageFlag() != 0)
#endif

#ifndef FFX_TARGET_JP
s32 Native_711f_BtlMsgDrawAmes(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    BattleTextOffset *temp_16;
    s32 temp_17;
    s32 temp_18;
    s32 temp_19;
    s32 temp_20;
    s32 temp_21;

    temp_21 = AtelPopStackInteger(arg0, arg2);
    temp_20 = AtelPopStackInteger(arg0, arg2);
    temp_19 = AtelPopStackInteger(arg0, arg2);
    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_17 = MS_MESSAGE_WINDOW(AtelPopStackInteger(arg0, arg2));
    temp_16 = btl.sceneBanks[0].messages;
#ifndef FFX_BTL_LEGACY
    btl.lastMessage = temp_18;
#endif
    if (temp_16 != 0 && MS_BATTLE_MESSAGES_ENABLED()) {
        TODrawAMES(temp_17, (u8 *)temp_16 + temp_16[temp_18 * 2 + MsGetSaveConfigHiragana()].offset, temp_19, temp_20, temp_21);
    }
    return 0;
}
#endif

int Native_7072_btlmes2(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;

#ifndef FFX_BTL_LEGACY
    g->lastMessage = x;
#endif
    p = g->sceneBanks[1].messages;
    if (p != 0) {
        TODrawAMES_EVJIMAKU(y, (u8 *)p + p[x * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

#ifndef FFX_TARGET_JP
int Native_7120_BtlMsgShow(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);

    MS_MESSAGE_WINDOW(b);
#ifdef FFX_BTL_EARLY
    return MsSystemMessageOpen(a);
#else
    MsSystemMessageOpen(a);
    return 0;
#endif
}
#endif

int Native_70b7_btlmesa(Actor *a, AtelOpState *unused, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;

#ifndef FFX_BTL_LEGACY
    g->lastMessage = x;
#endif
    p = g->sceneBanks[1].messages;
    if (p != 0) {
        TODrawAMES_EVJIMAKU_ALBHED(y, (u8 *)p + p[x * 2 + MsGetSaveConfigHiragana()].offset);
    }
    return 0;
}

#ifndef FFX_TARGET_JP
int Native_7121_BtlMsgDrawAlbhed(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = MS_MESSAGE_WINDOW(AtelPopStackInteger(a, ctx));
    GameState *g = &btl;
    BattleTextOffset *p;
#ifndef FFX_BTL_LEGACY
    g->lastMessage = x;
#endif
    p = g->sceneBanks[0].messages;
    if (p != 0 && MS_BATTLE_MESSAGES_ENABLED()) {
        TODrawAMES_EVJIMAKU_ALBHED(y, (u8 *)p + p[x * 2 + MsGetSaveConfigHiragana()].offset);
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

    if (id != 0xFF) {
        c = MsGetChr(id);
        c->weaponFadeFrames = 8;
        MsResetWeaponEffectAttribute(id, c);
        MsWeaponSetTransparent(id, c->weaponReadSlot, c->weaponFadeFrames);
    }
    return 0;
}

int Native_7079_btlResetWeapon(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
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
    int msg = 0x30E2;
    if (sum < 0x20) {
        msg = 0x30DE;
    } else if (sum < 0x30) {
        msg = 0x30DF;
    } else if (sum < 0x3F) {
        msg = 0x30E0;
    } else if (sum <= 0x4F) {
        msg = 0x30E1;
    }
#ifdef BTL_NATIVE_TRACE
    printf(g_MsSetCommandFmt, msg, y, x);
#endif
    return msg;
}

int Native_70eb_btlGetYoujinboRandom(void) {
    return brnd(0x11);
}

int Native_70e3_btlGetEffectMemory(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int size = AtelPopStackInteger(a, ctx);
    GameState *g = &btl;
    if (g->effectMemory == 0) {
        g->effectMemorySize = size;
        Sg_MemSetAlign(0x40);
        g->effectMemory = user_malloc(size, 5, g_MsScriptAllocMemLabel, -1);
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
        id = 0xFF;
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

    if (id != 0xFF) {
        MsGetChr(id)->fAB2 = 0;
    }
    return 0;
}

int Native_7012_btlTerminateEffect(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        c->fF5 = 0;
        switch (c->effectState) {
        case 2:
            c->effectState = 3;
            break;
        case 9:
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

    if (id != 0xFF && c->motionDisabled == 0) {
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
