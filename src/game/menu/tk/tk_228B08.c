/* tu_253 0x228b08-0x22b9f8: medium; ~Tk (config/tu_map.tsv) */
/* The Status screen, menu number 6 in the process table of the menu (tk_242040.c). It shows face, stats, weapon,
 * armor and overdrive gauge of a character; L1 and R1 change the character, confirm turns the pages with the
 * abilities of the worn equipment and the learned commands. The aeon, Overdrive and Equip screens draw with parts of
 * this file. It also reads the status layout and collects the commands of an aeon. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"

/* Steps of the status screen. Confirm goes from the main page through the pages of g_TkMenuStatusPageWindowTasks. */
enum {
    STATUS_READ,
    STATUS_OPEN,
    STATUS_SHOW,
    STATUS_RETURN,
    STATUS_MAIN,
    STATUS_ABILITIES_OPEN, /* page 0, of the weapon and the armor */
    STATUS_ABILITIES,
    STATUS_PAGE1_OPEN,
    STATUS_PAGE1,
    STATUS_PAGE2_OPEN,
    STATUS_PAGE2,
    STATUS_PAGE3_OPEN,
    STATUS_PAGE3,
    STATUS_PAGE4_OPEN,
    STATUS_PAGE4,
    STATUS_PAGES_END,
    STATUS_PAGE5, /* no step leads here */
    STATUS_CLOSE,
    STATUS_CLOSE_WAIT,
    STATUS_END
};

Task *MenuStatus_OpenMainWindow(void);

/* tk_224930 draw helpers (not in funcs.h: other units call them without a prototype) */
void TkMn2SaveFontShade(void);
void TkMn2RestoreFontShade(void);
void MenuDrawChrNameOrCommand(int id, int x, int y, int color);

int TkMn2InitStatusBG(void)
{
    g_TkMn2StatusBGDiff = 0;
    g_TkMn2StatusBGValue = 0;
    NO_RESULT;
}

int TMn2SetStatusBGDiff(int diff)
{
    g_TkMn2StatusBGDiff = diff;
    NO_RESULT;
}

int TkMn2CalcStatusBGRatio(void)
{
    g_TkMn2StatusBGValue += g_TkMn2StatusBGDiff;
    g_TkMn2StatusBGValue = g_TkMn2StatusBGValue < 0 ? 0 : (g_TkMn2StatusBGValue > 0x1000 ? 0x1000 : g_TkMn2StatusBGValue);
    NO_RESULT;
}

s16 TkMn2GetStatusBG(void)
{
    return g_TkMn2StatusBGValue;
}

void TkMn2GetStatusWeaponMesPos(s16 *dst, int shifted)
{
    if (shifted) {
        dst[0] = g_TkMn2StatusWeaponMesPlateShifted.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMesPlateShifted.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    } else {
        dst[0] = g_TkMn2StatusWeaponMesPlate.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMesPlate.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    }
}

void TkMn2GetStatusWeaponMesPos2(s16 *dst, int shifted)
{
    if (shifted) {
        dst[0] = g_TkMn2StatusWeaponMes2PlateShifted.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMes2PlateShifted.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    } else {
        dst[0] = g_TkMn2StatusWeaponMes2Plate.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMes2Plate.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    }
}

