/* tu_237 0x20ec90-0x210340: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/battle_menu_ext.h"

MenuSceneBank *TkMenuGetSceneDataAdrs(int a)
{
    return g_TkMenuSceneBankTable[a];
}

void TkMenuSetSceneDataAdrs(int i, void *e)
{
    g_TkMenuSceneBankTable[i] = e;
}

MenuScene *TkMenuGetSceneRecord(int a, int idx)
{
    MenuSceneBank *base;

    if (idx != 0) {
        base = TkMenuGetSceneDataAdrs(a);
        if (base != 0) {
            return MENU_SCENE(base, idx);
        }
    }
    return 0;
}

MenuScene *MenuScene_ResetGroup(int a, int idx, int start)
{
    MenuScene *e = TkMenuGetSceneRecord(a, idx);
    MenuTrackGroup *grp;
    MenuTrack *an;
    int n;

    if (e != 0) {
        e->groupAndFlags &= 0x3FFFFFFF;
        grp = (MenuTrackGroup *)((u8 *)TkMenuGetSceneDataAdrs(a) + (e->groupAndFlags & 0x3FFFFFFF));
        for (n = grp->count, an = grp->tracks; n > 0; n--, an++) {
            if (!start) {
                an->idAndFlags &= 0x3FFFFFFF;
            } else {
                an->idAndFlags |= 0x80000000;
            }
            an->position = 0;
            an->previousPosition = 0;
            an->waitTrack = -1;
            an->remainingFrames = 0;
            an->loopStart = 0;
            an->loopCount = 0;
        }
    }
    return e;
}

void TkMenuStartScene(int a, int idx)
{
    MenuScene *e = MenuScene_ResetGroup(a, idx, 1);

    if (e != 0) {
        e->groupAndFlags |= 0xC0000000;
    }
}

void TkMenuStopScene(int a, int idx)
{
    MenuScene *e = MenuScene_ResetGroup(a, idx, 0);

    if (e != 0) {
        e->groupAndFlags &= 0x3FFFFFFF;
    }
}

MenuScene *TkMenuIsStartScene(int a, int idx)
{
    MenuScene *e = TkMenuGetSceneRecord(a, idx);

    if (e && (e->groupAndFlags & 0x80000000)) {
        return e;
    }
    return 0;
}

MenuScene *TkMenuIsTermScene(int a, int idx)
{
    MenuScene *e = TkMenuGetSceneRecord(a, idx);

    if (e && !(e->groupAndFlags & 0x40000000)) {
        return e;
    }
    return 0;
}

void MenuScene_KeyLerp(u16 flags, UiPrim *a, UiPrim *b, float t)
{
    int kind;
    u32 col0;
    u32 col1;
    int x;
    int y;
    UiPrim s0;
    UiPrim s1;
    UiPrim s2;
    UiPrim s3;
    UiPrim s4;

    kind = flags;
    kind &= UI_PRIM_KIND;
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
        return;
    }
    if (a == b) {
        col0 = a->col0;
        col1 = a->col1;
    } else {
        u32 a0 = a->col0;
        u32 b0 = b->col0;
        u32 a1, b1;
        int r0 = a0 & 0xFF;
        int g0 = (a0 >> 8) & 0xFF;
        int bl0 = (a0 >> 16) & 0xFF;
        int al0 = a0 >> 24;
        int br0 = b0 & 0xFF;
        int bg0 = (b0 >> 8) & 0xFF;
        int bbl0 = (b0 >> 16) & 0xFF;
        int bal0 = b0 >> 24;

        if (br0 != r0) {
            r0 = (int)(br0 * (1.0f - t) + r0 * t);
        }
        if (bg0 != g0) {
            g0 = (int)(bg0 * (1.0f - t) + g0 * t);
        }
        if (bbl0 != bl0) {
            bl0 = (int)(bbl0 * (1.0f - t) + bl0 * t);
        }
        if (bal0 != al0) {
            al0 = (int)(bal0 * (1.0f - t) + al0 * t);
        }
        col0 = r0 | (g0 << 8) | (bl0 << 16) | (al0 << 24);
        a1 = a->col1;
        b1 = b->col1;
        r0 = a1 & 0xFF;
        g0 = (a1 >> 8) & 0xFF;
        bl0 = (a1 >> 16) & 0xFF;
        al0 = a1 >> 24;
        br0 = b1 & 0xFF;
        bg0 = (b1 >> 8) & 0xFF;
        bbl0 = (b1 >> 16) & 0xFF;
        bal0 = b1 >> 24;
        if (br0 != r0) {
            r0 = (int)(br0 * (1.0f - t) + r0 * t);
        }
        if (bg0 != g0) {
            g0 = (int)(bg0 * (1.0f - t) + g0 * t);
        }
        if (bbl0 != bl0) {
            bl0 = (int)(bbl0 * (1.0f - t) + bl0 * t);
        }
        if (bal0 != al0) {
            al0 = (int)(bal0 * (1.0f - t) + al0 * t);
        }
        col1 = r0 | (g0 << 8) | (bl0 << 16) | (al0 << 24);
    }
    x = UI_LERP(a->x, b->x, t);
    y = UI_LERP(a->y, b->y, t);
    if (flags & UI_PRIM_SCREEN) {
        x += g_TkMenuSceneOffsetX;
        y += g_TkMenuSceneOffsetY;
    }
    switch (kind) {
    case 4: {
        int p10 = UI_LERP(a->p10, b->p10, t);
        int p12 = UI_LERP(a->p12, b->p12, t);

        s0.col0 = col0;
        s0.col1 = col1;
        s0.x = x;
        s0.y = y;
        s0.p10 = p10;
        s0.p12 = p12;
        TOSeqDrawRect(&s0);
        break;
    }
    case 5: {
        int p10 = UI_LERP(a->p10, b->p10, t);
        int p12 = UI_LERP(a->p12, b->p12, t);

        if (flags & UI_PRIM_SCREEN) {
            p10 += g_TkMenuSceneOffsetX;
            p12 += g_TkMenuSceneOffsetY;
        }
        s1.col0 = col0;
        s1.col1 = col1;
        s1.x = x;
        s1.y = y;
        s1.p10 = p10;
        s1.p12 = p12;
        TOMkpUiPrimLine(&s1);
        break;
    }
    case 6: {
        int b14 = b->p14.u;
        int a14 = a->p14.u;
        int p14;
        int p10;
        int p12;

        if (b14 == a14) {
            p14 = a14;
        } else {
            p14 = (int)(b14 * (1.0f - t) + a14 * t);
        }
        p10 = UI_LERP(a->p10, b->p10, t);
        p12 = UI_LERP(a->p12, b->p12, t);

        s2.col0 = col0;
        s2.col1 = col1;
        s2.x = x;
        s2.y = y;
        s2.p10 = p10;
        s2.p12 = p12;
        s2.p14.s = p14;
        TOMakePktSeqPrimLayout(&s2);
        break;
    }
    case 7: {
        int p10 = UI_LERP(a->p10, b->p10, t);
        int p12 = UI_LERP(a->p12, b->p12, t);
        int p14 = UI_LERP(a->p14.s, b->p14.s, t);

        s3.col0 = col0;
        s3.col1 = col1;
        s3.x = x;
        s3.y = y;
        s3.p10 = p10;
        s3.p12 = p12;
        s3.p14.s = p14;
        TOMakePktSeqPrimMes((struct R4Msg *)&s3);
        break;
    }
    case 10: {
        int p14 = UI_LERP(a->p14.s, b->p14.s, t);
        int p16 = UI_LERP(a->p16, b->p16, t);
        int p18 = UI_LERP(a->p18, b->p18, t);
        int p10 = UI_LERP(a->p10, b->p10, t);
        int p12 = UI_LERP(a->p12, b->p12, t);
        int p1C = UI_LERP(a->p1C, b->p1C, t);
        int p1E = UI_LERP(a->p1E, b->p1E, t);

        s4.col0 = col0;
        s4.col1 = col1;
        s4.x = x;
        s4.y = y;
        s4.p10 = p10;
        s4.p12 = p12;
        s4.p14.s = p14;
        s4.p16 = p16;
        s4.p18 = p18;
        s4.p1C = p1C;
        s4.p1E = p1E;
        TOMakePktSeqPrimFunc((struct R4Msg *)&s4);
        break;
    }
    }
}

float MenuScene_KeyEase(u16 mode, int elapsed, int duration)
{
    float t = (float)elapsed / (float)duration;

    if (duration) {
        switch (mode & 0x7000) {
        case 0x1000:
            break;
        case 0x2000:
            t = 1.0f - t;
            t = t * t;
            t = 1.0f - t;
            break;
        case 0x3000:
            t = t * t;
            break;
        case 0x4000:
            t = 1.0f - t;
            t *= 3.14159265358979323846f;
            if (t > 3.14159265358979323846f) {
                t = 3.14159265358979323846f;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }
            t = func_002E8648(t) + 1.0f;
            t *= 0.5f;
            break;
        }
    } else {
        t = 1.0f;
    }
    return t;
}

void MenuScene_KeyPick(u16 *code, MenuTrack *an, int t, int dur)
{
    UiPrim *cur = (UiPrim *)&code[an->position]; /* DEBT(CAST): primitives are stored inline in the command stream */
    UiPrim *prev = (UiPrim *)&code[an->previousPosition];
    u16 fc = cur->flags;
    u16 fp = prev->flags;
    float f;

    if (an->duration < 0) {
        MenuScene_KeyLerp(fp, prev, prev, 0.0f);
        return;
    }
    if (t == 0) {
        MenuScene_KeyLerp(fc, cur, cur, 0.0f);
        return;
    }
    if (t == dur) {
        MenuScene_KeyLerp(fp, prev, prev, 0.0f);
        return;
    }
    f = MenuScene_KeyEase(fp, t, dur);
    if ((fc & UI_PRIM_KIND) == (fp & UI_PRIM_KIND)) {
        MenuScene_KeyLerp(fc, prev, cur, f);
        return;
    }
    if (f >= 0.5f) {
        MenuScene_KeyLerp(fp, prev, prev, 0.0f);
        return;
    }
    MenuScene_KeyLerp(fc, cur, cur, 0.0f);
}

