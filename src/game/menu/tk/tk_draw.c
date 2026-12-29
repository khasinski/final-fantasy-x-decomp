/* tu_270 0x2454c0-0x249328: low; ~Tk (config/tu_map.tsv) */
/* Draw layer of the menu screens. Most functions append an element to the current GS packet: sprites and stretched
 * bars from the menu sprite table, text and values, names with icons, window frames, scroll bars, rectangles and
 * scissor areas. TkMenuDrawKick closes the packet, sends it by DMA to VIF1 and starts the next one. Text and most
 * icons are built by the TO packet functions. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/menu_packet.h"
#include "ffx/gs_values.h"
#include "ffx/menu_vram.h"
#include "ffx/dma_channel.h"
#include "ffx/model_work.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_draw.h"
#include "ffx/menu_screens.h"

u64 TOGetGsRegWord(void);
GsAdPacket *TkMenuDrawEndCapBarR(GsAdPacket *packet, int x, int y, int id, int w, int inset);
GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *packet, int x, int y, int id, int w, int inset);
GsAdPacket *MenuDraw_BarV(GsAdPacket *packet, int w, TkSpr *spr, int x, int y);
GsAdPacket *MenuDraw_Bar(GsAdPacket *packet, int h, TkSpr *spr, int x, int y);
GsAdPacket *MenuDraw_Bar2(GsAdPacket *packet, int w, int h, TkSpr *spr, int x, int y);
GsAdPacket *TkMenuDrawThreeSegmentBar(GsAdPacket *packet, int x, int y, int leftWidth, int rightWidth);

/* Indices in g_TkMenuSpriteTable, separate from the TOMkpShape sheets. */
enum {
    TK_SPR_BAR_LEFT = 0x29, TK_SPR_BAR_MIDDLE = 0x2A, TK_SPR_BAR_RIGHT = 0x2B,
    TK_SPR_TRACK_TOP = 0x2C, TK_SPR_TRACK_BOTTOM = 0x2D, TK_SPR_SCROLL_ARROW = 0x2E
};
enum { TK_BAR_SEGMENT_WIDTH = 16, TK_BAR_CAPS_WIDTH = 36, TK_FRAME_CORNER = 16 };
enum { TK_OPAQUE = 0x80, TK_HALF_TEXEL = 8, TK_LAST_U = 255 << 4, TK_SCROLL_ROW = 4096 };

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

void TkMenuDrawScissorClear(void) { TkMenuDrawScissorRect(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1); }

void TkMenuDrawEndTag(void)
{
    TkDmaTag *tag = (TkDmaTag *)g_TkMenuPacketPtr;

#ifdef FFX_TARGET_JP
    /* JP ends the chain with a quadword of VIF NOPs.
     * DEBT(ORDER): keep the final QWC store before the address store. */
    volatile TkDmaTag *header = tag;
    u32 *padding = (u32 *)(tag + 1);

    tag->control = DMA_TAG_END(0) >> 24;
    padding[0] = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0;
    padding[3] = 0;
    header->qwc = 1;
    header->address = 0;
    padding[2] = 0;
    padding[1] = 0;
#else
    tag->control = DMA_TAG_END(0) >> 24;
    tag->qwc = 0;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0;
#endif
}

void TkMenuDrawEnv(void)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *cur = packet + 1;

    cur[0].data = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    cur[0].reg = GIF_REG_AD;
    cur[1].data = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    cur[1].reg = GS_REG_CLAMP_1;
    cur[2].data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
    cur[2].reg = GS_REG_TEST_1;
    cur[3].data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    cur[3].reg = GS_REG_ALPHA_1;
    cur[4].data = 0;
    cur[4].reg = GS_REG_PABE;
    cur += 5;
    tkFinishPacket(packet, cur);
    g_TkMenuPacketPtr = cur;
}

