/* tu_251 0x226bf0-0x227c88: low; ~Tk (config/tu_map.tsv) */
/* Second part of the drawing code of the TkMn2 menu screens, based on tk_224930.c. It draws numbers, shapes, plates,
 * windows and the hand cursor, reads positions, rectangles and colours from the menu layout data by name, and gives
 * the names and help texts of commands and abilities and the help texts of items. For Customize and for teaching an
 * aeon an ability it draws the window with the needed item, the owned number and what is left after paying. */
#include "common.h"
#include "ffx/menu_packet.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_draw.h"

void TkMn2DrawValueLR(int x, int y, int value, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpValueFontLClutRight(packet + 1, value, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawValueMR(int x, int y, int value, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpValueFontMClutRight(packet + 1, value, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawValueSR(int x, int y, int value, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpValueFont3d80(packet + 1, value, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawShapeByKind(int x, int y, int kind)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpShapeByKind(packet + 1, x, y, kind);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawShapeXY(int x, int y, int shape)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAddPktShapeXY(packet + 1, shape, x, y);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawCommonPlateL(FlagRec *plate)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpShapePair(packet + 1, plate->shapeLeft, plate->shapeRight, plate->rect[0], plate->rect[1], plate->rect[2], plate->color0, plate->color1);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawCommonPlateR(FlagRec *plate)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpShapeLeftRight(packet + 1, plate->shapeLeft, plate->shapeRight, plate->rect[0], plate->rect[1], plate->rect[2], plate->color0, plate->color1);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawRectPlate(FlagRec *plate) { TkMn2DrawRect(plate->rect[0], plate->rect[1], plate->rect[2], plate->rect[3], plate->color0, plate->color1); }

void TkMn2DrawCommonWindow(FlagRec *plate)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpWindowFrame(packet + 1, plate->rect[0], plate->rect[1], plate->rect[2], plate->rect[3], plate->color0, plate->color1);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawWeaponName(int x, int y, int weapon, int color)
{
    GsAdPacket *packet = g_TkMn2DrawCursor;

    g_TkMn2DrawCursor = packet + 1;
    g_TkMn2DrawCursor = TOAdpMenuIconWeaponName(packet + 1, weapon, x, y, color);
    tkFinishPacket(packet, g_TkMn2DrawCursor);
}

void TkMn2DrawHandCursor(int x, int y, int blink)
{
    GsAdPacket *packet;

    if (!(TkMenuGetFrameCount() & 2) || blink == 0) {
        packet = g_TkMn2DrawCursor;
        g_TkMn2DrawCursor = packet + 1;
        g_TkMn2DrawCursor = TOAdpShapeCursorId45Id9(packet + 1, 0, x, y);
        tkFinishPacket(packet, g_TkMn2DrawCursor);
    }
}

void TkMn2DrawStatusPlate(int x, int y, int w, int h, int chr, int label, int offset)
{
    u8 *slot = (u8 *)MsGetSavePlayerPtr(chr); /* DEBT(CAST): byte table view of the party slot */

    TkMn2DrawShapeByKind(x, y, 0x10);
    TkMn2DrawShapeXY(x + w + 0x58, y + h, 0x10A);
    TkMn2DrawMesL(x + 0x1D, y + 1, TOMenuGetStatusMes(label), 0);
    TkMn2DrawValueMR(x + 0xD3, y + 6, slot[offset], 0);
}

void TkMn2GetCommonPlate(void *plate_, const void *rectName, const void *color0Name, const void *color1Name, int shapeLeft, int shapeRight) {
    FlagRec *plate = plate_;

    TkMn2SeqGetRect(rectName, plate->rect);
    plate->color0 = TkMn2SeqGetColor(color0Name);
    plate->color1 = TkMn2SeqGetColor(color1Name);
    plate->shapeLeft = shapeLeft;
    plate->shapeRight = shapeRight;
}

#ifndef FFX_MSG_EARLY
void TkMn2GetCommonPlateCustom(int bank, FlagRec *plate, const void *rectName, const void *color0Name, const void *color1Name, int shapeLeft, int shapeRight) {
    TkMn2SeqGetRectCustom(bank, rectName, plate->rect);
    plate->color0 = TkMn2SeqGetColorCustom(bank, color0Name);
    plate->color1 = TkMn2SeqGetColorCustom(bank, color1Name);
    plate->shapeLeft = shapeLeft;
    plate->shapeRight = shapeRight;
}
#endif

void TkMn2SeqGetRect(const void *name, void *rect_) {
    s16 *rect = rect_;

    TOSeqGetRect(1, name, rect, rect + 1, rect + 2, rect + 3);
}

#ifndef FFX_MSG_EARLY
void TkMn2SeqGetRectCustom(int bank, const void *name, s16 *rect) { TOSeqGetRect(bank, name, rect, rect + 1, rect + 2, rect + 3); }
#endif

int TkMn2SeqGetColor(const void *name) {
    int color;

    TOSeqGetColor(1, name, &color);
    return color;
}

#ifndef FFX_MSG_EARLY
int TkMn2SeqGetColorCustom(int bank, const void *name) {
    int color;

    TOSeqGetColor(bank, name, &color);
    return color;
}
#endif

int TkMn2SeqGetNum(const void *name) {
    s16 value;

    TOSeqGetNum(1, name, &value);
    return value;
}

#ifndef FFX_MSG_EARLY
s16 TkMn2SeqGetNumCustom(int bank, const void *name) {
    s16 value;

    TOSeqGetNum(bank, name, &value);
    return value;
}
#endif

void TkMn2SeqGetPos(const void *name, void *pos_) {
    s16 *pos = pos_;

    TOSeqGetPoint(1, name, pos, pos + 1);
}

#ifndef FFX_MSG_EARLY
void TkMn2SeqGetPosCustom(int bank, const void *name, s16 *pos) { TOSeqGetPoint(bank, name, pos, pos + 1); }
#endif

void TkMn2SeqStartScene(const void *name) { TOSeqStartScene(1, name); }

void TkMn2SeqStopScene(const void *name) { TOSeqStopScene(1, name); }

void TkMn2DrawScissorWipeY(int y, int h, int mode, int ratio)
{
    int top;
    int height;
    int hidden;

    switch (mode) {
    case 1:
        hidden = (h * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            top = y + (h - hidden);
        } else {
            top = y;
        }
        height = hidden - 2;
        if (height < 0) {
            height = 0;
        }
        break;
    case 2:
        hidden = (h * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            top = y;
        } else {
            top = y + hidden + 2;
        }
        height = h - hidden;
        if (height < 0) {
            height = 0;
        }
        break;
    case 0:
    default:
        top = y;
        height = h;
        break;
    }
    TkMn2DrawScissorRect(0, top, 0x200, height - 1);
}

void TkMn2DumpPlate(FlagRec *plate)
{
    printf(g_TkMn2DumpPlateXFmt, plate->rect[0]);
    printf(g_TkMn2DumpPlateYFmt, plate->rect[1]);
    printf(g_TkMn2DumpPlateWFmt, plate->rect[2]);
    printf(g_TkMn2DumpPlateHFmt, plate->rect[3]);
    printf(g_TkMn2DumpPlateC0Fmt, plate->color0);
    printf(g_TkMn2DumpPlateC1Fmt, plate->color1);
}

u8 *TkMn2GetCommandName(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &pos);

    pos += command->action.name.parts[hiragana].offset;
    return pos;
}

u8 *TkMn2GetCommandHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &pos);

    pos += command->action.help.parts[hiragana].offset;
    return pos;
}

u8 *TkMn2GetItemHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana();
    BattleItemData *item = MsGetRomItem(id, &pos);

    if (hiragana != 0) {
        hiragana = 1;
    }
    pos += item->action.help.parts[hiragana].offset;
    return pos;
}

u8 *TkMn2GetAbilityHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    BattleAutoAbility *ability = MsGetRomAbility(id, &pos);

    pos += ability->help.parts[hiragana].offset;
    return pos;
}

u8 *TkMn2GetAbilityMes(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    BattleAutoAbility *ability = MsGetRomAbility(id, &pos);

    pos += ability->name.parts[hiragana].offset;
    return pos;
}

u8 *TkMn2ArmsMes(int id) { return MsMenuGetText(5, id, MsGetSaveConfigHiragana()); }

extern s16 g_TkMenuWeaponAbilityIconOfs[2];

int TkMn2ItemRequireWindow(int x, int y, int id, int cost, int unused)
{
    FlagRec plate = g_TkMn2SummonItemPlate;
    int px;
    int py;

    plate.rect[0] = x;
    plate.rect[1] = y;
    TkMn2DrawCommonWindow(&plate);
    px = x + g_TkMn2SummonReqCellOfs[0];
    py = y + g_TkMn2SummonReqCellOfs[1];
    TkMn2DrawShapeByKind(px, py, 8);
    TkMn2DrawShapeXY(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    TkMn2DrawShapeXY(x + g_TkMn2SummonReqIconOfs[0] + 0x10, y + g_TkMn2SummonReqIconOfs[1], 0xFF);
    px = x + g_TkMn2SummonReqCellOfs[0];
    py = y + g_TkMn2SummonReqCellOfs[1];
    if (id >= 0) {
        int count = MsGetSaveItemNum(id);
        int lack = 0;
        int iconX;
        int remainX;
        int remainY;

        if (count < cost) {
            lack = 1;
        }
        TkMn2DrawMenuItem(id, px, py, lack);
        iconX = x + g_TkMn2SummonReqIconOfs[0];
        py = y + g_TkMn2SummonReqIconOfs[1];
        px = iconX + 0x10;
        TkMn2DrawValueMR(iconX + g_TkMn2SummonReqValueOfs[0], py + g_TkMn2SummonReqValueOfs[1], count, lack);
        count -= cost;
        remainX = px + g_TkMn2SummonReqRemainValueOfs[0] - 0x10;
        remainY = py + g_TkMn2SummonReqRemainValueOfs[1];
        if (lack == 1) {
            TkMn2DrawMesMR(remainX, remainY, TkMenuMainMes(0x15), 1);
        } else {
            TkMn2DrawValueMR(remainX, remainY, count, lack);
        }
    }
    NO_RESULT;
}

void TkMn2ItemRequireWindow2(int x, int y, int id, int cost)
{
    FlagRec plate = g_TkMn2KaizouItemPlate;
    int px;
    int py;

    plate.rect[0] = x;
    plate.rect[1] = y;
    TkMn2DrawCommonWindow(&plate);
    TkMn2DrawSheetCellPlate(plate.rect[0] - g_TkMn2KaizouReqFrameOfs[0], plate.rect[1] - g_TkMn2KaizouReqFrameOfs[1], 8);
    TkMn2DrawSheetCellPlate(plate.rect[0] + g_TkMn2KaizouReqMojiPlate4Rect[0] - g_TkMn2KaizouItemPlate.rect[0],
                  plate.rect[1] + g_TkMn2KaizouReqMojiPlate4Rect[1] - g_TkMn2KaizouItemPlate.rect[1], 9);
    px = x + g_TkMn2KaizouReqItemOfs[0];
    py = y + g_TkMn2KaizouReqItemOfs[1];
    TkMn2DrawShapeXY(px + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, py + g_TkMenuWeaponAbilityIconOfs[1], 0x10B);
    {
        int ox = g_TkMn2KaizouItemPlate.rect[0] - 0x10;
        px = (x + g_TkMn2KaizouReqIconOfs[0]) - ox;
        py = (y + g_TkMn2KaizouReqIconOfs[1]) - g_TkMn2KaizouItemPlate.rect[1];
    }
    TkMn2DrawShapeXY(px, py, 0xFF);
    if (id >= 0) {
        int count = MsGetSaveItemNum(id);
        int lack = 0;

        x += g_TkMn2KaizouReqItemOfs[0];
        y += g_TkMn2KaizouReqItemOfs[1];
        TkMn2DrawValueMR(x + 0xD3, y + 6, cost, 0);
        if (count < cost) {
            lack = 1;
        }
        TkMn2DrawMenuItem(id, x, y, 0);
        TkMn2DrawValueMR(px + g_TkMn2KaizouReqValueOfs[0] - 0x10, py + g_TkMn2KaizouReqValueOfs[1], count, 0);
        count -= cost;
        x = px + g_TkMn2KaizouReqRemainValueOfs[0] - 0x10;
        y = py + g_TkMn2KaizouReqRemainValueOfs[1];
        if (lack == 1) {
            TkMn2DrawMesMR(x, y, TkMenuMainMes(0x15), 0);
        } else {
            TkMn2DrawValueMR(x, y, count, 0);
        }
    }
}
