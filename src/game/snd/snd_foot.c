/* tu_340 0x2d6808-0x2d7090: low; ~Snd (config/tu_map.tsv) */
/* Footsteps, cloth and other sounds that the motion of a character triggers. A table gives the sound effect for each
 * kind of step, each of 16 characters and up to four ground types; the event loader fills it from the event script.
 * Ch_Sound and script commands play from it. Three bit masks switch the step, cloth and event sounds of each
 * character on and off, a fourth selects 3D sound; a battle saves and restores all four. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/snd_trace.h"

#ifdef FFX_TARGET_SEP28
extern char g_SndKickMaskFmt[], g_SndKickEventErrFmt[], g_SndFootLargeFmt[], g_SndFootMinusFmt[];
#endif

s32 *SndGetFootSepWork(s32 a, s32 b, s32 c);

void TkSndSetFootKickStay(s32 v) {
    g_SndFootKickStay = v;
}

extern s32 g_SndFootSepWork[16][4];
extern s32 g_SndFootSepKind1[16][4];
extern s32 g_SndFootSepKind5[16][4];
extern s32 g_SndFootSepKind2[16];
extern s32 g_SndFootSepKind3[16];
extern s32 g_SndFootSepKind6[16];
extern s32 g_SndFootSepKind7[16];
extern s32 g_SndFootSepKind4[16];
extern s32 g_SndFootSepKind8[16][4];
extern s32 g_SndFootSepKind9[16][4];
extern s32 g_SndFootSepKind13[16][4];
extern s32 g_SndFootSepKind10[16];
extern s32 g_SndFootSepKind11[16];
extern s32 g_SndFootSepKind14[16];
extern s32 g_SndFootSepKind15[16];
extern s32 g_SndFootSepKind12[16];

s32 *SndGetFootSepWork(s32 a, s32 b, s32 c)
{
    s32 *r;

    b = (b < 0) ? 0 : (b > 15 ? 15 : b);

    switch (a) {
    case 10:
        r = &g_SndFootSepKind10[b];
        break;
    case 11:
        r = &g_SndFootSepKind11[b];
        break;
    case 12:
        r = &g_SndFootSepKind12[b];
        break;
    case 14:
        r = &g_SndFootSepKind14[b];
        break;
    case 15:
        r = &g_SndFootSepKind15[b];
        break;
    case 13:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepKind13[b][c];
        break;
    case 9:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepKind9[b][c];
        break;
    case 8:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepKind8[b][c];
        break;
    case 2:
        r = &g_SndFootSepKind2[b];
        break;
    case 3:
        r = &g_SndFootSepKind3[b];
        break;
    case 4:
        r = &g_SndFootSepKind4[b];
        break;
    case 6:
        r = &g_SndFootSepKind6[b];
        break;
    case 7:
        r = &g_SndFootSepKind7[b];
        break;
    case 5:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepKind5[b][c];
        break;
    case 1:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepKind1[b][c];
        break;
    case 0:
    default:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        r = &g_SndFootSepWork[b][c];
        break;
    }
    return r;
}

void SndClearFootSepWork(s32 unused)
{
    int i, j, k;
    int limit;

    g_SndFootKickStay = 0;
    for (i = 0; i < 16; i++) {
        switch (i) {
        case 2: case 3: case 4: case 6: case 7:
        case 10: case 11: case 12: case 14: case 15:
            limit = 0;
            break;
        case 0: case 1: case 5: case 8: case 9: case 13:
        default:
            limit = 3;
            break;
        }
        for (j = 0; j < 16; j++) {
            for (k = 0; k <= limit; k++) {
                s32 *p = SndGetFootSepWork(i, j, k);

                if (*p) {
                    *p = 0;
                }
            }
        }
    }
}

void SndRemoveFootSepWork(void) {
    SndClearFootSepWork(1);
    g_SndFoot3dMask.cur = 0;
    g_SndFootMask.cur = 0xFFFFFFFF;
    g_SndKinuMask.cur = 0xFFFFFFFF;
    g_SndEventMask.cur = 0xFFFFFFFF;

    g_SndFoot3dCtrl = 0;
    g_SndEventSoundTable = 0;
}

void SndInitFootSepWork(void) {
    SndClearFootSepWork(0);
    g_SndFoot3dMask.cur = 0;
    g_SndFootMask.cur = 0xFFFFFFFF;
    g_SndKinuMask.cur = 0xFFFFFFFF;
    g_SndEventMask.cur = 0xFFFFFFFF;
    g_SndFoot3dCtrl = 0;
    g_SndEventSoundTable = 0;
}

void SndClearFootStatus(void) {
    g_SndFoot3dMask.cur = 0;
    g_SndFootMask.cur = 0;
    g_SndKinuMask.cur = 0;
    g_SndEventMask.cur = 0;
}

void SndResetFootStatus(void) {
    g_SndFoot3dMask.cur = 0;
    g_SndFootMask.cur = 0xFFFFFFFF;
    g_SndKinuMask.cur = 0xFFFFFFFF;
    g_SndEventMask.cur = 0xFFFFFFFF;
}

void SndPushFootStatus(void) {
    g_SndFoot3dMask.saved = g_SndFoot3dMask.cur;
    g_SndFootMask.saved = g_SndFootMask.cur;
    g_SndKinuMask.saved = g_SndKinuMask.cur;
    g_SndEventMask.saved = g_SndEventMask.cur;
}

void SndPopFootStatus(void) {
    g_SndFoot3dMask.cur = g_SndFoot3dMask.saved;
    g_SndFootMask.cur = g_SndFootMask.saved;
    g_SndKinuMask.cur = g_SndKinuMask.saved;
    g_SndEventMask.cur = g_SndEventMask.saved;
}

void SndSetFoot3dStatus(s32 bit, s32 on) {
    u32 mask = 1 << bit;

    if (on) {
        g_SndFoot3dMask.cur |= mask;
    } else {
        g_SndFoot3dMask.cur &= ~mask;
    }
}

void SndSetFootStatus(s32 bit, s32 on) {
    u32 mask = 1 << bit;

    if (on) {
        g_SndFootMask.cur |= mask;
    } else {
        g_SndFootMask.cur &= ~mask;
    }
    SND_TRACE(g_SndKickMaskFmt, g_SndFootMask.cur);
}

s32 SndGetFootMask(void) {
    return g_SndFootMask.cur;
}

s32 SndGetFoot3dMask(void) {
    return g_SndFoot3dMask.cur;
}

s32 SndGetKinuMask(void) {
    return g_SndKinuMask.cur;
}

s32 SndGetEventMask(void) {
    return g_SndEventMask.cur;
}

void SndSetKinuStatus(s32 bit, s32 on) {
    u32 mask = 1 << bit;

    if (on) {
        g_SndKinuMask.cur |= mask;
    } else {
        g_SndKinuMask.cur &= ~mask;
    }
}

void SndSetEventStatus(s32 bit, s32 on) {
    u32 mask = 1 << bit;

    if (on) {
        g_SndEventMask.cur |= mask;
    } else {
        g_SndEventMask.cur &= ~mask;
    }
}

void SndSetFootSep(s32 a, s32 b, s32 c, s32 d) {
    *SndGetFootSepWork(a, b, c) = d;
}

s32 SndKickFootEvent(u32 idx) {
    u32 *tbl = g_SndEventSoundTable;

    if (tbl == 0) {
        return 0;
    }
    if (idx >= tbl[0]) {
        SND_TRACE(g_SndKickEventErrFmt, idx);
        return 0;
    }
    return tbl[idx + 1];
}

extern void Snd3dFootRequest(Snd3dWork *a, int b, int c);

void SndKickFoot(s32 kind, s32 ch, s32 pan, s32 var)
{
    s32 mask;
    s32 sep;
    s32 v;
    s32 slot;
    AtelSoundRecord *wk;

    if (kind == 0xFF) {
        AtelClearCameraMatrixFlag();
        mask = g_SndEventMask.cur;
        sep = SndKickFootEvent(var);
    } else {
        if (ch >= 16) {
            SND_TRACE(g_SndFootLargeFmt, ch);
            return;
        }
        if (ch < 0) {
            SND_TRACE(g_SndFootMinusFmt, ch);
            return;
        }
        AtelClearCameraMatrixFlag();
        switch (kind) {
        case 4:
            mask = g_SndKinuMask.cur;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        default:
            mask = g_SndFootMask.cur;
            break;
        }
        if (var >= 0) {
            s32 maxv;
            switch (kind) {
            case 4: case 12:
                maxv = 1;
                break;
            case 0: case 1: case 2: case 3: case 5:
            case 8: case 9: case 10: case 11: case 13:
                maxv = 3;
                break;
            case 6: case 7: case 14: case 15:
            default:
                maxv = 0;
                break;
            }
            if (var > maxv) {
                switch (kind) {
                case 4: case 12:
                    maxv = 1;
                    break;
                case 0: case 1: case 2: case 3: case 5:
                case 8: case 9: case 10: case 11: case 13:
                    maxv = 3;
                    break;
                case 6: case 7: case 14: case 15:
                default:
                    maxv = 0;
                    break;
                }
                v = maxv;
            } else {
                v = var;
            }
        } else {
            v = 0;
        }
        var = v;
        if (g_SndFootKickStay) {
            kind += 8;
        }
        sep = *SndGetFootSepWork(kind, ch, pan);
    }

    if (sep == 0) {
        return;
    }
    if (kind != 0xFF) {
        sep += var;
    }
    slot = (ch < 16) ? g_SndPcToActorFoot[ch] : 0;
    if (!((mask >> ch) & 1)) {
        return;
    }
    if (!(((s32)g_SndFoot3dMask.cur >> ch) & 1) || (wk = g_SndFoot3dCtrl) == 0 || slot < 0) {
        g_TkSndKickFlag = 1;
        g_TkSndLastKickId = pan;
        SndSepPlaySimple(sep);
    } else {
        wk->work.sep = sep;
        wk->work.source.actorId = slot;
        wk->work.param = &wk->params;
        wk->params.flags = (wk->params.flags | ATEL_SOUND_ACTOR) & ~ATEL_SOUND_SEGMENT;
        g_TkSndKickFlag = 1;
        g_TkSndLastKickId = pan;
        Snd3dFootRequest(&wk->work, 1, 0x100);
    }
}