void TkMenuDrawSp3AUR(int x, int y, int id, int alpha);
void TkMenuDrawSp3A(int x, int y, int id, int alpha);
int TkMenuGetFrameCount(void);

void TkMenuDrawScrollBar(int x, int y, int h, int top, int page, int total)
{
    TkSpr *spr = TkMenuGetTableEntry(TK_SPR_TRACK_TOP, &g_TkMenuSpriteTable);
    int trackHeight = h - 0x18;
    int alpha = TkMenuGetFrameCount() << 3;

    /* Blink the arrows every 16 frames. */
    alpha &= 0xFF;
    alpha = (alpha >= TK_OPAQUE) ? 0 : TK_OPAQUE;
    if (page < total) {
        if (top != 0) {
            TkMenuDrawSp3AUR(x, y - 7, TK_SPR_SCROLL_ARROW, alpha);
        }
        if (top + page < total) {
            TkMenuDrawSp3A(x, y + h - 9, TK_SPR_SCROLL_ARROW, alpha);
        }
        TkMenuDrawSp3(x + 3, y + 9, TK_SPR_TRACK_TOP);
        TkMenuDrawSp3(x + 3, y + 9 + h - 0x16, TK_SPR_TRACK_BOTTOM);
        TkMenuDrawSp3StretchD(spr, x + 3, y + 0x11, h - 0x20);
        {
            int trackY = y + 0xD;
            int thumbY = (trackHeight * top) / total;
            int thumbHeight = (trackHeight * page) / total - 1;
            TkMenuDrawRect(x + 5, trackY + thumbY, 5, thumbHeight, 0x80DFA6AD, 0x80DFA6AD);
        }
    }
}

void TkMenuDrawFrameBox(int id, int x, int y, int w, int h)
{
    enum { CORNER = TK_FRAME_CORNER, MARGINS = 2 * CORNER };
    /* The table puts the four corners before the five stretchable tiles. */
    TkMenuDrawSp3(x, y, id);
    TkMenuDrawSp3(x + w - CORNER, y, id + 1);
    TkMenuDrawSp3(x, y + h - CORNER, id + 2);
    TkMenuDrawSp3(x + w - CORNER, y + h - CORNER, id + 3);
    TkMenuDrawSp3StretchR(TkMenuGetTableEntry(id + 4, &g_TkMenuSpriteTable), x + CORNER, y, w - MARGINS);
    TkMenuDrawSp3StretchD(TkMenuGetTableEntry(id + 5, &g_TkMenuSpriteTable), x, y + CORNER, h - MARGINS);
    TkMenuDrawSp3StretchRD(TkMenuGetTableEntry(id + 6, &g_TkMenuSpriteTable), x + CORNER, y + CORNER, w - MARGINS, h - MARGINS);
    TkMenuDrawSp3StretchD(TkMenuGetTableEntry(id + 7, &g_TkMenuSpriteTable), x + w - CORNER, y + CORNER, h - MARGINS);
    TkMenuDrawSp3StretchR(TkMenuGetTableEntry(id + 8, &g_TkMenuSpriteTable), x + CORNER, y + h - CORNER, w - MARGINS);
}

void TkMenuDrawScissorRect(int x, int y, int w, int h)
{
    GsAdPacket *packet;
    GsAdPacket *cur;
    int right, bottom;
    int x0, x1, y0, y1;

    right = w + x;
    bottom = h + y;
    if (x >= 0) {
        x0 = x < MENU_SCREEN_W ? x : MENU_SCREEN_W - 1;
    } else {
        x0 = 0;
    }
    if (right >= 0) {
        x1 = right < MENU_SCREEN_W ? right : MENU_SCREEN_W - 1;
    } else {
        x1 = 0;
    }
    if (y >= 0) {
        y0 = y < MENU_SCREEN_H ? y : MENU_SCREEN_H - 1;
    } else {
        y0 = 0;
    }
    if (bottom >= 0) {
        if (bottom >= MENU_SCREEN_H) {
            y1 = MENU_SCREEN_H - 1;
        } else {
            y1 = bottom;
        }
    } else {
        y1 = 0;
    }
    packet = g_TkMenuPacketPtr;
    cur = packet + 1;
    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    cur[0].reg = GIF_REGS2(GIF_REG_AD, GIF_REG_AD);
    cur[1].data = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    cur[1].reg = GS_REG_SCISSOR_1;
    cur[2].data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 1);
    cur[2].reg = GS_REG_TEST_1;
    cur += 3;
    tkFinishPacket(packet, cur);
    g_TkMenuPacketPtr = cur;
}

