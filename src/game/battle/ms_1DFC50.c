/* tu_208 0x1dfc50-0x1e08f0: low; ~Ms (config/tu_map.tsv) */
/* Playing of character sounds in battle: a table per kind of character maps a sound number to a sound of the
 * character's own data or a common one, partly with variants for underwater, and it is played at the character's
 * position. Three small groups stand beside it: stopping the music and starting that of the battle end, the Sphere
 * Grid stat bonuses and commands of each character, and the flight path of a thrown ball to its target and back. */
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

#ifdef FFX_TARGET_SEP28
extern char g_MsChrSoundFmt[], g_MsChrSoundSameFmt[], g_MsRegSoundFmt[];
extern char g_MsRegSoundSameFmt[];
#endif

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
    u8 pad0[0x1759];
    u8 b1759;
    u8 pad175A[2];
    u32 w175C[280];
} Gs1DFD60;

u32 MsChrSeGet(u32 id, int idx)
{
    u32 res = 0;
    u16 *tbl;
    BtlChr *chr;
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

    chr = MsGetChr(id);
    ok = 1;
    if (idx == 6) {
        if (chr->footSoundOn == 0 || chr->condition.bytes.death != 0) {
            ok = 0;
        }
    }

    if (ok != 0 && (u32)idx < 0x21) {
        u16 v = tbl[idx];
        int add = 0;

        if ((v & 0x100) != 0) {
            add = (s8)(chr->footSoundVariant % 4);
            chr->footSoundVariant = (chr->footSoundVariant % 4) + 1;
        }
        if ((v & 0x200) != 0) {
            add = (s8)((s8)(u8)chr->footSoundVariant % 2);
            chr->footSoundVariant = ((s8)(u8)chr->footSoundVariant % 2) + 1;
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
                Gs1DFD60 *gs = (Gs1DFD60 *)&btl;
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
            chr = MsGetChr(chr->ownerId);
            if (chr->soundReady != 0 && v < 0x20) {
                res = chr->sepIds[v];
            }
            break;
        }
    }
    return res;
}

void MsChrSEfoot(int arg, int v)
{
    u8 id = arg;
    MsGetChr(id)->footSoundOn = v;
}

