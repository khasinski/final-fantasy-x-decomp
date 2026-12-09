/* tu_213 0x1e4cd0-0x1e7af0: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/g3.h"
#include "ffx/q4.h"
#define func_001E5538 _hdr_func_001E5538
#define MsGetTargetList _hdr_MsGetTargetList
#define MsGetDamageInfo _hdr_MsGetDamageInfo
#include "ffx/r3.h"
#include "ffx/u2.h"
#undef MsGetDamageInfo
#undef MsGetTargetList
#undef func_001E5538
#include "ffx/v3.h"
#include "ffx/s3.h"

void MsEffectChrMotionOut(u8 id)
{
    BtlChr *c = MsGetChr(id);

    if (c->fABF == 0) {
        D_00319430 = 1;
        c->fABF = 1;
        c->fF6 = 0;
        c->f1BC.b += 3;
        c->f1C9.b = c->f1BC.b;
        MsSetMotion(id, 0x12, 1, 0, 1, 0, 0);
    }
}

void MsEffectChrMotionIn(u8 id)
{
    float pos[4];
    BtlChr *c = MsGetChr(id);

    if (c->fABF != 0) {
        c->fABF = 0;
        c->f1BC.b -= 3;
        c->f1C9.b = c->f1BC.b;
        c->fB0 = 0xFF;
        c->fDC = 1;
        MsSetChrMoveFlag(id, 0);
        MsGetChrEscapePos(id, (int)pos);
        MsSetChrPosReset(id, pos);
        MsStatusEffectCheck(id);
        MsSetWeaponEffectAttribute(id, c);
        MsSetMotion(id, 0x32, 1, 0, 1, 0, 0);
    }
}

int func_001E4E08(u8 id) {
    return MsGetChr(id)->fF2 != 0;
}

int func_001E4E30(void) {
    int best_id = -1;
    int best_val = -1;
    int i;
    for (i = 0; i < 7; i++) {
        if (MsGetRamChrFemale(i) != 0 && MsGetSavePlyJoin(i) != 0 &&
            MsGetChrStatDeath(i) == 0 && MsGetChrStatStone(i) == 0 &&
            (D_003172F0.f20FE == 0 || i == 6)) {
            int val = D_003194D0.w2C[i];
            if (best_val < val) {
                best_val = val;
                best_id = i;
            }
        }
    }
    return best_id;
}

int func_001E4F20(int *out)
{
    if (out != 0) {
        *out = D_003172F0.ent[0].w4;
    }
    return D_003172F0.ent[0].handle;
}

int func_001E4F40(void)
{
    return D_003188B0;
}

void func_001E4F50(void) {
}

extern u8 D_00319296[];

u8 *MsGetBattleList(int mode, int *out) {
    int count = 0;
    int total;
    int i;
    int j;
    u8 id;
    u8 *res = D_00319296;

    switch (mode) {
    case 5:
        for (i = 0; i < 0x12; i++) {
            if (MsGetChr(i)->f10 != 0 && MsGetRamChrSummon(i) != 0) {
                res[count++] = i;
            }
        }
        break;
    case 8:
        for (i = 0; i < 0x12; i++) {
            if (MsGetChr(i)->f10 != 0) {
                res[count++] = i;
            }
        }
        break;
    case 9:
    case 16:
        for (i = 0; i < 7; i++) {
            BtlChr *c;
            id = D_003192B5[i];
            c = MsGetChr(id);
            if (id != 0xFF && c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0) {
                res[count++] = id;
            }
        }
        for (i = 0; i < 0x12; i++) {
            BtlChr *c = MsGetChr(i);
            if ((c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0) || D_003172F0.f2119 == i) {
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
            if (c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0) {
                res[count++] = i + 0x14;
            }
        }
        break;
    case 19:
        for (i = 0; i < 8; i++) {
            BtlChr *c = MsGetMon(i);
            if (c->fE != 0xFFFF && c->fA99 != 0) {
                res[count++] = i + 0x14;
            }
        }
        break;
    case 10:
        for (i = 0; i < 0x11; i++) {
            BtlChr *c;
            id = ((struct { u8 pad[0x1FD3]; u8 f1FD3[17]; } *)&D_003172F0)->f1FD3[i];
            c = MsGetChr(id);
            if (id != 0xFF && c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0 && D_003172F0.f2119 != i) {
                res[count++] = id;
            }
        }
        for (i = 0; i < 8; i++) {
            BtlChr *c = MsGetChr(i);
            if (c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0 && D_003172F0.f2119 != i) {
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
        GsEnt48 *cmd = MsGetChrCommand2(id);
        int mask;
        int seen;
        int i;

        res = c->fA00;
        if (cmd != 0) {
            mask = cmd->f8[cmd->f2].targets;
        } else {
            mask = c->fA80;
        }
        seen = 0;
        for (i = 0; i < 7; i++) {
            u8 chr_id = D_003192B5[i];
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

int func_001E5538(int id, int mask) {
    if (!((mask >> id) & 1)) {
        BtlChr *c = MsGetChr(id);
        int parent = c->fFF;
        mask |= 1 << id;
        if (parent != 0xFF) {
            mask = func_001E5538(parent, mask);
        }
        if (c->f100 != 0) {
            int i;
            for (i = 0; i < 31; i++) {
                parent = MsGetChr(i)->fFF;
                if (parent == id) {
                    mask = func_001E5538(i, mask);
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

        res = c->fA20;
        mask2 = 0;
        for (i = 0; i < 0x1F; i++) {
            id = list[i];
            if (id != 0xFF) {
                mask1 |= 1 << id;
                mask2 = func_001E5538(id, mask2);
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
extern char D_0056F9F0[];

u8 *MsGetTargetRandomList(int characterId, int *out, int shuffle) {
    u8 id = (u8)characterId;
    u8 *res = 0;
    int count = 0;
    int sp0;

    if (MsBtlChrNumCheck(id) != 0) {
        int i;
        u8 *list;

        res = MsGetChr(id)->fA40;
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
                    MsBattleError(D_0056F9F0);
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

u8 *func_001E58F8(u8 id, int *out)
{
    u8 *r = 0;

    if (MsBtlChrNumCheck(id)) {
        r = MsGetChr(id)->fA40;
    }
    if (out != 0) {
        *out = D_0031942E;
    }
    return r;
}

float func_001E5B70(int mode, float *a, float *b, float *c);

u8 *MsGetTargetSortList(u8 id, int *out_cnt, int mode) {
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
            func_001B6790(t, v2);
            *(float *)chr->padC28 = func_001E5B70(mode, v1, v0, v2);
        }
        for (i = 0; i < cnt - 1; i++) {
            int best = -1;
            float best_v = 0.0f;
            for (j = i; j < cnt; j++) {
                chr = MsGetChr(list[j]);
                if (best < 0 || *(float *)chr->padC28 < best_v) {
                    best_v = *(float *)chr->padC28;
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
s32 _E5B70_func_002EC198(s64, s64) __asm__("func_002EC198");
s64 _E5B70_func_002ED038(float) __asm__("func_002ED038");

float func_001E5B70(int mode, float *a, float *b, float *c) {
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
    if (_E5B70_func_002EC198(_E5B70_func_002ED038(len), 0) != 0) {
        return (dx * c[0] - dz * c[2] + d) / len;
    }
    return 0.0f;
}

int MsGetYoujinbouCom(void)
{
    return D_0031D274;
}

void MsAddYoujinbouCom(int delta)
{
    D_003194D0.f3DA4 = MsCheckRange(D_003194D0.f3DA4 + delta, 0, 0xFF);
}

int func_001E5CC0(void)
{
    return D_0031D278;
}

void func_001E5CD0(int v)
{
    D_0031D278 = v;
}

int MsGetSummonEnergy(int id) {
    return MsGetChr(id)->f3A1;
}

int MsCheckSummon(int id, BtlChr *c, int a, EvList *e) {
    int ret = -1;

    if (a == 0) {
        int page = e->page;
        int i;
        u16 ev;
        switch (id) {
        case 14:
            for (i = 0; i < 2; i++) {
                ev = e->ev[page][i];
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
                ev = e->ev[page][i];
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
    D_003172F0.f213A = 0;
    D_003172F0.f213B = 0;
    D_003172F0.f213C = 0;
    D_003172F0.f203C = 0;
    D_003172F0.f213D = 0;
}

int MsStoneRegist(int id) {
    int r = 1;
    int i;
    for (i = 0; i < D_003172F0.f213B; i++) {
        if (D_003172F0.f2080[i] == id) {
            r = 0;
            break;
        }
    }
    if ((D_003172F0.f203C >> id) & 1) {
        r = 0;
    }
    if (r != 0 && D_003172F0.f213B < 0x1F) {
        D_003172F0.f2080[D_003172F0.f213B] = id;
        D_003172F0.f213B++;
    }
    return r;
}

int func_001E5FF8(void) {
    GameState *g;
    int r = 0;
    int i;
    int k;

    if (D_003172F0.f213B > 0 && D_003172F0.f213A != 0) {
        r = 1;
        while (D_003172F0.f213C < 3) {
            i = D_003172F0.f2080[0];
            D_003172F0.f203C |= 1 << i;
            D_003172F0.f213B--;
            g = &D_003172F0; /* DEBT(FAKE): alias only steers the base register of the loop tests */
            for (k = 0; k < D_003172F0.f213B; k++) {
                D_003172F0.f2080[k] = D_003172F0.f2080[k + 1];
            }
            if (MsDeathEffectStart(i, 7)) {
                D_003172F0.f213C++;
            }
            if (g->f213B <= 0) {
                break;
            }
        }
    }
    return r;
}