void TkMenuDrawRect(int x, int y, int w, int h, u32 colorLeft, u32 colorRight)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *cur = packet + 1;
    int x0 = (x + MENU_ORIGIN_X) << 4;
    int y0 = (y + MENU_ORIGIN_Y) << 4;
    int x1 = (x + w + MENU_ORIGIN_X) << 4;
    int y1 = (y + h + MENU_ORIGIN_Y) << 4;

    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 10);
    cur[0].reg = MENU_REGS_QUAD;
    cur[1].data = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV;
    cur[1].reg = colorLeft;
    cur[2].data = x0 | ((u64)y0 << 16);
    cur[2].reg = colorRight;
    cur[3].data = x1 | ((u64)y0 << 16);
    cur[3].reg = colorLeft;
    cur[4].data = x0 | ((u64)y1 << 16);
    cur[4].reg = colorRight;
    cur[5].data = x1 | ((u64)y1 << 16);
    cur[5].reg = 0;
    cur += 6;
    tkFinishPacket(packet, cur);
    g_TkMenuPacketPtr = cur;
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

void TkMenuDrawSp3ThreeSegmentBar(int x, int y, int leftWidth, int rightWidth)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;

    g_TkMenuPacketPtr = packet + 1;
    g_TkMenuPacketPtr = TkMenuDrawThreeSegmentBar(packet + 1, x, y, leftWidth, rightWidth);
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
    g_TkMenuPacketPtr = TOAdpBlackBarXYWDefault(packet + 1, 0, y, MENU_SCREEN_W);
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
    case TK_WIPE_OUT:
        y = bounds->height;
        h = (y * (ratio < 0 ? -ratio : ratio)) / TK_WIPE_FULL;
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
    case TK_WIPE_IN:
        h = bounds->height;
        hidden = (h * (ratio < 0 ? -ratio : ratio)) / TK_WIPE_FULL;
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
    case TK_WIPE_STATIC:
    default:
        y = bounds->y + 3;
        h = bounds->height - 6;
        break;
    }
    TkMenuDrawScissorRect(0, y, MENU_SCREEN_W - 1, h);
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
    u32 size = (u8 *)end - (u8 *)tag;

    size += 15; /* round up to quadwords, the tag itself does not count */
    size = size / 16 - 1;
    tag->control = DMA_TAG_CNT(0) >> 24;
    tag->mark = 0;
    tag->qwc = size;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = 0x50000000 | size;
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

static __inline__ void spriteTexture(GsAdPacket *packet, u64 tex, u32 alpha)
{
    GsAdPacket *texPacket;

    packet[0].data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    {
        /* DEBT(REG): without v1 GCC groups this store with TEX1 and shifts the tag registers. */
        register u64 adReg EE_ONLY(__asm__("$3")) = GIF_REG_AD;
        packet[0].reg = adReg;
    }
    packet[1].data = SCE_GS_SET_TEX1(1, 0, 0, 0, 0, 0, 0);
    packet[1].reg = GS_REG_TEX1_1;
    packet[2].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 2);
    texPacket = packet + 2;
    texPacket[0].reg = GIF_REGS2(GIF_REG_TEX0_1, GIF_REG_RGBAQ);
    texPacket[1].data = tex;
    /* DEBT(FAKE): without the second use of tex (which folds to zero),
     * GCC computes texPacket before the TEX1 data store in all three bodies. */
    texPacket[1].reg = (u32)((alpha << 24) | 0x808080) | ((tex >> 32) >> 32);
}

