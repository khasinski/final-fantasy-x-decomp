/* tu_251 0x226bf0-0x227c88: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_draw.h"

void TkMn2DrawValueLR(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpValueFontLClutRight(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawValueMR(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpValueFontMClutRight(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawValueSR(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpValueFont3d80(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawShapeByKind(int a, int b, int c)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpShapeByKind(p + 1, a, b, c);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawShapeXY(int a, int b, int c)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAddPktShapeXY(p + 1, c, a, b);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawCommonPlateL(FlagRec *a)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpShapePair(p + 1, a->x10, a->x14, a->rect[0], a->rect[1], a->rect[2], a->x08, a->x0C);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawCommonPlateR(FlagRec *a)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpShapeLeftRight(p + 1, a->x10, a->x14, a->rect[0], a->rect[1], a->rect[2], a->x08, a->x0C);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawRectPlate(FlagRec *r) { TkMn2DrawRect(r->rect[0], r->rect[1], r->rect[2], r->rect[3], r->x08, r->x0C); }

void TkMn2DrawCommonWindow(FlagRec *a)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = TOAdpWindowFrame(p + 1, a->rect[0], a->rect[1], a->rect[2], a->rect[3], a->x08, a->x0C);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawWeaponName(int a, int b, int c, int d)
{
    CmdRec *p = g_TkMn2DrawCursor;
    u32 n;

    g_TkMn2DrawCursor = p + 1;
    g_TkMn2DrawCursor = (CmdRec *)TOAdpMenuIconWeaponName(p + 1, c, a, b, d);
    n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void TkMn2DrawHandCursor(int a, int b, int c)
{
    CmdRec *p;
    u32 n;

    if (!(TkMenuGetFrameCount() & 2) || c == 0) {
        p = g_TkMn2DrawCursor;
        g_TkMn2DrawCursor = p + 1;
        g_TkMn2DrawCursor = TOAdpShapeCursorId45Id9(p + 1, 0, a, b);
        n = ((u32)((u8 *)g_TkMn2DrawCursor - (u8 *)p) + 15) >> 4;
        p->b3 = 0x10;
        p->b2 = 0;
        p->w0 = n - 1;
        p->w4 = 0;
        p->w8 = 0;
        p->wC = 0x50000000 | (n - 1);
    }
}

void TkMn2DrawStatusPlate(int x, int y, int w, int h, int id, int e, int k)
{
    u8 *s = (u8 *)MsGetSavePlayerPtr(id); /* DEBT(CAST): byte table view of the party slot */

    TkMn2DrawShapeByKind(x, y, 0x10);
    TkMn2DrawShapeXY(x + w + 0x58, y + h, 0x10A);
    TkMn2DrawMesL(x + 0x1D, y + 1, TOMenuGetStatusMes(e), 0);
    TkMn2DrawValueMR(x + 0xD3, y + 6, s[k], 0);
}

void TkMn2GetCommonPlate(void *o_, const void *a1, const void *a2, const void *a3, int t0, int t1) {
    FlagRec *o = o_;

    TkMn2SeqGetRect(a1, o->rect);
    o->x08 = TkMn2SeqGetColor(a2);
    o->x0C = TkMn2SeqGetColor(a3);
    o->x10 = t0;
    o->x14 = t1;
}

void TkMn2GetCommonPlateCustom(int a0, FlagRec *o, const void *a2, const void *a3, const void *t0, int t1, int t2) {
    TkMn2SeqGetRectCustom(a0, a2, o->rect);
    o->x08 = TkMn2SeqGetColorCustom(a0, a3);
    o->x0C = TkMn2SeqGetColorCustom(a0, t0);
    o->x10 = t1;
    o->x14 = t2;
}

void TkMn2SeqGetRect(const void *name, void *rect_) {
    s16 *rect = rect_;

    TOSeqGetRect(1, name, rect, rect + 1, rect + 2, rect + 3);
}

void TkMn2SeqGetRectCustom(int a0, const void *a1, s16 *rect) { TOSeqGetRect(a0, a1, rect, rect + 1, rect + 2, rect + 3); }

int TkMn2SeqGetColor(const void *id) {
    int v;

    TOSeqGetColor(1, id, &v);
    return v;
}

int TkMn2SeqGetColorCustom(int a0, const void *a1) {
    int v;

    TOSeqGetColor(a0, a1, &v);
    return v;
}

s16 TkMn2SeqGetNum(const void *id) {
    s16 v;

    TOSeqGetNum(1, id, &v);
    return v;
}

s16 TkMn2SeqGetNumCustom(int a0, const void *a1) {
    s16 v;

    TOSeqGetNum(a0, a1, &v);
    return v;
}

