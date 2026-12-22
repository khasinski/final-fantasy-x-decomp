/* tu_208 0x1dfc50-0x1e08f0: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

int MsMusicSync(int a)
{
    int h;
    int r;

    if (SndSyncMusicStandby(0) == 0) {
        h = SndGetNowPlayMusic();
        SndMusicStop(h);
        SndMusicClear(h);
        SndMusicReplayPointClear(a);
        SndMusicStart(a);
        r = -1;
    } else {
        r = 0;
    }
    return r;
}

int MsMusicStop(int a)
{
    SndMusicStop(a);
    SndMusicClear(a);
    return 0;
}

void MsNowMusicStop(void)
{
    int h = SndGetNowPlayMusic();

    SndMusicStop(h);
    SndMusicClear(h);
}

void MsMusicVolume(int a, int b)
{
    SndMusicVolumeTranslate(SndGetNowPlayMusic(), b, a);
}

extern u16 g_BtlChrSeTable[];
extern u16 g_BtlChrSeTableOther[];
extern u16 g_BtlChrSeTableMonster[];

typedef struct {
    u8 pad0[0x14];
    u8 b14;
    u8 pad15[0xBA];
    s8 bCF;
    s8 bD0;
    u8 padD1[0x9BB];
    s8 bA8C;
    u8 padA8D[0xDF];
    u32 wB6C[32];
    u8 bBEC;
} BtlChr1DFD60;

typedef struct {
    u8 pad0[0x1759];
    u8 b1759;
    u8 pad175A[2];
    u32 w175C[280];
} Gs1DFD60;

u32 MsChrSeGet(u32 id, int idx)
{
    u32 res = 0;
    u16 *tbl;
    BtlChr1DFD60 *chr;
    int ok;

    if ((s32)id < 8) {
        tbl = g_BtlChrSeTable;
    } else if ((s32)id < 20) {
        tbl = g_BtlChrSeTableOther;
    } else if ((s32)id < 28) {
        tbl = g_BtlChrSeTableMonster;
    } else {
        tbl = g_BtlChrSeTableOther;
    }

    chr = (BtlChr1DFD60 *)MsGetChr(id);
    ok = 1;
    if (idx == 6) {
        if (chr->bCF == 0 || chr->bA8C != 0) {
            ok = 0;
        }
    }

    if (ok != 0 && (u32)idx < 0x21) {
        u16 v = tbl[idx];
        int add = 0;

        if ((v & 0x100) != 0) {
            add = (s8)(chr->bD0 % 4);
            chr->bD0 = (chr->bD0 % 4) + 1;
        }
        if ((v & 0x200) != 0) {
            add = (s8)((s8)(u8)chr->bD0 % 2);
            chr->bD0 = ((s8)(u8)chr->bD0 % 2) + 1;
        }
        if ((v & 0x400) != 0) {
            add = (u8)g_BtlUnderwater & 1;
        }
        if ((v & 0x800) != 0) {
            if (g_BtlUnderwater != 0) {
                add = 8;
            }
        }
        switch (v & 0xF000) {
        case 0x1000:
            {
                Gs1DFD60 *gs = (Gs1DFD60 *)&D_003172F0;
                v &= 0xFF;
                v += add;
                if (gs->b1759 != 0 && v < 10) {
                    res = gs->w175C[id * 10 + v];
                }
            }
            break;
        case 0x2000:
            v &= 0xFF;
            v += add;
            res = v | 0x80000000U;
            break;
        default:
            v &= 0xFF;
            v += add;
            chr = (BtlChr1DFD60 *)MsGetChr(chr->b14);
            if (chr->bBEC != 0 && v < 0x20) {
                res = chr->wB6C[v];
            }
            break;
        }
    }
    return res;
}

void MsChrSEfoot(int arg, int v)
{
    u8 id = arg;
    MsGetChr(id)->fCF = v;
}

int MsChrSePlay(int id, int b) {
    u32 r;
    if (MsGetChrTop() != 0) {
        id &= 0xFF;
        r = MsChrSeGet(id, b);
        if (r != 0 && D_003172F0.f2010 != r) {
            MsSEP3Dregist(3, id, r, 0, 0);
            D_003172F0.f2010 = r;
            return r;
        }
    }
    return 0;
}

u32 MsChrSePlay2(int id, int b) {
    u32 r;
    if (MsGetChrTop() != 0) {
        id &= 0xFF;
        r = MsChrSeGet(id, b);
        if (r != 0) {
            MsSEP3Dregist(3, id, r, 1, 0);
            return r;
        }
    }
    return 0;
}

int MsChrSePlayUnhasted(u8 id, int b)
{
    int r = 0;

    if (MsGetChr(id)->params.statusTurns[BTL_HASTE] == 0) {
        r = MsChrSePlay(id, b);
    }
    return r;
}

int MsChrSEplayMotion(int id, int b) {
    int r = 0;
    BtlChr *c;

    if (MsGetChrTop() != 0) {
        id &= 0xFF;
        c = MsGetChr(id);
        if (c->f15 != 0 && c->f40 != 0.0) {
            r = MsChrSePlay(id, b);
        }
    }
    return r;
}

int MsChrSeFade(u8 id, int unused, int v) {
    u32 h = MsChrSeGet(id, unused);
    if (h != 0) {
        MsSEP3DfadeOut(h, v);
        return -1;
    }
    return 0;
}

int MsRegSEplay(int id, u32 key) {
    if (key != 0) {
        key |= 0x80000000;
        id = (u8)id;
        if (D_003172F0.w2014 != key) {
            MsSEP3Dregist(3, id, key, 0, 0);
            D_003172F0.w2014 = key;
            return key;
        }
    }
    return 0;
}

u32 MsRegSEplay2(int id, u32 v) {
    if (v != 0) {
        v |= 0x80000000;
        MsSEP3Dregist(3, id & 0xFF, v, 1, 0);
        return v;
    }
    return 0;
}

int MsRegSEplay3(u8 id, int key)
{
    int r = 0;

    if (MsGetChr(id)->params.statusTurns[BTL_HASTE] == 0) {
        r = MsRegSEplay(id, key);
    }
    return r;
}

int MsRegSEfade(int a, u32 key, int c)
{
    if (key != 0) {
        MsSEP3DfadeOut(key | 0x80000000, c);
        return -1;
    }
    return 0;
}

void MsInitChrAbilityMap(void) {
    int i;
    for (i = 0; i < 8; i++) {
        MsStructClear(&g_BtlAbilityMap[i], sizeof(g_BtlAbilityMap[i]));
    }
}

SphereGridBonuses *MsGetAbilityMap(int i) {
    if ((u32)i >= 8) {
        return 0;
    }
    return &g_BtlAbilityMap[i];
}

void MsAbilityMapSetCommand(int a, int v)
{
    SphereGridBonuses *b;

    if ((v >> 12) == 3) {
        v &= 0xFFF;
        b = MsGetAbilityMap(a);
        b->commandBits[v / 16] |= 1 << (v & 0xF);
    }
}

extern float g_BtlBallTargetOfs[];

void func_001E0410(s32 id) {
    float pos[4];
    BtlChr *c = MsGetChr(id);
    int i;

    func_001B6790(id, pos);
    for (i = 0; i < 3; i++) {
        c->f50[i] = pos[i];
    }
    MsGetChrInfo(0xD, c->fA80, 0x10, g_BtlBallTargetOfs);
}

extern double D_0056F7E8;
extern double D_0056F7F0;
double func_002ED038(float);
void MsMoveSplineSet(int v);
void MsAddPoint(float *dst, float *a, float *b);
void MsVectorNormal2(float *dst, float *a, float *b, float f);
void MsMiddlePoint(float *dst, float *a, float *b, float f1, float f2);
struct Chr;
void Ch_OptposGet(struct Chr *chr, int index, void *dst);

void MsSetBallSpline(int id) {
    register double _x __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    float pos[4];
    float tmp[4];
    float opt[4];
    float rot[4];
    BtlChr *chr;
    BtlChr *owner;
    u8 owner_id;
    int target;
    int dmg;
    int i;
    float t;
    float dt;

    target = -1;
    chr = MsGetChr(id);
    owner_id = chr->f14;
    owner = MsGetChr(owner_id);
    MsMoveSplineSet(2);
    for (i = 0; i < 31; i++) {
        if ((owner->fA80 >> i) & 1) {
            target = i;
            break;
        }
    }
    dmg = 0;
    if (target >= 0) {
        dmg = MsGetDamageResult(owner_id, target, 0, 0, 0);
    }
    switch (chr->motionLevel) {
    case 0:
    case 1:
        if (target == owner_id && chr->motionLevel == 0) {
            func_001B6790(target, pos);
            MsGetChrDir(target, rot);
            MsVectorPolar2Rect(tmp, 0, rot[0], 0.0f, 40.0f);
            MsAddPoint(pos, pos, tmp);
            if (g_BtlUnderwater == 0) {
                pos[1] = MsGetChrGround(target);
            }
        } else {
            float d = MsGetMoveTargetPos(id, chr, 12, pos, 0);
            MsAddPoint(pos, pos, g_BtlBallTargetOfs);
            if (dmg == 1) {
                MsVectorNormal2(tmp, chr->f50, pos, d);
                MsAddPoint(pos, pos, tmp);
                if (g_BtlUnderwater == 0) {
                    pos[1] = MsGetChrGround(target);
                }
            }
        }
        MsMoveSplineRegist(2, 0, 0, chr->f50);
        MsMoveSplineRegist(2, 0, 0, chr->f50);
        t = 0.0f;
        dt = 1.3f;
        for (i = 0; i < 7; ) {
            int n;

            t += dt;
            MsMiddlePoint(tmp, chr->f50, pos, t, 10.0f - t);
            n = 7 - i;
            i++;
            tmp[1] += (chr->f50[1] - tmp[1]) * n * 0.03125f;
            MsMoveSplineRegist(2, 0, 0, tmp);
            {
                double _d;
                _x = func_002ED038(dt);
                __asm__(".set noat\nlui $1, %%hi(D_0056F7E8)\n.set at" : "+r"(_x));
                __asm__(".set noat\nld %0, %%lo(D_0056F7E8)($1)\n.set at" : "=r"(_d), "+r"(_x));
                dt = func_002EC440(func_002EBC08(_x, _d));
            }
        }
        MsMoveSplineRegist(2, 0, 0, pos);
        MsMoveSplineRegist(2, 0, 0, pos);
        break;
    case 2:
    case 3:
        {
            float y_off;
            float vy;
            float ay;

            MsMoveSplineRegist(2, 0, 0, chr->f50);
            MsMoveSplineRegist(2, 0, 0, chr->f50);
            Ch_OptposGet(owner->chr, 11, opt);
            t = 0.0f;
            dt = 1.1f;
            y_off = 0.0f;
            vy = (float)(-(int)((u32)chr->f11A / 3) - 1);
            ay = -vy * 0.25f;
            for (i = 0; i < 7; ) {
                t += dt;
                y_off += vy;
                i++;
                MsMiddlePoint(tmp, chr->f50, opt, t, 10.0f - t);
                vy += ay;
                tmp[1] += y_off;
                MsMoveSplineRegist(2, 0, 0, tmp);
                {
                    double _d;
                    _x = func_002ED038(dt);
                    __asm__(".set noat\nlui $1, %%hi(D_0056F7F0)\n.set at" : "+r"(_x));
                    __asm__(".set noat\nld %0, %%lo(D_0056F7F0)($1)\n.set at" : "=r"(_d), "+r"(_x));
                    dt = func_002EC440(func_002EBC08(_x, _d));
                }
            }
            MsMoveSplineRegist(2, 0, 0, opt);
            MsMoveSplineRegist(2, 0, 0, opt);
            if ((int)chr->f11A - (int)chr->f112 < 8) {
                chr->motionLevel = 3;
            }
        }
        break;
    }
}