int MsStoneEffectCheck(void)
{
    return D_003172F0.f213B + D_003172F0.f213C;
}

void MsStoneMove(int a, BtlChr *c)
{
    D_003172F0.f213D++;
    MsSetMotion(a, 0x4F, 1, 0, 1, 0, 0);
}

int func_001E6148(int *p)
{
    if (*p != 0) {
        return 1;
    }
    return 5;
}

void func_001E6160(Actor *a, void *u, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    func_002EF240(D_0056FA20, y, x);
    MsBattleLabelExe(y, 1, x);
}

int func_001E61D0(void) {
    return 1;
}

int func_001E61D8(Actor *ctx, void *unused, ScriptCtx *arg)
{
    func_001AEA68(AtelPopStackInteger(ctx, arg));
    return 0;
}

int func_001E6200(Actor *ctx, void *unused, ScriptCtx *arg)
{
    return func_001AEAB0(AtelPopStackInteger(ctx, arg));
}

int func_001E6228(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);

    return func_001AEAE8(b, a);
}

int func_001E6280(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    D_0031880D = v & 1;
    return 0;
}

int func_001E62B0(Actor *a, void *u, ScriptCtx *c) {
    D_00318804 = AtelPopStackFloat(a, c);
    return 0;
}

int func_001E62D8(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *func_00144158(ctx);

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

int func_001E6350(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *func_00144158(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->f32 = flag;
    }
    return 0;
}

int func_001E63B0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *func_00144158(ctx);

    if (id != 0xFF) {
        msSetChrBodyHit(MsGetChr(id), 0, flag);
    }
    return 0;
}

