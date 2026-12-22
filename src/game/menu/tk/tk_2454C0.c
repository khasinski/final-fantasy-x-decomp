/* tu_270 0x2454c0-0x249328: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_packet.h"
#include "ffx/dma_channel.h"
#include "ffx/model_work.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_draw.h"

u64 TOGetGsRegWord(void);
void TkMenuDrawScissorRect(int x, int y, int w, int h);
GsAdPacket *TkMenuDrawEndCapBarR(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *MenuDraw_BarV(GsAdPacket *q, int n, TkSpr *src, int x, int y);
GsAdPacket *MenuDraw_Bar(GsAdPacket *q, int n, TkSpr *src, int x, int y);
GsAdPacket *MenuDraw_Bar2(GsAdPacket *q, int n1, int n, TkSpr *src, int x, int y);
GsAdPacket *TkMenuDrawThreeSegmentBar(GsAdPacket *q, int x, int y, int w1, int w2);

u32 func_002454C0(void) { return 0x1D57B00; }

void *TkMenuGetBuildDateStringB(void) {
    return g_TkMenuBuildDateStringB;
}

int TkMenuDraw1612Width(u8 *s) { return TOGetTextWidthInterMode(s); }

int TkMenuDraw1208Width(u8 *s) { return TOTextWidthGlyphs(s); }

int TkMenuDraw1612WidthHeight(u8 *text, int font) { return TOGetMessageSizePackedFont(font, text); }


void TkMenuDrawInitString(void)
{
    TkVU1SyncPath();
    g_TkMenuPacketBase = g_TkMenuPacketPtr = Sg_PacketGetPtr();
}

void TkMenuDrawScissorClear(void) { TkMenuDrawScissorRect(0, 0, 0x1FF, 0x19F); }

void TkMenuDrawEndTag(void)
{
    TkDmaTag *p = (TkDmaTag *)g_TkMenuPacketPtr;

    p->control = 0x70;
    p->qwc = 0;
    p->address = 0;
    p->vifNop = 0;
    p->vifDirect = 0;
}

void TkMenuDrawEnv(void)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);

    q[0].data = 0x1000000000008004UL;
    q[0].reg = 0xE;
    q[1].data = 5;
    q[1].reg = 8;
    q[2].data = 0x3000D;
    q[2].reg = 0x47;
    q[3].data = 0x44;
    q[3].reg = 0x42;
    q[4].data = 0;
    q[4].reg = 0x49;
    q += 5;
    tkFinishPacket(tag, (u8 *)q);
    g_TkMenuPacketPtr = (u8 *)q;
}

void TkMenuDrawSp3StretchD(TkSpr *a, int b, int c, int d);
void TkMenuDrawSp3AUR(int a, int b, int c, int d);
void TkMenuDrawSp3A(int a, int b, int c, int d);
void TkMenuDrawSp3(int a, int b, int c);
int TkMenuGetFrameCount(void);

void TkMenuDrawScrollBar(int x, int y, int h, int top, int page, int total)
{
    int rx = x;
    register int ry __asm__("$18") = y; /* DEBT(REG): retain the scrollbar origin in s2 across sprite calls. */
    TkSpr *spr = TkMenuGetTableEntry(0x2C, &g_TkMenuSpriteTable);
    int bar_h = h - 0x18;
    int alpha = TkMenuGetFrameCount() << 3;

    alpha &= 0xFF;
    alpha = (alpha > 0x7F) ? 0 : 0x80;
    if (page < total) {
        if (top != 0) {
            TkMenuDrawSp3AUR(rx, ry - 7, 0x2E, alpha);
        }
        if (top + page < total) {
            TkMenuDrawSp3A(rx, ry + h - 9, 0x2E, alpha);
        }
        TkMenuDrawSp3(rx + 3, ry + 9, 0x2C);
        __asm__("" : "+r"(ry)); /* DEBT(ORDER): form the bottom edge after drawing the top edge. */
        TkMenuDrawSp3(rx + 3, h + ry - 0xD, 0x2D);
        TkMenuDrawSp3StretchD(spr, rx + 3, ry + 0x11, h - 0x20);
        {
            register int y0 __asm__("$2") = ry + 0xD; /* DEBT(REG): keep the thumb origin in v0 during scaling. */
            int ty = (bar_h * top) / total;
            int th = (bar_h * page) / total - 1;
            TkMenuDrawRect(rx + 5, y0 + ty, 5, th, 0x80DFA6AD, 0x80DFA6AD);
        }
    }
}

