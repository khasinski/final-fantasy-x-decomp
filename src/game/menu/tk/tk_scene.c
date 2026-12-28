/* tu_237 0x20ec90-0x210340: medium; ~Tk (config/tu_map.tsv) */
/* Player for the 2D layout scenes of the menus. A scene is a group of tracks with small command lists: wait, loop and
 * draw a rectangle, line, shape or animation, blended between two keys in place, size and colour. There are 3 data
 * banks (system, menu, battle), loaded by meswin_main.c. to_seq.c starts, stops and draws the scenes by name;
 * to_seq_param.c reads named layout values (positions, rectangles, colours) from the same banks. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/battle_menu_ext.h"

/* Commands of a track; the primitives 4 to 7 and 10 are the kinds of UiPrim.flags. */
enum {
    TRACK_END,
    TRACK_NOP,
    TRACK_WAIT_TRACK, /* until the track with this id has ended */
    TRACK_DELAY,
    TRACK_RECT,
    TRACK_LINE,
    TRACK_LAYOUT,
    TRACK_MESSAGE,
    TRACK_LOOP, /* back to the loop start */
    TRACK_LOOP_START,
    TRACK_FUNCTION
};

#define TRACK_LOOP_FOREVER 0x800 /* in the TRACK_LOOP command */

/* MenuScene.groupAndFlags and MenuTrack.idAndFlags */
#define SCENE_STARTED 0x80000000
#define SCENE_RUNNING 0x40000000
#define SCENE_OFFSET_MASK 0x3FFFFFFF

MenuSceneBank *TkMenuGetSceneDataAdrs(int bank)
{
    return g_TkMenuSceneBankTable[bank];
}

void TkMenuSetSceneDataAdrs(int bank, void *data)
{
    g_TkMenuSceneBankTable[bank] = data;
}

MenuScene *TkMenuGetSceneRecord(int bank, int handle)
{
    MenuSceneBank *data;

    if (handle != 0) {
        data = TkMenuGetSceneDataAdrs(bank);
        if (data != 0) {
            return MENU_SCENE(data, handle);
        }
    }
    return 0;
}

MenuScene *MenuScene_ResetGroup(int bank, int handle, int start)
{
    MenuScene *scene = TkMenuGetSceneRecord(bank, handle);
    MenuTrackGroup *group;
    MenuTrack *track;
    int count;

    if (scene != 0) {
        scene->groupAndFlags &= SCENE_OFFSET_MASK;
        group = (MenuTrackGroup *)((u8 *)TkMenuGetSceneDataAdrs(bank) + (scene->groupAndFlags & SCENE_OFFSET_MASK));
        for (count = group->count, track = group->tracks; count > 0; count--, track++) {
            if (!start) {
                track->idAndFlags &= SCENE_OFFSET_MASK;
            } else {
                track->idAndFlags |= SCENE_STARTED;
            }
            track->position = 0;
            track->previousPosition = 0;
            track->waitTrack = -1;
            track->remainingFrames = 0;
            track->loopStart = 0;
            track->loopCount = 0;
        }
    }
    return scene;
}

void TkMenuStartScene(int bank, int handle)
{
    MenuScene *scene = MenuScene_ResetGroup(bank, handle, 1);

    if (scene != 0) {
        scene->groupAndFlags |= SCENE_STARTED | SCENE_RUNNING;
    }
}

void TkMenuStopScene(int bank, int handle)
{
    MenuScene *scene = MenuScene_ResetGroup(bank, handle, 0);

    if (scene != 0) {
        scene->groupAndFlags &= SCENE_OFFSET_MASK;
    }
}

MenuScene *TkMenuIsStartScene(int bank, int handle)
{
    MenuScene *scene = TkMenuGetSceneRecord(bank, handle);

    if (scene && (scene->groupAndFlags & SCENE_STARTED)) {
        return scene;
    }
    return 0;
}

MenuScene *TkMenuIsTermScene(int bank, int handle)
{
    MenuScene *scene = TkMenuGetSceneRecord(bank, handle);

    if (scene && !(scene->groupAndFlags & SCENE_RUNNING)) {
        return scene;
    }
    return 0;
}

