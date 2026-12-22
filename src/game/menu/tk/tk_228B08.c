/* tu_253 0x228b08-0x22b9f8: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

Task *MenuStatus_OpenMainWindow(void);

/* tk_224930 draw helpers (not in funcs.h: other units call them without a prototype) */
void TkMn2SetFontShade(int r, int g, int b, int a);
void TkMn2SaveFontShade(void);
void TkMn2RestoreFontShade(void);
void TkMn2DrawSheetCellPlateShade(int x, int y, int k);
void MenuDrawChrNameOrCommand(int id, int x, int y, int z);
void TkMenuDrawMenuCommand(int id, int x, int y, int z);
void TkMenuDrawMenuAbility(int id, int x, int y, int z);

void TkMn2InitStatusBG(void)
{
    g_TkMn2StatusBGDiff = 0;
    g_TkMn2StatusBGValue = 0;
}

void TMn2SetStatusBGDiff(int vArg)
{
    s16 v = vArg;
    g_TkMn2StatusBGDiff = v;
}

void TkMn2CalcStatusBGRatio(void)
{
    g_TkMn2StatusBGValue += g_TkMn2StatusBGDiff;
    g_TkMn2StatusBGValue = g_TkMn2StatusBGValue < 0 ? 0 : (g_TkMn2StatusBGValue > 0x1000 ? 0x1000 : g_TkMn2StatusBGValue);
}

s16 TkMn2GetStatusBG(void)
{
    return g_TkMn2StatusBGValue;
}

void TkMn2GetStatusWeaponMesPos(s16 *dst, int a1)
{
    if (a1) {
        dst[0] = g_TkMn2StatusWeaponMesPlateShifted[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMesPlateShifted[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    } else {
        dst[0] = g_TkMn2StatusWeaponMesPlate[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMesPlate[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    }
}

void TkMn2GetStatusWeaponMesPos2(s16 *dst, int a1)
{
    if (a1) {
        dst[0] = g_TkMn2StatusWeaponMes2PlateShifted[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMes2PlateShifted[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    } else {
        dst[0] = g_TkMn2StatusWeaponMes2Plate[0] + g_TkMn2StatusWeaponMesTextOfs[0];
        dst[1] = g_TkMn2StatusWeaponMes2Plate[1] + g_TkMn2StatusWeaponMesTextOfs[1];
    }
}

void TkMn2GetStatusPos(void)
{
    g_TkMn2StatusBGColor0 = ((u32 (*)(const void *))TkMn2SeqGetColor)(g_TkMn2StatusSeqColMenubg0); /* DEBT(TYPE): stored into u32 without conversion */
    g_TkMn2StatusBGColor1 = ((u32 (*)(const void *))TkMn2SeqGetColor)(g_TkMn2StatusSeqColMenubg1);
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
    g_TkMn2StatusStatPlateStepY = V5_TkMn2SeqGetNum_int(g_TkMn2StatusSeqNumPmplt);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageGaugePlate, g_TkMn2StatusSeqRectLgplt, g_TkMn2StatusSeqColLgplt0, g_TkMn2StatusSeqColLgplt1, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageSummonGaugePlate, g_TkMn2StatusSeqRect3lgplt, g_TkMn2StatusSeqCol3lgplt0, g_TkMn2StatusSeqCol3lgplt1, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageTypePlate, g_TkMn2StatusSeqRectLtplt, g_TkMn2StatusSeqColLtplt0, g_TkMn2StatusSeqColLtplt1, 0x109, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2LimitPageOverDriveNamePlate, g_TkMn2StatusSeqRectLtbplt, g_TkMn2StatusSeqColLtbplt, g_TkMn2StatusSeqColLtbplt, 0x109, 0xd9);
    TkMn2GetCommonPlate(&g_TkMn2StatusEquipPlate, g_TkMn2StatusSeqRectWpnbplt, g_TkMn2StatusSeqColWpnbplt, g_TkMn2StatusSeqColWpnbplt, 0, 0);
    TkMn2GetCommonPlate(g_TkMn2StatusWeaponMesPlate, g_TkMn2StatusSeqRectWpnlplt, g_TkMn2StatusSeqColWpnlplt0, g_TkMn2StatusSeqColWpnlplt1, 0xda, 0xdb);
    TkMn2GetCommonPlate(g_TkMn2StatusWeaponMes2Plate, g_TkMn2StatusSeqRectWpnrplt, g_TkMn2StatusSeqColWpnrplt0, g_TkMn2StatusSeqColWpnrplt1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2StatusEquipPlate2, g_TkMn2StatusSeqRectWpnbline, g_TkMn2StatusSeqColWpnbplt, g_TkMn2StatusSeqColWpnbplt, 0xde, 0xdf);
    TkMn2GetCommonPlate(&g_TkMn2StatusCommonPlate, g_TkMn2StatusSeqRectStsmw, g_TkMn2StatusSeqColMssgwind0, g_TkMn2StatusSeqColMssgwind1, 0xd8, 0xd9);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosExtex, g_TkMn2StatusIconOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosExmssg, g_TkMn2StatusLabelOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPos6nameplt, g_TkMn2Status6NamePltPos2);
    g_TkMn2StatusPlateYStep = V5_TkMn2SeqGetNum_int(g_TkMn2StatusSeqNumWpnplt);
    g_TkMn2StatusEquipPlateShifted = g_TkMn2StatusEquipPlate;
    *(FlagRec *)g_TkMn2StatusWeaponMesPlateShifted = *(FlagRec *)g_TkMn2StatusWeaponMesPlate; /* DEBT(CAST): declared u16[] in r5.h */
    *(FlagRec *)g_TkMn2StatusWeaponMes2PlateShifted = *(FlagRec *)g_TkMn2StatusWeaponMes2Plate;
    g_TkMn2StatusEquipPlate2Shifted = g_TkMn2StatusEquipPlate2;
    g_TkMn2StatusEquipPlateShifted.rect[1] += g_TkMn2StatusPlateYStep;
    ((FlagRec *)g_TkMn2StatusWeaponMesPlateShifted)->rect[1] += g_TkMn2StatusPlateYStep;
    ((FlagRec *)g_TkMn2StatusWeaponMes2PlateShifted)->rect[1] += g_TkMn2StatusPlateYStep;
    g_TkMn2StatusEquipPlate2Shifted.rect[1] += g_TkMn2StatusPlateYStep;
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosTypshape, g_TkMn2LimitPageIconPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLtstr, g_TkMn2LimitPageLtstrPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLgshape, g_TkMn2LimitPageTextPosA);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPos3lgshape, g_TkMn2LimitPageTextPosB);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnmoji, g_TkMn2StatusWeaponMesTextOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnicon, g_TkMn2StatusWeaponNameOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosWpnnm, g_TkMn2StatusNoArmorMesOfs);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLtstr, g_TkMn2LimitPageOverDriveNameOfs);
    g_TkMn2StatusWindowRowStep = V5_TkMn2SeqGetNum_int(g_TkMn2StatusSeqNumStaplt);
    g_TkMn2FaceSlideWidth = V5_TkMn2SeqGetNum_int(g_TkMn2StatusSeqNumFace1);
    g_TkMn2FaceSlideHeight = V5_TkMn2SeqGetNum_int(g_TkMn2StatusSeqNumFace2);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosFace, g_TkMn2StatusFaceSlidePos);
    TkMn2SeqGetRect(g_TkMn2StatusSeqRectSmojiplt, g_TkMn2StatusWindowHeadRect);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosLstaplt, g_TkMn2StatusWindowLeftPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosRstaplt, g_TkMn2StatusWindowRightPos);
    TkMn2SeqGetPos(g_TkMn2StatusSeqPosFaceb, g_TkMn2FaceSlideOfs);
}