u16 *MenuScene_TrackAdvance(u16 *pc, MenuTrack *a, int op, int flag)
{
    u8 *st = &g_TkMenuSceneOpLengthTable[op];
    u16 *r = pc + *st;

    if (flag) {
        a->previousPosition = a->position;
    }
    a->position += *st;
    return r;
}

u16 *MenuScene_TrackJump(u16 *pc, MenuTrack *a, u8 *root, int pos, s32 *ofs, int flag)
{
    if (flag) {
        a->previousPosition = a->position;
    }
    a->position = pos;
    return (u16 *)(root + ofs[a->idAndFlags]) + pos;
}

int MenuScene_TrackStep(u8 *root, MenuTrackGroup *grp, MenuTrack *an, s32 *ofs)
{
    int ret = 1;
    int loop = 1;
    u16 *code = (u16 *)(root + ofs[an->idAndFlags]);
    u16 *pc = code + an->position;

    if (an->remainingFrames != 0) {
        an->remainingFrames--;
        MenuScene_KeyPick(code, an, an->remainingFrames, an->duration);
    } else {
        do {
            u16 op = *pc;
            int kind = op & 0x7FF;

            switch (kind) {
            case 2:
                an->duration = -1;
                an->remainingFrames = 0;
                if (an->waitTrack < 0) {
                    u32 n = grp->count;
                    MenuTrack *e = grp->tracks;
                    u16 id = pc[1];
                    u32 i;

                    for (i = 0; i < n; i++, e++) {
                        if (id == (e->idAndFlags & 0x3FFFFFFF)) {
                            an->waitTrack = i;
                            break;
                        }
                    }
                }
                if (an->waitTrack >= 0 && (grp->tracks + an->waitTrack)->idAndFlags < 0) {
                    loop = 0;
                } else {
                    an->duration = 0;
                    an->waitTrack = -1;
                    pc = MenuScene_TrackAdvance(pc, an, kind, 0);
                }
                break;
            case 3: {
                u16 dur = pc[1];

                an->duration = -1;
                an->remainingFrames = dur;
                if (dur != 0) {
                    an->remainingFrames = dur - 1;
                    loop = 0;
                }
                pc = MenuScene_TrackAdvance(pc, an, kind, 1);
                break;
            }
            case 4:
            case 5:
            case 6:
            case 7:
            case 10: {
                u16 dur = pc[1];

                pc = MenuScene_TrackAdvance(pc, an, kind, 1);
                an->remainingFrames = dur;
                an->duration = dur;
                if (dur != 0) {
                    an->remainingFrames = dur - 1;
                    loop = 0;
                }
                break;
            }
            case 8:
                if (op & 0x800) {
                    an->loopCount = 1;
                } else if (an->loopCount <= 0) {
                    an->loopCount = pc[1];
                } else {
                    an->loopCount--;
                }
                if (an->loopCount > 0) {
                    pc = MenuScene_TrackJump(pc, an, root, an->loopStart, ofs, 0);
                } else {
                    pc = MenuScene_TrackAdvance(pc, an, kind, 0);
                    an->loopCount = 0;
                }
                break;
            case 9:
                pc = MenuScene_TrackAdvance(pc, an, kind, 0);
                an->loopStart = an->position;
                break;
            case 1:
                pc = MenuScene_TrackAdvance(pc, an, kind, 1);
                break;
            case 0:
                an->idAndFlags &= 0x3FFFFFFF;
                an->duration = -1;
                an->remainingFrames = 0;
                ret = 0;
                loop = 0;
                break;
            }
        } while (loop != 0);
        MenuScene_KeyPick(code, an, an->remainingFrames, an->duration);
    }
    return ret;
}