GsAdPacket *MenuDraw_Sp3Body(GsAdPacket *packet, int unused, int x, int y, int id, int offx, int offy, int alpha)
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
    x += MENU_ORIGIN_X * 16;
    y += MENU_ORIGIN_Y * 16;
    tex = TOGetGsRegWord();
    spriteTexture(packet, tex, alpha);
    packet += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = part->u << 4;
            u0 += TK_HALF_TEXEL;
            v0 = part->v << 4;
            v0 += TK_HALF_TEXEL;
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
            if (u1 > TK_LAST_U) {
                excess = u1 - TK_LAST_U;
                x1 -= excess;
                u1 = TK_LAST_U;
            }
            packet[1].reg = u0 | ((u64)v0 << 16);
            packet[2].data = x0 | ((u64)y0 << 16);
            packet[2].reg = u1 | ((u64)v1 << 16);
            packet[3].data = x1 | ((u64)y1 << 16);
            part++;
            packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
            packet[0].reg = MENU_REGS_SPRITE;
            packet[1].data = MENU_PRIM_SPRITE;
            packet += 4;
        }
    }
    return packet;
}


GsAdPacket *MenuDraw_Sp3RBody(GsAdPacket *packet, int unused, int x, int y, int id, int offx, int offy, int alpha)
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
    x += MENU_ORIGIN_X * 16;
    y += MENU_ORIGIN_Y * 16;
    tex = TOGetGsRegWord();
    spriteTexture(packet, tex, alpha);
    packet += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = (part->u << 4) - TK_HALF_TEXEL;
            if (u0 < 0) {
                u0 = 0;
            }
            v0 = (part->v << 4) + TK_HALF_TEXEL;
            v1 = v0 + (part->th << 4);
            x0 = x - (part->dx << 4) + offx;
            y0 = (part->dy << 4) + y + offy;
            packet[1].reg = u0 | ((u64)v0 << 16);
            packet[2].data = x0 | ((u64)y0 << 16);
            packet[2].reg = (u0 + (part->tw << 4)) | ((u64)v1 << 16);
            packet[3].data = (x0 - (part->w << 4)) | ((u64)(y0 + (part->h << 4)) << 16);
            part++;
            packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
            packet[0].reg = MENU_REGS_SPRITE;
            packet[1].data = MENU_PRIM_SPRITE;
            packet += 4;
        }
    }
    return packet;
}


GsAdPacket *MenuDraw_Sp3UBody(GsAdPacket *packet, int unused, int x, int y, int id, int offx, int offy, int alpha)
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
    x += MENU_ORIGIN_X * 16;
    y += MENU_ORIGIN_Y * 16;
    tex = TOGetGsRegWord();
    spriteTexture(packet, tex, alpha);
    packet += 4;
    if (spr != 0) {
        part = spr->parts;
        for (i = 0; i < spr->count; i++) {
            u0 = part->u << 4;
            u0 += TK_HALF_TEXEL;
            v0 = part->v << 4;
            v0 -= TK_HALF_TEXEL;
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
            v1 -= TK_HALF_TEXEL;
            x1 = x0 + (part->w << 4);
            y1 = y0 + (part->h << 4);
            if (u1 > TK_LAST_U) {
                excess = u1 - TK_LAST_U;
                x1 -= excess;
                u1 = TK_LAST_U;
            }
            packet[1].reg = u0 | ((u64)v0 << 16);
            packet[2].data = x0 | ((u64)y1 << 16);
            packet[2].reg = u1 | ((u64)v1 << 16);
            packet[3].data = x1 | ((u64)y0 << 16);
            part++;
            packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
            packet[0].reg = MENU_REGS_SPRITE;
            packet[1].data = MENU_PRIM_SPRITE;
            packet += 4;
        }
    }
    return packet;
}