void TkMenuDrawFrameBox(int id, int x, int y, int w, int h)
{
    TkMenuDrawSp3(x, y, id);
    TkMenuDrawSp3(x + w - 0x10, y, id + 1);
    TkMenuDrawSp3(x, y + h - 0x10, id + 2);
    TkMenuDrawSp3(x + w - 0x10, y + h - 0x10, id + 3);
    TkMenuDrawSp3StretchR(TkMenuGetTableEntry(id + 4, &g_TkMenuSpriteTable), x + 0x10, y, w - 0x20);
    TkMenuDrawSp3StretchD(TkMenuGetTableEntry(id + 5, &g_TkMenuSpriteTable), x, y + 0x10, h - 0x20);
    TkMenuDrawSp3StretchRD(TkMenuGetTableEntry(id + 6, &g_TkMenuSpriteTable), x + 0x10, y + 0x10, w - 0x20, h - 0x20);
    TkMenuDrawSp3StretchD(TkMenuGetTableEntry(id + 7, &g_TkMenuSpriteTable), x + w - 0x10, y + 0x10, h - 0x20);
    TkMenuDrawSp3StretchR(TkMenuGetTableEntry(id + 8, &g_TkMenuSpriteTable), x + 0x10, y + h - 0x10, w - 0x20);
}

void TkMenuDrawScissorRect(int x, int y, int w, int h)
{
    u8 *p;
    TkDmaTag *tag;
    GsAdPacket *q;
    int dx, dy;
    int x0, x1, y0, y1;

    dx = w + x;
    dy = h + y;
    if (x >= 0) {
        x0 = x < 0x200 ? x : 0x1FF;
    } else {
        x0 = 0;
    }
    if (dx >= 0) {
        x1 = dx < 0x200 ? dx : 0x1FF;
    } else {
        x1 = 0;
    }
    if (y >= 0) {
        y0 = y < 0x1A0 ? y : 0x19F;
    } else {
        y0 = 0;
    }
    if (dy >= 0) {
        if (dy >= 0x1A0) {
            y1 = 0x19F;
        } else {
            y1 = dy;
        }
    } else {
        y1 = 0;
    }
    p = g_TkMenuPacketPtr;
    tag = (TkDmaTag *)p;
    q = (GsAdPacket *)(p + 0x10);
    q[0].data = 0x2000000000008001UL;
    q[0].reg = 0xEE;
    q[1].data = ((u64)x0) | ((u64)x1 << 16) | ((u64)y0 << 32) | ((u64)y1 << 48);
    q[1].reg = 0x40;
    q[2].data = 0x3000C;
    q[2].reg = 0x47;
    q += 3;
    tkFinishPacket(tag, (u8 *)q);
    g_TkMenuPacketPtr = (u8 *)q;
}

void TkMenuDrawRect(int x, int y, int w, int h, u32 c0, u32 c1)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);
    int x0 = (x + 0x700) << 4;
    int y0 = (y + 0x730) << 4;
    int x1 = (x + w + 0x700) << 4;
    int y1 = (y + h + 0x730) << 4;

    q[0].data = 0xA400000000008001UL;
    q[0].reg = 0xF515151510UL;
    q[1].data = 0x14C;
    q[1].reg = c0;
    q[2].data = x0 | ((u64)y0 << 16);
    q[2].reg = c1;
    q[3].data = x1 | ((u64)y0 << 16);
    q[3].reg = c0;
    q[4].data = x0 | ((u64)y1 << 16);
    q[4].reg = c1;
    q[5].data = x1 | ((u64)y1 << 16);
    q[5].reg = 0;
    q += 6;
    tkFinishPacket(tag, (u8 *)q);
    g_TkMenuPacketPtr = (u8 *)q;
}