void TkMn2GetStatusPos(void)
{
    g_TkMn2StatusBGColor0 = TkMn2SeqGetColor(g_TkMn2StatusSeqColMenubg0);
    g_TkMn2StatusBGColor1 = TkMn2SeqGetColor(g_TkMn2StatusSeqColMenubg1);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRect3nameplt, g_TkMn2StatusNamePlateRect);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPos6nameplt, g_TkMn2SummonNamePlatePos);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectWpnbplt, g_TkMn2StatusWeaponPlateBRect);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectWpnlplt, g_TkMn2StatusWeaponMesPlateRect);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectWpnrplt, g_TkMn2StatusWeaponMes2PlateRect);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectWpnbline, g_TkMn2StatusEquipPlate2Rect);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnlplt, g_TkMn2SummonCmdRowPos);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectLg, g_TkMn2OverDriveGaugeRect);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLg, g_TkMn2OverDriveGaugePos);
    g_TkMn2OverDriveGaugeColorB = TkMn2SeqGetColor(g_TkMn2StatusSeqColLmtg0);
    g_TkMn2OverDriveGaugeColorA = TkMn2SeqGetColor(g_TkMn2StatusSeqColLmtg1);
    g_TkMn2StatusWeaponPlateBColor = TkMn2SeqGetColor(g_TkMn2StatusSeqColWpnbplt);
    g_TkMn2StatusWeaponPlateLColor0 = TkMn2SeqGetColor(g_TkMn2StatusSeqColWpnlplt0);
    g_TkMn2StatusWeaponPlateLColor1 = TkMn2SeqGetColor(g_TkMn2StatusSeqColWpnlplt1);
    g_TkMn2StatusWeaponMes2PlateColor0 = TkMn2SeqGetColor(g_TkMn2StatusSeqColWpnrplt0);
    g_TkMn2StatusWeaponMes2PlateColor1 = TkMn2SeqGetColor(g_TkMn2StatusSeqColWpnrplt1);
    g_TkMn2OverDriveGaugeColor = TkMn2SeqGetColor(g_TkMn2StatusSeqColLmtgf0);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLpmplt, g_TkMn2StatusLeftStatPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosRpmplt, g_TkMn2StatusRightStatPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosPmshape, g_TkMenuWeaponAbilityIconOfs);
    g_TkMn2StatusStatPlateStepY = TkMn2SeqGetNum(g_TkMn2StatusSeqNumPmplt);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageGaugePlate, g_TkMn2StatusSeqRectLgplt, g_TkMn2StatusSeqColLgplt0, g_TkMn2StatusSeqColLgplt1, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageSummonGaugePlate, g_TkMn2StatusSeqRect3lgplt, g_TkMn2StatusSeqCol3lgplt0, g_TkMn2StatusSeqCol3lgplt1, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageTypePlate, g_TkMn2StatusSeqRectLtplt, g_TkMn2StatusSeqColLtplt0, g_TkMn2StatusSeqColLtplt1, 0x109, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageOverDriveNamePlate, g_TkMn2StatusSeqRectLtbplt, g_TkMn2StatusSeqColLtbplt, g_TkMn2StatusSeqColLtbplt, 0x109, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2StatusEquipPlate, g_TkMn2StatusSeqRectWpnbplt, g_TkMn2StatusSeqColWpnbplt, g_TkMn2StatusSeqColWpnbplt, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2StatusWeaponMesPlate, g_TkMn2StatusSeqRectWpnlplt, g_TkMn2StatusSeqColWpnlplt0, g_TkMn2StatusSeqColWpnlplt1, 0xda, 0xdb);
    TkMn2GetCommonPlate(&g_TkMn2StatusWeaponMes2Plate, g_TkMn2StatusSeqRectWpnrplt, g_TkMn2StatusSeqColWpnrplt0, g_TkMn2StatusSeqColWpnrplt1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2StatusEquipPlate2, g_TkMn2StatusSeqRectWpnbline, g_TkMn2StatusSeqColWpnbplt, g_TkMn2StatusSeqColWpnbplt, 0xde, 0xdf);
    TkMn2GetCommonPlate(&g_TkMn2StatusCommonPlate, g_TkMn2StatusSeqRectStsmw, g_TkMn2StatusSeqColMssgwind0, g_TkMn2StatusSeqColMssgwind1, 0xd8, 0xd9);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosExtex, g_TkMn2StatusIconOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosExmssg, g_TkMn2StatusLabelOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPos6nameplt, g_TkMn2Status6NamePltPos2);
    g_TkMn2StatusPlateYStep = TkMn2SeqGetNum(g_TkMn2StatusSeqNumWpnplt);
    g_TkMn2StatusEquipPlateShifted = g_TkMn2StatusEquipPlate;
    g_TkMn2StatusWeaponMesPlateShifted = g_TkMn2StatusWeaponMesPlate;
    g_TkMn2StatusWeaponMes2PlateShifted = g_TkMn2StatusWeaponMes2Plate;
    g_TkMn2StatusEquipPlate2Shifted = g_TkMn2StatusEquipPlate2;
    g_TkMn2StatusEquipPlateShifted.rect[1] += g_TkMn2StatusPlateYStep;
    g_TkMn2StatusWeaponMesPlateShifted.rect[1] += g_TkMn2StatusPlateYStep;
    g_TkMn2StatusWeaponMes2PlateShifted.rect[1] += g_TkMn2StatusPlateYStep;
    g_TkMn2StatusEquipPlate2Shifted.rect[1] += g_TkMn2StatusPlateYStep;
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosTypshape, g_TkMn2LimitPageIconPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLtstr, g_TkMn2LimitPageLtstrPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLgshape, g_TkMn2LimitPageTextPosA);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPos3lgshape, g_TkMn2LimitPageTextPosB);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnmoji, g_TkMn2StatusWeaponMesTextOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnicon, g_TkMn2StatusWeaponNameOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnnm, g_TkMn2StatusNoArmorMesOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLtstr, g_TkMn2LimitPageOverDriveNameOfs);
    g_TkMn2StatusWindowRowStep = TkMn2SeqGetNum(g_TkMn2StatusSeqNumStaplt);
    g_TkMn2FaceSlideWidth = TkMn2SeqGetNum(g_TkMn2StatusSeqNumFace1);
    g_TkMn2FaceSlideHeight = TkMn2SeqGetNum(g_TkMn2StatusSeqNumFace2);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosFace, g_TkMn2StatusFaceSlidePos);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectSmojiplt, g_TkMn2StatusWindowHeadRect);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLstaplt, g_TkMn2StatusWindowLeftPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosRstaplt, g_TkMn2StatusWindowRightPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosFaceb, g_TkMn2FaceSlideOfs);
}

int MenuMn2_Ease(int ratio, int dir) {
    if (dir < 0) {
        ratio = 0x1000 - Math_ExpEaseLookupReverse(0x1000 - ratio);
    } else {
        ratio = Math_ExpEaseLookupReverse(ratio);
    }
    return ratio;
}


