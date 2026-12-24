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
    UiPrim rect;
    UiPrim line;
    UiPrim layoutPrim;
    UiPrim mes;
    UiPrim func;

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
        u32 aCol0 = a->col0;
        u32 bCol0 = b->col0;
        u32 aCol1, bCol1;
        int red = aCol0 & 0xFF;
        int green = (aCol0 >> 8) & 0xFF;
        int blue = (aCol0 >> 16) & 0xFF;
        int alpha = aCol0 >> 24;
        int bRed = bCol0 & 0xFF;
        int bGreen = (bCol0 >> 8) & 0xFF;
        int bBlue = (bCol0 >> 16) & 0xFF;
        int bAlpha = bCol0 >> 24;

        if (bRed != red) {
            red = (int)(bRed * (1.0f - t) + red * t);
        }
        if (bGreen != green) {
            green = (int)(bGreen * (1.0f - t) + green * t);
        }
        if (bBlue != blue) {
            blue = (int)(bBlue * (1.0f - t) + blue * t);
        }
        if (bAlpha != alpha) {
            alpha = (int)(bAlpha * (1.0f - t) + alpha * t);
        }
        col0 = red | (green << 8) | (blue << 16) | (alpha << 24);
        aCol1 = a->col1;
        bCol1 = b->col1;
        red = aCol1 & 0xFF;
        green = (aCol1 >> 8) & 0xFF;
        blue = (aCol1 >> 16) & 0xFF;
        alpha = aCol1 >> 24;
        bRed = bCol1 & 0xFF;
        bGreen = (bCol1 >> 8) & 0xFF;
        bBlue = (bCol1 >> 16) & 0xFF;
        bAlpha = bCol1 >> 24;
        if (bRed != red) {
            red = (int)(bRed * (1.0f - t) + red * t);
        }
        if (bGreen != green) {
            green = (int)(bGreen * (1.0f - t) + green * t);
        }
        if (bBlue != blue) {
            blue = (int)(bBlue * (1.0f - t) + blue * t);
        }
        if (bAlpha != alpha) {
            alpha = (int)(bAlpha * (1.0f - t) + alpha * t);
        }
        col1 = red | (green << 8) | (blue << 16) | (alpha << 24);
    }
    x = UI_LERP(a->x, b->x, t);
    y = UI_LERP(a->y, b->y, t);
    if (flags & UI_PRIM_SCREEN) {
        x += g_TkMenuSceneOffsetX;
        y += g_TkMenuSceneOffsetY;
    }
    switch (kind) {
    case 4: {
        int x2 = UI_LERP(a->x2, b->x2, t);
        int y2 = UI_LERP(a->y2, b->y2, t);

        rect.col0 = col0;
        rect.col1 = col1;
        rect.x = x;
        rect.y = y;
        rect.x2 = x2;
        rect.y2 = y2;
        TOSeqDrawRect(&rect);
        break;
    }
    case 5: {
        int x2 = UI_LERP(a->x2, b->x2, t);
        int y2 = UI_LERP(a->y2, b->y2, t);

        if (flags & UI_PRIM_SCREEN) {
            x2 += g_TkMenuSceneOffsetX;
            y2 += g_TkMenuSceneOffsetY;
        }
        line.col0 = col0;
        line.col1 = col1;
        line.x = x;
        line.y = y;
        line.x2 = x2;
        line.y2 = y2;
        TOMkpUiPrimLine(&line);
        break;
    }
    case 6: {
        int bLayout = b->layout.u;
        int aLayout = a->layout.u;
        int layout;
        int x2;
        int y2;

        if (bLayout == aLayout) {
            layout = aLayout;
        } else {
            layout = (int)(bLayout * (1.0f - t) + aLayout * t);
        }
        x2 = UI_LERP(a->x2, b->x2, t);
        y2 = UI_LERP(a->y2, b->y2, t);

        layoutPrim.col0 = col0;
        layoutPrim.col1 = col1;
        layoutPrim.x = x;
        layoutPrim.y = y;
        layoutPrim.x2 = x2;
        layoutPrim.y2 = y2;
        layoutPrim.layout.s = layout;
        TOMakePktSeqPrimLayout(&layoutPrim);
        break;
    }
    case 7: {
        int x2 = UI_LERP(a->x2, b->x2, t);
        int y2 = UI_LERP(a->y2, b->y2, t);
        int layout = UI_LERP(a->layout.s, b->layout.s, t);

        mes.col0 = col0;
        mes.col1 = col1;
        mes.x = x;
        mes.y = y;
        mes.x2 = x2;
        mes.y2 = y2;
        mes.layout.s = layout;
        TOMakePktSeqPrimMes(&mes);
        break;
    }
    case 10: {
        int layout = UI_LERP(a->layout.s, b->layout.s, t);
        int p16 = UI_LERP(a->p16, b->p16, t);
        int p18 = UI_LERP(a->p18, b->p18, t);
        int x2 = UI_LERP(a->x2, b->x2, t);
        int y2 = UI_LERP(a->y2, b->y2, t);
        int anim = UI_LERP(a->anim, b->anim, t);
        int p1E = UI_LERP(a->p1E, b->p1E, t);

        func.col0 = col0;
        func.col1 = col1;
        func.x = x;
        func.y = y;
        func.x2 = x2;
        func.y2 = y2;
        func.layout.s = layout;
        func.p16 = p16;
        func.p18 = p18;
        func.anim = anim;
        func.p1E = p1E;
        TOMakePktSeqPrimFunc(&func);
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
            t = cosf(t) + 1.0f;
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
    u16 curFlags = cur->flags;
    u16 prevFlags = prev->flags;
    float ratio;

    if (an->duration < 0) {
        MenuScene_KeyLerp(prevFlags, prev, prev, 0.0f);
        return;
    }
    if (t == 0) {
        MenuScene_KeyLerp(curFlags, cur, cur, 0.0f);
        return;
    }
    if (t == dur) {
        MenuScene_KeyLerp(prevFlags, prev, prev, 0.0f);
        return;
    }
    ratio = MenuScene_KeyEase(prevFlags, t, dur);
    if ((curFlags & UI_PRIM_KIND) == (prevFlags & UI_PRIM_KIND)) {
        MenuScene_KeyLerp(curFlags, prev, cur, ratio);
        return;
    }
    if (ratio >= 0.5f) {
        MenuScene_KeyLerp(prevFlags, prev, prev, 0.0f);
        return;
    }
    MenuScene_KeyLerp(curFlags, cur, cur, 0.0f);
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

void TkMenuSetSceneOffset(int a, int idx, int x, int y)
{
    MenuSceneBank *base;
    MenuScene *e;

    if (idx != 0) {
        base = TkMenuGetSceneDataAdrs(a);
        if (base != 0) {
            e = MENU_SCENE(base, idx);
            e->x = x;
            e->y = y;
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
            if (strcmp((u8 *)root + scene->nameOffset, name) == 0) {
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
            if (strcmp((u8 *)root + (w & 0xFFFFFF), name) == 0) {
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