GsAdPacket *MenuDraw_SpriteP(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3Body(packet, 0, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpritePA(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(packet, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP8(GsAdPacket *packet, int x, int y, int id, int unused)
{
    return MenuDraw_Sp3Body(packet, 0, x, y, id, 8, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteP8A(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(packet, 0, x, y, id, 8, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP1(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3Body(packet, 1, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteP1A(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(packet, 1, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteP2(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3Body(packet, 2, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteP2A(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3Body(packet, 2, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_Sprite(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(packet, 0, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteA(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3RBody(packet, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_Sprite1(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(packet, 1, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_Sprite2(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3RBody(packet, 2, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteV(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3UBody(packet, 0, x, y, id, 0, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteVA(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3UBody(packet, 0, x, y, id, 0, 0, alpha);
}

GsAdPacket *MenuDraw_SpriteV8(GsAdPacket *packet, int x, int y, int id)
{
    return MenuDraw_Sp3UBody(packet, 0, x, y, id, 8, 0, TK_OPAQUE);
}

GsAdPacket *MenuDraw_SpriteV8A(GsAdPacket *packet, int x, int y, int id, int alpha)
{
    return MenuDraw_Sp3UBody(packet, 0, x, y, id, 8, 0, alpha);
}

/* The inset variant offsets the stretched strip by six pixels and
 * the second cap by eight. The mirrored version uses negative offsets. */
GsAdPacket *TkMenuDrawEndCapBarR(GsAdPacket *packet, int x, int y, int id, int w, int inset)
{
    TkSprPart *part;
    GsAdPacket *cur;
    TkSpr *spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);

    TkMenuGetTableEntry(id + 1, &g_TkMenuSpriteTable);
    switch (inset) {
    case 0:
        w -= TK_BAR_CAPS_WIDTH;
        break;
    case 1:
        w -= TK_BAR_CAPS_WIDTH;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = packet;
    if (w > 0) {
        u64 tex = TOGetGsRegWord();
        int x0;
        int x1;
        int y0;
        int y1;
        int u;
        int v;
        int texHeight;

        cur = tkPutTex0(cur, tex, 0x80808080UL);

        part = spr->parts;
        x0 = x + part->w;
        if (inset != 0) {
            x0 += 6;
        }
        x0 += MENU_ORIGIN_X;
        y0 = y + MENU_ORIGIN_Y;
        y1 = y0 + part->h;
        x1 = x0 + w;
        u = (spr->parts[0].u + part->w - 1) << 4;
        v = (part->v << 4) + TK_HALF_TEXEL;
        texHeight = part->th << 4;
        u += TK_HALF_TEXEL;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
        cur[0].reg = MENU_REGS_SPRITE;
        cur[1].data = MENU_PRIM_SPRITE;
        cur[1].reg = u | ((u64)v << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u | ((u64)(v + texHeight) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        part = spr->parts;
    }
    cur = MenuDraw_SpriteP(cur, x, y, id);
    x += part->w + w;
    return MenuDraw_SpriteP(cur, inset != 0 ? x + 8 : x, y, id + 1);
}

GsAdPacket *TkMenuDrawEndCapBarL(GsAdPacket *packet, int x, int y, int id, int w, int inset)
{
    TkSprPart *part;
    GsAdPacket *cur;
    TkSpr *spr = TkMenuGetTableEntry(id, &g_TkMenuSpriteTable);

    TkMenuGetTableEntry(id + 1, &g_TkMenuSpriteTable);
    switch (inset) {
    case 0:
        w -= TK_BAR_CAPS_WIDTH;
        break;
    case 1:
        w -= TK_BAR_CAPS_WIDTH;
        break;
    }
    if (w < 0) {
        w = 0;
    }
    cur = packet;
    if (w > 0) {
        u64 tex = TOGetGsRegWord();
        int x0;
        int x1;
        int y0;
        int y1;
        int u;
        int v;
        int texHeight;

        cur = tkPutTex0(cur, tex, 0x80808080UL);

        part = spr->parts;
        x0 = x - part->w;
        if (inset != 0) {
            x0 -= 6;
        }
        x0 += MENU_ORIGIN_X;
        y0 = y + MENU_ORIGIN_Y;
        y1 = y0 + part->h;
        x1 = x0 - w;
        u = (spr->parts[0].u + part->w - 1) << 4;
        v = (part->v << 4) + TK_HALF_TEXEL;
        texHeight = part->th << 4;
        u -= TK_HALF_TEXEL;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
        cur[0].reg = MENU_REGS_SPRITE;
        cur[1].data = MENU_PRIM_SPRITE;
        cur[1].reg = u | ((u64)v << 16);
        cur[2].data = x0 | ((u64)y0 << 16);
        cur[2].reg = u | ((u64)(v + texHeight) << 16);
        cur[3].data = x1 | ((u64)y1 << 16);
        cur += 4;
    } else {
        part = spr->parts;
    }
    cur = MenuDraw_Sprite(cur, x, y, id);
    x -= part->w + w;
    return MenuDraw_Sprite(cur, inset != 0 ? x - 8 : x, y, id + 1);
}

GsAdPacket *MenuDraw_BarV(GsAdPacket *packet, int w, TkSpr *spr, int x, int y)
{
    if (w > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + MENU_ORIGIN_Y;
        int y1 = y0 + part->h;
        int x0 = x + MENU_ORIGIN_X;
        int x1 = x0 + w;
        int u = (spr->parts[0].u + part->w - 1) << 4;
        int v = (part->v << 4) + TK_HALF_TEXEL;
        int texHeight = part->th << 4;
        u += TK_HALF_TEXEL;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;

        packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
        packet[0].reg = MENU_REGS_SPRITE;
        packet[1].data = MENU_PRIM_SPRITE;
        packet[1].reg = u | ((u64)v << 16);
        packet[2].data = x0 | ((u64)y0 << 16);
        packet[2].reg = u | ((u64)(v + texHeight) << 16);
        packet[3].data = x1 | ((u64)y1 << 16);
        packet += 4;
    }
    return packet;
}

GsAdPacket *MenuDraw_Bar(GsAdPacket *packet, int h, TkSpr *spr, int x, int y)
{
    if (h > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + MENU_ORIGIN_Y;
        int y1 = y0 + h;
        int v = (part->v + part->th - 1) << 4;
        int x0 = x + MENU_ORIGIN_X;
        int x1 = x0 + part->w;
        int u = spr->parts[0].u << 4;
        int texWidth = part->tw << 4;
        u64 vBits;
        u += TK_HALF_TEXEL;
        v += TK_HALF_TEXEL;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        vBits = (u64)v << 16;

        packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
        packet[0].reg = MENU_REGS_SPRITE;
        packet[1].data = MENU_PRIM_SPRITE;
        packet[1].reg = u | vBits;
        packet[2].data = x0 | ((u64)y0 << 16);
        packet[2].reg = (u + texWidth) | vBits;
        packet[3].data = x1 | ((u64)y1 << 16);
        packet += 4;
    }
    return packet;
}

GsAdPacket *MenuDraw_Bar2(GsAdPacket *packet, int w, int h, TkSpr *spr, int x, int y)
{
    if (h > 0) {
        TkSprPart *part = spr->parts;
        int y0 = y + MENU_ORIGIN_Y;
        int y1 = y0 + h;
        int x0 = x + MENU_ORIGIN_X;
        int x1 = x0 + w;
        int v = (part->v + part->th - 1) << 4;
        int u = (spr->parts[0].u << 4) + TK_HALF_TEXEL;
        int texWidth = part->tw << 4;
        v += TK_HALF_TEXEL;
        y0 <<= 4;
        y1 <<= 4;
        x0 <<= 4;
        x1 <<= 4;
        packet[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 6);
        packet[0].reg = MENU_REGS_SPRITE;
        packet[1].data = MENU_PRIM_SPRITE;
        packet[1].reg = u | ((u64)v << 16);
        packet[2].data = x0 | ((u64)y0 << 16);
        packet[2].reg = (u + texWidth) | ((u64)v << 16);
        packet[3].data = x1 | ((u64)y1 << 16);
        packet += 4;
    }
    return packet;
}

GsAdPacket *TkMenuDrawThreeSegmentBar(GsAdPacket *packet, int x, int y, int leftWidth, int rightWidth)
{
    TkSpr *leftBar = TkMenuGetTableEntry(TK_SPR_BAR_LEFT, &g_TkMenuSpriteTable);
    TkSpr *rightBar;
    u64 tex;

    leftWidth -= TK_BAR_SEGMENT_WIDTH;
    rightBar = TkMenuGetTableEntry(TK_SPR_BAR_MIDDLE, &g_TkMenuSpriteTable);
    rightWidth -= TK_BAR_SEGMENT_WIDTH;
    tex = TOGetGsRegWord();
    packet = tkPutTex0(packet, tex, 0x80808080UL);
    packet = MenuDraw_SpriteP(packet, x, y, TK_SPR_BAR_LEFT);
    packet = MenuDraw_BarV(packet, leftWidth, leftBar, x + leftBar->parts[0].w, y);
    x += TK_BAR_SEGMENT_WIDTH + leftWidth;
    packet = MenuDraw_SpriteP(packet, x, y, TK_SPR_BAR_MIDDLE);
    packet = MenuDraw_BarV(packet, rightWidth, rightBar, x + rightBar->parts[0].w, y);
    {
        int end = x + TK_BAR_SEGMENT_WIDTH;
        return MenuDraw_SpriteP(packet, end + rightWidth, y, TK_SPR_BAR_RIGHT);
    }
}

void TkMenuDrawTriangle(int x0, int y0, int x1, int y1, int x2, int y2)
{
    GsAdPacket *packet = g_TkMenuPacketPtr;
    GsAdPacket *cur = packet + 1;


    cur[0].data = SCE_GIF_SET_TAG(1, 1, 0, 0, 1, 8);
    cur[0].reg = MENU_REGS_TRIANGLE;
    cur[1].data = GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV;
    cur[1].reg = 0x80FFFFFFFFUL;
    cur[2].data = (x0 << 4) | ((u64)(y0 << 4) << 16);
    cur[2].reg = 0x80FFFFFFFFUL;
    cur[3].data = (x1 << 4) | ((u64)(y1 << 4) << 16);
    cur[3].reg = 0x80FFFFFFFFUL;
    cur[4].data = (x2 << 4) | ((u64)(y2 << 4) << 16);
    cur[4].reg = 0;
    cur += 5;
    tkFinishPacket(packet, cur);
    g_TkMenuPacketPtr = cur;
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
    rounded = distance + (TK_SCROLL_ROW - 1);
    hiddenRows = rounded / TK_SCROLL_ROW;
    row = firstRow - hiddenRows;
    rowY = y - (hiddenRows * rowHeight);
    if (scroll != 0) {
        shift = rowHeight * scroll;
        count += hiddenRows * 2;
        rowY += shift / TK_SCROLL_ROW;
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
    DmaChannel *channel = sceDmaGetChan(1);

    DMA_ENABLE_TAG_TRANSFER(channel);
    TkVU1SyncPath();
    FlushCache(0);
    sceDmaSend(channel, g_TkMenuPacketBase);
}

void TkMenuDrawKick(void)
{
    TkMenuDrawScissorClear();
    TkMenuDrawEndTag();
    TkMenuSendDmaVif1(g_TkMenuPacketBase);
    TkVU1SyncPath();
    TkMenuDrawInitString();
}