int func_001E6418(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int flag = AtelPopStackInteger(ctx, arg) & 1;
    u8 id = *func_00144158(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->f1C5 = flag;
    }
    return 0;
}

int func_001E6478(Actor *a, int unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int v = AtelPopStackInteger(a, ctx);
    int id = *func_00144158(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        c->f1CC = v;
        c->f1F8 = f;
        MsSetChrHeight(id);
    }
    return 0;
}

int func_001E6500(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    D_0031731C = v & 1;
    return 0;
}

int func_001E6530(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    D_003193FE = v & 1;
    return 0;
}

int func_001E6560(void)
{
    return D_003192F8;
}

s8 func_001E6570(void)
{
    return D_003193EE;
}

int func_001E6580(Actor *a, void *u, ScriptCtx *ctx) {
    u8 id = *func_00144158(a);
    int v = AtelPopStackInteger(a, ctx);
    func_002EF240(D_0056FA38, v, v, id);
    return 0;
}

int func_001E65E8(Actor *a, void *u, ScriptCtx *ctx) {
    u8 id = *func_00144158(a);
    int v = AtelPopStackInteger(a, ctx);
    func_002EF240(D_0056FA58, v, v, id);
    return 0;
}

int func_001E6650(Actor *a, void *u, ScriptCtx *ctx) {
    u8 id = *func_00144158(a);
    float f = AtelPopStackFloat(a, ctx);
    func_002EF240(D_0056FA78, f, id);
    return 0;
}

