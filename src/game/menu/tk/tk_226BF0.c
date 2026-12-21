/* tu_251 0x226bf0-0x227c88: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_draw.h"

void func_00226BF0(int a, int b, int c, int d)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = (CmdRec *)func_001F3C58(p + 1, c, a, b, d);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226C78(int a, int b, int c, int d)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = (CmdRec *)TOAdpValueFontMClutRight(p + 1, c, a, b, d);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226D00(int a, int b, int c, int d)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = (CmdRec *)TOAdpValueFont3d80(p + 1, c, a, b, d);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226D88(int a, int b, int c)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = TOAdpShapeByKind(p + 1, a, b, c);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226E10(int a, int b, int c)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = (CmdRec *)func_001FE170(p + 1, c, a, b);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226E90(FlagRec *a)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = func_001FF020(p + 1, a->x10, a->x14, a->rect[0], a->rect[1], a->rect[2], a->x08, a->x0C);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226F28(FlagRec *a)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = func_001FF0F8(p + 1, a->x10, a->x14, a->rect[0], a->rect[1], a->rect[2], a->x08, a->x0C);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00226FC0(FlagRec *r) { TkMn2DrawRect(r->rect[0], r->rect[1], r->rect[2], r->rect[3], r->x08, r->x0C); }

void func_00226FE0(FlagRec *a)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = func_001FA320(p + 1, a->rect[0], a->rect[1], a->rect[2], a->rect[3], a->x08, a->x0C);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_00227070(int a, int b, int c, int d)
{
    CmdRec *p = D_0069384C;
    u32 n;

    D_0069384C = p + 1;
    D_0069384C = (CmdRec *)func_001F5290(p + 1, c, a, b, d);
    n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
    p->b3 = 0x10;
    p->b2 = 0;
    p->w0 = n - 1;
    p->w4 = 0;
    p->w8 = 0;
    p->wC = 0x50000000 | (n - 1);
}

void func_002270F8(int a, int b, int c)
{
    CmdRec *p;
    u32 n;

    if (!(func_00242040() & 2) || c == 0) {
        p = D_0069384C;
        D_0069384C = p + 1;
        D_0069384C = func_001FE578(p + 1, 0, a, b);
        n = ((u32)((u8 *)D_0069384C - (u8 *)p) + 15) >> 4;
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

    func_00226D88(x, y, 0x10);
    func_00226E10(x + w + 0x58, y + h, 0x10A);
    TkMn2DrawMesL(x + 0x1D, y + 1, TOMenuGetStatusMes(e), 0);
    func_00226C78(x + 0xD3, y + 6, s[k], 0);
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

void func_002274A0(int y, int h, int mode, int ratio)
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
    func_00225800(0, y1, 0x200, h1 - 1);
}

void TkMn2DumpPlate(FlagRec *a)
{
    func_002EF240(D_00571390, a->rect[0]);
    func_002EF240(D_00571398, a->rect[1]);
    func_002EF240(D_005713A0, a->rect[2]);
    func_002EF240(D_005713A8, a->rect[3]);
    func_002EF240(D_005713B0, a->x08);
    func_002EF240(D_005713C0, a->x0C);
}

u8 *TkMn2GetCommandName(int id) {
    u8 *pos;
    int sel = func_0013A398() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.name.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetCommandHelp(int id) {
    u8 *pos;
    int sel = func_0013A398() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetItemHelp(int id) {
    u8 *pos;
    int sel = func_0013A398();
    BattleItemData *t = MsGetRomItem(id, &pos);

    if (sel != 0) {
        sel = 1;
    }
    pos += t->action.help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetAbilityHelp(int id) {
    u8 *pos;
    int sel = func_0013A398() != 0;
    BattleAutoAbility *t = MsGetRomAbility(id, &pos);

    pos += t->help.parts[sel].offset;
    return pos;
}

u8 *TkMn2GetAbilityMes(int id) {
    u8 *pos;
    int sel = func_0013A398() != 0;
    BattleAutoAbility *t = MsGetRomAbility(id, &pos);

    pos += t->name.parts[sel].offset;
    return pos;
}

u8 *TkMn2ArmsMes(int a0) { return MsMenuGetText(5, a0, MsGetSaveConfigHiragana()); }

extern s16 D_00325878[2];

void func_002277F8(int x, int y, int id, int cost, int unused)
{
    FlagRec plate = D_00325A40;
    int px;
    int py;

    plate.rect[0] = x;
    plate.rect[1] = y;
    func_00226FE0(&plate);
    px = x + D_00325A58[0];
    py = y + D_00325A58[1];
    func_00226D88(px, py, 8);
    func_00226E10(px + D_00325878[0] + 0x58, py + D_00325878[1], 0xD7);
    func_00226E10(x + D_00325A60[0] + 0x10, y + D_00325A60[1], 0xFF);
    px = x + D_00325A58[0];
    py = y + D_00325A58[1];
    if (id >= 0) {
        int val = func_001BFE30(id);
        register int one __asm__("$16") = 1;
        int lack = val < cost;
        int x2;
        int x3;
        int y3;

        func_00226890(id, px, py, lack);
        x2 = x + D_00325A60[0];
        py = y + D_00325A60[1];
        px = x2 + 0x10;
        func_00226C78(x2 + D_00325A68[0], py + D_00325A68[1], val, lack);
        val -= cost;
        x3 = px + D_00325A70[0] - 0x10;
        y3 = py + D_00325A70[1];
        if (lack == one) {
            func_002265A8(x3, y3, TkMenuMainMes(0x15), 1);
        } else {
            func_00226C78(x3, y3, val, lack);
        }
    }
}

void func_00227A08(int x, int y, int id, int cost)
{
    FlagRec plate = D_00325AD0;
    int px;
    int py;

    plate.rect[0] = x;
    plate.rect[1] = y;
    func_00226FE0(&plate);
    func_00226210(plate.rect[0] - D_00325AC8[0], plate.rect[1] - D_00325AC8[1], 8);
    func_00226210(plate.rect[0] + D_00325AF0[0] - D_00325AD0.rect[0],
                  plate.rect[1] + D_00325AF0[1] - D_00325AD0.rect[1], 9);
    px = x + D_00325AE8[0];
    py = y + D_00325AE8[1];
    func_00226E10(px + D_00325878[0] + 0x58, py + D_00325878[1], 0x10B);
    {
        int ox = D_00325AD0.rect[0] - 0x10;
        px = (x + D_00325AF8[0]) - ox;
        py = (y + D_00325AF8[1]) - D_00325AD0.rect[1];
    }
    func_00226E10(px, py, 0xFF);
    if (id >= 0) {
        int val = func_001BFE30(id);
        register int one __asm__("$17") = 1;
        int lack;

        x += D_00325AE8[0];
        y += D_00325AE8[1];
        func_00226C78(x + 0xD3, y + 6, cost, 0);
        lack = val < cost;
        func_00226890(id, x, y, 0);
        func_00226C78(px + D_00325B08[0] - 0x10, py + D_00325B08[1], val, 0);
        val -= cost;
        x = px + D_00325B10[0] - 0x10;
        y = py + D_00325B10[1];
        if (lack == one) {
            func_002265A8(x, y, TkMenuMainMes(0x15), 0);
        } else {
            func_00226C78(x, y, val, 0);
        }
    }
}