void TkMenuCtrlStatus(Task *task)
{
    s32 *state = &task->control.step;
    int pad = TOMenuGetControlPad();
    int rep = TOMenuGetControlPadRep();
    int trg = TOMenuGetControlPadTrg();

    Menu_CursorEase(0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2CalcStatusBGRatio();

    switch (*state) {
    case STATUS_READ:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *state = STATUS_OPEN;
        }
        break;
    case STATUS_OPEN:
        *state = STATUS_SHOW;
        break;
    case STATUS_RETURN:
        TMn2SetStatusBGDiff(-0x155);
        TkMn2SeqStopScene(g_TkMn2StatusSeqScene12);
        /* fallthrough */
    case STATUS_SHOW:
        *state = STATUS_MAIN;
        break;
    case STATUS_MAIN:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuMainFreeWindowGroup(0);
            *state = STATUS_ABILITIES_OPEN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            *state = STATUS_CLOSE;
        } else if (TkMenuGetPlayerListMax() >= 2 && TkMenuGetPlayerSwitchEnabled() != 0) {
            if ((rep & OP_PAD_L1) && pad == OP_PAD_L1) {
                SndSepPlaySimple(0x80000004);
                TkMenuSetPrevPlayer();
            } else if ((rep & OP_PAD_R1) && pad == OP_PAD_R1) {
                SndSepPlaySimple(0x80000004);
                TkMenuSetNextPlayer();
            }
        }
        break;
    case STATUS_ABILITIES_OPEN:
        TMn2SetStatusBGDiff(0x155);
        TkMn2SeqStartScene(g_TkMn2StatusSeqScene12);
        TkMenuOpenStatusPageWindow(0, 0, 0, 0);
        *state = STATUS_ABILITIES;
        break;
    case STATUS_ABILITIES:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(0);
            *state = STATUS_PAGE1_OPEN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(0);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGE1_OPEN:
        TkMenuOpenStatusPageWindow(0, 1, 0x40, 0);
        *state = STATUS_PAGE1;
        break;
    case STATUS_PAGE1:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(1);
            *state = STATUS_PAGE2_OPEN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(1);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGE2_OPEN:
        TkMenuOpenStatusPageWindow(0, 2, 0x41, 0);
        *state = STATUS_PAGE2;
        break;
    case STATUS_PAGE2:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(2);
            *state = STATUS_PAGE3_OPEN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(2);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGE3_OPEN:
        TkMenuOpenStatusPageWindow(0, 3, 0x45, 0);
        *state = STATUS_PAGE3;
        break;
    case STATUS_PAGE3:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(3);
            *state = STATUS_PAGE4_OPEN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(3);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGE4_OPEN:
        TkMenuOpenStatusPageWindow(0, 4, 0x44, 0);
        *state = STATUS_PAGE4;
        break;
    case STATUS_PAGE4:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(4);
            *state = STATUS_PAGES_END;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(4);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGE5:
        if (trg & OP_PAD_CIRCLE) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(5);
            *state = STATUS_RETURN;
        } else if (trg & OP_PAD_CROSS) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(5);
            *state = STATUS_RETURN;
        }
        break;
    case STATUS_PAGES_END:
        *state = STATUS_RETURN;
        break;
    case STATUS_CLOSE:
        *state = STATUS_CLOSE_WAIT;
        break;
    case STATUS_CLOSE_WAIT:
        *state = STATUS_END;
        break;
    case STATUS_END:
        TkMenuMainSleepMenu(TK_MENU_STATUS);
        g_TkMenuStatusMainWindow->closeRequested = 1;
        if (task->startArg == 0) {
            TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        }
        break;
    }
}

extern s16 g_TkMn2FaceSlideOfsY;
extern s16 g_TkMn2StatusBGY;

int TkMn2DrawStatusBG(int ratio, int mode)
{
    u32 alpha;
    int top;
    u32 color0;
    u32 color1;

    alpha = ratio >> 5;
    alpha <<= 24;
    if (alpha != 0) {
        color0 = g_TkMn2StatusBGColor0;
        color1 = g_TkMn2StatusBGColor1;
        color0 &= 0xFFFFFF;
        color1 &= 0xFFFFFF;
        color0 |= alpha;
        color1 |= alpha;
        switch (mode) {
        case 4:
            top = 0x25;
            break;
        case 1:
            top = g_TkMn2FaceSlideOfsY;
            break;
        default:
            top = g_TkMn2StatusBGY;
            break;
        }
        TkMn2DrawRect(0, top, MENU_SCREEN_W, MENU_SCREEN_H - top, color0, color1);
    }
    NO_RESULT;
}

void TkMn2DrawOverDriveGauge(int x, int y, int cur, int max)
{
    int w;
    int h;
    int ratio;
    int inv;
    u32 colorA;
    u32 colorB;
    int color0;
    int color1;
    int red, green, blue, alpha;

    if (max == 0 || cur == 0) {
        return;
    }
    h = g_TkMn2OverDriveGaugeRect[3];
    w = g_TkMn2OverDriveGaugeRect[2];
    if (cur >= max) {
        ratio = 0x1000;
    } else {
        ratio = (cur << 12) / max;
    }
    colorA = g_TkMn2OverDriveGaugeColorA;
    colorB = g_TkMn2OverDriveGaugeColorB;
    inv = 0x1000 - ratio;
    red = colorA & 0xFF;
    green = (colorA >> 8) & 0xFF;
    blue = (colorA >> 16) & 0xFF;
    alpha = colorA >> 24;
    red = (int)((colorB & 0xFF) * inv + red * ratio) / 4096;
    green = (int)(((colorB >> 8) & 0xFF) * inv + green * ratio) / 4096;
    blue = (int)(((colorB >> 16) & 0xFF) * inv + blue * ratio) / 4096;
    alpha = (int)((colorB >> 24) * inv + alpha * ratio) / 4096;
    color1 = red | (green << 8) | (blue << 16) | (alpha << 24);
    w = w * ratio / 4096;
    if (ratio == 0x1000) {
        color0 = color1 = g_TkMn2OverDriveGaugeColor;
    } else {
        color0 = colorB;
    }
    TkMn2DrawRect(x, y, w, h, color0, color1);
}


