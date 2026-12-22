/* tu_249 0x224430-0x224930: medium; ~TkMenuCtrlWorldMap (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"

void TkMenuCtrlWorldMap(Task *o)
{
    s32 *state = &o->control.step;
    u16 trig;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    switch (o->control.step) {
    case 0:
        *state = 1;
        break;
    case 1:
        if (TODVDFileReadPoll() == 0) {
            *state = 2;
        }
        break;
    case 2:
        TODVDFileStartRead(0x12, 0x17, (void *)0x800000);
        *state = 3;
        break;
    case 3:
        if (TODVDFileReadPoll() == 0) {
            TOTransImageHL((void *)0x800000, 0x3800, 0x13, 0, 0, 0x200, 0x1A0);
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
        if (trig & 0x40) {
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

void MenuWorldMap_ResetStep(Task *o) { o->control.step = 0; }

void MenuWorldMap_SleepNop(void) {
}

void MenuWorldMap_RemoveNop(void) {
}

Task * TOMenuOpenWorldMapWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuWorldMapTask = t;
    t->canClose = 0;
    {
        s32 *step = &t->control.step;
        *step = 0;
    }
    MENU_MAP(t)->alpha = 0;
    t->onRegister = MenuWorldMap_WindowInitNop;
    t->update = Menu_FadeStep;
    t->draw = TOMenuDrawWorldMapWindow;
    t->layer = 0x7;
    MENU_MAP(t)->color[0] = 0x80;
    MENU_MAP(t)->color[1] = 0x80;
    MENU_MAP(t)->color[2] = 0x80;
    MENU_MAP(t)->alphaStep = 0x6;
    TkMenuMainRegistWindow(t);
    return t;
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

void Menu_FadeStep(Task *o) {
    MENU_MAP(o)->alpha += MENU_MAP(o)->alphaStep;
    if (MENU_MAP(o)->alpha < 0) {
        MENU_MAP(o)->alpha = 0;
    }
    if (MENU_MAP(o)->alpha > 0x80) {
        MENU_MAP(o)->alpha = 0x80;
    }
}

extern s32 g_TkMenuMainPlateAColor0;
extern s32 g_TkMenuMainPlateAColor1;
extern s32 g_TkMenuMainPlateBColor0;
extern s32 g_TkMenuMainPlateBColor1;
void TOMkpUIPicture(int, int, int, int);
void TOSeqSetScenePosByName(int, void *, int, int);

void TOMenuDrawWorldMapWindow(Task *t)
{
    int col;

    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    col = (t->data.map.alpha << 24) | 0x808080;
    TOMkpUIPicture(0, 0, col, col);
    if (t->data.map.alpha == 0x80) {
        int mx = AtelGetItemMapX();
        int my = AtelGetItemMapY();
        int minx;
        int r1;
        int r2;
        int dx;
        int a;

        if (mx != 0 || my != 0) {
            mx /= 2;
            my = my / 2 - 0x10;
            TOSeqStartScene(1, g_TOMenuWorldMapSeqScene30);
            TOSeqSetScenePosByName(1, g_TOMenuWorldMapSeqScene30, mx, my);
        }
        if (g_TkMenuMainPlateAX < g_TkMenuMainPlateBX) {
            minx = g_TkMenuMainPlateAX;
        } else {
            minx = g_TkMenuMainPlateBX;
        }
        r1 = g_TkMenuMainPlateAX + g_TkMenuMainPlateAW;
        r2 = g_TkMenuMainPlateBX + g_TkMenuMainPlateBW;
        minx = (0x200 - (((r1 < r2) ? r1 : r2) - minx)) / 2 - minx;
        TOMkpShapePair(0xD2, 0xD3, g_TkMenuMainPlateAX + minx, g_TkMenuMainPlateAY, g_TkMenuMainPlateAW, g_TkMenuMainPlateAColor0, g_TkMenuMainPlateAColor1);
        TOMkpShapePair(0xD8, 0xD9, g_TkMenuMainPlateBX + minx, g_TkMenuMainPlateBY, g_TkMenuMainPlateBW, g_TkMenuMainPlateBColor0, g_TkMenuMainPlateBColor1);
        TOMkpShapeXY(0xEF, g_TkMenuMainPlateBX + g_TkMenuMainPlateBIconOfsX + minx, g_TkMenuMainPlateBY + g_TkMenuMainPlateBIconOfsY);
        a = AtelGetPlaceId();
        TODrawPlainTextDefault(AtelGetSaveDicName(a, MsGetSaveConfigEnglish()), g_TkMenuMainPlateBX + g_TkMenuMainPlateBTextOfsX + minx, g_TkMenuMainPlateBY + g_TkMenuMainPlateBTextOfsY);
    }
    TOMenuDrawKickTmp();
}

s32 TkMenuWorldMapWindowWord64(void)
{
    return MENU_MAP(g_TOMenuWorldMapTask)->alpha;
}

void TkMenuWorldMapWindowSetWord68(s32 v)
{
    MENU_MAP(g_TOMenuWorldMapTask)->alphaStep = v;
}