void TkMn2SeqGetPos(const void *name, void *out_) {
    s16 *out = out_;

    TOSeqGetPoint(1, name, out, out + 1);
}

void TkMn2SeqGetPosCustom(int a0, const void *a1, s16 *out) { TOSeqGetPoint(a0, a1, out, out + 1); }

void TkMn2SeqStartScene(const void *name) { TOSeqStartScene(1, name); }

void TkMn2SeqStopScene(const void *name) { TOSeqStopScene(1, name); }

void TkMn2DrawScissorWipeY(int y, int h, int mode, int ratio)
{
    int y1;
    int h1;
    int dy;

    switch (mode) {
    case 1:
        dy = (h * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            y1 = y + (h - dy);
        } else {
            y1 = y;
        }
        h1 = dy - 2;
        if (h1 < 0) {
            h1 = 0;
        }
        break;
    case 2:
        dy = (h * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            y1 = y;
        } else {
            y1 = y + dy + 2;
        }
        h1 = h - dy;
        if (h1 < 0) {
            h1 = 0;
        }
        break;
    case 0:
    default:
        y1 = y;
        h1 = h;
        break;
    }
    TkMn2DrawScissorRect(0, y1, 0x200, h1 - 1);
}

void TkMn2DumpPlate(FlagRec *a)
{
    func_002EF240(g_TkMn2DumpPlateXFmt, a->rect[0]);
    func_002EF240(g_TkMn2DumpPlateYFmt, a->rect[1]);
    func_002EF240(g_TkMn2DumpPlateWFmt, a->rect[2]);
    func_002EF240(g_TkMn2DumpPlateHFmt, a->rect[3]);
    func_002EF240(g_TkMn2DumpPlateC0Fmt, a->x08);
    func_002EF240(g_TkMn2DumpPlateC1Fmt, a->x0C);
}

u8 *TkMn2GetCommandName(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.name.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetCommandHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetItemHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana();
    BattleItemData *t = MsGetRomItem(id, &pos);

    if (sel != 0) {
        sel = 1;
    }
    pos += t->action.help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetAbilityHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    BattleAutoAbility *t = MsGetRomAbility(id, &pos);

    pos += t->help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetAbilityMes(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    BattleAutoAbility *t = MsGetRomAbility(id, &pos);

    pos += t->name.parts[sel].offset;
    return pos;
}

u8 *TkMn2ArmsMes(int a0) { return MsMenuGetText(5, a0, MsGetSaveConfigHiragana()); }

extern s16 g_TkMenuWeaponAbilityIconOfs[2];

void TkMn2ItemRequireWindow(int x, int y, int id, int cost, int unused)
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
        int val = MsGetSaveItemNum(id);
        register int one __asm__("$16") = 1;
        int lack = val < cost;
        int x2;
        int x3;
        int y3;

        TkMn2DrawMenuItem(id, px, py, lack);
        x2 = x + g_TkMn2SummonReqIconOfs[0];
        py = y + g_TkMn2SummonReqIconOfs[1];
        px = x2 + 0x10;
        TkMn2DrawValueMR(x2 + g_TkMn2SummonReqValueOfs[0], py + g_TkMn2SummonReqValueOfs[1], val, lack);
        val -= cost;
        x3 = px + g_TkMn2SummonReqRemainValueOfs[0] - 0x10;
        y3 = py + g_TkMn2SummonReqRemainValueOfs[1];
        if (lack == one) {
            TkMn2DrawMesMR(x3, y3, TkMenuMainMes(0x15), 1);
        } else {
            TkMn2DrawValueMR(x3, y3, val, lack);
        }
    }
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
        int val = MsGetSaveItemNum(id);
        register int one __asm__("$17") = 1;
        int lack;

        x += g_TkMn2KaizouReqItemOfs[0];
        y += g_TkMn2KaizouReqItemOfs[1];
        TkMn2DrawValueMR(x + 0xD3, y + 6, cost, 0);
        lack = val < cost;
        TkMn2DrawMenuItem(id, x, y, 0);
        TkMn2DrawValueMR(px + g_TkMn2KaizouReqValueOfs[0] - 0x10, py + g_TkMn2KaizouReqValueOfs[1], val, 0);
        val -= cost;
        x = px + g_TkMn2KaizouReqRemainValueOfs[0] - 0x10;
        y = py + g_TkMn2KaizouReqRemainValueOfs[1];
        if (lack == one) {
            TkMn2DrawMesMR(x, y, TkMenuMainMes(0x15), 0);
        } else {
            TkMn2DrawValueMR(x, y, val, 0);
        }
    }
}