int MenuMn2_Ease(int x, int dir) {
    if (dir < 0) {
        x = 0x1000 - Math_ExpEaseLookupReverse(0x1000 - x);
    } else {
        x = Math_ExpEaseLookupReverse(x);
    }
    return x;
}


void TkMenuCtrlStatus(Task *t)
{
    s32 *st = &t->control.step;
    int pad = TOMenuGetControlPad();
    int rep = TOMenuGetControlPadRep();
    int trg = TOMenuGetControlPadTrg();

    Menu_CursorEase(0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos);
    TkMn2CalcStatusBGRatio();

    switch (*st) {
    case 0:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *st = 1;
        }
        break;
    case 1:
        *st = 2;
        break;
    case 3:
        TMn2SetStatusBGDiff(-0x155);
        TkMn2SeqStopScene(g_TkMn2StatusSeqScene12);
        /* fallthrough */
    case 2:
        *st = 4;
        break;
    case 4:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuMainFreeWindowGroup(0);
            *st = 5;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            *st = 0x11;
        } else if (TkMenuGetPlayerListMax() >= 2 && TkMenuGetPlayerSwitchEnabled() != 0) {
            if ((rep & 4) && pad == 4) {
                SndSepPlaySimple(0x80000004);
                TkMenuSetPrevPlayer();
            } else if ((rep & 8) && pad == 8) {
                SndSepPlaySimple(0x80000004);
                TkMenuSetNextPlayer();
            }
        }
        break;
    case 5:
        TMn2SetStatusBGDiff(0x155);
        TkMn2SeqStartScene(g_TkMn2StatusSeqScene12);
        TkMenuOpenStatusPageWindow(0, 0, 0, 0);
        *st = 6;
        break;
    case 6:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(0);
            *st = 7;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(0);
            *st = 3;
        }
        break;
    case 7:
        TkMenuOpenStatusPageWindow(0, 1, 0x40, 0);
        *st = 8;
        break;
    case 8:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(1);
            *st = 9;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(1);
            *st = 3;
        }
        break;
    case 9:
        TkMenuOpenStatusPageWindow(0, 2, 0x41, 0);
        *st = 10;
        break;
    case 10:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(2);
            *st = 11;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(2);
            *st = 3;
        }
        break;
    case 11:
        TkMenuOpenStatusPageWindow(0, 3, 0x45, 0);
        *st = 12;
        break;
    case 12:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(3);
            *st = 13;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(3);
            *st = 3;
        }
        break;
    case 13:
        TkMenuOpenStatusPageWindow(0, 4, 0x44, 0);
        *st = 14;
        break;
    case 14:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(4);
            *st = 15;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(4);
            *st = 3;
        }
        break;
    case 16:
        if (trg & 0x20) {
            SndSepPlaySimple(0x80000001);
            TkMenuCloseStatusPageWindow(5);
            *st = 3;
        } else if (trg & 0x40) {
            SndSepPlaySimple(0x80000004);
            TkMenuCloseStatusPageWindow(5);
            *st = 3;
        }
        break;
    case 15:
        *st = 3;
        break;
    case 17:
        *st = 18;
        break;
    case 18:
        *st = 19;
        break;
    case 19:
        TkMenuMainSleepMenu(6);
        ((u8 *)g_TkMenuStatusMainWindow)[0x41] = 1;
        if (t->x20 == 0) {
            TkMenuMainActiveMenu(1, 0);
        }
        break;
    }
}