void MenuScene_KeyLerp(u16 flags, UiPrim *from, UiPrim *to, float ratio)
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
    case TRACK_END:
    case TRACK_NOP:
    case TRACK_WAIT_TRACK:
    case TRACK_DELAY:
    case TRACK_LOOP:
    case TRACK_LOOP_START:
        return;
    }
    if (from == to) {
        col0 = from->col0;
        col1 = from->col1;
    } else {
        u32 fromCol0 = from->col0;
        u32 toCol0 = to->col0;
        u32 fromCol1, toCol1;
        int red = fromCol0 & 0xFF;
        int green = (fromCol0 >> 8) & 0xFF;
        int blue = (fromCol0 >> 16) & 0xFF;
        int alpha = fromCol0 >> 24;
        int toRed = toCol0 & 0xFF;
        int toGreen = (toCol0 >> 8) & 0xFF;
        int toBlue = (toCol0 >> 16) & 0xFF;
        int toAlpha = toCol0 >> 24;

        if (toRed != red) {
            red = (int)(toRed * (1.0f - ratio) + red * ratio);
        }
        if (toGreen != green) {
            green = (int)(toGreen * (1.0f - ratio) + green * ratio);
        }
        if (toBlue != blue) {
            blue = (int)(toBlue * (1.0f - ratio) + blue * ratio);
        }
        if (toAlpha != alpha) {
            alpha = (int)(toAlpha * (1.0f - ratio) + alpha * ratio);
        }
        col0 = red | (green << 8) | (blue << 16) | (alpha << 24);
        fromCol1 = from->col1;
        toCol1 = to->col1;
        red = fromCol1 & 0xFF;
        green = (fromCol1 >> 8) & 0xFF;
        blue = (fromCol1 >> 16) & 0xFF;
        alpha = fromCol1 >> 24;
        toRed = toCol1 & 0xFF;
        toGreen = (toCol1 >> 8) & 0xFF;
        toBlue = (toCol1 >> 16) & 0xFF;
        toAlpha = toCol1 >> 24;
        if (toRed != red) {
            red = (int)(toRed * (1.0f - ratio) + red * ratio);
        }
        if (toGreen != green) {
            green = (int)(toGreen * (1.0f - ratio) + green * ratio);
        }
        if (toBlue != blue) {
            blue = (int)(toBlue * (1.0f - ratio) + blue * ratio);
        }
        if (toAlpha != alpha) {
            alpha = (int)(toAlpha * (1.0f - ratio) + alpha * ratio);
        }
        col1 = red | (green << 8) | (blue << 16) | (alpha << 24);
    }
    x = UI_LERP(from->x, to->x, ratio);
    y = UI_LERP(from->y, to->y, ratio);
    if (flags & UI_PRIM_SCREEN) {
        x += g_TkMenuSceneOffsetX;
        y += g_TkMenuSceneOffsetY;
    }
    switch (kind) {
    case TRACK_RECT: {
        int x2 = UI_LERP(from->x2, to->x2, ratio);
        int y2 = UI_LERP(from->y2, to->y2, ratio);

        rect.col0 = col0;
        rect.col1 = col1;
        rect.x = x;
        rect.y = y;
        rect.x2 = x2;
        rect.y2 = y2;
        TOSeqDrawRect(&rect);
        break;
    }
    case TRACK_LINE: {
        int x2 = UI_LERP(from->x2, to->x2, ratio);
        int y2 = UI_LERP(from->y2, to->y2, ratio);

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
    case TRACK_LAYOUT: {
        int toLayout = to->layout.u;
        int fromLayout = from->layout.u;
        int layout;
        int x2;
        int y2;

        if (toLayout == fromLayout) {
            layout = fromLayout;
        } else {
            layout = (int)(toLayout * (1.0f - ratio) + fromLayout * ratio);
        }
        x2 = UI_LERP(from->x2, to->x2, ratio);
        y2 = UI_LERP(from->y2, to->y2, ratio);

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
    case TRACK_MESSAGE: {
        int x2 = UI_LERP(from->x2, to->x2, ratio);
        int y2 = UI_LERP(from->y2, to->y2, ratio);
        int layout = UI_LERP(from->layout.s, to->layout.s, ratio);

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
    case TRACK_FUNCTION: {
        int layout = UI_LERP(from->layout.s, to->layout.s, ratio);
        int p16 = UI_LERP(from->p16, to->p16, ratio);
        int p18 = UI_LERP(from->p18, to->p18, ratio);
        int x2 = UI_LERP(from->x2, to->x2, ratio);
        int y2 = UI_LERP(from->y2, to->y2, ratio);
        int anim = UI_LERP(from->anim, to->anim, ratio);
        int p1E = UI_LERP(from->p1E, to->p1E, ratio);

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

/* Weight of the old key: 1 at the start of the blend, 0 at the end. */
float MenuScene_KeyEase(u16 mode, int remaining, int duration)
{
    float ratio = (float)remaining / (float)duration;

    if (duration) {
        switch (mode & UI_PRIM_EASE) {
        case 0x1000: /* linear */
            break;
        case 0x2000: /* fast at the end */
            ratio = 1.0f - ratio;
            ratio = ratio * ratio;
            ratio = 1.0f - ratio;
            break;
        case 0x3000: /* slow at the end */
            ratio = ratio * ratio;
            break;
        case 0x4000: /* cosine */
            ratio = 1.0f - ratio;
            ratio *= 3.14159265358979323846f;
            if (ratio > 3.14159265358979323846f) {
                ratio = 3.14159265358979323846f;
            }
            if (ratio < 0.0f) {
                ratio = 0.0f;
            }
            ratio = cosf(ratio) + 1.0f;
            ratio *= 0.5f;
            break;
        }
    } else {
        ratio = 1.0f;
    }
    return ratio;
}

void MenuScene_KeyPick(u16 *code, MenuTrack *track, int remaining, int duration)
{
    UiPrim *cur = (UiPrim *)&code[track->position]; /* DEBT(CAST): primitives are stored inline in the command stream */
    UiPrim *prev = (UiPrim *)&code[track->previousPosition];
    u16 curFlags = cur->flags;
    u16 prevFlags = prev->flags;
    float ratio;

    if (track->duration < 0) {
        MenuScene_KeyLerp(prevFlags, prev, prev, 0.0f);
        return;
    }
    if (remaining == 0) {
        MenuScene_KeyLerp(curFlags, cur, cur, 0.0f);
        return;
    }
    if (remaining == duration) {
        MenuScene_KeyLerp(prevFlags, prev, prev, 0.0f);
        return;
    }
    ratio = MenuScene_KeyEase(prevFlags, remaining, duration);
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

u16 *MenuScene_TrackAdvance(u16 *pc, MenuTrack *track, int op, int savePrevious)
{
    u16 *next = pc + g_TkMenuSceneOpLengthTable[op];

    if (savePrevious) {
        track->previousPosition = track->position;
    }
    track->position += g_TkMenuSceneOpLengthTable[op];
    return next;
}

u16 *MenuScene_TrackJump(u16 *pc, MenuTrack *track, u8 *root, int position, s32 *commands, int savePrevious)
{
    if (savePrevious) {
        track->previousPosition = track->position;
    }
    track->position = position;
    return (u16 *)(root + commands[track->idAndFlags]) + position;
}

int MenuScene_TrackStep(u8 *root, MenuTrackGroup *group, MenuTrack *track, s32 *commands)
{
    int running = 1;
    int loop = 1;
    u16 *code = (u16 *)(root + commands[track->idAndFlags]);
    u16 *pc = code + track->position;

    if (track->remainingFrames != 0) {
        track->remainingFrames--;
        MenuScene_KeyPick(code, track, track->remainingFrames, track->duration);
    } else {
        do {
            u16 op = *pc;
            int kind = op & UI_PRIM_KIND;

            switch (kind) {
            case TRACK_WAIT_TRACK:
                track->duration = -1;
                track->remainingFrames = 0;
                if (track->waitTrack < 0) {
                    u32 count = group->count;
                    MenuTrack *other = group->tracks;
                    u16 id = pc[1];
                    u32 i;

                    for (i = 0; i < count; i++, other++) {
                        if (id == (other->idAndFlags & SCENE_OFFSET_MASK)) {
                            track->waitTrack = i;
                            break;
                        }
                    }
                }
                if (track->waitTrack >= 0 && (group->tracks + track->waitTrack)->idAndFlags < 0) {
                    loop = 0;
                } else {
                    track->duration = 0;
                    track->waitTrack = -1;
                    pc = MenuScene_TrackAdvance(pc, track, kind, 0);
                }
                break;
            case TRACK_DELAY: {
                u16 duration = pc[1];

                track->duration = -1;
                track->remainingFrames = duration;
                if (duration != 0) {
                    track->remainingFrames = duration - 1;
                    loop = 0;
                }
                pc = MenuScene_TrackAdvance(pc, track, kind, 1);
                break;
            }
            case TRACK_RECT:
            case TRACK_LINE:
            case TRACK_LAYOUT:
            case TRACK_MESSAGE:
            case TRACK_FUNCTION: {
                u16 duration = pc[1];

                pc = MenuScene_TrackAdvance(pc, track, kind, 1);
                track->remainingFrames = duration;
                track->duration = duration;
                if (duration != 0) {
                    track->remainingFrames = duration - 1;
                    loop = 0;
                }
                break;
            }
            case TRACK_LOOP:
                if (op & TRACK_LOOP_FOREVER) {
                    track->loopCount = 1;
                } else if (track->loopCount <= 0) {
                    track->loopCount = pc[1];
                } else {
                    track->loopCount--;
                }
                if (track->loopCount > 0) {
                    pc = MenuScene_TrackJump(pc, track, root, track->loopStart, commands, 0);
                } else {
                    pc = MenuScene_TrackAdvance(pc, track, kind, 0);
                    track->loopCount = 0;
                }
                break;
            case TRACK_LOOP_START:
                pc = MenuScene_TrackAdvance(pc, track, kind, 0);
                track->loopStart = track->position;
                break;
            case TRACK_NOP:
                pc = MenuScene_TrackAdvance(pc, track, kind, 1);
                break;
            case TRACK_END:
                track->idAndFlags &= SCENE_OFFSET_MASK;
                track->duration = -1;
                track->remainingFrames = 0;
                running = 0;
                loop = 0;
                break;
            }
        } while (loop != 0);
        MenuScene_KeyPick(code, track, track->remainingFrames, track->duration);
    }
    return running;
}

int TkMenuExecScene(int bank, int handle)
{
    MenuScene *scene = TkMenuIsStartScene(bank, handle);
    MenuSceneBank *root;
    s32 *commands;
    MenuTrackGroup *group;
    MenuTrack *track;
    int count;
    int running;

    if (scene == 0) {
        return 0;
    }
    running = 0;
    g_TkMenuSceneOffsetX = scene->x;
    g_TkMenuSceneOffsetY = scene->y;
    root = TkMenuGetSceneDataAdrs(bank);
    commands = (s32 *)((u8 *)root + root->commandTable);
    group = (MenuTrackGroup *)((u8 *)root + (scene->groupAndFlags & SCENE_OFFSET_MASK));
    for (count = group->count, track = group->tracks; count > 0; count--, track++) {
        running |= MenuScene_TrackStep((u8 *)root, group, track, commands);
    }
    if (running == 0) {
        scene->groupAndFlags &= ~SCENE_RUNNING;
    }
    return running;
}

void TkMenuExecLayer(int bank, int layer)
{
    MenuSceneBank *root;
    s32 *handles;
    s32 count;

    layer = layer < 0 ? 0 : (layer < 16 ? layer : 15);
    root = TkMenuGetSceneDataAdrs(bank);
    if (root == 0 || root->layers[layer] == 0) {
        return;
    }
    handles = (s32 *)((u8 *)root + root->layers[layer]);
    for (count = *handles++; count != 0; count--) {
        TkMenuExecScene(bank, *handles++);
    }
}

void TOMenuExecLayerHandle(int bank, int layer, int handle)
{
    MenuSceneBank *root;
    s32 *handles;
    s32 count;

    layer = layer < 0 ? 0 : (layer < 16 ? layer : 15);
    root = TkMenuGetSceneDataAdrs(bank);
    if (root == 0 || root->layers[layer] == 0) {
        return;
    }
    handles = (s32 *)((u8 *)root + root->layers[layer]);
    for (count = *handles++; count != 0; count--) {
        if (handle == *handles++) {
            TkMenuExecScene(bank, handle);
        }
    }
}

int TkMenuGetSceneOffsetX(int bank, int handle)
{
    MenuSceneBank *data;

    if (handle == 0) {
        return 0;
    }
    data = TkMenuGetSceneDataAdrs(bank);
    if (data == 0) {
        return 0;
    }
    return MENU_SCENE(data, handle)->x;
}

int TkMenuGetSceneOffsetY(int bank, int handle)
{
    MenuSceneBank *data;

    if (handle == 0) {
        return 0;
    }
    data = TkMenuGetSceneDataAdrs(bank);
    if (data == 0) {
        return 0;
    }
    return MENU_SCENE(data, handle)->y;
}

void TkMenuSetSceneOffset(int bank, int handle, int x, int y)
{
    MenuSceneBank *data;
    MenuScene *scene;

    if (handle != 0) {
        data = TkMenuGetSceneDataAdrs(bank);
        if (data != 0) {
            scene = MENU_SCENE(data, handle);
            scene->x = x;
            scene->y = y;
        }
    }
}

int TkMenuGetSceneHandle(int bank, const char *name)
{
    MenuSceneBank *root;
    const u8 *s;
    u8 ch;
    u32 hash;
    s32 *bucket;
    int count;

    bank = bank < 0 ? 0 : (bank < 8 ? bank : 7);
    root = TkMenuGetSceneDataAdrs(bank);
    if (root == 0) {
        return 0;
    }
    hash = 0;
    s = (const u8 *)name;
    while ((ch = *s++) != 0) {
        hash ^= ch;
    }
    bucket = (s32 *)(sptr)root->sceneBuckets[hash & 0xF];
    if (bucket != 0) {
        bucket = (s32 *)((u8 *)bucket + (uptr)root);
        for (count = *bucket++; count != 0; count--, bucket += sizeof(MenuScene) / sizeof(*bucket)) {
            MenuScene *scene = (MenuScene *)bucket;
            if (strcmp((u8 *)root + scene->nameOffset, name) == 0) {
                return (u8 *)scene - (u8 *)root;
            }
        }
    }
    return 0;
}

u32 TkMenuGetParam(int bank, int handle)
{
    MenuScene *scene;

    if (handle < 0) {
        return 0;
    }
    scene = (MenuScene *)TkMenuGetSceneDataAdrs(bank);
    if (scene == 0) {
        return 0;
    }
    scene = MENU_SCENE(scene, handle);
    return scene->groupAndFlags;
}

int TkMenuGetParamOffset(int bank, int handle, int index)
{
    MenuParameter *param;
    int value;

    if (handle < 0) {
        return 0;
    }
    param = (MenuParameter *)TkMenuGetSceneDataAdrs(bank);
    if (param == 0) {
        value = 0;
    } else {
        param = (MenuParameter *)((u8 *)param + handle);
        value = *(param->values + index);
    }
    return value;
}

int TkMenuGetParamHandle(int bank, const char *name)
{
    MenuSceneBank *root;
    const u8 *s;
    u8 ch;
    u32 hash;
    u32 *bucket;
    int count;
    u32 nameAndCount;
    int step;

    bank = bank < 0 ? 0 : (bank < 8 ? bank : 7);
    root = TkMenuGetSceneDataAdrs(bank);
    if (root == 0) {
        return 0;
    }
    hash = 0;
    s = (const u8 *)name;
    while ((ch = *s++) != 0) {
        hash ^= ch;
    }
    bucket = (u32 *)(sptr)root->parameterBuckets[hash & 0xF];
    if (bucket != 0) {
        bucket = (u32 *)((u8 *)bucket + (uptr)root);
        for (count = *bucket++; count != 0; count--) {
            nameAndCount = ((MenuParameter *)bucket)->nameAndCount;
            if (strcmp((u8 *)root + (nameAndCount & 0xFFFFFF), name) == 0) {
                return (u8 *)bucket - (u8 *)root;
            }
            step = (nameAndCount >> 24) + 1;
            bucket += step;
        }
    }
    return 0;
}

void TkMenuInitSeq(void)
{
    int bank;

    for (bank = 0; bank < 8; bank++) {
        TkMenuSetSceneDataAdrs(bank, 0);
    }
}

#ifndef FFX_PARTIAL_EE
/* Number of u16 words by which MenuScene_TrackAdvance moves the PC. */
u8 g_TkMenuSceneOpLengthTable[TRACK_FUNCTION + 1] PAL_DATA("track_lengths") = {
    [TRACK_END] = 2,
    [TRACK_NOP] = 2,
    [TRACK_WAIT_TRACK] = 2,
    [TRACK_DELAY] = 2,
    [TRACK_RECT] = 10,
    [TRACK_LINE] = 10,
    [TRACK_LAYOUT] = 12,
    [TRACK_MESSAGE] = 12,
    [TRACK_LOOP] = 2,
    [TRACK_LOOP_START] = 2,
    [TRACK_FUNCTION] = 16
};
#endif
