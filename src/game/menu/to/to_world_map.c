/* tu_249 0x224430-0x224930: medium; ~TkMenuCtrlWorldMap (config/tu_map.tsv) */
/* The world map screen of the menu, registered as menu 0x17. It reads the map picture from disc, fades it in, and
 * shows it until the player presses cancel, then fades it out. On the picture it draws a marker at the map position
 * given by the event system and the name of the current place. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_layout.h"
#include "ffx/op_pad.h"
#include "ffx/gs_psm.h"
#include "ffx/globals.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_vram.h"
#include "ffx/menu_work_addr.h"

enum {
    MAP_INIT, MAP_WAIT_DVD, MAP_READ, MAP_UPLOAD, MAP_OPEN, MAP_FADE_IN,
    MAP_ENABLE_INPUT, MAP_WAIT_CANCEL, MAP_STOP_MARKER, MAP_FADE_OUT, MAP_CLOSE
};

enum {
    MAP_FILE_GROUP = 0x12,
    MAP_IMAGE_FILE = 0x17,
    MAP_TEXTURE_BLOCK = TO_VRAM_SUMMON_FACE,
    MAP_LAYER = 7,
    MAP_OPAQUE = 128,
    MAP_FADE_STEP = 6,
    MAP_NEUTRAL_CHANNEL = 128,
    MAP_NEUTRAL_RGB = 0x808080,
    MAP_MARKER_Y_OFFSET = 16,
    MAP_PLACE_ICON = 0xef
};

#ifdef FFX_MSG_EARLY
void TOReadMessageFileAsync(int id, void *buf, int unused);
#endif

void TkMenuCtrlWorldMap(Task *window)
{
    s32 *state = &window->control.step;
    u16 trigger;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    trigger = TOMenuGetControlPadTrg();
    switch (window->control.step) {
    case MAP_INIT:
        *state = MAP_WAIT_DVD;
        break;
    case MAP_WAIT_DVD:
        if (TODVDFileReadPoll() == 0) {
            *state = MAP_READ;
        }
        break;
    case MAP_READ:
#ifdef FFX_MSG_EARLY
        TOReadMessageFileAsync(MAP_IMAGE_FILE, TO_BUF_WORK, 0);
#else
        TODVDFileStartRead(MAP_FILE_GROUP, MAP_IMAGE_FILE, TO_BUF_WORK);
#endif
        *state = MAP_UPLOAD;
        break;
    case MAP_UPLOAD:
        if (TODVDFileReadPoll() == 0) {
            TOTransImageHL(TO_BUF_WORK, MAP_TEXTURE_BLOCK, SCE_GS_PSMT8, 0, 0, MENU_SCREEN_W, MENU_SCREEN_H);
            *state = MAP_OPEN;
        }
        break;
    case MAP_OPEN:
        TOMenuOpenWorldMapWindow();
        *state = MAP_FADE_IN;
        break;
    case MAP_FADE_IN:
        if (TkMenuWorldMapWindowGetAlpha() == MAP_OPAQUE) {
            *state = MAP_ENABLE_INPUT;
        }
        break;
    case MAP_ENABLE_INPUT:
        *state = MAP_WAIT_CANCEL;
        break;
    case MAP_WAIT_CANCEL:
        if (trigger & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            *state = MAP_STOP_MARKER;
        }
        break;
    case MAP_STOP_MARKER:
        TOSeqStopScene(1, g_TOMenuWorldMapSeqScene30);
        TkMenuWorldMapWindowSetAlphaStep(-MAP_FADE_STEP);
        *state = MAP_FADE_OUT;
        break;
    case MAP_FADE_OUT:
        if (TkMenuWorldMapWindowGetAlpha() == 0) {
            *state = MAP_CLOSE;
        }
        break;
    case MAP_CLOSE:
        MenuWorldMap_CloseWindow();
        TkMenuMainSleepMenu(TK_MENU_WORLD_MAP);
        break;
    }
}

void MenuWorldMap_DrawNop(void) {
}

void MenuWorldMap_RegistNop(void) {
}

void MenuWorldMap_ResetStep(Task *window) { window->control.step = 0; }

void MenuWorldMap_SleepNop(void) {
}

void MenuWorldMap_RemoveNop(void) {
}

Task * TOMenuOpenWorldMapWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    g_TOMenuWorldMapTask = window;
    window->canClose = 0;
    {
        s32 *step = &window->control.step;
        *step = 0;
    }
    MENU_MAP(window)->alpha = 0;
    window->onRegister = MenuWorldMap_WindowInitNop;
    window->update = Menu_FadeStep;
    window->draw = TOMenuDrawWorldMapWindow;
    window->layer = MAP_LAYER;
    MENU_MAP(window)->color[0] = MAP_NEUTRAL_CHANNEL;
    MENU_MAP(window)->color[1] = MAP_NEUTRAL_CHANNEL;
    MENU_MAP(window)->color[2] = MAP_NEUTRAL_CHANNEL;
    MENU_MAP(window)->alphaStep = MAP_FADE_STEP;
    TkMenuMainRegistWindow(window);
    return window;
}

void MenuWorldMap_CloseWindow(void)
{
    if (g_TOMenuWorldMapTask != 0) {
        g_TOMenuWorldMapTask->closeRequested = 1;
        g_TOMenuWorldMapTask = 0;
    }
}

void MenuWorldMap_WindowInitNop(Task *window) {
}

void Menu_FadeStep(Task *window) {
    MENU_MAP(window)->alpha += MENU_MAP(window)->alphaStep;
    if (MENU_MAP(window)->alpha < 0) {
        MENU_MAP(window)->alpha = 0;
    }
    if (MENU_MAP(window)->alpha > MAP_OPAQUE) {
        MENU_MAP(window)->alpha = MAP_OPAQUE;
    }
}

extern s32 g_TkMenuMainPlateAColor0;
extern s32 g_TkMenuMainPlateAColor1;
extern s32 g_TkMenuMainPlateBColor0;
extern s32 g_TkMenuMainPlateBColor1;

void TOMenuDrawWorldMapWindow(Task *window)
{
    int rgba;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    rgba = (window->data.map.alpha << 24) | MAP_NEUTRAL_RGB;
    TOMkpUIPicture(0, 0, rgba, rgba);
    if (window->data.map.alpha == MAP_OPAQUE) {
        int mapX = AtelGetItemMapX();
        int mapY = AtelGetItemMapY();
        int minX;
        int rightA;
        int rightB;
        int place;
        u8 *placeName;

        if (mapX != 0 || mapY != 0) {
            mapX /= 2;
            mapY = mapY / 2 - MAP_MARKER_Y_OFFSET;
            TOSeqStartScene(1, g_TOMenuWorldMapSeqScene30);
            TOSeqSetScenePosByName(1, g_TOMenuWorldMapSeqScene30, mapX, mapY);
        }
        if (g_TkMenuMainPlateAX < g_TkMenuMainPlateBX) {
            minX = g_TkMenuMainPlateAX;
        } else {
            minX = g_TkMenuMainPlateBX;
        }
        rightA = g_TkMenuMainPlateAX + g_TkMenuMainPlateAW;
        rightB = g_TkMenuMainPlateBX + g_TkMenuMainPlateBW;
        minX = (MENU_SCREEN_W - (((rightA < rightB) ? rightA : rightB) - minX)) / 2 - minX;
        TOMkpShapePair(MENU_SHAPE_PLACE_SUB_PLATE_A2, MENU_SHAPE_PLACE_SUB_PLATE_BAR_A2, g_TkMenuMainPlateAX + minX, g_TkMenuMainPlateAY, g_TkMenuMainPlateAW, g_TkMenuMainPlateAColor0, g_TkMenuMainPlateAColor1);
        TOMkpShapePair(MENU_SHAPE_PLACE_PLATE_A2, MENU_SHAPE_PLACE_PLATE_BAR_A2, g_TkMenuMainPlateBX + minX, g_TkMenuMainPlateBY, g_TkMenuMainPlateBW, g_TkMenuMainPlateBColor0, g_TkMenuMainPlateBColor1);
        TOMkpShapeXY(MAP_PLACE_ICON, g_TkMenuMainPlateBX + g_TkMenuMainPlateBIconOfsX + minX,
                     g_TkMenuMainPlateBY + g_TkMenuMainPlateBIconOfsY);
        place = AtelGetPlaceId();
#ifdef FFX_MSG_EARLY
        /* Early EE builds pass only the place. The later call sets a1 as well. */
        placeName = EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(place HOST_ONLY(, 0));
#else
        placeName = AtelGetSaveDicName(place, MsGetSaveConfigEnglish());
#endif
        TODrawPlainTextDefault(placeName, g_TkMenuMainPlateBX + g_TkMenuMainPlateBTextOfsX + minX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBTextOfsY);
    }
    TOMenuDrawKickTmp();
}

s32 TkMenuWorldMapWindowGetAlpha(void)
{
    return MENU_MAP(g_TOMenuWorldMapTask)->alpha;
}

void TkMenuWorldMapWindowSetAlphaStep(s32 step)
{
    MENU_MAP(g_TOMenuWorldMapTask)->alphaStep = step;
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuWorldMapProcs PAL_DATA("tk_world_map") = {
    .update = (int (*)())TkMenuCtrlWorldMap,
    .draw = (int (*)())MenuWorldMap_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))MenuWorldMap_RegistNop,
    .activate = (void (*)(V5Proc *, int))MenuWorldMap_ResetStep,
    .sleep = (void (*)(V5Proc *))MenuWorldMap_SleepNop,
    .remove = (void (*)(V5Proc *))MenuWorldMap_RemoveNop,
};
#endif
