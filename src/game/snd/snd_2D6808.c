/* tu_340 0x2d6808-0x2d7090: low; ~Snd (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: pad/event glue (see w10.h). */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"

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
    register s32 *base __asm__("$2");

    b = (b < 0) ? 0 : (b > 15 ? 15 : b);

    switch (a) {
    case 10:
        return &g_SndFootSepKind10[b];
    case 11:
        return &g_SndFootSepKind11[b];
    case 12:
        return &g_SndFootSepKind12[b];
    case 14:
        return &g_SndFootSepKind14[b];
    case 15:
        return &g_SndFootSepKind15[b];
    case 13:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepKind13[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    case 9:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepKind9[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    case 8:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepKind8[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    case 2:
        return &g_SndFootSepKind2[b];
    case 3:
        return &g_SndFootSepKind3[b];
    case 4:
        return &g_SndFootSepKind4[b];
    case 6:
        return &g_SndFootSepKind6[b];
    case 7:
        return &g_SndFootSepKind7[b];
    case 5:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepKind5[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    case 1:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepKind1[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    case 0:
    default:
        c = (c < 0) ? 0 : (c > 3 ? 3 : c);
        base = g_SndFootSepWork[0];
        return (s32 *)((b << 4) + (uptr)(base + c));
    }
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
        EE_PROTO(int (*)(void), AtelClearCameraMatrixFlag)();
        mask = g_SndEventMask.cur;
        sep = SndKickFootEvent(var);
    } else {
        if (ch >= 16) {
            return;
        }
        if (ch < 0) {
            return;
        }
        EE_PROTO(int (*)(void), AtelClearCameraMatrixFlag)();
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
        wk->params.flags = (wk->params.flags | 2) & ~1;
        g_TkSndKickFlag = 1;
        g_TkSndLastKickId = pan;
        Snd3dFootRequest(&wk->work, 1, 0x100);
    }
}