extern s16 g_TkMn2FaceSlideOfsY;
extern s16 g_TkMn2StatusBGY;

void TkMn2DrawStatusBG(int a, int b)
{
    u32 alpha;
    int y;
    u32 c0;
    u32 c1;

    alpha = a >> 5;
    alpha <<= 24;
    if (alpha != 0) {
        c0 = g_TkMn2StatusBGColor0;
        c1 = g_TkMn2StatusBGColor1;
        c0 &= 0xFFFFFF;
        c1 &= 0xFFFFFF;
        c0 |= alpha;
        c1 |= alpha;
        switch (b) {
        case 4:
            y = 0x25;
            break;
        case 1:
            y = g_TkMn2FaceSlideOfsY;
            break;
        default:
            y = g_TkMn2StatusBGY;
            break;
        }
        TkMn2DrawRect(0, y, 0x200, 0x1A0 - y, c0, c1);
    }
}

void TkMn2DrawOverDriveGauge(int x, int y, int cur, int max)
{
    int w;
    int h;
    int r;
    int inv;
    u32 ca;
    u32 cb;
    int c0;
    int c1;
    int k0, k8, k16, k24;

    if (max == 0 || cur == 0) {
        return;
    }
    h = g_TkMn2OverDriveGaugeRect[3];
    w = g_TkMn2OverDriveGaugeRect[2];
    if (cur >= max) {
        r = 0x1000;
    } else {
        r = (cur << 12) / max;
    }
    ca = g_TkMn2OverDriveGaugeColorA;
    cb = g_TkMn2OverDriveGaugeColorB;
    inv = 0x1000 - r;
    k0 = ca & 0xFF;
    k8 = (ca >> 8) & 0xFF;
    k16 = (ca >> 16) & 0xFF;
    k24 = ca >> 24;
    k0 = (int)((cb & 0xFF) * inv + k0 * r) / 4096;
    k8 = (int)(((cb >> 8) & 0xFF) * inv + k8 * r) / 4096;
    k16 = (int)(((cb >> 16) & 0xFF) * inv + k16 * r) / 4096;
    k24 = (int)((cb >> 24) * inv + k24 * r) / 4096;
    c1 = k0 | (k8 << 8) | (k16 << 16) | (k24 << 24);
    w = w * r / 4096;
    if (r == 0x1000) {
        c0 = c1 = g_TkMn2OverDriveGaugeColor;
    } else {
        c0 = cb;
    }
    TkMn2DrawRect(x, y, w, h, c0, c1);
}


