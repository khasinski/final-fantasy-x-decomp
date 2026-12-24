/* tu_270 0x2454c0-0x249328: low; ~Tk (config/tu_map.tsv) */
/* Draw layer of the menu screens. Most functions append an element to the current GS packet: sprites and stretched
 * bars from the menu sprite table, text and values, names with icons, window frames, scroll bars, rectangles and
 * scissor areas. TkMenuDrawKick closes the packet, sends it by DMA to VIF1 and starts the next one. Text and most
 * icons are built by the TO packet functions. */
#include "common.h"
#include "ffx/gs_regs.h"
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
GsAdPacket *TkMenuDrawEndCapBarR(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *q, int x, int y, int id, int w, int flag);
GsAdPacket *MenuDraw_BarV(GsAdPacket *q, int w, TkSpr *spr, int x, int y);
GsAdPacket *MenuDraw_Bar(GsAdPacket *q, int h, TkSpr *spr, int x, int y);
GsAdPacket *MenuDraw_Bar2(GsAdPacket *q, int w, int h, TkSpr *spr, int x, int y);
GsAdPacket *TkMenuDrawThreeSegmentBar(GsAdPacket *q, int x, int y, int w1, int w2);

u32 TkMenuGetSaveFileBuffer(void) { return (uptr)MENU_SAVE_FILE; }

void *TkMenuGetBuildDateStringB(void) {
    return g_TkMenuBuildDateStringB;
}

int TkMenuDraw1612Width(u8 *text) { return TOGetTextWidthInterMode(text); }

int TkMenuDraw1208Width(u8 *text) { return TOTextWidthGlyphs(text); }

int TkMenuDraw1612WidthHeight(u8 *text, int font) { return TOGetMessageSizePackedFont(font, text); }


void TkMenuDrawInitString(void)
{
    TkVU1SyncPath();
    g_TkMenuPacketBase = g_TkMenuPacketPtr = Sg_PacketGetPtr();
}

void TkMenuDrawScissorClear(void) { TkMenuDrawScissorRect(0, 0, 0x1FF, 0x19F); }

void TkMenuDrawEndTag(void)
{
    TkDmaTag *tag = (TkDmaTag *)g_TkMenuPacketPtr;

    tag->control = 0x70;
    tag->qwc = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0;
}

void TkMenuDrawEnv(void)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *q = packet + 1;

    q[0].data = 0x1000000000008004UL;
    q[0].reg = 0xE;
    q[1].data = 5;
    q[1].reg = GS_REG_CLAMP_1;
    q[2].data = 0x3000D;
    q[2].reg = GS_REG_TEST_1;
    q[3].data = 0x44;
    q[3].reg = GS_REG_ALPHA_1;
    q[4].data = 0;
    q[4].reg = GS_REG_PABE;
    q += 5;
    tkFinishPacket(packet, q);
    g_TkMenuPacketPtr = q;
}

void TkMenuDrawSp3AUR(int x, int y, int id, int alpha);
void TkMenuDrawSp3A(int x, int y, int id, int alpha);
int TkMenuGetFrameCount(void);

