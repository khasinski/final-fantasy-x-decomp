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
    case 0:
        *state = 1;
        break;
    case 1:
        if (TODVDFileReadPoll() == 0) {
            *state = 2;
        }
        break;
    case 2:
#ifdef FFX_MSG_EARLY
        TOReadMessageFileAsync(0x17, (void *)0x800000, 0);
#else
        TODVDFileStartRead(0x12, 0x17, (void *)0x800000);
#endif
        *state = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            TOTransImageHL((void *)0x800000, 0x3800, SCE_GS_PSMT8, 0, 0, 0x200, 0x1A0);
            *state = 4;
        }
        break;
    case 4:
        TOMenuOpenWorldMapWindow();
        *state = 5;
        break;
    case 5:
        if (TkMenuWorldMapWindowWord64() == 0x80) {
            *state = 6;
        }
        break;
    case 6:
        *state = 7;
        break;
    case 7:
        if (trigger & OP_PAD_CROSS) {
            PLAY_SE(0x80000004);
            *state = 8;
        }
        break;
    case 8:
        TOSeqStopScene(1, g_TOMenuWorldMapSeqScene30);
        TkMenuWorldMapWindowSetWord68(-6);
        *state = 9;
        break;
    case 9:
        if (TkMenuWorldMapWindowWord64() == 0) {
            *state = 10;
        }
        break;
    case 10:
        MenuWorldMap_CloseWindow();
        TkMenuMainSleepMenu(0x17);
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
    window->layer = 0x7;
    MENU_MAP(window)->color[0] = 0x80;
    MENU_MAP(window)->color[1] = 0x80;
    MENU_MAP(window)->color[2] = 0x80;
    MENU_MAP(window)->alphaStep = 0x6;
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
    if (MENU_MAP(window)->alpha > 0x80) {
        MENU_MAP(window)->alpha = 0x80;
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
    rgba = (window->data.map.alpha << 24) | 0x808080;
    TOMkpUIPicture(0, 0, rgba, rgba);
    if (window->data.map.alpha == 0x80) {
        int mapX = AtelGetItemMapX();
        int mapY = AtelGetItemMapY();
        int minX;
        int rightA;
        int rightB;
        int place;
        u8 *placeName;

        if (mapX != 0 || mapY != 0) {
            mapX /= 2;
            mapY = mapY / 2 - 0x10;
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
        minX = (0x200 - (((rightA < rightB) ? rightA : rightB) - minX)) / 2 - minX;
        TOMkpShapePair(MENU_SHAPE_PLACE_SUB_PLATE_A2, MENU_SHAPE_PLACE_SUB_PLATE_BAR_A2, g_TkMenuMainPlateAX + minX, g_TkMenuMainPlateAY, g_TkMenuMainPlateAW, g_TkMenuMainPlateAColor0, g_TkMenuMainPlateAColor1);
        TOMkpShapePair(MENU_SHAPE_PLACE_PLATE_A2, MENU_SHAPE_PLACE_PLATE_BAR_A2, g_TkMenuMainPlateBX + minX, g_TkMenuMainPlateBY, g_TkMenuMainPlateBW, g_TkMenuMainPlateBColor0, g_TkMenuMainPlateBColor1);
        TOMkpShapeXY(0xEF, g_TkMenuMainPlateBX + g_TkMenuMainPlateBIconOfsX + minX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBIconOfsY);
        place = AtelGetPlaceId();
#ifdef FFX_MSG_EARLY
        placeName = EE_PROTO(u8 *(*)(int), AtelGetSaveDicName)(place HOST_ONLY(, 0));
#else
        placeName = AtelGetSaveDicName(place, MsGetSaveConfigEnglish());
#endif
        TODrawPlainTextDefault(placeName, g_TkMenuMainPlateBX + g_TkMenuMainPlateBTextOfsX + minX, g_TkMenuMainPlateBY + g_TkMenuMainPlateBTextOfsY);
    }
    TOMenuDrawKickTmp();
}

s32 TkMenuWorldMapWindowWord64(void)
{
    return MENU_MAP(g_TOMenuWorldMapTask)->alpha;
}

void TkMenuWorldMapWindowSetWord68(s32 step)
{
    MENU_MAP(g_TOMenuWorldMapTask)->alphaStep = step;
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuWorldMapProcs __attribute__((section(".data.tk_world_map"))) = {
    .update = (int (*)())TkMenuCtrlWorldMap,
    .draw = (int (*)())MenuWorldMap_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))MenuWorldMap_RegistNop,
    .activate = (void (*)(V5Proc *, int))MenuWorldMap_ResetStep,
    .sleep = (void (*)(V5Proc *))MenuWorldMap_SleepNop,
    .remove = (void (*)(V5Proc *))MenuWorldMap_RemoveNop,
};
#endif