void MenuPlayer_DrawFaceSlide(int x, int y, int a, int b, int c)
{
    int alpha;
    int x2;

    b = TkMenuGetPlayerFromIndex(b);
    c = TkMenuGetPlayerFromIndex(c);
    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, b);
    }
    if (a != 0) {
        alpha = (0x1000 - (a < 0 ? -a : a)) >> 5;
        x2 = x + (a * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(x2, y, c);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuSummon_DrawFaceSlide(int x, int y, int a, int b, int c)
{
    int alpha;
    int x2;

    b = TkMenuGetSummonFromIndex(b);
    c = TkMenuGetSummonFromIndex(c);
    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, b);
    }
    if (a != 0) {
        alpha = (0x1000 - (a < 0 ? -a : a)) >> 5;
        x2 = x + (a * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(x2, y, c);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuNameEntry_DrawSummonFaceSlide(int x, int y, int a, int b, int c)
{
    int alpha;
    int x2;

    TkMn2DrawScissorRect(x, y, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight);
    if (TOMenuGetFirstReadEndFlag() != 0) {
        TkMn2DrawCharFace(x, y, b);
    }
    if (a != 0) {
        alpha = (0x1000 - (a < 0 ? -a : a)) >> 5;
        x2 = x + (a * g_TkMn2FaceSlideWidth) / 4096;
        TkMn2SaveFontShade();
        TkMn2SetFontShade(0x80, 0x80, 0x80, alpha);
        if (TOMenuGetFirstReadEndFlag() != 0) {
            TkMn2DrawCharFace(x2, y, c);
        }
        TkMn2RestoreFontShade();
    }
    TkMn2DrawScissorClear();
}

void MenuStatus_OffsetRect(int dx, int dy, U3Box *dst, U3Box *src, int size)
{
    *dst = *src;
    dst->x += dx;
    dst->y += dy;
    if (size) {
        dst->w = g_TkMn2LimitPageSummonGaugePlate.w;
        dst->h = g_TkMn2LimitPageSummonGaugePlate.h;
    }
}

extern u16 g_TkMenuSummonCommands[];

extern void TkMn2DrawCommonPlateL(FlagRec *);
extern void TkMn2DrawCommonPlateR(FlagRec *);
extern void TkMn2DrawWeaponName(int, int, int, int);

void DrawLimitPageOverDrive(int x, int y, int chr)
{
    FlagRec box;
    int off = 0;
    int dx = x - g_TkMn2LimitPageGaugePlate.rect[0];
    int dy = y - g_TkMn2LimitPageGaugePlate.rect[1];
    int px, py;

    if (chr < 8) {
        MenuStatus_OffsetRect(dx, dy, (U3Box *)&box, (U3Box *)&g_TkMn2LimitPageOverDriveNamePlate, 0);
        TkMn2DrawRectPlate(&box);
        MenuStatus_OffsetRect(dx, dy, (U3Box *)&box, (U3Box *)&g_TkMn2LimitPageTypePlate, 0);
        TkMn2DrawRectPlate(&box);
        MenuStatus_OffsetRect(dx, dy, (U3Box *)&box, (U3Box *)&g_TkMn2LimitPageGaugePlate, 0);
        TkMn2DrawCommonPlateL(&box);
        TkMn2DrawShapeXY(g_TkMn2LimitPageTypePlate.rect[0] + g_TkMn2LimitPageIconPos[0] + dx,
                      g_TkMn2LimitPageTypePlate.rect[1] + g_TkMn2LimitPageIconPos[1] + dy, 0x109);
        {
            int tx = dx + 0x10;
            px = g_TkMn2LimitPageGaugePlate.rect[0] + g_TkMn2LimitPageTextPosA[0] + tx;
            py = g_TkMn2LimitPageGaugePlate.rect[1] + g_TkMn2LimitPageTextPosA[1] + dy;
        }
    } else {
        off = 0xF;
        MenuStatus_OffsetRect(dx, dy, (U3Box *)&box, (U3Box *)&g_TkMn2LimitPageGaugePlate, 1);
        box.x08 = ((FlagRec *)&g_TkMn2LimitPageSummonGaugePlate)->x0C;
        TkMn2DrawCommonPlateL(&box);
        {
            int tx = dx + 0x10;
            px = g_TkMn2LimitPageGaugePlate.rect[0] + g_TkMn2LimitPageTextPosB[0] + tx;
            py = g_TkMn2LimitPageGaugePlate.rect[1] + g_TkMn2LimitPageTextPosB[1] + dy;
        }
    }
    TkMn2DrawShapeXY(px, py, 0x108);
    TkMn2DrawOverDriveGauge(g_TkMn2OverDriveGaugeRect[0] + dx + off, g_TkMn2OverDriveGaugeRect[1] + dy, TkMenuGetLimit(chr), TkMenuGetLimitMax(chr));
    if (chr < 8) {
        px = g_TkMn2LimitPageOverDriveNamePlate.rect[0] + g_TkMn2LimitPageOverDriveNameOfs[0] + dx;
        py = g_TkMn2LimitPageOverDriveNamePlate.rect[1] + g_TkMn2LimitPageOverDriveNameOfs[1] + dy;
        TkMn2DrawMesL(px, py, TkMenuMenu1Mes(TkMn2GetOverDriveId(chr) + 0x1033), 0);
    }
}

extern FlagRec _fr_g_TkMn2StatusWeaponMesPlate __asm__("g_TkMn2StatusWeaponMesPlate");
extern FlagRec _fr_g_TkMn2StatusWeaponMes2Plate __asm__("g_TkMn2StatusWeaponMes2Plate");
extern FlagRec _fr_g_TkMn2StatusWeaponMesPlateShifted __asm__("g_TkMn2StatusWeaponMesPlateShifted");
extern FlagRec _fr_g_TkMn2StatusWeaponMes2PlateShifted __asm__("g_TkMn2StatusWeaponMes2PlateShifted");
extern s16 _s16_g_TkMn2StatusWeaponMesTextOfs[2] __asm__("g_TkMn2StatusWeaponMesTextOfs");

void MenuStatus_DrawEquipPlate(int chr, int x)
{
    FlagRec r;
    int cy;
    int px;
    register int py __asm__("$17");
    int w;
    int a;

    r = g_TkMn2StatusEquipPlate;
    r.rect[0] += x;
    TkMn2DrawCommonWindow(&r);

    r = _fr_g_TkMn2StatusWeaponMesPlate;
    r.rect[0] += x;
    TkMn2DrawCommonPlateL(&r);

    r = _fr_g_TkMn2StatusWeaponMes2Plate;
    r.rect[0] += x;
    TkMn2DrawRectPlate(&r);

    r = g_TkMn2StatusEquipPlateShifted;
    r.rect[0] += x;
    TkMn2DrawCommonWindow(&r);

    r = _fr_g_TkMn2StatusWeaponMesPlateShifted;
    r.rect[0] += x;
    TkMn2DrawCommonPlateL(&r);

    r = _fr_g_TkMn2StatusWeaponMes2PlateShifted;
    r.rect[0] += x;
    TkMn2DrawRectPlate(&r);

    r = g_TkMn2StatusEquipPlate2;
    r.rect[0] += x;
    TkMn2DrawCommonPlateR(&r);

    r = g_TkMn2StatusEquipPlate2Shifted;
    r.rect[0] += x;
    TkMn2DrawCommonPlateR(&r);

    {
        int cy;
        int cx;
        u8 *msg;
        TkMn2DrawShapeXY(x + _fr_g_TkMn2StatusWeaponMes2Plate.rect[0] + 0x58, _fr_g_TkMn2StatusWeaponMes2Plate.rect[1], 0xD7);
        TkMn2DrawShapeXY(x + _fr_g_TkMn2StatusWeaponMes2PlateShifted.rect[0] + 0x58, _fr_g_TkMn2StatusWeaponMes2PlateShifted.rect[1], 0xD7);
        cy = _fr_g_TkMn2StatusWeaponMesPlate.rect[1];
        cx = _fr_g_TkMn2StatusWeaponMesPlate.rect[0];
        px = x + cx;
        px += _s16_g_TkMn2StatusWeaponMesTextOfs[0];
        py = cy + _s16_g_TkMn2StatusWeaponMesTextOfs[1];
        msg = TOMenuGetStatusMes(5);
        TkMn2DrawMesL(px, py, msg, 0);
        cy = _fr_g_TkMn2StatusWeaponMesPlateShifted.rect[1];
        cx = _fr_g_TkMn2StatusWeaponMesPlateShifted.rect[0];
        px = x + cx;
        px += _s16_g_TkMn2StatusWeaponMesTextOfs[0];
        py = _s16_g_TkMn2StatusWeaponMesTextOfs[1];
        py = cy + py;
        TkMn2DrawMesL(px, py, TOMenuGetStatusMes(6), 0);
        w = TkMenuGetWeapon(chr);
        cx = _fr_g_TkMn2StatusWeaponMes2Plate.rect[0];
        cy = _fr_g_TkMn2StatusWeaponMes2Plate.rect[1];
        {
            int wx = x + cx;
            wx += g_TkMn2StatusWeaponNameOfs[0];
            TkMn2DrawWeaponName(wx, cy + g_TkMn2StatusWeaponNameOfs[1], w, 0);
        }
        a = TkMenuGetArmor(chr);
        cx = _fr_g_TkMn2StatusWeaponMes2PlateShifted.rect[0];
        cy = _fr_g_TkMn2StatusWeaponMes2PlateShifted.rect[1];
        if (a != 0xFF) {
            TkMn2DrawWeaponName(x + cx + g_TkMn2StatusWeaponNameOfs[0], cy + g_TkMn2StatusWeaponNameOfs[1], a, 0);
        } else {
            TkMn2DrawMesL(x + cx + g_TkMn2StatusNoArmorMesOfs[0], cy + g_TkMn2StatusNoArmorMesOfs[1], TOMenuGetStatusMes(0x17), 0);
        }
    }
}

extern s16 _s16_g_TkMn2StatusWeaponMesPlate[2] __asm__("g_TkMn2StatusWeaponMesPlate");

void MenuSummon_DrawCommandRow(int x, int y, int idx)
{
    int dx = x + (g_TkMn2SummonCmdRowPos[0] - _s16_g_TkMn2StatusWeaponMesPlate[0]);
    int dy = y + (g_TkMn2SummonCmdRowPos[1] - _s16_g_TkMn2StatusWeaponMesPlate[1]);
    FlagRec r0 = g_TkMn2StatusEquipPlate;
    FlagRec r1 = *(FlagRec *)_s16_g_TkMn2StatusWeaponMesPlate;
    FlagRec r2 = *(FlagRec *)g_TkMn2StatusWeaponMes2Plate;
    FlagRec r3 = g_TkMn2StatusEquipPlate2;

    r0.rect[0] += dx;
    r1.rect[0] += dx;
    r2.rect[0] += dx;
    r3.rect[0] += dx;
    r0.rect[1] += dy;
    r1.rect[1] += dy;
    r2.rect[1] += dy;
    r3.rect[1] += dy;
    TkMn2DrawCommonWindow(&r0);
    TkMn2DrawCommonPlateL(&r1);
    TkMn2DrawRectPlate(&r2);
    TkMn2DrawCommonPlateR(&r3);
    TkMn2DrawShapeXY(r2.rect[0] + 0x58, r2.rect[1], 0xD7);
    TkMn2DrawMesL(r1.rect[0] + _s16_g_TkMn2StatusWeaponMesTextOfs[0], r1.rect[1] + _s16_g_TkMn2StatusWeaponMesTextOfs[1],
                  idx < g_TkMenuSummonCommandCountA ? TOMenuGetStatusMes(0x15) : TOMenuGetStatusMes(0x16), 0);
    {
        u16 cmd = g_TkMenuSummonCommands[idx];
        int ox = _s16_g_TkMn2StatusWeaponMesTextOfs[0];
        int oy = _s16_g_TkMn2StatusWeaponMesTextOfs[1];
        register int tx __asm__("$2") = r2.rect[0];
        register int ty __asm__("$5") = r2.rect[1];
        TkMn2DrawMesL(tx + ox, ty + oy, TkMn2GetCommandName(cmd), 0);
    }
}

void MenuSummon_DrawCommandRows(int unused, int a)
{
    int n = g_TkMenuSummonCommandCountA + g_TkMenuSummonCommandCountB;
    int step;
    int y;
    int i;

    if (n < 4) {
        step = g_TkMn2StatusPlateYStep;
    } else {
        step = g_TkMn2StatusPlateYStep - 4;
    }
    y = 0;
    for (i = 0; i < n; i++) {
        MenuSummon_DrawCommandRow(a, y, i);
        y += step;
    }
}

void MenuStatus_DrawSummonPlate(int a, int b, int c, int mode)
{
    switch (mode) {
    case 0:
        break;
    case 1:
    case 3:
        TkMn2DrawSummonPlateCheckHP(g_TkMn2SummonNamePlatePos[0], g_TkMn2SummonNamePlatePos[1], c);
        break;
    case 2:
        break;
    }
}

void MenuStatus_DrawEquipPlate(int, int);

void MenuStatus_DrawPage(int x, int y, int chr, int mode, int *p4, int *p5, int *p6, int *p7, int t52)
{
    int s2 = (MenuMn2_Ease(t52, 1) * 0x155) / 0x1000;

    MenuPlayer_DamageClass(chr);
    switch (mode) {
    case 0:
        chr = TkMenuGetCurrentPlayer();
        ((int (*)(int))TkMn2TransFaceTex)(0); /* DEBT(TYPE): header declares void, compiled as returning int */
        MenuPlayer_DrawFaceSlide(x + g_TkMn2StatusFaceSlidePos[0], y + g_TkMn2StatusFaceSlidePos[1], *p4, *p5, *p6);
        break;
    case 3:
        chr = TkMenuGetCurrentSummon();
        break;
    case 1:
        chr = TkMenuGetCurrentSummon();
        ((int (*)(int))TkMn2TransFaceTex)(1);
        MenuSummon_DrawFaceSlide(x + g_TkMn2FaceSlideOfs[0], y + g_TkMn2FaceSlideOfs[1], *p4, *p5, *p6);
        break;
    }
    switch (mode) {
    case 0:
        MenuStatus_DrawEquipPlate(chr, s2);
        DrawLimitPageOverDrive(s2 + g_TkMn2LimitPageGaugePlate.rect[0], g_TkMn2LimitPageGaugePlate.rect[1], chr);
    case 2:
        TkMn2DrawChrStatusPlate(g_TkMn2StatusNamePlateRect[0], g_TkMn2StatusNamePlateRect[1], chr);
        break;
    case 3:
        DrawLimitPageOverDrive(s2 + g_TkMn2LimitPageSummonGaugePlate.x, g_TkMn2LimitPageSummonGaugePlate.y, chr);
        break;
    case 1:
        DrawLimitPageOverDrive(s2 + g_TkMn2LimitPageSummonGaugePlate.x, g_TkMn2LimitPageSummonGaugePlate.y, chr);
        MenuSummon_DrawCommandRows(chr, s2);
        break;
    }
    TkMn2DrawKickPacket();
}

typedef struct { s32 a; s32 b; } StatEntry;
extern StatEntry g_TkMn2StatusStatEntryTable[];
extern void TkMn2DrawStatusPlate(int, int, int, int, int, int, int);

void TkMn2MainStatusPlayerStatus(int unused, int y, int chr, int t52)
{
    FlagRec r;
    int off;
    int sx;
    int sy;
    int i;
    int lt18;

    i = 0;
    off = (MenuMn2_Ease(t52, 1) * 0xD0) / 4096;
    sx = g_TkMn2StatusLeftStatPos[0];
    sy = g_TkMn2StatusLeftStatPos[1];
    while (1) {
        int a;
        int b;

        MsGetSavePlayerPtr(chr);
        a = g_TkMn2StatusStatEntryTable[i].a;
        b = g_TkMn2StatusStatEntryTable[i].b;
        if (a < 0) {
            break;
        }
        if (i == 4) {
            sx = g_TkMn2StatusRightStatPos[0];
            sy = g_TkMn2StatusRightStatPos[1];
        }
        TkMn2DrawStatusPlate(sx, y + sy + Menu_RowSlideOffset(off, i % 4), g_TkMenuWeaponAbilityIconOfs[0], g_TkMenuWeaponAbilityIconOfs[1], chr, a, b);
        i++;
        sy += g_TkMn2StatusStatPlateStepY;
        TkMn2DrawKickSyncPacket2();
    }
    if ((lt18 = (chr < 0x12), !lt18) || chr < 0xE) {
        r = g_TkMn2StatusCommonPlate;
        r.rect[1] += y;
        TkMn2DrawCommonWindow(&r);
        TkMn2DrawShapeXY(g_TkMn2StatusCommonPlate.rect[0] + g_TkMn2StatusIconOfs[0], y + g_TkMn2StatusCommonPlate.rect[1] + g_TkMn2StatusIconOfs[1], 0xF3);
        TkMn2DrawMesL(g_TkMn2StatusCommonPlate.rect[0] + g_TkMn2StatusLabelOfs[0], y + g_TkMn2StatusCommonPlate.rect[1] + g_TkMn2StatusLabelOfs[1], TOMenuGetStatusMes(0x1A), 0);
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

void MenuStatus_Start(Task *o, int a1)
{
    g_TkMenuFaceSlideRatio = 0;
    g_TkMenuFaceSlideFromPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFaceSlideToPos = TkMenuGetCurrentPlayerPos();
    g_TkMenuFacePlayerPos = TkMenuGetCurrentPlayerPos();
    o->x20 = a1;
    o->control.step = 0;
    {
        Task *task = MenuStatus_OpenMainWindow();
        g_TkMenuStatusMainWindow = task;
    }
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

void MenuStatus_MainWindowCtrl(Task *o) { TkMenuWindowStepFade(o); }

void MenuStatus_DrawMainWindow(Task *t)
{
    int v = TkMenuGetCurrentPlayer();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket_void();
    MenuStatus_DrawPage(0, 0, v, 0, &g_TkMenuFaceSlideRatio, &g_TkMenuFaceSlideFromPos, &g_TkMenuFaceSlideToPos, &g_TkMenuFacePlayerPos, t->openRatio);
    TkMn2MainStatusPlayerStatus(0, 0, v, t->openRatio);
    TkMn2DrawStatusBG(TkMn2GetStatusBG(), 0);
    TkMn2DrawKickSyncPacket();
}

int MenuStatus_MainWindowCanClose(Task *window) { return 1; }

Task * MenuStatus_OpenMainWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    t->update = MenuStatus_MainWindowCtrl;
    t->draw = MenuStatus_DrawMainWindow;
    t->canClose = MenuStatus_MainWindowCanClose;
    t->layer = 0x2;
    t->group = 0x3;
    t->openStep = 0x155;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMn2WindowStepFade(Task *o) {
    if (o->openStep != 0) {
        o->openRatio += o->openStep;
        if (o->openRatio >= 0x1000) {
            o->openRatio = 0x1000;
        }
        if (o->openRatio <= 0) {
            o->openRatio = 0;
        }
    }
}

int TkMenuGetCommandMax(MenuCommandEntry *p, int flag, int a2, int a3)
{
    int n = 0;

    if (flag == 0) {
        return 8;
    }
    while (p->group != 0xFF) {
        if (p->group == a2 && p->subgroup == a3) {
            n++;
        }
        p++;
    }
    return n;
}

int TkMenuGetCommandOffset(MenuCommandEntry *p, int flag, int a2, int a3)
{
    int n = 0;

    if (flag == 0) {
        return 0;
    }
    while (p->group != 0xFF) {
        if (p->group == a2 && p->subgroup == a3) {
            return n;
        }
        p++;
        n++;
    }
    return 0;
}

extern int MsGetSaveCommandMenuPanel(int);

void TkMenuFlushSummonCommand(int chr)
{
    u8 *dummy;
    MenuCommandEntry *tbl;
    int n;
    int off;
    u16 cmd;
    int i;

    tbl = MsMenuStatusNum(0, &dummy);
    TOGetSaveGilAddress();

    n = TkMenuGetCommandMax(tbl, 1, chr, 1);
    off = TkMenuGetCommandOffset(tbl, 1, chr, 1);
    g_TkMenuSummonCommandCountA = 0;
    for (i = 0; i < n; i++) {
        cmd = (tbl + off)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    n = TkMenuGetCommandMax(tbl, 1, chr, 3);
    off = TkMenuGetCommandOffset(tbl, 1, chr, 3);
    for (i = 0; i < n; i++) {
        cmd = (tbl + off)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    n = TkMenuGetCommandMax(tbl, 1, chr, 4);
    off = TkMenuGetCommandOffset(tbl, 1, chr, 4);
    for (i = 0; i < n; i++) {
        if (MsGetSaveCommand(chr, (tbl + off)[i].id)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = tbl[off].id;
            break;
        }
    }

    n = TkMenuGetCommandMax(tbl, 1, chr, 5);
    off = TkMenuGetCommandOffset(tbl, 1, chr, 5);
    for (i = 0; i < n; i++) {
        cmd = (tbl + off)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA++] = cmd;
        }
    }

    n = TkMenuGetCommandMax(tbl, 1, chr, 2);
    off = TkMenuGetCommandOffset(tbl, 1, chr, 2);
    g_TkMenuSummonCommandCountB = 0;
    for (i = 0; i < n; i++) {
        cmd = (tbl + off)[i].id;
        if (MsGetSaveCommand(chr, cmd)) {
            g_TkMenuSummonCommands[g_TkMenuSummonCommandCountA + g_TkMenuSummonCommandCountB] = cmd;
            g_TkMenuSummonCommandCountB++;
        }
    }
}

int TkMenuGetDispCommand(int a0, int a1, int a2, int chr, int *out)
{
    u8 *dummy;
    s32 dummy2;
    int count = 0;
    MenuCommandEntry *tbl;
    int n;
    int off;
    int ret;
    int i;

    tbl = MsMenuStatusNum(0, &dummy);
    n = TkMenuGetCommandMax(tbl, a0, a1, a2);
    off = TkMenuGetCommandOffset(tbl, a0, a1, a2);
    ret = n;
    for (i = 0; i < ret; i++) {
        out[i] = 0;
    }
    if (a1 == 1) {
        for (i = 0; i < n; i++) {
            int c64 = 0x64;
            u16 id;

            id = (tbl + i)[off].id;
            if (id != c64) {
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
        return n;
    }
    if (a0 == 0) {
        int w = TkMenuGetWeapon(chr);
        int a = TkMenuGetArmor(chr);

        if (w != 0xFF) {
            u16 *p = MsGetSaveWeapon(w, &dummy2)->abilities;
            for (i = 0; i < 4; i++) {
                u16 v = p[i];
                if (v != 0 && v != 0xFF) {
                    *out++ = v;
                }
            }
        }
        if (a != 0xFF) {
            u16 *p = MsGetSaveWeapon(a, &dummy2)->abilities;
            for (i = 0; i < 4; i++) {
                u16 v = p[i];
                if (v != 0 && v != 0xFF) {
                    *out++ = v;
                }
            }
        }
    } else if (a1 < 0x48) {
        if (a1 < 0x40) {
            goto other_cmd; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MsGetSavePlayerPtr(chr);
        for (i = 0; i < n; i++) {
            u16 id = (tbl + i)[off].id;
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
    } else {
    other_cmd:
        TOGetSaveGilAddress();
        for (i = 0; i < n; i++) {
            u16 id = (tbl + i)[off].id;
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
    }
    return chr < 8 ? ret : count;
}

void MenuStatus_WindowDraw(Task *t)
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

    kind = MENU_PAGE(t)->kind;
    sub = MENU_PAGE(t)->sub;
    page = MENU_PAGE(t)->page;
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    V5_TkMn2DrawInitPacket_void();
    if (MENU_PAGE(t)->mode == 0) {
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
    slide = MenuMn2_Ease(t->openRatio, t->openStep);
    if (t->openStep > 0) {
        dx = 0;
        dy = slide * 0xD0 / 4096;
    } else {
        dy = 0;
        dx = slide / 16;
    }
    TkMn2SaveFontShade();
    TkMn2SetFontShade(0x80, 0x80, 0x80, t->openRatio >> 5);
    TkMn2DrawSheetCellPlateShade(g_TkMn2StatusWindowHeadRect[0], headY + dy, MENU_PAGE(t)->width);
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

int TkMenuWindowFadedOut(Task *o) { return o->openRatio == 0; }

Task *TkMenuOpenStatusPageWindow(int a, int idx, int c, int d)
{
    Task *t;
    int k;
    int prio;
    MenuWindowCallback cb;

    k = 0;
    switch (idx) {
    case 0:
        k = 1;
        break;
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 5;
        break;
    case 4:
        k = 4;
        break;
    }
    t = TkMenuMainAllocWindow();
    g_TkMenuStatusPageWindowTasks[idx] = t;
    cb = MenuStatus_PageWindowInitNop;
    MENU_PAGE(t)->kind = c;
    MENU_PAGE(t)->sub = d;
    prio = idx + 3;
    MENU_PAGE(t)->page = idx;
    MENU_PAGE(t)->mode = a;
    MENU_PAGE(t)->width = k;
    t->onRegister = cb;
    t->update = TkMn2WindowStepFade;
    t->draw = MenuStatus_WindowDraw;
    t->canClose = TkMenuWindowFadedOut;
    t->layer = prio;
    t->openStep = 0xAA;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuCloseStatusPageWindow(int i)
{
    Task *t;

    if (g_TkMenuStatusPageWindowTasks[i] != 0) {
        g_TkMenuStatusPageWindowTasks[i]->closeRequested = 1;
        t = g_TkMenuStatusPageWindowTasks[i];
        g_TkMenuStatusPageWindowTasks[i] = 0;
        t->openStep = -0xAA;
    }
}