int TkMenuExecScene(int a, int idx)
{
    MenuScene *e = TkMenuIsStartScene(a, idx);
    MenuSceneBank *root;
    s32 *ofs;
    MenuTrackGroup *grp;
    MenuTrack *an;
    int n;
    int res;

    if (e == 0) {
        return 0;
    }
    res = 0;
    g_TkMenuSceneOffsetX = e->x;
    g_TkMenuSceneOffsetY = e->y;
    root = TkMenuGetSceneDataAdrs(a);
    ofs = (s32 *)((u8 *)root + root->commandTable);
    grp = (MenuTrackGroup *)((u8 *)root + (e->groupAndFlags & 0x3FFFFFFF));
    for (n = grp->count, an = grp->tracks; n > 0; n--, an++) {
        res |= MenuScene_TrackStep((u8 *)root, grp, an, ofs);
    }
    if (res == 0) {
        e->groupAndFlags &= 0xBFFFFFFF;
    }
    return res;
}

void TkMenuExecLayer(int a, int g)
{
    MenuSceneBank *root;
    s32 *p;
    s32 n;

    g = g < 0 ? 0 : (g < 16 ? g : 15);
    root = TkMenuGetSceneDataAdrs(a);
    if (root == 0 || root->layers[g] == 0) {
        return;
    }
    p = (s32 *)((u8 *)root + root->layers[g]);
    for (n = *p++; n != 0; n--) {
        TkMenuExecScene(a, *p++);
    }
}