void TkMenuDrawScrollBar(int x, int y, int h, int top, int page, int total)
{
    TkSpr *spr = TkMenuGetTableEntry(0x2C, &g_TkMenuSpriteTable);
    int bar_h = h - 0x18;
    int alpha = TkMenuGetFrameCount() << 3;

    alpha &= 0xFF;
    alpha = (alpha > 0x7F) ? 0 : 0x80;
    if (page < total) {
        if (top != 0) {
            TkMenuDrawSp3AUR(x, y - 7, 0x2E, alpha);
        }
        if (top + page < total) {
            TkMenuDrawSp3A(x, y + h - 9, 0x2E, alpha);
        }
        TkMenuDrawSp3(x + 3, y + 9, 0x2C);
        TkMenuDrawSp3(x + 3, y + 9 + h - 0x16, 0x2D);
        TkMenuDrawSp3StretchD(spr, x + 3, y + 0x11, h - 0x20);
        {
            int y0 = y + 0xD;
            int ty = (bar_h * top) / total;
            int th = (bar_h * page) / total - 1;
            TkMenuDrawRect(x + 5, y0 + ty, 5, th, 0x80DFA6AD, 0x80DFA6AD);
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
    GsAdPacket *packet;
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
    packet = g_TkMenuPacketPtr;
    q = packet + 1;
    q[0].data = 0x2000000000008001UL;
    q[0].reg = 0xEE;
    q[1].data = ((u64)x0) | ((u64)x1 << 16) | ((u64)y0 << 32) | ((u64)y1 << 48);
    q[1].reg = GS_REG_SCISSOR_1;
    q[2].data = 0x3000C;
    q[2].reg = GS_REG_TEST_1;
    q += 3;
    tkFinishPacket(packet, q);
    g_TkMenuPacketPtr = q;
}

void TkMenuDrawRect(int x, int y, int w, int h, u32 c0, u32 c1)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *q = packet + 1;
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
    tkFinishPacket(packet, q);
    g_TkMenuPacketPtr = q;
}

void TkMenuDrawBarCaps(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpBarCapsDefault(packet + 1, x, y, w);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawCursor2(int x, int y) {
    GsAdPacket *packet = g_TkMenuPacketPtr;
    int cursorY = y - 3;
    int cursorX = x - 0x16;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpCursorFlip(packet + 1, cursorX, cursorY, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawBarCaps2(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpBarCapsDefault(packet + 1, x, y, w);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void func_00245CF8(void) {
}

void TkMenuDrawEndCapBarRSprite20(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarR(packet + 1, x, y, 0x20, w, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite24(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarR(packet + 1, x, y, 0x24, w, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite26(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarR(packet + 1, x, y, 0x26, w, 0x1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarRSprite22(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarR(packet + 1, x, y, 0x22, w, 0x1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite20(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarL(packet + 1, x, y, 0x20, w, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite24(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarL(packet + 1, x, y, 0x24, w, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite26(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarL(packet + 1, x, y, 0x26, w, 0x1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEndCapBarLSprite22(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawEndCapBarL(packet + 1, x, y, 0x22, w, 0x1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3ThreeSegmentBar(int x, int y, int w1, int w2)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawThreeSegmentBar(packet + 1, x, y, w1, w2);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawBarCaps_thunk(int x, int y, int w) { TkMenuDrawBarCaps(x, y, w); }

void TkMenuDrawBarCaps_thunk2(int x, int y, int w) { TkMenuDrawBarCaps(x, y, w); }

void TkMenuDrawSp30(int x, int y, int unused) { TkMenuDrawSp3(x, y, 0); }

void func_00246228(void) {
}

void TkMenuDrawSp3R0(int x, int y, int unused) { TkMenuDrawSp3R(x, y, 0); }

void TkMenuDrawEasyMes1612(u8 *text, int x, int y)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMesFontL(packet + 1, text, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1612WithMacro(u8 *text, int key, int x, int y)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMesFontLKey(packet + 1, key, text, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawBaseMesClutNonEmpty(char *text, int x, int y, int clut)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    if (strlen(text) != 0) {
        g_TkMenuPacketPtr = packet + 1;
        g_TkMenuPacketPtr = TOAddPktBaseMesFont(packet + 1, text, x, y, clut);
        tkFinishPacket(packet, g_TkMenuPacketPtr);
    }
}

void TkMenuDrawEasyMes1612ClutRight(u8 *text, int right, int y, int clut)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMesFontLStyle(g_TkMenuPacketPtr, text, right - TkMenuDraw1612Width(text), y, clut);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1612ClutAlpha(u8 *text, int x, int y, int clut, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMesFontLStyleAlpha(packet + 1, text, x, y, clut, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawChar1612(u8 *text, int x, int y)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMesFontLChar(packet + 1, text, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontS(int value, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpValueFontS(packet + 1, value, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontSRight(int value, int right, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpValueFontSRight(packet + 1, value, right, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawValueFontLRight(int value, int right, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpValueFontLRight(packet + 1, value, right, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1208(u8 *text, int x, int y)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpStrFontS(packet + 1, text, x, y, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawMes1208Clut(u8 *text, int x, int y, int clut)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpStrFontS(packet + 1, text, x, y, clut);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawEasyMes1208Right(u8 *text, int right, int y)
{
    GsAdPacket *packet;
    u16 width = TkMenuDraw1208Width(text);

    packet = g_TkMenuPacketPtr;
    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpStrFontS(packet + 1, text, right - width, y, 0);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawItemNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMenuItemNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawWeaponNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMenuWeaponNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawAbilityNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMenuAbilityNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawChrNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktChrNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawKeyItemNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMenuKeyItemNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawActionNameIcon(int id, int x, int y, int style)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAddPktMenuActionNameIcon(packet + 1, id, x, y, style);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawThreePartBarH14(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpThreePartBarH14(packet + 1, x, y, w);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

int TkMenuDrawWindowFrameSetScissor(int x, int y, int w, int h)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpWindowFrameSheet3E00(packet + 1, x, y, x + w - 1, y + h - 1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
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
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpWindowFrameSheet3E00(packet + 1, x, y, x + w - 1, y + h - 1);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawThreePartBarH18(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpThreePartBarH18(packet + 1, x, y, w);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawBlackBarFullWidth(int y) {
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpBlackBarXYWDefault(packet + 1, 0, y, 0x200);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawBlackBar(int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpBlackBarXYWDefault(packet + 1, x, y, w);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

int TkMenuDrawWindow1612(int x, int y, int w, int h)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpWindow1612Frame(packet + 1, x, y, w, h);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
    if (w >= 0x25) {
        if (h >= 0xB) {
            TkMenuDrawScissorRect(x + 0x12, y + 5, w - 0x24, h - 0xA);
            return 1;
        }
        return 0;
    }
    return 0;
}

void TkMenuDrawCurvedBox(int flags, struct TkBoxParam *box) {
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_CurvedBox(packet + 1, flags, box);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawScissorWipeY(MenuClipBounds *bounds, int mode, int ratio)
{
    int y, h, hidden, offset, hiddenOffset;

    switch (mode) {
    case 1:
        y = bounds->height;
        h = (y * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            offset = y - h + 3;
            y = bounds->y + offset;
        } else {
            y = bounds->y;
        }
        h = h - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 2:
        h = bounds->height;
        hidden = (h * (ratio < 0 ? -ratio : ratio)) / 4096;
        if (ratio >= 0) {
            y = bounds->y + 3;
        } else {
            hiddenOffset = hidden + 3;
            y = bounds->y + hiddenOffset;
        }
        h = h - hidden - 6;
        if (h < 0) {
            h = 0;
        }
        break;
    case 0:
    default:
        y = bounds->y + 3;
        h = bounds->height - 6;
        break;
    }
    TkMenuDrawScissorRect(0, y, 0x1FF, h);
}

void TkMenuDrawScissorWipeYTrimTop10(MenuClipBounds *bounds, int mode, int ratio) {
    int y = bounds->y;
    int height = bounds->height;

    bounds->height = height - 10;
    bounds->y = y + 10;
    TkMenuDrawScissorWipeY(bounds, mode, ratio);
    bounds->y = y;
    bounds->height = height;
}

void TkMenuDrawIconSpriteTriple(int x, int y) {
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpIconSpriteTriple(packet + 1, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawIconSprite(int x, int y, int index)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TOAdpIconSprite(packet + 1, x, y, index);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP(packet + 1, x, y, id);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3A(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpritePA(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AHalf(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP8A(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3Half(int x, int y, int id, int unused)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP8(packet + 1, x, y, id, unused);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchD(TkSpr *spr, int x, int y, int h)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_Bar(packet + 1, h, spr, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchR(TkSpr *spr, int x, int y, int w)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_BarV(packet + 1, w, spr, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3StretchRD(TkSpr *spr, int x, int y, int w, int h)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_Bar2(packet + 1, w, h, spr, x, y);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

/* tkFinishPacket with the count computed in steps; the original has both forms. */
static inline void tkFinishSpritePacket(TkDmaTag *tag, void *end)
{
    u32 n = (u8 *)end - (u8 *)tag;

    n += 15; /* round up to quadwords, the tag itself does not count */
    n = n / 16 - 1;
    tag->control = 0x10;
    tag->mark = 0;
    tag->qwc = n;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | n;
}

void TkMenuDrawSp3Tex0(u64 tex, u32 col)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)packet;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = tkPutTex0(packet + 1, tex, col);
    tkFinishSpritePacket(tag, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3R(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_Sprite(packet + 1, x, y, id);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3RA(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteA(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3UR(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteV(packet + 1, x, y, id);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AUR(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteVA(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3URHalf(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteV8(packet + 1, x, y, id);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3AURHalf(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteV8A(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3WithBorder(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)packet;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP1(packet + 1, x, y, id);
    tkFinishSpritePacket(tag, g_TkMenuPacketPtr);
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void TkMenuDrawSp3AWithBorder(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    TkDmaTag *tag = (TkDmaTag *)packet;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP1A(packet + 1, x, y, id, alpha);
    tkFinishSpritePacket(tag, g_TkMenuPacketPtr);
    TkMenuDrawRect(x, y, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 0x3B, 0x5E, 2, 0x40808080, 0x40808080);
    TkMenuDrawRect(x, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
    TkMenuDrawRect(x + 0x53, y + 2, 0xB, 0x39, 0x40808080, 0x40808080);
}

void TkMenuDrawSp3P2(int x, int y, int id)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP2(packet + 1, x, y, id);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

void TkMenuDrawSp3P2A(int x, int y, int id, int alpha)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = MenuDraw_SpriteP2A(packet + 1, x, y, id, alpha);
    tkFinishPacket(packet, g_TkMenuPacketPtr);
}

TkSpr *TkMenuGetTableEntry(u32 id, TkSpriteTable *table)
{
    if (id >= table->count) {
        return 0;
    }
    return (TkSpr *)((u8 *)table + table->offsets[id]);
}

static __inline__ void spriteTexture(GsAdPacket *q, u64 tex, u32 alpha)
{
    GsAdPacket *p2;

    q[0].data = 0x1000000000000001UL;
    {
        register u64 adReg __asm__("$3") = 0xE; /* DEBT(REG): keep the GIF register selector in v1 during tag stores. */
        q[0].reg = adReg;
    }
    q[1].data = 1;
    q[1].reg = GS_REG_TEX1_1;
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
    TkSprPart *part;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int v1;
    int u1;
    int x1;
    int y1;
    int excess;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = part->u << 4;
            u0 += 8;
            v0 = part->v << 4;
            v0 += 8;
            x0 = part->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = part->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (part->tw << 4);
            v1 = v0 + (part->th << 4);
            x1 = x0 + (part->w << 4);
            y1 = y0 + (part->h << 4);
            if (u1 > 0xFF0) {
                excess = u1 - 0xFF0;
                x1 -= excess;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = u1 | ((u64)v1 << 16);
            q[3].data = x1 | ((u64)y1 << 16);
            part++;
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
    TkSprPart *part;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int v1;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = (part->u << 4) - 8;
            if (u0 < 0) {
                u0 = 0;
            }
            v0 = (part->v << 4) + 8;
            v1 = v0 + (part->th << 4);
            x0 = x - (part->dx << 4) + offx;
            y0 = (part->dy << 4) + y + offy;
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y0 << 16);
            q[2].reg = (u0 + (part->tw << 4)) | ((u64)v1 << 16);
            q[3].data = (x0 - (part->w << 4)) | ((u64)(y0 + (part->h << 4)) << 16);
            part++;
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
    TkSprPart *part;
    u64 tex;
    u32 i;
    int u0;
    int v0;
    int x0;
    int y0;
    int v1;
    int u1;
    int x1;
    int y1;
    int excess;

    x <<= 4;
    y <<= 4;
    spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);
    x += 0x7000;
    y += 0x7300;
    tex = TOGetGsRegWord();
    spriteTexture(q, tex, alpha);
    q += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = part->u << 4;
            u0 += 8;
            v0 = part->v << 4;
            v0 -= 8;
            if (v0 < 0) {
                v0 = 0;
            }
            x0 = part->dx << 4;
            x0 += x;
            x0 += offx;
            y0 = part->dy << 4;
            y0 += y;
            y0 += offy;
            u1 = u0 + (part->tw << 4);
            v1 = v0 + (part->th << 4);
            v1 -= 8;
            x1 = x0 + (part->w << 4);
            y1 = y0 + (part->h << 4);
            if (u1 > 0xFF0) {
                excess = u1 - 0xFF0;
                x1 -= excess;
                u1 = 0xFF0;
            }
            q[1].reg = u0 | ((u64)v0 << 16);
            q[2].data = x0 | ((u64)y1 << 16);
            q[2].reg = u1 | ((u64)v1 << 16);
            q[3].data = x1 | ((u64)y0 << 16);
            part++;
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
    TkSprPart *part;
    GsAdPacket *cur;
    TkSpr *spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);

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
        cur[1].reg = GS_REG_TEX1_1;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *texPacket = cur + 2;
            cur += 4;
            texPacket[0].reg = 0x16;
            texPacket[1].data = tex;
            texPacket[1].reg = 0x80808080UL;
        }

        part = spr->parts;
        x0 = x + part->w;
        if (flag != 0) {
            x0 += 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + part->h;
        x1 = x0 + w;
        u1 = (spr->parts[0].u + part->w - 1) << 4;
        v0 = (part->v << 4) + 8;
        h1 = part->th << 4;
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
        part = spr->parts;
    }
    cur = MenuDraw_SpriteP(cur, x, y, id);
    x += part->w + w;
    return MenuDraw_SpriteP(cur, flag != 0 ? x + 8 : x, y, id + 1);
}

GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *q, int x, int y, int id, int w, int flag)
{
    TkSprPart *part;
    GsAdPacket *cur;
    TkSpr *spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);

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
        cur[1].reg = GS_REG_TEX1_1;
        cur[2].data = 0x2400000000008001UL;
        {
            GsAdPacket *texPacket = cur + 2;
            cur += 4;
            texPacket[0].reg = 0x16;
            texPacket[1].data = tex;
            texPacket[1].reg = 0x80808080UL;
        }

        part = spr->parts;
        x0 = x - part->w;
        if (flag != 0) {
            x0 -= 6;
        }
        x0 += 0x700;
        y0 = y + 0x730;
        y1 = y0 + part->h;
        x1 = x0 - w;
        u1 = (spr->parts[0].u + part->w - 1) << 4;
        v0 = (part->v << 4) + 8;
        h1 = part->th << 4;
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
        part = spr->parts;
    }
    cur = MenuDraw_Sprite(cur, x, y, id);
    x -= part->w + w;
    return MenuDraw_Sprite(cur, flag != 0 ? x - 8 : x, y, id + 1);
}

GsAdPacket *MenuDraw_BarV(GsAdPacket *q, int w, TkSpr *spr, int x, int y)
{
    if (w > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + 0x730;
        int y1 = y0 + part->h;
        int x0 = x + 0x700;
        int x1 = x0 + w;
        int u1 = (spr->parts[0].u + part->w - 1) << 4;
        int v0 = (part->v << 4) + 8;
        int h1 = part->th << 4;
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

GsAdPacket *MenuDraw_Bar(GsAdPacket *q, int h, TkSpr *spr, int x, int y)
{
    if (h > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + 0x730;
        int y1 = y0 + h;
        int v1 = (part->v + part->th - 1) << 4;
        int x0 = x + 0x700;
        int x1 = x0 + part->w;
        int u0 = spr->parts[0].u << 4;
        int w1 = part->tw << 4;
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

GsAdPacket *MenuDraw_Bar2(GsAdPacket *q, int w, int h, TkSpr *spr, int x, int y)
{
    if (h > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + 0x730;
        int y1 = y0 + h;
        int x0 = x + 0x700;
        int x1 = x0 + w;
        int v1 = (part->v + part->th - 1) << 4;
        int u1 = (spr->parts[0].u << 4) + 8;
        int w1 = part->tw << 4;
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
    TkSpr *leftBar = TkMenuGetTableEntry(0x29, &g_TkMenuSpriteTable);
    TkSpr *rightBar;
    u64 tex;
    GsAdPacket *texPacket;

    w1 -= 0x10;
    rightBar = TkMenuGetTableEntry(0x2A, &g_TkMenuSpriteTable);
    w2 -= 0x10;
    tex = TOGetGsRegWord();
    q[0].data = 0x1000000000000001UL;
    q[0].reg = 0xE;
    q[1].data = 1;
    q[1].reg = GS_REG_TEX1_1;
    q[2].data = 0x2400000000008001UL;
    texPacket = q + 2;
    q += 4;
    texPacket[0].reg = 0x16;
    texPacket[1].data = tex;
    texPacket[1].reg = 0x80808080UL;
    q = MenuDraw_SpriteP(q, x, y, 0x29);
    q = MenuDraw_BarV(q, w1, leftBar, x + leftBar->parts[0].w, y);
    x += 0x10 + w1;
    q = MenuDraw_SpriteP(q, x, y, 0x2A);
    q = MenuDraw_BarV(q, w2, rightBar, x + rightBar->parts[0].w, y);
    {
        int end = x + 0x10;
        return MenuDraw_SpriteP(q, end + w2, y, 0x2B);
    }
}

void TkMenuDrawTriangle(int x0, int y0, int x1, int y1, int x2, int y2)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *q = packet + 1;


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
    tkFinishPacket(packet, q);
    g_TkMenuPacketPtr = q;
}

/* scroll: distance from firstRow in 1/4096 of a row; while it is not 0, the hidden rows on both sides are drawn too. */
void TkMenuDrawScrollListRows(s32 x, s32 y, s32 rowHeight, s32 rows, s32 firstRow, s32 scroll, s32 (*drawRow)(s32 row, s32 x, s32 y)) {
    s32 shift;
    s32 hiddenRows;
    s32 rounded;
    s32 left;
    s32 rowY;
    s32 row;
    s32 distance;
    s32 count;

    count = rows;
    distance = (scroll < 0) ? -scroll : scroll;
    rounded = distance + 0xFFF;
    hiddenRows = ((s32)rounded / 4096);
    row = firstRow - hiddenRows;
    rowY = y - (hiddenRows * rowHeight);
    if (scroll != 0) {
        shift = rowHeight * scroll;
        count += hiddenRows * 2;
        rowY += ((s32)shift / 4096);
    }
    if (count > 0) {
        left = count;
        do {
            left -= 1;
            drawRow(row, x, rowY);
            rowY += rowHeight;
            row += 1;
        } while (left != 0);
    }
}

void TkMenuSendDmaVif1(void *buf) /* the argument is not used, the global is read again */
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