int MsChrSePlay(int id, int b) {
    u32 r;
    if (MsGetChrTop() != 0) {
        id &= 0xFF;
        r = MsChrSeGet(id, b);
        if (r != 0) {
            if (btl.lastChrSound != r) {
#ifdef FFX_TARGET_SEP28
                if (btl.debugTrace != 0) {
                    printf(g_MsChrSoundFmt, r & 0x7FFFFFFF, id, b);
                }
#endif
                MsSEP3Dregist(3, id, r, 0, 0);
                btl.lastChrSound = r;
                return r;
            }
#ifdef FFX_TARGET_SEP28
            else if (btl.debugTrace != 0) {
                printf(g_MsChrSoundSameFmt, r, id);
            }
#endif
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

int MsChrSePlayUnhasted(int arg, int b)
{
    u8 id = arg;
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
        if (c->shown != 0 && c->opacity != 0.0) {
            r = MsChrSePlay(id, b);
        }
    }
    return r;
}

int MsChrSeFade(int arg, int unused, int v) {
    u8 id = arg;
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
        if (btl.lastRegSound != key) {
#ifdef FFX_TARGET_SEP28
            if (btl.debugTrace != 0) {
                printf(g_MsRegSoundFmt, key, id);
            }
#endif
            MsSEP3Dregist(3, id, key, 0, 0);
            btl.lastRegSound = key;
            return key;
        }
#ifdef FFX_TARGET_SEP28
        else if (btl.debugTrace != 0) {
            printf(g_MsRegSoundSameFmt, btl.lastRegSound, id);
        }
#endif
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

int MsRegSEplay3(int arg, int key)
{
    u8 id = arg;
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

void MsInitBallSpline(s32 id) {
    float pos[4];
    BtlChr *c = MsGetChr(id);
    int i;

    MsGetChrPos(id, pos);
    for (i = 0; i < 3; i++) {
        c->moveStartPos[i] = pos[i];
    }
    MsGetChrInfo(0xD, c->targets, 0x10, g_BtlBallTargetOfs);
}

void MsMoveSplineSet(int v);
void MsAddPoint(float *dst, float *a, float *b);
void MsVectorNormal2(float *dst, float *a, float *b, float f);
void MsMiddlePoint(float *dst, float *a, float *b, float f1, float f2);
struct Chr;

void MsSetBallSpline(int id) {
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
    owner_id = chr->ownerId;
    owner = MsGetChr(owner_id);
    MsMoveSplineSet(2);
    for (i = 0; i < 31; i++) {
        if ((owner->targets >> i) & 1) {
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
            MsGetChrPos(target, pos);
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
                MsVectorNormal2(tmp, chr->moveStartPos, pos, d);
                MsAddPoint(pos, pos, tmp);
                if (g_BtlUnderwater == 0) {
                    pos[1] = MsGetChrGround(target);
                }
            }
        }
        MsMoveSplineRegist(2, 0, 0, chr->moveStartPos);
        MsMoveSplineRegist(2, 0, 0, chr->moveStartPos);
        t = 0.0f;
        dt = 1.3f;
        for (i = 0; i < 7; i++) {
            t += dt;
            MsMiddlePoint(tmp, chr->moveStartPos, pos, t, 10.0f - t);
            tmp[1] += (chr->moveStartPos[1] - tmp[1]) * (7 - i) * 0.03125f;
            MsMoveSplineRegist(2, 0, 0, tmp);
            dt -= 0.001;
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

            MsMoveSplineRegist(2, 0, 0, chr->moveStartPos);
            MsMoveSplineRegist(2, 0, 0, chr->moveStartPos);
            Ch_OptposGet(owner->chr, 11, opt);
            t = 0.0f;
            dt = 1.1f;
            y_off = 0.0f;
            vy = (float)(-(int)((u32)chr->moveFrames / 3) - 1);
            ay = -vy * 0.25f;
            for (i = 0; i < 7; i++) {
                t += dt;
                y_off += vy;
                MsMiddlePoint(tmp, chr->moveStartPos, opt, t, 10.0f - t);
                vy += ay;
                tmp[1] += y_off;
                MsMoveSplineRegist(2, 0, 0, tmp);
                dt -= 0.001;
            }
            MsMoveSplineRegist(2, 0, 0, opt);
            MsMoveSplineRegist(2, 0, 0, opt);
            if ((int)chr->moveFrames - (int)chr->moveFrame < 8) {
                chr->motionLevel = 3;
            }
        }
        break;
    }
}

#ifndef FFX_PARTIAL_EE
/* MsChrSeGet takes a base index from the low byte. The high bits
 * select the character bank and the variant added to the index. */
enum {
    SE_NONE         = 0xff,
    SE_CYCLE_FOUR   = 0x100,
    SE_CYCLE_TWO    = 0x200,
    SE_WATER_PLUS1  = 0x400,
    SE_WATER_PLUS8  = 0x800,
    SE_CHR_BANK     = 0x1000,
};

u16 g_BtlChrSeTable[33] PAL_DATA("btl_chr_se") = {
    0, 1, 2, 3, 4, SE_WATER_PLUS1 | 11,
    SE_CHR_BANK | SE_CYCLE_FOUR, SE_CHR_BANK | 4, SE_CHR_BANK | 5,
    SE_NONE, SE_NONE, 10, 10, 10, 9, 9, 9, 9, 9,
    SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE,
    SE_WATER_PLUS8 | 5, SE_WATER_PLUS1 | 14, SE_WATER_PLUS1 | 16, 18, SE_NONE,
};

u16 g_BtlChrSeTableOther[33] PAL_DATA("btl_chr_se_other") = {
    0, 1, 2, 3, 4, SE_WATER_PLUS1 | 11, SE_CYCLE_TWO | 6, SE_NONE, 8,
    SE_NONE, SE_NONE, 10, 10, 10, 9, 9, 9, 9, 9,
    SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE, SE_NONE,
    SE_WATER_PLUS8 | 5, SE_WATER_PLUS1 | 14, SE_WATER_PLUS1 | 16, 18, SE_NONE,
};

u16 g_BtlChrSeTableMonster[33] PAL_DATA("btl_chr_se_monster") = {
    19, 19, 19, SE_NONE, SE_NONE, 4, SE_CYCLE_TWO | 5, SE_CYCLE_TWO | 5, SE_CYCLE_TWO | 5,
    0, 1, 2, 3, 11, 7, 8, 9, 10, 20, 12, 13, 14, 15, 16, 17, 18,
    SE_NONE, 21, SE_NONE, 22, SE_NONE, SE_NONE, 23,
};
#endif