int func_001E66C0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_003193FC = AtelPopStackInteger(ctx, arg);
    return 0;
}

s8 func_001E66E8(void)
{
    return D_003193FC;
}

int func_001E66F8(void)
{
    return func_001AF358();
}

int func_001E6718(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int r = 0;
    int v = AtelPopStackInteger(ctx, arg);

    if (D_003172F0.f10 != 0) {
        if (D_003172F0.p120 != 0) {
            if (*D_003172F0.p120 == v >> 16) {
                r = 1;
            }
        }
    }
    return r;
}

extern void _ms_Ch_SetSysMotion(Chr *, int, int) __asm__("Ch_SetSysMotion");

int func_001E6778(Actor *a, void *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    u8 id = *func_00144158(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        Chr *chr;
        c->f1C8 = 0;
        MsStatusEffectClear(id);
        func_001CFDB0(id, c);
        chr = c->chr;
        if (chr != 0 && c->fA8E == 0) {
            s8 s;
            Ch_ResetMotion(chr);
            s = c->f20;
            _ms_Ch_SetSysMotion(chr, s, ms_motion_trans(c, 1));
        }
        func_001B57F0(id, 0);
        if (v != 0) {
            c->fA88 = 0;
        }
    }
    return 0;
}

int func_001E6858(Actor *a, void *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    D_003172F0.f2121 = v;
    if (D_003172F0.f10 == 1) {
        D_003172F0.f10 = 2;
    }
    return v;
}

u8 func_001E68A0(void)
{
    return D_00319411;
}

int func_001E68B0(Actor *a, int *out, ScriptCtx *ctx) {
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    if (D_003172F0.f14 == 0) {
        D_003172F0.f14 = 2;
        if (func_001B2DF0(x, 2, a, &v) < 0) {
            D_003172F0.f14 = 0;
        }
    }
    *out = v;
    return func_002EF240(D_0056FA90, v, D_003172F0.f14);
}

int func_001E6950(int a, int *b) {
    return func_001E6148(b);
}

int func_001E6970(Actor *a, int *out, ScriptCtx *ctx) {
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    if (D_003172F0.f14 == 0) {
        D_003172F0.f14 = 1;
        if (func_001B2DF0(x, 2, a, &v) < 0) {
            D_003172F0.f14 = 0;
        }
    }
    *out = v;
    return func_002EF240(D_0056FAB0, v, D_003172F0.f14);
}

int func_001E6A10(int a, int *b) {
    return func_001E6148(b);
}

int func_001E6A30(void)
{
    D_00317304 = 0;
    return 0;
}

extern char D_0056FAF0[];
extern char D_0056FB18[];
extern char D_0056FAD0[];