void MenuPlayer_DrawFaceSlide(int x, int y, int ratio, int from, int to)
{
    int alpha;
    int slideX;

    from = TkMenuGetPlayerFromIndex(from);
    to = TkMenuGetPlayerFromIndex(to);
    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, from);
    }
    if (ratio != 0) {
        alpha = (0x1000 - (ratio < 0 ? -ratio : ratio)) >> 5;
        slideX = x + (ratio * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(slideX, y, to);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuSummon_DrawFaceSlide(int x, int y, int ratio, int from, int to)
{
    int alpha;
    int slideX;

    from = TkMenuGetSummonFromIndex(from);
    to = TkMenuGetSummonFromIndex(to);
    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, from);
    }
    if (ratio != 0) {
        alpha = (0x1000 - (ratio < 0 ? -ratio : ratio)) >> 5;
        slideX = x + (ratio * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(slideX, y, to);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuNameEntry_DrawSummonFaceSlide(int x, int y, int ratio, int from, int to)
{
    int alpha;
    int slideX;

    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, from);
    }
    if (ratio != 0) {
        alpha = (0x1000 - (ratio < 0 ? -ratio : ratio)) >> 5;
        slideX = x + (ratio * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(slideX, y, to);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuStatus_OffsetRect(int dx, int dy, FlagRec *dst, FlagRec *src, int useSummonSize)
{
    *dst = *src;
    dst->rect[0] += dx;
    dst->rect[1] += dy;
    if (useSummonSize) {
        dst->rect[2] = g_TkMn2LimitPageSummonGaugePlate.rect[2];
        dst->rect[3] = g_TkMn2LimitPageSummonGaugePlate.rect[3];
    }
}

extern u16 g_TkMenuSummonCommands[];

extern void TkMn2DrawWeaponName(int x, int y, int weapon, int color);

void DrawLimitPageOverDrive(int x, int y, int chr)
{
    FlagRec box;
    int gaugeX = 0;
    int dx = x - g_TkMn2LimitPageGaugePlate.rect[0];
    int dy = y - g_TkMn2LimitPageGaugePlate.rect[1];
    int px, py;

    if (chr < 8) {
        MenuStatus_OffsetRect(dx, dy, &box, &g_TkMn2LimitPageOverDriveNamePlate, 0);
        TkMn2DrawRectPlate(&box);
        MenuStatus_OffsetRect(dx, dy, &box, &g_TkMn2LimitPageTypePlate, 0);
        TkMn2DrawRectPlate(&box);
        MenuStatus_OffsetRect(dx, dy, &box, &g_TkMn2LimitPageGaugePlate, 0);
        TkMn2DrawCommonPlateL(&box);
        TkMn2DrawShapeXY(g_TkMn2LimitPageTypePlate.rect[0] + g_TkMn2LimitPageIconPos[0] + dx,
                      g_TkMn2LimitPageTypePlate.rect[1] + g_TkMn2LimitPageIconPos[1] + dy, 0x109);
        {
            int tx = dx + 0x10;
            px = g_TkMn2LimitPageGaugePlate.rect[0] + g_TkMn2LimitPageTextPosA[0] + tx;
            py = g_TkMn2LimitPageGaugePlate.rect[1] + g_TkMn2LimitPageTextPosA[1] + dy;
        }
    } else {
        gaugeX = 0xF;
        MenuStatus_OffsetRect(dx, dy, &box, &g_TkMn2LimitPageGaugePlate, 1);
        box.color0 = g_TkMn2LimitPageSummonGaugePlate.color1;
        TkMn2DrawCommonPlateL(&box);
        {
            int tx = dx + 0x10;
            px = g_TkMn2LimitPageGaugePlate.rect[0] + g_TkMn2LimitPageTextPosB[0] + tx;
            py = g_TkMn2LimitPageGaugePlate.rect[1] + g_TkMn2LimitPageTextPosB[1] + dy;
        }
    }
    TkMn2DrawShapeXY(px, py, 0x108);
    TkMn2DrawOverDriveGauge(g_TkMn2OverDriveGaugeRect[0] + dx + gaugeX, g_TkMn2OverDriveGaugeRect[1] + dy, TkMenuGetLimit(chr), TkMenuGetLimitMax(chr));
    if (chr < 8) {
        px = g_TkMn2LimitPageOverDriveNamePlate.rect[0] + g_TkMn2LimitPageOverDriveNameOfs[0] + dx;
        py = g_TkMn2LimitPageOverDriveNamePlate.rect[1] + g_TkMn2LimitPageOverDriveNameOfs[1] + dy;
        TkMn2DrawMesL(px, py, TkMenuMenu1Mes(TkMn2GetOverDriveId(chr) + 0x1033), 0);
    }
}


void MenuStatus_DrawEquipPlate(int chr, int slideX)
{
    FlagRec plate;
    int px;
    int py;
    int weapon;
    int armor;

    plate = g_TkMn2StatusEquipPlate;
    plate.rect[0] += slideX;
    TkMn2DrawCommonWindow(&plate);

    plate = g_TkMn2StatusWeaponMesPlate;
    plate.rect[0] += slideX;
    TkMn2DrawCommonPlateL(&plate);

    plate = g_TkMn2StatusWeaponMes2Plate;
    plate.rect[0] += slideX;
    TkMn2DrawRectPlate(&plate);

    plate = g_TkMn2StatusEquipPlateShifted;
    plate.rect[0] += slideX;
    TkMn2DrawCommonWindow(&plate);

    plate = g_TkMn2StatusWeaponMesPlateShifted;
    plate.rect[0] += slideX;
    TkMn2DrawCommonPlateL(&plate);

    plate = g_TkMn2StatusWeaponMes2PlateShifted;
    plate.rect[0] += slideX;
    TkMn2DrawRectPlate(&plate);

    plate = g_TkMn2StatusEquipPlate2;
    plate.rect[0] += slideX;
    TkMn2DrawCommonPlateR(&plate);

    plate = g_TkMn2StatusEquipPlate2Shifted;
    plate.rect[0] += slideX;
    TkMn2DrawCommonPlateR(&plate);

    TkMn2DrawShapeXY(slideX + g_TkMn2StatusWeaponMes2Plate.rect[0] + 0x58, g_TkMn2StatusWeaponMes2Plate.rect[1], 0xD7);
    TkMn2DrawShapeXY(slideX + g_TkMn2StatusWeaponMes2PlateShifted.rect[0] + 0x58, g_TkMn2StatusWeaponMes2PlateShifted.rect[1], 0xD7);
    px = g_TkMn2StatusWeaponMesPlate.rect[0];
    py = g_TkMn2StatusWeaponMesPlate.rect[1];
    TkMn2DrawMesL(slideX + px + g_TkMn2StatusWeaponMesTextOfs[0], py + g_TkMn2StatusWeaponMesTextOfs[1], TOMenuGetStatusMes(5), 0);
    px = g_TkMn2StatusWeaponMesPlateShifted.rect[0];
    py = g_TkMn2StatusWeaponMesPlateShifted.rect[1];
    TkMn2DrawMesL(slideX + px + g_TkMn2StatusWeaponMesTextOfs[0], py + g_TkMn2StatusWeaponMesTextOfs[1], TOMenuGetStatusMes(6), 0);
    weapon = TkMenuGetWeapon(chr);
    px = g_TkMn2StatusWeaponMes2Plate.rect[0];
    py = g_TkMn2StatusWeaponMes2Plate.rect[1];
    TkMn2DrawWeaponName(slideX + px + g_TkMn2StatusWeaponNameOfs[0], py + g_TkMn2StatusWeaponNameOfs[1], weapon, 0);
    armor = TkMenuGetArmor(chr);
    px = g_TkMn2StatusWeaponMes2PlateShifted.rect[0];
    py = g_TkMn2StatusWeaponMes2PlateShifted.rect[1];
    if (armor != 0xFF) {
        TkMn2DrawWeaponName(slideX + px + g_TkMn2StatusWeaponNameOfs[0], py + g_TkMn2StatusWeaponNameOfs[1], armor, 0);
    } else {
        TkMn2DrawMesL(slideX + px + g_TkMn2StatusNoArmorMesOfs[0], py + g_TkMn2StatusNoArmorMesOfs[1], TOMenuGetStatusMes(0x17), 0);
    }
}


void MenuSummon_DrawCommandRow(int x, int y, int index)
{
    int dx = x + (g_TkMn2SummonCmdRowPos[0] - g_TkMn2StatusWeaponMesPlate.rect[0]);
    int dy = y + (g_TkMn2SummonCmdRowPos[1] - g_TkMn2StatusWeaponMesPlate.rect[1]);
    FlagRec equipPlate = g_TkMn2StatusEquipPlate;
    FlagRec mesPlate = g_TkMn2StatusWeaponMesPlate;
    FlagRec mes2Plate = g_TkMn2StatusWeaponMes2Plate;
    FlagRec equipPlate2 = g_TkMn2StatusEquipPlate2;
    int textX;
    int textY;

    equipPlate.rect[0] += dx;
    mesPlate.rect[0] += dx;
    mes2Plate.rect[0] += dx;
    equipPlate2.rect[0] += dx;
    equipPlate.rect[1] += dy;
    mesPlate.rect[1] += dy;
    mes2Plate.rect[1] += dy;
    equipPlate2.rect[1] += dy;
    TkMn2DrawCommonWindow(&equipPlate);
    TkMn2DrawCommonPlateL(&mesPlate);
    TkMn2DrawRectPlate(&mes2Plate);
    TkMn2DrawCommonPlateR(&equipPlate2);
    TkMn2DrawShapeXY(mes2Plate.rect[0] + 0x58, mes2Plate.rect[1], 0xD7);
    textX = mesPlate.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
    textY = mesPlate.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    TkMn2DrawMesL(textX, textY, index < g_TkMenuSummonCommandCountA ? TOMenuGetStatusMes(0x15) : TOMenuGetStatusMes(0x16), 0);
    textX = mes2Plate.rect[0] + g_TkMn2StatusWeaponMesTextOfs[0];
    textY = mes2Plate.rect[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    TkMn2DrawMesL(textX, textY, TkMn2GetCommandName(g_TkMenuSummonCommands[index]), 0);
}

void MenuSummon_DrawCommandRows(int unused, int x)
{
    int count = g_TkMenuSummonCommandCountA + g_TkMenuSummonCommandCountB;
    int step;
    int y;
    int i;

    if (count < 4) {
        step = g_TkMn2StatusPlateYStep;
    } else {
        step = g_TkMn2StatusPlateYStep - 4;
    }
    y = 0;
    for (i = 0; i < count; i++) {
        MenuSummon_DrawCommandRow(x, y, i);
        y += step;
    }
}

void MenuStatus_DrawSummonPlate(int x, int y, int chr, int mode, s32 *slideRatio, s32 *slideFrom, s32 *slideTo, s32 *playerPos)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        TkMn2DrawSummonPlateCheckHP(g_TkMn2SummonNamePlatePos[0], g_TkMn2SummonNamePlatePos[1], chr);
        break;
    case 2:
        break;
    }
}

void MenuStatus_DrawEquipPlate(int chr, int slideX);

int MenuStatus_DrawPage(int x, int y, int chr, int mode, int *slideRatio, int *slideFrom, int *slideTo, int *playerPos, int openRatio)
{
    int slideX = (MenuMn2_Ease(openRatio, 1) * 0x155) / 0x1000;

    MenuPlayer_DamageClass(chr);
    switch (mode) {
    case 0:
        chr = TkMenuGetCurrentPlayer();
        TkMn2TransFaceTex(0);
        MenuPlayer_DrawFaceSlide(x + g_TkMn2StatusFaceSlidePos[0], y + g_TkMn2StatusFaceSlidePos[1], *slideRatio, *slideFrom, *slideTo);
        break;
    case 3:
        chr = TkMenuGetCurrentSummon();
        break;
    case 1:
        chr = TkMenuGetCurrentSummon();
        TkMn2TransFaceTex(1);
        MenuSummon_DrawFaceSlide(x + g_TkMn2FaceSlideOfs[0], y + g_TkMn2FaceSlideOfs[1], *slideRatio, *slideFrom, *slideTo);
        break;
    }
    switch (mode) {
    case 0:
        MenuStatus_DrawEquipPlate(chr, slideX);
        DrawLimitPageOverDrive(slideX + g_TkMn2LimitPageGaugePlate.rect[0], g_TkMn2LimitPageGaugePlate.rect[1], chr);
    case 2:
        TkMn2DrawChrStatusPlate(g_TkMn2StatusNamePlateRect[0], g_TkMn2StatusNamePlateRect[1], chr);
        break;
    case 3:
        DrawLimitPageOverDrive(slideX + g_TkMn2LimitPageSummonGaugePlate.rect[0], g_TkMn2LimitPageSummonGaugePlate.rect[1], chr);
        break;
    case 1:
        DrawLimitPageOverDrive(slideX + g_TkMn2LimitPageSummonGaugePlate.rect[0], g_TkMn2LimitPageSummonGaugePlate.rect[1], chr);
        MenuSummon_DrawCommandRows(chr, slideX);
        break;
    }
    TkMn2DrawKickPacket();
    NO_RESULT;
}

typedef struct { s32 labelId; s32 statOffset; } StatEntry; /* text of the status menu, offset in PartySlot; labelId < 0 ends the table */
extern StatEntry g_TkMn2StatusStatEntryTable[];
extern void TkMn2DrawStatusPlate(int x, int y, int w, int h, int chr, int label, int offset);

void TkMn2MainStatusPlayerStatus(int unused, int offsetY, int chr, int openRatio)
{
    FlagRec plate;
    int off;
    int rowX;
    int rowY;
    int i;

    i = 0;
    off = (MenuMn2_Ease(openRatio, 1) * 0xD0) / 4096;
    rowX = g_TkMn2StatusLeftStatPos[0];
    rowY = g_TkMn2StatusLeftStatPos[1];
    while (1) {
        int labelId;
        int statOffset;

        MsGetSavePlayerPtr(chr);
        labelId = g_TkMn2StatusStatEntryTable[i].labelId;
        statOffset = g_TkMn2StatusStatEntryTable[i].statOffset;
        if (labelId < 0) {
            break;
        }
        if (i == 4) {
            rowX = g_TkMn2StatusRightStatPos[0];
            rowY = g_TkMn2StatusRightStatPos[1];
        }
        TkMn2DrawStatusPlate(rowX, offsetY + rowY + Menu_RowSlideOffset(off, i % 4), g_TkMenuWeaponAbilityIconOfs[0], g_TkMenuWeaponAbilityIconOfs[1], chr, labelId, statOffset);
        i++;
        rowY += g_TkMn2StatusStatPlateStepY;
        TkMn2DrawKickSyncPacket2();
    }
    switch (chr) {
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
        break;
    default:
            plate = g_TkMn2StatusCommonPlate;
            plate.rect[1] += offsetY;
            TkMn2DrawCommonWindow(&plate);
            TkMn2DrawShapeXY(g_TkMn2StatusCommonPlate.rect[0] + g_TkMn2StatusIconOfs[0], offsetY + g_TkMn2StatusCommonPlate.rect[1] + g_TkMn2StatusIconOfs[1], 0xF3);
            TkMn2DrawMesL(g_TkMn2StatusCommonPlate.rect[0] + g_TkMn2StatusLabelOfs[0], offsetY + g_TkMn2StatusCommonPlate.rect[1] + g_TkMn2StatusLabelOfs[1], TOMenuGetStatusMes(0x1A), 0);
        break;
    }
    TkMn2DrawKickSyncPacket();
}

void MenuStatus_DrawNop(void) {
}

void TkMenuStatusClearWindowSlots(void)
{
    int i;

    for (i = 5; i >= 0; i--) {
        g_TkMenuStatusPageWindowTasks[i] = 0;
    }
    TkMn2GetStatusPos();
}

void MenuStatus_Start(Task *task, int startArg)
{
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentPlayerPos();
    task->startArg = startArg;
    task->control.step = 0;
    g_TkMenuStatusMainWindow = MenuStatus_OpenMainWindow();
    TkMn2InitStatusBG();
    TkMn2SeqStartScene(g_TkMn2StatusSeqScene0);
    TkMn2SeqStartScene(g_TkMn2StatusSeqScene11);
}

void TkMenuStatusCloseAllWindows(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        TkMenuCloseStatusPageWindow(i);
    }
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMn2StatusSeqScene11);
    TkMn2SeqStopScene(g_TkMn2StatusSeqScene12);
}

void MenuStatus_RemoveNop(void) {
}

void MenuStatus_MainWindowCtrl(Task *window) { TkMenuWindowStepFade(window); }

void MenuStatus_DrawMainWindow(Task *window)
{
    int player = TkMenuGetCurrentPlayer();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    MenuStatus_DrawPage(0, 0, player, 0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, window->openRatio);
    TkMn2MainStatusPlayerStatus(0, 0, player, window->openRatio);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 0);
    TkMn2DrawKickSyncPacket();
}