void TOMenuExecLayerHandle(int a, int g, int idx)
{
    MenuSceneBank *root;
    s32 *p;
    s32 n;

    g = g < 0 ? 0 : (g < 16 ? g : 15);
    root = TkMenuGetSceneDataAdrs(a);
    if (root == 0 || root->layers[g] == 0) {
        return;
    }
    p = (s32 *)((u8 *)root + root->layers[g]);
    for (n = *p++; n != 0; n--) {
        if (idx == *p++) {
            TkMenuExecScene(a, idx);
        }
    }
}

int TkMenuGetSceneOffsetX(int a, int idx)
{
    MenuSceneBank *base;

    if (idx == 0) {
        return 0;
    }
    base = TkMenuGetSceneDataAdrs(a);
    if (base == 0) {
        return 0;
    }
    return MENU_SCENE(base, idx)->x;
}

int TkMenuGetSceneOffsetY(int a, int idx)
{
    MenuSceneBank *base;

    if (idx == 0) {
        return 0;
    }
    base = TkMenuGetSceneDataAdrs(a);
    if (base == 0) {
        return 0;
    }
    return MENU_SCENE(base, idx)->y;
}

void TkMenuSetSceneOffset(int a, int idx, int v0, int v1)
{
    MenuSceneBank *base;
    MenuScene *e;

    if (idx != 0) {
        base = TkMenuGetSceneDataAdrs(a);
        if (base != 0) {
            e = MENU_SCENE(base, idx);
            e->x = v0;
            e->y = v1;
        }
    }
}