int func_001E6A40(void) {
    int ret = 5;
    int i;

    if (D_003172F0.f14 != 0 && D_003172F0.f15 == 1) {
        D_003172F0.f15 = 0;
    }
    if (D_003172F0.f2114 >= 0 || D_003172F0.f2100 != 0 || D_003172F0.f2108 != 0 || D_003172F0.f1511 != 0 || D_003172F0.f2074 != 0) {
        D_003172F0.f2138 = -1;
        ret = 0;
        D_003172F0.f2139 = 0xDE;
        if (D_003172F0.f3B != 0) {
            func_002EF240(D_0056FAD0, D_003172F0.f2114, D_003172F0.f2100, D_003172F0.f2108, D_003172F0.f1511);
        }
    } else {
        for (i = 0; i < 0x1F; i++) {
            BtlChr *c = MsGetChr(i);
            int hit = 0;

            if (c->fA88 != 0 && (c->f1C8 != 0 || c->fF2 != 0 || c->fABB != 0)) {
                D_003172F0.f2139 = 0xDF;
                D_003172F0.f2138 = i;
                if (D_003172F0.f3B != 0) {
                    func_002EF240(D_0056FAF0, i, c->f1C8, c->fF2, c->fABB);
                }
                hit = 1;
            } else if (c->f10 != 0 && (c->fF6 != 0 || c->fAB0 != 0)) {
                D_003172F0.f2139 = 0xDD;
                D_003172F0.f2138 = i;
                if (D_003172F0.f3B != 0) {
                    func_002EF240(D_0056FB18, i, c->fF6, c->fAB0);
                }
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

int func_001E6C08(void)
{
    if (D_00318A42 == 1) {
        return 5;
    }
    return 0;
}

int func_001E6C20(Actor *a, int *out, ScriptCtx *ctx) {
    int r;
    int v = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx) - 1;
    if (y < 0) {
        y = 0;
    }
    if (D_0031732B != 0) {
        func_002EF240(D_0056FB38, x);
    }
    r = MsAtelRequestCamera(y, 0xFF, x, 0xFFFF, 1, 2, a, &v);
    *out = v;
    return r;
}

int func_001E6CD8(int a, int *b) {
    return func_001E6148(b);
}

int func_001E6CF8(int v) {
    if (v < 0) {
        v = 0;
    }
    if (v >= 7) {
        v = 6;
    }
    return v;
}

s32 func_001E6D18(Actor *arg0, s32 arg1, ScriptCtx *arg2) {
    s32 temp_16;
    s32 temp_17;
    s32 temp_18;
    s32 temp_19;
    s32 temp_20;
    s32 temp_21;

    temp_21 = AtelPopStackInteger(arg0, arg2);
    temp_20 = AtelPopStackInteger(arg0, arg2);
    temp_19 = AtelPopStackInteger(arg0, arg2);
    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_17 = func_001E6CF8(AtelPopStackInteger(arg0, arg2));
    temp_16 = D_003172F0.h32[1].w14;
    D_003172F0.f1980 = temp_18;
    if (temp_16 != 0) {
        func_00217610(temp_17, temp_16 + *(u16 *)((((temp_18 * 2) + MsGetSaveConfigHiragana()) * 4) + temp_16), temp_19, temp_20, temp_21);
    }
    return 0;
}

s32 func_001E6E08(Actor *arg0, s32 arg1, ScriptCtx *arg2) {
    s32 temp_16;
    s32 temp_17;
    s32 temp_18;
    s32 temp_19;
    s32 temp_20;
    s32 temp_21;

    temp_21 = AtelPopStackInteger(arg0, arg2);
    temp_20 = AtelPopStackInteger(arg0, arg2);
    temp_19 = AtelPopStackInteger(arg0, arg2);
    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_17 = func_001E6CF8(AtelPopStackInteger(arg0, arg2));
    temp_16 = D_003172F0.h32[0].w14;
    D_003172F0.f1980 = temp_18;
    if (temp_16 != 0) {
        if (func_001BD320() != 0) {
            func_00217610(temp_17, temp_16 + *(u16 *)((((temp_18 * 2) + MsGetSaveConfigHiragana()) * 4) + temp_16), temp_19, temp_20, temp_21);
        }
    }
    return 0;
}

extern void _ms_Ch_SetSysMotion(Chr *, int, int) __asm__("Ch_SetSysMotion");
extern void _ms_func_002176B0(int, u8 *) __asm__("func_002176B0");
extern void _ms_func_002177B0(int, u8 *) __asm__("func_002177B0");

int func_001E6F08(Actor *a, void *unused, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = func_001E6CF8(AtelPopStackInteger(a, ctx));
    GameState *g = &D_003172F0;
    u8 *p;

    g->f1980 = x;
    p = (u8 *)g->h32[1].w14; /* DEBT(TYPE): text table pointer kept as int */
    if (p != 0) {
        _ms_func_002176B0(y, p + ((V3TxtOfs *)p)[x * 2 + MsGetSaveConfigHiragana()].ofs);
    }
    return 0;
}

int func_001E6FA0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);

    func_001E6CF8(b);
    MsSystemMessageOpen(a);
    return 0;
}

int func_001E7000(Actor *a, void *unused, ScriptCtx *ctx)
{
    int x = AtelPopStackInteger(a, ctx);
    int y = func_001E6CF8(AtelPopStackInteger(a, ctx));
    GameState *g = &D_003172F0;
    u8 *p;

    g->f1980 = x;
    p = (u8 *)g->h32[1].w14; /* DEBT(TYPE): text table pointer kept as int */
    if (p != 0) {
        _ms_func_002177B0(y, p + ((V3TxtOfs *)p)[x * 2 + MsGetSaveConfigHiragana()].ofs);
    }
    return 0;
}

int func_001E7098(Actor *a, void *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = func_001E6CF8(AtelPopStackInteger(a, ctx));
    GameState *g = &D_003172F0;
    u8 *p;
    g->f1980 = x;
    p = (u8 *)g->h32[0].w14; /* DEBT(TYPE): text table pointer kept as int */
    if (p != 0 && func_001BD320() != 0) {
        _ms_func_002177B0(y, p + ((V3TxtOfs *)p)[x * 2 + MsGetSaveConfigHiragana()].ofs);
    }
    return 0;
}

int func_001E7140(Actor *ctx, int *out, ScriptCtx *arg)
{
    return *out = func_001E6CF8(AtelPopStackInteger(ctx, arg));
}

int func_001E7178(Actor *ctx, int *p)
{
    int id = *p;
    int r = 5;

    if (TOGetMessageStatus(id) != 0) {
        if (func_00207EE0(id) == 0) {
            r = 0;
        } else {
            TOCloseMessageWindow(id);
        }
    }
    return r;
}

int func_001E71D8(Actor *ctx, int *out, ScriptCtx *arg)
{
    return *out = func_001E6CF8(AtelPopStackInteger(ctx, arg));
}

int func_001E7210(int unused, int *p) {
    int h = *p;
    int r = 5;
    int v = TOGetMessageStatus(h);
    if (v != 0) {
        if (func_00207EE0(h) == 1 || (SndGetStreamState() == 0 && v == 3)) {
            TOCloseMessageWindow(h);
        } else {
            r = 0;
        }
    }
    return r;
}

int func_001E72A0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    TOCloseMessageWindow(func_001E6CF8(AtelPopStackInteger(ctx, arg)));
    return 0;
}