int MenuStatus_MainWindowCanClose(Task *window) { return 1; }

Task * MenuStatus_OpenMainWindow(void)
{
    Task *window = TkMenuMainAllocWindow();

    window->update = MenuStatus_MainWindowCtrl;
    window->draw = MenuStatus_DrawMainWindow;
    window->canClose = MenuStatus_MainWindowCanClose;
    window->layer = 0x2;
    window->group = 0x3;
    window->openStep = 0x155;
    TkMenuMainRegistWindow(window);
    return window;
}

void TkMn2WindowStepFade(Task *window) {
    if (window->openStep != 0) {
        window->openRatio += window->openStep;
        if (window->openRatio >= 0x1000) {
            window->openRatio = 0x1000;
        }
        if (window->openRatio <= 0) {
            window->openRatio = 0;
        }
    }
}

int TkMenuGetCommandMax(MenuCommandEntry *entry, int flag, int group, int subgroup)
{
    int count = 0;

    if (flag == 0) {
        return 8;
    }
    while (entry->group != 0xFF) {
        if (entry->group == group && entry->subgroup == subgroup) {
            count++;
        }
        entry++;
    }
    return count;
}

int TkMenuGetCommandOffset(MenuCommandEntry *entry, int flag, int group, int subgroup)
{
    int offset = 0;

    if (flag == 0) {
        return 0;
    }
    while (entry->group != 0xFF) {
        if (entry->group == group && entry->subgroup == subgroup) {
            return offset;
        }
        entry++;
        offset++;
    }
    return 0;
}