void TkMenuDrawBarCaps(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpBarCapsDefault(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawCursor2(int a, int b) {
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    int y = b - 3; /* DEBT(ORDER): temporaries steer argument evaluation order */
    int x = a - 0x16;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpCursorFlip(p + 0x10, x, y, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawBarCaps2(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpBarCapsDefault(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void func_00245CF8(void) {
}

void TkMenuDrawEndCapBarRSprite20(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarR((GsAdPacket *)(tag + 1), a, b, 0x20, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite24(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarR((GsAdPacket *)(tag + 1), a, b, 0x24, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite26(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarR((GsAdPacket *)(tag + 1), a, b, 0x26, c, 0x1);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite22(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarR((GsAdPacket *)(tag + 1), a, b, 0x22, c, 0x1);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite20(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarL((GsAdPacket *)(tag + 1), a, b, 0x20, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite24(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarL((GsAdPacket *)(tag + 1), a, b, 0x24, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite26(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarL((GsAdPacket *)(tag + 1), a, b, 0x26, c, 0x1);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite22(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawEndCapBarL((GsAdPacket *)(tag + 1), a, b, 0x22, c, 0x1);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3ThreeSegmentBar(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TkMenuDrawThreeSegmentBar((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawBarCaps_thunk(int a0, int a1, int a2) { TkMenuDrawBarCaps(a0, a1, a2); }

void func_00246218(int a0, int a1, int a2) { TkMenuDrawBarCaps(a0, a1, a2); }

void TkMenuDrawSp30(int a0, int a1, int a2) { TkMenuDrawSp3(a0, a1, 0); }

void func_00246228(void) {
}

void TkMenuDrawSp3R0(int a0, int a1, int a2) { TkMenuDrawSp3R(a0, a1, 0); }

void TkMenuDrawEasyMes1612(u8 *a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAddPktMesFontL(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1612WithMacro(u8 *a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAddPktMesFontLKey(p + 0x10, b, a, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawBaseMesClutNonEmpty(char *s, int x, int y, int a)
{
    TkDmaTag *c = (TkDmaTag *)g_TkMenuPacketPtr;
    u8 *end;

    if (func_002F0840(s) != 0) {
        g_TkMenuPacketPtr = (u8 *)(c + 1);
        end = TOAddPktBaseMesFont(c + 1, s, x, y, a);
        g_TkMenuPacketPtr = (u8 *)end;
        tkFinishPacket(c, end);
    }
}

void TkMenuDrawEasyMes1612ClutRight(u8 *s, int y, int a, int b)
{
    TkDmaTag *c = (TkDmaTag *)g_TkMenuPacketPtr;
    u8 *end;

    g_TkMenuPacketPtr = (u8 *)(c + 1);
    end = TOAddPktMesFontLStyle(g_TkMenuPacketPtr, s, y - TkMenuDraw1612Width(s), a, b);
    g_TkMenuPacketPtr = (u8 *)end;
    tkFinishPacket(c, end);
}

void TkMenuDrawEasyMes1612ClutAlpha(u8 *a, int b, int c, int d, int e)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAddPktMesFontLStyleAlpha(p + 0x10, a, b, c, d, e);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawChar1612(u8 *a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAddPktMesFontLChar(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontS(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpValueFontS(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontSRight(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpValueFontSRight(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontLRight(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpValueFontLRight(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1208(u8 *a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAdpStrFontS(p + 0x10, a, b, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawMes1208Clut(u8 *a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAdpStrFontS(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1208Right(u8 *a, int b, int c)
{
    u8 *p;
    TkDmaTag *tag;
    u16 w = TkMenuDraw1208Width(a);

    p = g_TkMenuPacketPtr;
    tag = (TkDmaTag *)p;
    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAdpStrFontS(p + 0x10, a, b - w, c, 0);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawItemNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktMenuItemNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawWeaponNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAddPktMenuWeaponNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawAbilityNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktMenuAbilityNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawChrNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktChrNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawKeyItemNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktMenuKeyItemNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawActionNameIcon(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAddPktMenuActionNameIcon(p + 0x10, a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawThreePartBarH14(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpThreePartBarH14(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

int TkMenuDrawWindowFrameSetScissor(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)g_TkMenuPacketPtr;
    u8 *end;

    g_TkMenuPacketPtr = (u8 *)(c + 1);
    end = TOAdpWindowFrameSheet3E00(c + 1, x, y, x + w - 1, y + h - 1);
    g_TkMenuPacketPtr = (u8 *)end;
    tkFinishPacket(c, end);
    if (w >= 0x29) {
        if (h >= 9) {
            TkMenuDrawScissorRect(x + 0x14, y + 4, w - 0x28, h - 8);
            return 1;
        }
        return 0;
    }
    return 0;
}

void TkMenuDrawWindowFrame(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)g_TkMenuPacketPtr;
    u8 *end;

    g_TkMenuPacketPtr = (u8 *)(c + 1);
    end = TOAdpWindowFrameSheet3E00(c + 1, x, y, x + w - 1, y + h - 1);
    g_TkMenuPacketPtr = (u8 *)end;
    tkFinishPacket(c, end);
}

void TkMenuDrawThreePartBarH18(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpThreePartBarH18(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawBlackBarFullWidth(int a) {
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpBlackBarXYWDefault(p + 0x10, 0, a, 0x200);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawBlackBar(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAdpBlackBarXYWDefault(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

int TkMenuDrawWindow1612(int x, int y, int w, int h)
{
    TkDmaTag *c = (TkDmaTag *)g_TkMenuPacketPtr;
    u8 *end;

    g_TkMenuPacketPtr = (u8 *)(c + 1);
    end = TOAdpWindow1612Frame(c + 1, x, y, w, h);
    g_TkMenuPacketPtr = (u8 *)end;
    tkFinishPacket(c, end);
    if (w >= 0x25) {
        if (h >= 0xB) {
            TkMenuDrawScissorRect(x + 0x12, y + 5, w - 0x24, h - 0xA);
            return 1;
        }
        return 0;
    }
    return 0;
}

void TkMenuDrawCurvedBox(int a, int b) {
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = MenuDraw_CurvedBox(p + 0x10, a, b);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawScissorWipeY(MenuClipBounds *o, int mode, int v)
{
    int y, h, d, t1, t2;

    switch (mode) {
    case 1:
        y = o->height;
        h = (y * (v < 0 ? -v : v)) / 4096;
        if (v >= 0) {
            t1 = y - h + 3;
            y = o->y + t1;
        } else {
            y = o->y;
        }
        h = h - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 2:
        h = o->height;
        d = (h * (v < 0 ? -v : v)) / 4096;
        if (v >= 0) {
            y = o->y + 3;
        } else {
            t2 = d + 3;
            y = o->y + t2;
        }
        h = h - d - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 0:
    default:
        y = o->y + 3;
        h = o->height - 6;
        break;
    }
    TkMenuDrawScissorRect(0, y, 0x1FF, h);
}

void TkMenuDrawScissorWipeYTrimTop10(MenuClipBounds *o, int mode, int v) {
    int b = o->y;
    int a = o->height;

    o->height = a - 10;
    o->y = b + 10;
    TkMenuDrawScissorWipeY(o, mode, v);
    o->y = b;
    o->height = a;
}

void TkMenuDrawIconSpriteTriple(int a, int b) {
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = TOAdpIconSpriteTriple(p + 0x10, a, b);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawIconSprite(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)TOAdpIconSprite(p + 0x10, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3A(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpritePA((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AHalf(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP8A((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3Half(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP8((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchD(TkSpr *a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_Bar((GsAdPacket *)(tag + 1), d, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchR(TkSpr *a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_BarV((GsAdPacket *)(tag + 1), d, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchRD(TkSpr *a, int b, int c, int d, int e)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_Bar2((GsAdPacket *)(tag + 1), d, e, a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

static inline u8 *_tk_PutTex0(u8 *p, u64 tex, u32 col)
{
    GsAdPacket *cur = (GsAdPacket *)p;

    cur[0].data = 0x1000000000000001UL;
    cur[0].reg = 0xE;
    cur[1].data = 1;
    cur[1].reg = 0x14;
    cur += 2;
    cur[0].data = 0x2400000000008001UL;
    cur[0].reg = 0x16;
    cur[1].data = tex;
    cur[1].reg = col;
    cur += 2;
    return (u8 *)cur;
}

void TkMenuDrawSp3Tex0(u64 tex, u32 col)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = _tk_PutTex0(0x10 + p, tex, col);
    n = (u32)(g_TkMenuPacketPtr - p);
    n = (n + 15) >> 4;
    tag->control = 0x10;
    tag->mark = 0;
    tag->qwc = n - 1;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | (n - 1);
}

void TkMenuDrawSp3R(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_Sprite((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3RA(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteA((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3UR(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteV((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AUR(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteVA((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3URHalf(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteV8((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AURHalf(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteV8A((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3WithBorder(int x, int y, int z)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP1((GsAdPacket *)(tag + 1), x, y, z);
    n = (u32)(g_TkMenuPacketPtr - p);
    n += 15;
    n = (n >> 4) - 1; /* DEBT(FAKE): split keeps the original register use */
    tag->control = 0x10;
    tag->qwc = n;
    tag->mark = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | n;
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void TkMenuDrawSp3AWithBorder(int x, int y, int z, int w)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    u32 n;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP1A((GsAdPacket *)(tag + 1), x, y, z, w);
    n = (u32)(g_TkMenuPacketPtr - p);
    n += 15;
    n = (n >> 4) - 1; /* DEBT(FAKE): split keeps the original register use */
    tag->control = 0x10;
    tag->qwc = n;
    tag->mark = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | n;
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void TkMenuDrawSp3P2(int a, int b, int c)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP2((GsAdPacket *)(tag + 1), a, b, c);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3P2A(int a, int b, int c, int d)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;

    g_TkMenuPacketPtr = p + 0x10;
    g_TkMenuPacketPtr = (u8 *)MenuDraw_SpriteP2A((GsAdPacket *)(tag + 1), a, b, c, d);
    tkFinishPacket(tag, g_TkMenuPacketPtr);
}

TkSpr *TkMenuGetTableEntry(u32 i, TkSpriteTable *tbl)
{
    if (i >= tbl->count) {
        return 0;
    }
    return (TkSpr *)((u8 *)tbl + tbl->offsets[i]);
}

static __inline__ void spriteTexture(GsAdPacket *q, u64 tex, u32 alpha)
{
    GsAdPacket *p2;

    q[0].data = 0x1000000000000001UL;
    {
        register u64 r14 asm("$3") = 0xE; /* DEBT(REG): keep the GIF register selector in v1 during tag stores. */
        q[0].reg = r14;
    }
    q[1].data = 1;
    q[1].reg = 0x14;
    q[2].data = 0x2400000000008001UL;
    p2 = q + 2;
    p2[0].reg = 0x16;
    p2[1].data = tex;
    /* DEBT(FAKE): A second use of tex keeps the result live until GCC folds the shifted term to zero. */
    p2[1].reg = (u32)((alpha << 24) | 0x808080) | ((tex >> 32) >> 32);
}

GsAdPacket *MenuDraw_Sp3Body(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;
    int u1;
    int x1;
    int y1;
    int d;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = e->u << 4;
            u0 += 8;
            v0 = e->v << 4;
            v0 += 8;
            x0 = e->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = e->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (e->tw << 4);
            vb = v0 + (e->th << 4);
            x1 = x0 + (e->w << 4);
            y1 = y0 + (e->h << 4);
            if (u1 > 0xFF0) {
                d = u1 - 0xFF0;
                x1 -= d;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = u1 | ((u64)vb << 16);
            q[3].data = x1 | ((u64)y1 << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *MenuDraw_Sp3RBody(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = (e->u << 4) - 8;
            if (u0 < 0) {
                u0 = 0;
            }
            v0 = (e->v << 4) + 8;
            vb = v0 + (e->th << 4);
            x0 = x - (e->dx << 4) + offx;
            y0 = (e->dy << 4) + y + offy;
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = (u0 + (e->tw << 4)) | ((u64)vb << 16);
            q[3].data = (x0 - (e->w << 4)) | ((u64)(y0 + (e->h << 4)) << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *MenuDraw_Sp3UBody(GsAdPacket *q, int unused, int x, int y, int id, int offx, int offy, int alpha)
{
    TkSpr *spr;
    TkSprPart *e;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int vb;
    int u1;
    int x1;
    int y1;
    int d;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        e = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = e->u << 4;
            u0 += 8;
            v0 = e->v << 4;
            v0 -= 8;
            if (v0 < 0) {
                v0 = 0;
            }
            x0 = e->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = e->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (e->tw << 4);
            vb = v0 + (e->th << 4);
            vb -= 8;
            x1 = x0 + (e->w << 4);
            y1 = y0 + (e->h << 4);
            if (u1 > 0xFF0) {
                d = u1 - 0xFF0;
                x1 -= d;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y1 << 16);
            q[2].reg = u1 | ((u64)vb << 16);
            q[3].data = x1 | ((u64)y0 << 16);
            e++;
            q[0].data = 0x6400000000008001UL;
            q[0].reg = 0xF53530UL;
            q[1].data = 0x156;
            q += 4;
        }
    }
    return q;
}


GsAdPacket *MenuDraw_SpriteP(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3Body(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpritePA(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP8(GsAdPacket *q, int x, int y, int id, int unused)
{
    return MenuDraw_Sp3Body(q, 0, x, y, id, 8, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteP8A(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(q, 0, x, y, id, 8, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP1(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3Body(q, 1, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteP1A(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(q, 1, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP2(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3Body(q, 2, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteP2A(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(q, 2, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_Sprite(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteA(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3RBody(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_Sprite1(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(q, 1, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_Sprite2(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(q, 2, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteV(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3UBody(q, 0, x, y, id, 0, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteVA(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3UBody(q, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteV8(GsAdPacket *q, int x, int y, int id)
{
    return MenuDraw_Sp3UBody(q, 0, x, y, id, 8, 0, 0x80);
}

GsAdPacket *MenuDraw_SpriteV8A(GsAdPacket *q, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3UBody(q, 0, x, y, id, 8, 0, alpha);
}

GsAdPacket *TkMenuDrawEndCapBarR(GsAdPacket *q, int x, int y, int id, int w, int flag)
{
    TkSprPart *p;
    GsAdPacket *cur;
    register TkSpr *src __asm__("$19") = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable); /* DEBT(REG): keep the sprite in s3 and the packet cursor in s2. */

    TkMenuGetTableEntry(id + 1, &g_TkMenuSpriteTable);
    switch (flag) {
    case 0:
        w -= 0x24;
        break;
    case 1:
        w -= 0x24;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = q;
    if (w > 0) {
        u64 tex = TOGetGsRegWord();
        int x0;
        int x1;
        int y0;
        int y1;
        int u1;
        int v0;
        int h1;

        cur[0].data = 0x1000000000000001UL;
        cur[0].reg = 0xE;
        cur[1].data = 1;
        cur[1].reg = 0x14;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *p2 = cur + 2;
            cur += 4;
            p2[0].reg = 0x16;
            p2[1].data = tex;
            p2[1].reg = 0x80808080UL;
        }

        p = src->parts;
        x0 = x + p->w;
        if (flag != 0) {
            x0 += 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + p->h;
        x1 = x0 + w;
        u1 = (src->parts[0].u + p->w - 1) << 4;
        v0 = (p->v << 4) + 8;
        h1 = p->th << 4;
        u1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = 0x6400000000008001UL;
        cur[0].reg = 0xF53530UL;
        cur[1].data = 0x156;
        cur[1].reg = u1 | ((u64)v0 << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u1 | ((u64)(v0 + h1) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        p = src->parts;
    }
    cur = MenuDraw_SpriteP(cur, x, y, id);
    x += p->w + w;
    return MenuDraw_SpriteP(cur, flag != 0 ? x + 8 : x, y, id + 1);
}

GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *q, int x, int y, int id, int w, int flag)
{
    TkSprPart *p;
    GsAdPacket *cur;
    TkSpr *src = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);

    TkMenuGetTableEntry(id + 1, &g_TkMenuSpriteTable);
    switch (flag) {
    case 0:
        w -= 0x24;
        break;
    case 1:
        w -= 0x24;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = q;
    if (w > 0) {
        u64 tex = TOGetGsRegWord();
        int x0;
        int x1;
        int y0;
        int y1;
        int u1;
        int v0;
        int h1;

        cur[0].data = 0x1000000000000001UL;
        cur[0].reg = 0xE;
        cur[1].data = 1;
        cur[1].reg = 0x14;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *p2 = cur + 2;
            cur += 4;
            p2[0].reg = 0x16;
            p2[1].data = tex;
            p2[1].reg = 0x80808080UL;
        }

        p = src->parts;
        x0 = x - p->w;
        if (flag != 0) {
            x0 -= 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + p->h;
        x1 = x0 - w;
        u1 = (src->parts[0].u + p->w - 1) << 4;
        v0 = (p->v << 4) + 8;
        h1 = p->th << 4;
        u1 -= 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = 0x6400000000008001UL;
        cur[0].reg = 0xF53530UL;
        cur[1].data = 0x156;
        cur[1].reg = u1 | ((u64)v0 << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u1 | ((u64)(v0 + h1) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        p = src->parts;
    }
    cur = MenuDraw_Sprite(cur, x, y, id);
    x -= p->w + w;
    return MenuDraw_Sprite(cur, flag != 0 ? x - 8 : x, y, id + 1);
}

GsAdPacket *MenuDraw_BarV(GsAdPacket *q, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + p->h;
        int x0 = x + 0x700;
        int x1 = x0 + n;
        int u1 = (src->parts[0].u + p->w - 1) << 4;
        int v0 = (p->v << 4) + 8;
        int h1 = p->th << 4;
        u1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u1 | ((u64)v0 << 16);
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = u1 | ((u64)(v0 + h1) << 16);
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *MenuDraw_Bar(GsAdPacket *q, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + n;
        int v1 = (p->v + p->th - 1) << 4;
        int x0 = x + 0x700;
        int x1 = x0 + p->w;
        int u0 = src->parts[0].u << 4;
        int w1 = p->tw << 4;
        u64 v1s;
        u0 += 8;
        v1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        v1s = (u64)v1 << 16;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u0 | v1s;
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = (u0 + w1) | v1s;
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *MenuDraw_Bar2(GsAdPacket *q, int n1, int n, TkSpr *src, int x, int y)
{
    if (n > 0) {
        TkSprPart *p = src->parts;
        int y0 = y + 0x730;
        int y1 = y0 + n;
        int x0 = x + 0x700;
        int x1 = x0 + n1;
        int v1 = (p->v + p->th - 1) << 4;
        int u1 = (src->parts[0].u << 4) + 8;
        int w1 = p->tw << 4;
        u64 v1s;
        v1 += 8;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        v1s = (u64)v1 << 16;

        q[0].data = 0x6400000000008001UL;
        q[0].reg = 0xF53530UL;
        q[1].data = 0x156;
        q[1].reg = u1 | ((u64)v1 << 16);
        q[2].data = x0 | ((u64)y0 << 16);
        q[2].reg = (u1 + w1) | ((u64)v1 << 16);
        q[3].data = x1 | ((u64)y1 << 16);
        q += 4;
    }
    return q;
}

GsAdPacket *TkMenuDrawThreeSegmentBar(GsAdPacket *q, int x, int y, int w1, int w2)
{
    register int rx __asm__("$22") = x; /* DEBT(REG): retain the left edge in s6 across the sprite lookups. */
    int ry = y;
    int rw1 = w1;
    int rw2 = w2;
    TkSpr *s1 = TkMenuGetTableEntry(0x29, &g_TkMenuSpriteTable);
    TkSpr *s2;
    u64 tex;
    GsAdPacket *p2;

    rw1 -= 0x10;
    s2 = TkMenuGetTableEntry(0x2A, &g_TkMenuSpriteTable);
    rw2 -= 0x10;
    tex = TOGetGsRegWord();
    q[0].data = 0x1000000000000001UL;
    q[0].reg = 0xE;
    q[1].data = 1;
    q[1].reg = 0x14;
    q[2].data = 0x2400000000008001UL;
    p2 = q + 2;
    q += 4;
    p2[0].reg = 0x16;
    p2[1].data = tex;
    p2[1].reg = 0x80808080UL;
    q = MenuDraw_SpriteP(q, rx, ry, 0x29);
    q = MenuDraw_BarV(q, rw1, s1, rx + s1->parts[0].w, ry);
    {
        register int t1 __asm__("$3") = rx + 0x10; /* DEBT(REG): form the second segment origin in v1 before adding the width. */
        rx = t1 + rw1;
    }
    q = MenuDraw_SpriteP(q, rx, ry, 0x2A);
    q = MenuDraw_BarV(q, rw2, s2, rx + s2->parts[0].w, ry);
    {
        int t2 = rx + 0x10;
        return MenuDraw_SpriteP(q, t2 + rw2, ry, 0x2B);
    }
}

void TkMenuDrawTriangle(int x0, int y0, int x1, int y1, int x2, int y2)
{
    u8 *p = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)p;
    GsAdPacket *q = (GsAdPacket *)(p + 0x10);


    q[0].data = 0x8400000000008001UL;
    q[0].reg = 0xF5151510UL;
    q[1].data = 0x14B;
    q[1].reg = 0x80FFFFFFFFUL;
    q[2].data = (x0 << 4) | ((u64)(y0 << 4) << 16);
    q[2].reg = 0x80FFFFFFFFUL;
    q[3].data = (x1 << 4) | ((u64)(y1 << 4) << 16);
    q[3].reg = 0x80FFFFFFFFUL;
    q[4].data = (x2 << 4) | ((u64)(y2 << 4) << 16);
    q[4].reg = 0;
    q += 5;
    tkFinishPacket(tag, (u8 *)q);
    g_TkMenuPacketPtr = (u8 *)q;
}

void TkMenuDrawScrollListRows(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 (*arg6)(s32, s32, s32)) {
    s32 temp_3;
    s32 temp_4;
    s32 temp_6;
    s32 var_16;
    s32 var_17;
    s32 var_18;
    s32 var_2;
    s32 var_7;

    var_7 = arg3;
    var_2 = (arg5 < 0) ? -arg5 : arg5;
    temp_6 = var_2 + 0xFFF;
    temp_4 = ((s32)temp_6 / 4096);
    var_18 = arg4 - temp_4;
    var_17 = arg1 - (temp_4 * arg2);
    if (arg5 != 0) {
        temp_3 = arg2 * arg5;
        var_7 += temp_4 * 2;
        var_17 += ((s32)temp_3 / 4096);
    }
    if (var_7 > 0) {
        var_16 = var_7;
        do {
            var_16 -= 1;
            arg6(var_18, arg0, var_17);
            var_17 += arg2;
            var_18 += 1;
        } while (var_16 != 0);
    }
}

void TkMenuSendDmaVif1(u8 *buf) /* DEBT(TYPE): argument unused, the global is reread */
{
    DmaChannel *h = sceDmaGetChan(1);

    DMA_ENABLE_TAG_TRANSFER(h);
    TkVU1SyncPath();
    FlushCache(0);
    sceDmaSend(h, g_TkMenuPacketBase);
}

void TkMenuDrawKick(void)
{
    TkMenuDrawScissorClear();
    TkMenuDrawEndTag();
    TkMenuSendDmaVif1(g_TkMenuPacketBase);
    TkVU1SyncPath();
    TkMenuDrawInitString();
}