int func_001E72D0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    func_001D9F58(AtelPopStackInteger(ctx, arg));
    return 0;
}

int func_001E72F8(void) {
    func_002156C0(1);
    return 0;
}

int func_001E7318(void) {
    func_002156C0(0);
    return 0;
}

int func_001E7338(Actor *ctx)
{
    u8 id = *func_00144158(ctx);
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        c->fC25 = 8;
        func_001CFDB0(id, c);
        func_001E0BF0(id, c->fC24, c->fC25);
    }
    return 0;
}

int func_001E73A8(Actor *a) {
    u8 id = *func_00144158(a);
    if (id != 0xFF) {
        BtlChr *c;
        func_002EF240(D_0056FB50, id);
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

void func_001E7438(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    D_003193ED = v & 3;
}

int func_001E7460(Actor *a, void *u, ScriptCtx *c) {
    s8 old = D_003172F0.f212C;
    D_003172F0.f212C = AtelPopStackInteger(a, c) & 1;
    return old;
}

void func_001E74A8(Actor *ctx, int *out, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    *out = v;
    MsRegMotionRead(v);
}

int func_001E74D8(void) {
    return D_003193EF != 0 ? 5 : 0;
}

int func_001E74F0(void) {
    MsRegMotionDispose();
    return 0;
}

typedef struct {
    float f0[4];
    u8 pad10[0x212D - 0x10];
    u8 f212D;
} GameState7510;
extern GameState7510 _gs_7510 __asm__("D_003172F0");
extern char D_0056FB68[];

int func_001E7510(Actor *a, void *unused, ScriptCtx *ctx) {
    _gs_7510.f0[3] = 1.0f;
    _gs_7510.f0[2] = AtelPopStackFloat(a, ctx);
    _gs_7510.f0[1] = AtelPopStackFloat(a, ctx);
    _gs_7510.f0[0] = AtelPopStackFloat(a, ctx);
    _gs_7510.f212D = 1;
    func_002EF240(D_0056FB68, _gs_7510.f0[0], _gs_7510.f0[1], _gs_7510.f0[2]);
    return 0;
}

void func_001E75D8(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_0031941F = AtelPopStackInteger(ctx, arg);
}

void func_001E7600(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_00319420 = AtelPopStackInteger(ctx, arg);
}

int func_001E7628(void) {
    return MsGetVoiceEventFlag();
}

int func_001E7648(void) {
    return func_001BD4B0();
}

int func_001E7668(void) {
    return MsGetGIL();
}

int func_001E7688(void) {
    return func_001E5CC0();
}

int func_001E76A8(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);

    func_001E5CD0(v);
    return v;
}

int func_001E76E0(Actor *a, void *unused, ScriptCtx *ctx) {
    int msg = 0x30E2;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int sum = y + x;
    if (sum < 0x20) {
        msg = 0x30DE;
    } else if (sum < 0x30) {
        msg = 0x30DF;
    } else if (sum < 0x3F) {
        msg = 0x30E0;
    } else if (sum <= 0x4F) {
        msg = 0x30E1;
    }
    func_002EF240(D_0056FB88, msg, y, x);
    return msg;
}

int func_001E7798(void) {
    return brnd(0x11);
}

int func_001E77B8(Actor *a, void *unused, ScriptCtx *ctx) {
    int size = AtelPopStackInteger(a, ctx);
    GameState *g = &D_003172F0;
    if (g->ent[0].handle == 0) {
        g->ent[0].w4 = size;
        func_0011C348(0x40);
        g->ent[0].handle = (s32)user_malloc(size, 5, D_0056FBA8, -1); /* DEBT(TYPE): handle/pointer kept as int */
        MsMemCheckRegist((void *)g->ent[0].handle, size); /* DEBT(TYPE): handle/pointer kept as int */
    }
    return 0;
}

s8 func_001E7838(void) {
    return D_00317325;
}

void func_001E7848(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_0031931C = AtelPopStackInteger(ctx, arg);
}

int func_001E7870(void) {
    D_00319405 = 1;
    return 0;
}

int func_001E7888(void) {
    D_00319405 = 2;
    return 0;
}

void func_001E78A0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_00319431 = AtelPopStackInteger(ctx, arg);
}