int TkMenuGetSceneHandle(int a, const char *name)
{
    MenuSceneBank *root;
    const u8 *c;
    u8 ch;
    u32 h;
    s32 *p;
    int n;

    a = a < 0 ? 0 : (a < 8 ? a : 7);
    root = TkMenuGetSceneDataAdrs(a);
    if (root == 0) {
        return 0;
    }
    h = 0;
    c = (const u8 *)name;
    while ((ch = *c++) != 0) {
        h ^= ch;
    }
    p = (s32 *)(sptr)root->sceneBuckets[h & 0xF];
    if (p != 0) {
        p = (s32 *)((u8 *)p + (uptr)root);
        for (n = *p++; n != 0; n--, p += sizeof(MenuScene) / sizeof(*p)) {
            MenuScene *scene = (MenuScene *)p;
            if (func_002F05E8((u8 *)root + scene->nameOffset, name) == 0) {
                return (u8 *)scene - (u8 *)root;
            }
        }
    }
    return 0;
}

u32 TkMenuGetParam(int a, int idx)
{
    MenuScene *scene;

    if (idx < 0) {
        return 0;
    }
    scene = (MenuScene *)TkMenuGetSceneDataAdrs(a);
    if (scene == 0) {
        return 0;
    }
    scene = MENU_SCENE(scene, idx);
    return scene->groupAndFlags;
}

int TkMenuGetParamOffset(int a, int idx, int i)
{
    MenuParameter *param;
    int ret;

    if (idx < 0) {
        return 0;
    }
    param = (MenuParameter *)TkMenuGetSceneDataAdrs(a);
    if (param == 0) {
        ret = 0;
    } else {
        param = (MenuParameter *)((u8 *)param + idx);
        ret = *(param->values + i);
    }
    return ret;
}

int TkMenuGetParamHandle(int a, const char *name)
{
    MenuSceneBank *root;
    const u8 *c;
    u8 ch;
    u32 h;
    u32 *p;
    int n;
    u32 w;
    int step;

    a = a < 0 ? 0 : (a < 8 ? a : 7);
    root = TkMenuGetSceneDataAdrs(a);
    if (root == 0) {
        return 0;
    }
    h = 0;
    c = (const u8 *)name;
    while ((ch = *c++) != 0) {
        h ^= ch;
    }
    p = (u32 *)(sptr)root->parameterBuckets[h & 0xF];
    if (p != 0) {
        p = (u32 *)((u8 *)p + (uptr)root);
        for (n = *p++; n != 0; n--) {
            w = ((MenuParameter *)p)->nameAndCount;
            if (func_002F05E8((u8 *)root + (w & 0xFFFFFF), name) == 0) {
                return (u8 *)p - (u8 *)root;
            }
            step = (w >> 24) + 1;
            p += step;
        }
    }
    return 0;
}

void TkMenuInitSeq(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        TkMenuSetSceneDataAdrs(i, 0);
    }
}