extern int MsGetSaveCommandMenuPanel(int cmd);

void TkMenuFlushSummonCommand(int chr)
{
    u8 *dummy;
    MenuCommandEntry *tbl;
    int count;
    int offset;
    u16 cmd;
    int i;

    tbl = MsMenuStatusNum(0, &dummy);
    TOGetSaveGilAddress();

    count = TkMenuGetCommandMax(tbl, 1, chr, 1);
    offset = TkMenuGetCommandOffset(tbl, 1, chr, 1);
    g_TkMenuSummonCommandCountA = 0;
    for (i = 0; i < count; i++) {
        cmd = (tbl + offset)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    count = TkMenuGetCommandMax(tbl, 1, chr, 3);
    offset = TkMenuGetCommandOffset(tbl, 1, chr, 3);
    for (i = 0; i < count; i++) {
        cmd = (tbl + offset)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    count = TkMenuGetCommandMax(tbl, 1, chr, 4);
    offset = TkMenuGetCommandOffset(tbl, 1, chr, 4);
    for (i = 0; i < count; i++) {
        if (MsGetSaveCommand(chr, (tbl + offset)[i].id)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = tbl[offset].id;
            break;
        }
    }

    count = TkMenuGetCommandMax(tbl, 1, chr, 5);
    offset = TkMenuGetCommandOffset(tbl, 1, chr, 5);
    for (i = 0; i < count; i++) {
        cmd = (tbl + offset)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    count = TkMenuGetCommandMax(tbl, 1, chr, 2);
    offset = TkMenuGetCommandOffset(tbl, 1, chr, 2);
    g_TkMenuSummonCommandCountB = 0;
    for (i = 0; i < count; i++) {
        cmd = (tbl + offset)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA + g_TkMenuSummonCommandCountB] = cmd;
            g_TkMenuSummonCommandCountB++;
        }
    }
}

int TkMenuGetDispCommand(int page, int kind, int sub, int chr, int *out)
{
    u8 *dummy;
    u8 *dummy2;
    int count = 0;
    MenuCommandEntry *tbl;
    int max;
    int offset;
    int ret;
    int i;

    tbl = MsMenuStatusNum(0, &dummy);
    max = TkMenuGetCommandMax(tbl, page, kind, sub);
    offset = TkMenuGetCommandOffset(tbl, page, kind, sub);
    ret = max;
    for (i = 0; i < ret; i++) {
        out[i] = 0;
    }
    if (kind == 1) {
        for (i = 0; i < max; i++) {
            u16 id = (tbl + i)[offset].id;
            if (id != 0x64) {
                if (MsGetSavePlyJoin(id)) {
                    *out = id;
                }
            } else {
                if (MsGetSavePlyJoin(0xF)) {
                    *out = id;
                }
            }
            out++;
        }
        return max;
    }
    if (page == 0) {
        int weapon = TkMenuGetWeapon(chr);
        int armor = TkMenuGetArmor(chr);

        if (weapon != 0xFF) {
            u16 *abilities = MsGetSaveWeapon(weapon, &dummy2)->abilities;
            for (i = 0; i < 4; i++) {
                u16 ability = abilities[i];
                if (ability != 0 && ability != 0xFF) {
                    *out++ = ability;
                }
            }
        }
        if (armor != 0xFF) {
            u16 *abilities = MsGetSaveWeapon(armor, &dummy2)->abilities;
            for (i = 0; i < 4; i++) {
                u16 ability = abilities[i];
                if (ability != 0 && ability != 0xFF) {
                    *out++ = ability;
                }
            }
        }
    } else {
        switch (kind) {
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
            MsGetSavePlayerPtr(chr);
            for (i = 0; i < max; i++) {
                u16 id = (tbl + i)[offset].id;
                if (MsGetSaveCommand(chr, id)) {
                    *out++ = id;
                    count++;
                } else if (chr < 8) {
                    if (!MsGetSaveCommandMenuPanel(id)) {
                        ret--;
                    } else {
                        out++;
                    }
                }
            }
            break;
        default:
            TOGetSaveGilAddress();
            for (i = 0; i < max; i++) {
                u16 id = (tbl + i)[offset].id;
                if (MsGetSaveCommand(chr, id)) {
                    *out++ = id;
                    count++;
                } else if (chr < 8) {
                    if (!MsGetSaveCommandMenuPanel(id)) {
                        ret--;
                    } else {
                        out++;
                    }
                }
            }
            break;
        }
    }
    return chr < 8 ? ret : count;
}

void MenuStatus_WindowDraw(Task *window)
{
    int cmds[24];
    int kind;
    int sub;
    int page;
    int chr;
    int baseY;
    int step;
    int headY;
    int count;
    int slide;
    int dy;
    int dx;
    int i;
    int id;
    int row;
    int x;
    int y;

    kind = MENU_PAGE(window)->kind;
    sub = MENU_PAGE(window)->sub;
    page = MENU_PAGE(window)->page;
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    if (MENU_PAGE(window)->mode == 0) {
        chr = TkMenuGetCurrentPlayer();
        baseY = g_TkMn2StatusWindowRightPos[1];
        step = g_TkMn2StatusWindowRowStep;
        headY = g_TkMn2StatusWindowHeadRect[1];
    } else {
        chr = TkMenuGetCurrentSummon();
        baseY = g_TkMn2StatusWindowRightPos[1] + 0xB;
        step = g_TkMn2StatusWindowRowStep - 1;
        headY = g_TkMn2StatusWindowHeadRect[1] + 0xB;
    }
    count = TkMenuGetDispCommand(page, kind, sub, chr, cmds);
    slide = MenuMn2_Ease(window->openRatio, window->openStep);
    if (window->openStep > 0) {
        dx = 0;
        dy = slide * 0xD0 / 4096;
    } else {
        dy = 0;
        dx = slide / 16;
    }
    TkMn2SaveFontShade();
    TkMn2SetFontShade(0x80, 0x80, 0x80, window->openRatio >> 5);
    TkMn2DrawSheetCellPlateShade(g_TkMn2StatusWindowHeadRect[0], headY + dy, MENU_PAGE(window)->width);
    TkMn2RestoreFontShade();
    for (i = 0; i < count; i++) {
        id = cmds[i];
        row = i / 2;
        y = step * row + baseY + Menu_RowSlideOffset(dy, row);
        if (i & 1) {
            x = g_TkMn2StatusWindowRightPos[0] + Menu_Scale32(dx, row);
        } else {
            x = g_TkMn2StatusWindowLeftPos[0] - Menu_Scale32(dx, row);
        }
        if (y < 0x1A1 && x < 0x201 && x >= -0x200) {
            TkMn2DrawShapeByKind(x, y, 0x10);
            TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
            if (id != 0) {
                if (kind == 1) {
                    MenuDrawChrNameOrCommand(id, x + 0xC, y + 1, 0);
                } else if (page == 0) {
                    TkMenuDrawMenuAbility(id, x, y, 0);
                } else {
                    TkMenuDrawMenuCommand(id, x, y, 0);
                }
            }
        }
    }
    TkMn2DrawKickSyncPacket2();
}

void MenuStatus_PageWindowInitNop(Task *window) {
}

int TkMenuWindowFadedOut(Task *window) { return window->openRatio == 0; }

Task *TkMenuOpenStatusPageWindow(int mode, int page, int kind, int sub)
{
    Task *window;
    int width;
    int layer;

    width = 0;
    switch (page) {
    case 0:
        width = 1;
        break;
    case 1:
        width = 2;
        break;
    case 2:
        width = 3;
        break;
    case 3:
        width = 5;
        break;
    case 4:
        width = 4;
        break;
    }
    window = TkMenuMainAllocWindow();
    g_TkMenuStatusPageWindowTasks[page] = window;
    MENU_PAGE(window)->kind = kind;
    MENU_PAGE(window)->sub = sub;
    layer = page + 3;
    MENU_PAGE(window)->page = page;
    MENU_PAGE(window)->mode = mode;
    MENU_PAGE(window)->width = width;
    window->onRegister = MenuStatus_PageWindowInitNop;
    window->update = TkMn2WindowStepFade;
    window->draw = MenuStatus_WindowDraw;
    window->canClose = TkMenuWindowFadedOut;
    window->layer = layer;
    window->openStep = 0xAA;
    TkMenuMainRegistWindow(window);
    return window;
}

void TkMenuCloseStatusPageWindow(int page)
{
    Task *window;

    if (g_TkMenuStatusPageWindowTasks[page] != 0) {
        g_TkMenuStatusPageWindowTasks[page]->closeRequested = 1;
        window = g_TkMenuStatusPageWindowTasks[page];
        g_TkMenuStatusPageWindowTasks[page] = 0;
        window->openStep = -0xAA;
    }
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuStatusProcs PAL_DATA("tk_status") = {
    .update = (int (*)())TkMenuCtrlStatus,
    .draw = (int (*)())MenuStatus_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))TkMenuStatusClearWindowSlots,
    .activate = (void (*)(V5Proc *, int))MenuStatus_Start,
    .sleep = (void (*)(V5Proc *))TkMenuStatusCloseAllWindows,
    .remove = (void (*)(V5Proc *))MenuStatus_RemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
#define STATUS_STAT(i) { 7 + (i), offsetof(PartySlot, stats) + (i) }
StatEntry g_TkMn2StatusStatEntryTable[9] PAL_DATA("status_stats") = {
    STATUS_STAT(0), STATUS_STAT(1), STATUS_STAT(2), STATUS_STAT(3),
    STATUS_STAT(4), STATUS_STAT(5), STATUS_STAT(6), STATUS_STAT(7),
    { -1, 0 }
};
#undef STATUS_STAT
#endif

#ifndef FFX_PARTIAL_EE
/* TkMn2GetStatusPos loads the plate, background colours, positions and rectangles. */
s16 g_TkMenuWeaponAbilityIconOfs[2] PAL_DATA("status_ability_icon") = { 0 };
s32 g_TkMn2StatusBGColor0 PAL_DATA("status_bg0") = 0;
s32 g_TkMn2StatusBGColor1 PAL_DATA("status_bg1") = 0;
FlagRec g_TkMn2StatusCommonPlate PAL_DATA("status_plate") = { 0 };
s16 g_TkMn2StatusIconOfs[2] PAL_DATA("status_icon") = { 0 };
s16 g_TkMn2StatusLabelOfs[2] PAL_DATA("status_label") = { 0 };
s16 g_TkMn2FaceSlideOfs[2] PAL_DATA("status_face_slide") = { 0 };
s16 g_TkMn2StatusWeaponMesPlateRect[4] PAL_DATA("status_weapon_left") = { 0 };
s16 g_TkMn2StatusWeaponMes2PlateRect[4] PAL_DATA("status_weapon_right") = { 0 };
#endif