void func_001E78C8(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_00319432 = AtelPopStackInteger(ctx, arg);
}

void func_001E78F0(Actor *ctx, void *unused, ScriptCtx *arg)
{
    D_0031936E = AtelPopStackInteger(ctx, arg);
}

int func_001E7918(Actor *ctx, void *unused, ScriptCtx *arg)
{
    int id = AtelPopStackInteger(ctx, arg);
    int i;

    if (id < 0) {
        id = 0xFF;
    } else {
        MsGetChr(id)->f3E = 1;
        for (i = 0; i < 2; i++) {
            MsGetWeapon(id, i)->f3E = 1;
        }
    }
    return id;
}

int func_001E7998(Actor *ctx)
{
    u8 id = *func_00144158(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->fAB2 = 0;
    }
    return 0;
}

int func_001E79D8(Actor *ctx)
{
    u8 id = *func_00144158(ctx);
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        c->fF5 = 0;
        switch (c->fABB) {
        case 2:
            c->fABB = 3;
            break;
        case 9:
            c->fF2 = 0;
            break;
        default:
            c->fF2 = 0;
            break;
        }
    }
    return 0;
}

s32 _m2c_MsEffectMagicMotion_func_00144158() __asm__("func_00144158");
/* DEBT(CAST) */ /* DEBT(FAKE) */
s32 MsEffectMagicMotion(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_18;
    register u32 temp_17 __asm__("$17");
    void *temp_16;

    temp_17 = _m2c_MsEffectMagicMotion_func_00144158(arg0);
    __asm__ volatile("" : "+r"(temp_17), "+r"(arg0));
    temp_18 = AtelPopStackInteger(arg0, arg2);
    temp_17 = *(u8 *)temp_17;
    temp_16 = MsGetChr(temp_17);
    if (temp_17 != 0xFF) {
        if ((*(s8 *)((u8 *)(temp_16) + (0xB3))) == 0) {
            MsTerminateMotion(temp_16);
            (*(s8 *)((u8 *)(temp_16) + (0xB2))) = temp_18;
            if (D_0031732B != 0) {
                func_002EF240(D_0056FBB0, temp_17, temp_18, (*(s8 *)((u8 *)(temp_16) + (0xF2))), (*(s8 *)((u8 *)(temp_16) + (0xF3))));
            }
        }
    }
    return 0;
}
