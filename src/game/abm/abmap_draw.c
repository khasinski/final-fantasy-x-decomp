/* tu_283 0x25aeb0-0x260a70: low; unk_25AEB0 (config/tu_map.tsv) */
/* Windows and drawing of the Sphere Grid screen. The first part keeps the screen's 12 menu windows: cursor and
 * scrolling from the pad, lists and help lines. The rest draws one frame for eiAbmDraw in abmap_main.c: background
 * grid, map markers, nodes, board model, links, node halos, the pulsing ring at the current character, fade,
 * character panel, rings and name labels, then the windows on top. */
#include "common.h"
#include "ffx/abmap_ids.h"
#include "ffx/battle_ids.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_sound.h"
#include "ffx/menu_work_addr.h"
#include "ffx/op_pad.h"
#include "ffx/dma_channel.h"
#include "ffx/oef2_range.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "abm_vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

/* Scroll progress counts eighths of a pixel for a row and frames for a page. */
enum {
    ABM_ROW_STEP = 53, ABM_ROW_END = 140, ABM_PAGE_FRAMES = 8,
    ABM_ITEM_WIDTH = 143,
    ABM_CLIP_XY = 0xc0,
    ABM_PACKET_OFFSET = 0x20000 /* after the model work buffer */
};

/* 4096.0f in both lanes, the upper limit for GS 12.4 coordinates. */
#define ABM_XY_LIMIT 0x4580000045800000ULL
#define ABM_ZBUF(mask) SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, mask)
#define ABM_ALPHA_BLEND SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80)
#define ABM_VERTEX_REGS GIF_REGS3(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZ2)

void abmap_menu_init(AbmMenuState *menus)
{
    g_AbmapMenuState = menus;
    abmap_fill_words(menus, 0, sizeof(*menus) / sizeof(int));
    g_AbmapMenuState->activeSlot = -1;
}

/* Window dimensions use 16-pixel columns and 20-pixel rows. */
void abmap_menu_setup_window(int slot, int x, int y, int cols, int rows, int itemsPerRow, int wide, int inset,
                   AbmMenuDrawFn drawEntry, AbmMenuHelpFn drawHelp)
{
    AbmMenuWindow *w = &g_AbmapMenuState->windows[slot];

    w->bounds.y = y;
    w->bounds.x = x;
    w->bounds.width = cols * ABM_COLUMN_WIDTH;
    if (wide) {
        w->bounds.x = x + 0x20;
        w->bounds.width = cols * ABM_COLUMN_WIDTH + 0x20;
    }
    w->start.x = w->bounds.x;
    w->bounds.height = rows * ABM_ROW_HEIGHT;
    w->start.y = w->bounds.y;
    w->rows = rows;
    w->start.width = w->bounds.width;
    w->columns = cols;
    w->entryCount = 0;
    w->start.height = rows * ABM_ROW_HEIGHT;
    w->selection = 0;
    w->topRow = 0;
    w->startRows = rows;
    w->visible = 0;
    w->startColumns = cols;
    w->showCursor = 0;
    w->scrollMode = ABM_SCROLL_IDLE;
    w->inset = inset;
    w->itemsPerRow = itemsPerRow;
    w->drawEntry = drawEntry;
    w->inputFlags = 0;
    w->showScrollbar = 0;
    w->drawHelp = drawHelp;
    w->update = 0;
}

void abmap_menu_show_window(int slot) {
    AbmMenuWindow *w = g_AbmapMenuState->windows + slot;

    w->visible = 1;
}

void abmap_menu_hide_window(int slot)
{
    AbmMenuWindow *window = &g_AbmapMenuState->windows[slot];

    window->visible = 0;
}

AbmMenuEntry *abmap_menu_get_selected_entry(int slot)
{
    AbmMenuWindow *window = &g_AbmapMenuState->windows[slot];

    return &window->entries[window->selection];
}

AbmMenuWindow *abmap_menu_activate_window(int slot, AbmMenuReqFn onChoice)
{
    AbmMenuWindow *window = &g_AbmapMenuState->windows[slot];

    window->visible = 1;
    window->showCursor = 1;
    window->inputFlags = 1 | ABM_MENU_ALLOW_CANCEL;
    g_AbmapMenuState->activeSlot = slot;
    g_AbmapMenuState->onChoice = onChoice;
    return window;
}

AbmMenuEntry *addMenuPrim(int slot, AbmRowLabel label, int rowData)
{
    AbmMenuWindow *w = &g_AbmapMenuState->windows[slot];
    AbmMenuEntry *e;

    if (w->entryCount >= ABM_MENU_CAPACITY) {
        printf(g_AbmapMenuPrimOverErrMsg, ABM_MENU_CAPACITY);
        func_002EA328(0);
    } else {
        e = &w->entries[w->entryCount++];
        if ((s16)w->rows * w->itemsPerRow < w->entryCount) {
            w->showScrollbar = 1;
        } else {
            w->showScrollbar = 0;
        }
        e->label = label;
        e->arg.word = rowData;
        e->disabled = 0;
        return e;
    }
}

void abmap_menu_update_windows(void)
{
    AbmMenuWindow *window = g_AbmapMenuState->windows;
    int n = ABM_MENU_COUNT;

    do {
        if (window->update != 0) {
            window->update(window);
        }
        window++;
    } while (--n != 0);
}

/* Page changes take precedence over single steps. Input is suspended while a list scrolls. */
void AbmapPadCtrl(void)
{
    s16 slot = g_AbmapMenuState->activeSlot;
    AbmMenuWindow *w;
    u16 pad;

    if (slot < 0) {
        return;
    }
    w = &g_AbmapMenuState->windows[slot];
    if (w->scrollMode != ABM_SCROLL_IDLE) {
        return;
    }
    {
        s16 count = w->entryCount;
        s16 rows = w->rows;
        pad = lpamng->input.slowRepeat;
        if (count > rows) {
            if (pad & OP_PAD_L2) {
                if (w->topRow > 0) {
                    PLAY_SE(MENU_SE_CURSOR);
                    w->previousTopRow = w->topRow;
                    w->topRow -= w->rows;
                    if (w->topRow < 0) {
                        w->topRow = 0;
                    }
                    w->scrollMode = ABM_SCROLL_PAGE_UP;
                    w->scrollProgress = 0;
                    w->selection += w->topRow - w->previousTopRow;
                    return;
                }
            } else if (pad & OP_PAD_R2) {
                if (w->topRow < count - rows) {
                    PLAY_SE(MENU_SE_CURSOR);
                    w->previousTopRow = w->topRow;
                    w->topRow += w->rows;
                    if (w->topRow >= w->entryCount - (s16)w->rows) {
                        w->topRow = w->entryCount - w->rows;
                    }
                    w->scrollMode = ABM_SCROLL_PAGE_DOWN;
                    w->scrollProgress = 0;
                    w->selection += w->topRow - w->previousTopRow;
                    return;
                }
            }
        }
    }
    if (pad & OP_PAD_UP) {
        if (w->selection > 0) {
            PLAY_SE(MENU_SE_CURSOR);
        }
        w->selection--;
        if (w->selection <= 0) {
            w->selection = 0;
        }
        if (w->topRow > w->selection) {
            w->topRow = w->selection;
            w->scrollMode = ABM_SCROLL_ROW_UP;
            w->scrollProgress = 0;
        }
    } else if (pad & OP_PAD_DOWN) {
        if (w->selection < w->entryCount - 1) {
            PLAY_SE(MENU_SE_CURSOR);
        }
        w->selection++;
        if (w->selection >= w->entryCount) {
            w->selection = w->entryCount - 1;
        }
        if (w->selection >= w->topRow + (s16)w->rows) {
            w->scrollProgress = 0;
            w->scrollMode = ABM_SCROLL_ROW_DOWN;
            w->topRow = w->selection - w->rows + 1;
        }
    }
    if (lpamng->input.pressed & OP_PAD_CIRCLE) {
        AbmMenuEntry *sub = &w->entries[w->selection];
        if (sub->disabled == 0) {
            if (!(w->inputFlags & ABM_MENU_SILENT_CONFIRM)) {
                PLAY_SE(MENU_SE_CURSOR);
            }
            w->visible = 0;
            g_AbmapMenuState->activeSlot = -1;
            g_AbmapMenuState->onChoice(w, sub, w->selection, 1);
        } else {
            PLAY_SE(MENU_SE_ERROR);
        }
    } else if (lpamng->input.pressed & OP_PAD_CROSS) {
        if (w->inputFlags & (ABM_MENU_ALLOW_CANCEL | ABM_MENU_CANCEL_SELECT_SECOND)) {
            if (w->inputFlags & ABM_MENU_CANCEL_SELECT_SECOND) {
                PLAY_SE(MENU_SE_CURSOR);
                w->selection = 1;
            } else {
                PLAY_SE(MENU_SE_CANCEL);
                w->visible = 0;
                g_AbmapMenuState->activeSlot = -1;
                g_AbmapMenuState->onChoice(w, &w->entries[w->selection], w->selection, 0);
            }
        } else {
            PLAY_SE(MENU_SE_ERROR);
        }
    }
}

void AbmapDrawPadArrow(AbmMenuWindow *w, int top, int ofs)
{
    u8 *start = g_pppPacketPtr;
    u8 *end;

    ofs += 12;
    end = TOAdpShapeCursorId8Id9(start + 0x10, TO_CURSOR_HAND, w->bounds.x + ofs,
                                 w->bounds.y + (w->selection - top) * ABM_ROW_HEIGHT + 8);
    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp((OpChain10 *)start, (end - start) >> 4, 1, 0);
}

void abmap_draw_rect_outline(int x0, int y0, int x1, int y1, s64 color);
void abmap_draw_filled_rect(int x0, int y0, int x1, int y1, s64 color);

void AbmapDrawScrollBar(s16 x, s16 y, s16 h, int pos, int count, int view)
{
    int y0 = y;
    int y1 = y0 + h;
    int x1 = x + 7;
    s16 y_start;
    s16 y_end;

    abmap_draw_rect_outline(x, y0, x1, y1 - 1, 0x3F80000080FFFFFFL);
    y0++;
    abmap_draw_filled_rect(x + 1, y0, x + 6, y1 - 2, 0x3F80000060100000L);
    y = y0;
    h--;
    if (pos == 0) {
        y_start = y;
    } else {
        y_start = y + pos * (h - 2) / count + 2;
    }
    if (pos + view == count) {
        y_end = y + h - 1;
    } else {
        y_end = y + (pos + view) * (h - 2) / count - 1;
    }
    if (y_start >= y_end) {
        y_end = y_start + 1;
    }
    abmap_draw_filled_rect(x + 1, y_start, x1, y_end, 0x3F80000080FFFFFFL);
}

int FFXGetLang(void);
int MsGetSaveConfigEnglish(void);
void abmap_draw_window_frame(int x0, int y0, int x1, int y1);

/* Clip the outgoing and incoming rows to the same window as the selection moves. */
void AbmapPadDrawList(AbmMenuWindow *w, int ofs)
{
    int x = w->bounds.x + ofs;
    int top;
    int total;
    int colW;
    int col;
    int baseX;
    int curX;
    int curY;
    int i;

    abmap_draw_window_frame(x, w->bounds.y, x + w->bounds.width, w->bounds.y + w->bounds.height);
    {
        int rows = (s16)w->rows;
        top = w->topRow;
        if (w->selection - top >= rows) {
            int lim = rows - 1;
            top += (w->selection - top) - lim;
        }
        if (w->showScrollbar != 0) {
            AbmapDrawScrollBar(w->bounds.width + x - 10, w->bounds.y - 2, w->bounds.height + 4, w->topRow, w->entryCount, rows);
        }
    }
    baseX = x + (s16)w->inset;
    curY = w->bounds.y;
    curX = baseX;
    col = 0;
    colW = w->bounds.width / w->itemsPerRow;
    total = (s16)w->rows * w->itemsPerRow;
    switch (w->scrollMode) {
    case ABM_SCROLL_IDLE: {
        int idx = top;
        AbmMenuEntry *sub = &w->entries[idx];

        for (i = 0; i < total && idx < w->entryCount; i++, idx++, sub++) {
            w->drawEntry(w, sub, idx, curX, curY);
            curX += colW;
#ifdef FFX_ABM_FIXED_TAGS
            col += colW;
            if (col >= w->bounds.width) {
#else
            if (++col >= w->itemsPerRow) {
#endif
                col = 0;
                curX = baseX;
                curY += ABM_ROW_HEIGHT;
            }
        }
        break;
    }
    case ABM_SCROLL_ROW_UP: {
        int idx = top;
        AbmMenuEntry *sub = &w->entries[idx];
        u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y, w->bounds.y + w->bounds.height - 1);

        abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
        curY += (w->scrollProgress >> 3) - ABM_ROW_HEIGHT;
        for (i = 0; i < (s16)w->rows + 1; i++, curY += ABM_ROW_HEIGHT, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
        }
        w->scrollProgress += ABM_ROW_STEP;
        if (w->scrollProgress >= ABM_ROW_END) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_ROW_DOWN: {
        int idx = top - 1;
        AbmMenuEntry *sub = &w->entries[idx];
        u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y, w->bounds.y + w->bounds.height - 1);

        abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
        curY -= (w->scrollProgress >> 3);
        for (i = 0; i < (s16)w->rows + 1; i++, curY += ABM_ROW_HEIGHT, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
        }
        w->scrollProgress += ABM_ROW_STEP;
        if (w->scrollProgress >= ABM_ROW_END) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_PAGE_UP: {
        int idx = w->previousTopRow;
        AbmMenuEntry *sub = &w->entries[idx];
        int dy;

        if (++w->scrollProgress >= ABM_PAGE_FRAMES) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        dy = (w->scrollProgress * w->bounds.height) / ABM_PAGE_FRAMES;
        if (w->scrollMode != ABM_SCROLL_IDLE) {
            u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y + dy, w->bounds.y + w->bounds.height - 1);

            abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->drawEntry(w, sub, idx, baseX, curY);
                curY += ABM_ROW_HEIGHT;
            }
        }
        {
            u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y, w->bounds.y + w->bounds.height - 1);

            abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
        }
        idx = top;
        sub = &w->entries[idx];
        curY = w->bounds.y + dy - w->bounds.height;
        for (i = 0; i < total; i++, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
            curY += ABM_ROW_HEIGHT;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_PAGE_DOWN: {
        int idx = w->previousTopRow;
        AbmMenuEntry *sub = &w->entries[idx];
        int dy;

        if (++w->scrollProgress >= ABM_PAGE_FRAMES) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        dy = w->bounds.height - (w->scrollProgress * w->bounds.height) / ABM_PAGE_FRAMES;
        if (w->scrollMode != ABM_SCROLL_IDLE) {
            u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y, w->bounds.y + dy - 1);

            abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->drawEntry(w, sub, idx, baseX, curY);
                curY += ABM_ROW_HEIGHT;
            }
        }
        {
            u64 sc = SCE_GS_SET_SCISSOR(x, x + w->bounds.width - 1, w->bounds.y, w->bounds.y + w->bounds.height - 1);

            abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
        }
        idx = top;
        sub = &w->entries[idx];
        curY = w->bounds.y + dy;
        for (i = 0; i < total; i++, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
            curY += ABM_ROW_HEIGHT;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    }
    if (w->showCursor != 0) {
        AbmapDrawPadArrow(w, top, ofs);
    }
}


/* Draw sliding windows on both sides until their trailing edge leaves the screen. */
void AbmapDrawPanels(void)
{
    AbmMenuWindow *w = g_AbmapMenuState->windows;
    int i;
    int v;
#ifdef FFX_ABM_LANGUAGE_WINDOWS
    int commandWidth, cursorWidth, moveX, quitX;
    int commandSlide, cursorSlide, itemSlide;
    int commandWrap, cursorWrap;

    if (g_AbmapCjkText != 0) {
        commandWidth = 0x52;
        cursorWidth = 0x76;
        moveX = 0xFD;
        quitX = 0x119;
    } else {
        commandWidth = 0x3F;
        cursorWidth = 0x5F;
        moveX = 0x14E;
        quitX = 0x15A;
    }
    commandSlide = commandWidth;
    cursorSlide = cursorWidth;
    /* Only the animated offset is variable. Keeping the width constant
     * avoids an extra saved register in the language-dependent layout. */
    itemSlide = ABM_ITEM_WIDTH;
    commandWrap = (0x200 - commandSlide) - commandSlide;
    cursorWrap = (0x200 - cursorSlide) - cursorSlide;
#else
    /* Fixed window widths let the compiler fold all three slide offsets. */
    enum { commandSlide = 0x3F, cursorSlide = 0x5F, itemSlide = ABM_ITEM_WIDTH,
           commandWidth = commandSlide, cursorWidth = cursorSlide, moveX = 0x14E, quitX = 0x15A,
           commandWrap = 0x200 - 2 * commandSlide, cursorWrap = 0x200 - 2 * cursorSlide };
#endif
    for (i = 0; i < ABM_MENU_COUNT; i++, w++) {
        if (w->visible == 0) {
            continue;
        }
        if (i == ABM_WIN_COMMAND) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == ABM_WINDOWS_LEFT) {
                    v = (lpamng->windowSlideStep * commandSlide) / 4 + commandSlide / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * commandSlide) / 4 + commandSlide / 5;
                }
            } else {
                v = commandWidth;
                if (lpamng->windowSide != ABM_WINDOWS_LEFT) v = 0;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - commandWidth);
            }
            if (v < commandWidth) {
                AbmapPadDrawList(w, commandWrap + v);
            }
        } else if (i == ABM_WIN_ITEMS) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == ABM_WINDOWS_LEFT) {
                    v = (lpamng->windowSlideStep * itemSlide) / 4 + itemSlide / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * itemSlide) / 4 + itemSlide / 5;
                }
            } else {
                v = (lpamng->windowSide != ABM_WINDOWS_LEFT) ? 0 : ABM_ITEM_WIDTH;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - ABM_ITEM_WIDTH);
            }
            if (v < ABM_ITEM_WIDTH) {
                AbmapPadDrawList(w, v + (512 - 2 * ABM_ITEM_WIDTH));
            }
        } else if (i == ABM_WIN_CURSOR) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == ABM_WINDOWS_LEFT) {
                    v = (lpamng->windowSlideStep * cursorSlide) / 4 + cursorSlide / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * cursorSlide) / 4 + cursorSlide / 5;
                }
            } else {
                v = (lpamng->windowSide != ABM_WINDOWS_LEFT) ? 0 : cursorWidth;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - cursorWidth);
            }
            if (v < cursorWidth) {
                AbmapPadDrawList(w, cursorWrap + v);
            }
        } else if (i == ABM_WIN_CONFIRM_MOVE) {
            v = moveX;
            AbmapPadDrawList(w, (lpamng->windowSide != ABM_WINDOWS_LEFT) ? v : 0);
        } else if (i == ABM_WIN_CONFIRM_QUIT) {
#ifdef FFX_ABM_FIXED_TAGS
            v = 0x129;
            AbmapPadDrawList(w, (lpamng->windowSide != ABM_WINDOWS_LEFT) ? v : 0);
#else
            v = 0;
            if (lpamng->windowSide != ABM_WINDOWS_LEFT) {
                if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    v = 0x129;
                } else {
                    v = quitX;
                }
            }
            AbmapPadDrawList(w, v);
#endif
        } else if (i == ABM_WIN_YES_NO) {
            v = 0x177;
            AbmapPadDrawList(w, (lpamng->windowSide != ABM_WINDOWS_LEFT) ? v : 0);
        } else {
            AbmapPadDrawList(w, 0);
        }
    }

    {
        AbmMenuState *base = g_AbmapMenuState;
        int id = base->activeSlot;

        if (id >= 0) {
            AbmMenuWindow *c = &base->windows[id];
            AbmMenuEntry *sub = &c->entries[c->selection];

            if (c->drawHelp != 0) {
                c->drawHelp(c, sub, c->selection);
            }
        }
    }
}


void AbmapSetHelpMessage(void) {
    u8 *out;
    AbmNodeParam *t = abmap_get_node_param(lpamng->nodes[lpamng->points[ABM_CURSOR].nodeIndex].parameterId, &out);

    abmap_draw_notice(abmap_get_text_by_hiragana(out, t->help.parts));
}

void abmap_help_hook_item_target(void)
{
    AbmapSetHelpMessage();
}

void abmap_help_hook_move_target(void)
{
    AbmapSetHelpMessage();
}

void abmap_call_active_draw(void)
{
    if (lpamng->active.draw != 0) {
        lpamng->active.draw();
    }
}

extern ShapeAnimation *g_AbmapMapTexTable[];
void abmap_send_gs_reg(s64 value, s64 reg);
/* STQ, RGBAQ and XYZ2 of one GS vertex, as PACKED data */
typedef struct { float s, t, q, w; u_long128 rgba; int x, y, z, f; } AbmGsVtx;
typedef struct { s64 tag[2]; s64 tex0; s64 tex0Reg; AbmGsVtx v[4]; } AbmGsTexQuadPkt;

/* Waits for the GIF channel, then sends qwc quadwords from the scratchpad. */
static inline void abmap_SendGif(void *pkt, int qwc)
{
    while (GIF_CHCR & ABM_DMA_START) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(pkt);
    DMA_GIF_QWC = qwc;
    GIF_CHCR = ABM_DMA_START;
}

static inline void abmap_ScaleSt(AbmGsVtx *dst, float *st, u32 q)
{
    VU0_ABM_SCALE_ST(dst, st, q);
}

/* Draws the map marker quads: each entry is transformed, perspective-divided, clip-tested and sent as one GS quad over GIF DMA. */
void AbmapDrawMap(void)
{
    float model[4][4] __attribute__((aligned(16)));
    float pad40[16] __attribute__((aligned(16))); /* Removing this gap shifts the corner and UV slots. */
    float v[4][4] __attribute__((aligned(16)));
    float uv[4][4] __attribute__((aligned(16)));
    float lo[4] __attribute__((aligned(16)));
    float hi[4] __attribute__((aligned(16)));
    int col[4] __attribute__((aligned(16)));
    AbmMarker *ent;
    int n;
    ShapeAnimation *tex;
    OpShapePacket *shape;
    u8 *vtx;
    float *p1, *p2, *p3;
    float *q1, *q2, *q3;
    u32 qa, qb, qc, qd; /* 1 / w of each corner, raw bits */
    u32 flag, clipped;
    AbmGsTexQuadPkt *pkt;
    u64 c;
    float z;
    s64 tag;
    AbmWork *w = lpamng;

    ent = w->markers;
    n = w->markerCount;
    col[0] = col[1] = col[2] = col[3] = 0x40;
#ifdef FFX_TARGET_JP
    if (dpcmp(fptodp(w->scale[0]), 0.5) < 0) {
        tag = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 13);
        col[3] = (u8)((w->scale[0] - 0.25f) * 256.0f) + 0x40;
    } else
#endif
    {
        tag = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED, 0, 13);
    }
    z = 0.0f;
    lo[0] = 1728.0f; lo[1] = 1792.0f; lo[2] = lo[3] = z;
    hi[0] = 2368.0f; hi[1] = 2304.0f; hi[2] = hi[3] = z;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(ABM_ZBUF(0), GS_REG_ZBUF_1);
    abmap_send_gs_reg(SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    abmap_send_gs_reg(ABM_ALPHA_BLEND, GS_REG_ALPHA_1);
    for (; n-- != 0; ent++) {
        tex = g_AbmapMapTexTable[ent->sizeIndex];
        shape = shapePacketAt(tex, tex->frames[0].offset);
        vtx = (u8 *)shape->vertices;
        MMI_ZERO_MAT4(model);
        model[0][0] = model[1][1] = model[2][2] = 1.0f;
        VU0_ABM_PACK_XYZ1(model[3], ent);
        VU0_ABM_LOAD_PRODUCT(lpamng->gridToScreen, model);
        VU0_ABM_XFORM_XY4(v[0], vtx);
        if (v[0][3] <= 0.0f) {
            continue;
        }
        {
            u8 *xy = vtx + 4;

            p1 = q1 = v[1];
            VU0_ABM_XFORM_XY4(p1, xy);
        }
        if (v[1][3] <= 0.0f) {
            continue;
        }
        {
            u8 *xy = vtx + 8;

            p2 = q2 = v[2];
            VU0_ABM_XFORM_XY4(p2, xy);
        }
        if (v[2][3] <= 0.0f) {
            continue;
        }
        {
            u8 *xy = vtx + 12;

            p3 = q3 = v[3];
            VU0_ABM_XFORM_XY4(p3, xy);
        }
        if (v[3][3] <= 0.0f) {
            continue;
        }
        VU0_ABM_PERSP_DIV_Q(v[0], v[0][3], qa);
        VU0_ABM_PERSP_DIV_Q(q1, v[1][3], qb);
        VU0_ABM_PERSP_DIV_Q(q2, v[2][3], qc);
        VU0_ABM_PERSP_DIV_Q(q3, v[3][3], qd);
        VU0_ABM_LOAD_LIMITS(lo, hi);
        VU0_ABM_ON_SCREEN(flag, v[0], c);
        if (flag & ABM_CLIP_XY) {
            VU0_ABM_ON_SCREEN(flag, q1, c);
            if (flag & ABM_CLIP_XY) {
                VU0_ABM_ON_SCREEN(flag, q2, c);
                if (flag & ABM_CLIP_XY) {
                    VU0_ABM_ON_SCREEN(flag, q3, c);
                    if (flag & ABM_CLIP_XY) {
                        continue;
                    }
                }
            }
        }
        VU0_ABM_CLEAR_LOW();
        VU0_ABM_RANGE_XY4(clipped, v[0], p1, p2, p3, ABM_XY_LIMIT);
        if (clipped & ABM_CLIP_XY) {
            continue;
        }
        VU0_ABM_PACK_XY_FIX12(uv[0], vtx + 0x10);
        VU0_ABM_PACK_XY_FIX12(uv[3], vtx + 0x14);
        g_AbmapPacketBufIndex ^= 1;
        pkt = g_AbmapGifPackets[g_AbmapPacketBufIndex];
        pkt->tag[1] = GIF_REG_AD | (ABM_VERTEX_REGS << 4) | (ABM_VERTEX_REGS << 16)
                      | (ABM_VERTEX_REGS << 28) | (ABM_VERTEX_REGS << 40);
        pkt->tag[0] = tag;
        uv[0][2] = uv[1][2] = uv[2][2] = uv[3][2] = 1.0f;
        uv[0][3] = uv[1][3] = uv[2][3] = uv[3][3] = 0.0f;
        uv[3][0] += uv[0][0];
        uv[3][1] += uv[0][1];
        uv[1][0] = uv[3][0];
        uv[1][1] = uv[0][1];
        uv[2][0] = uv[0][0];
        uv[2][1] = uv[3][1];
        /* A direct doubleword load retains the order of the tag and UV stores. */
        pkt->tex0 = *(s64 *)&shape->tex0;
        pkt->tex0Reg = GS_REG_TEX0_1;
        VU0_ABM_FTOI4_XY_SRC_FIRST(&pkt->v[0].x, v[0]);
        pkt->v[0].z = 0x3000;
        pkt->v[0].f = 0x8000;
        VU0_ABM_FTOI4_XY_SRC_FIRST(&pkt->v[1].x, q1);
        pkt->v[1].z = 0x3000;
        pkt->v[1].f = 0;
        VU0_ABM_FTOI4_XY_SRC_FIRST(&pkt->v[2].x, q2);
        pkt->v[2].z = 0x3000;
        pkt->v[2].f = 0;
        VU0_ABM_FTOI4_XY_SRC_FIRST(&pkt->v[3].x, q3);
        pkt->v[3].z = 0x3000;
        pkt->v[3].f = 0;
        abmap_ScaleSt(&pkt->v[0], uv[0], qa);
        abmap_ScaleSt(&pkt->v[1], uv[1], qb);
        abmap_ScaleSt(&pkt->v[2], uv[2], qc);
        abmap_ScaleSt(&pkt->v[3], uv[3], qd);
        pkt->v[0].rgba = pkt->v[1].rgba = pkt->v[2].rgba = pkt->v[3].rgba = ABM_QUAD(col);
        abmap_SendGif(pkt, 14);
    }
    abmap_free_gif_buffers();
}

extern u32 g_AbmapPlayerCursorRingColors[];
extern u8 g_AbmapCursorRingModel[];
extern u8 g_AbmapMapBoardModel[];
extern u8 g_AbmapMapBoardModelAlt[];
void sceVu0UnitMatrix(void *);
void sceVu0MulMatrix(void *, const void *, const void *);
void abmap_draw_cursor_ring(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    OpMdDrawReq param;
    AbmWork *base = lpamng;
    u8 *mdl = g_AbmapCursorRingModel;
    u8 *mat;
    float s;

    param.flags = 4;
    param.color.packed = g_AbmapPlayerCursorRingColors[base->currentPlayer];
    param.color.channel[3] = base->pulseLevel >> 1;
    param.alphaBlend = 0x48;
    param.workBuffer = (void *)TO_BUF_CMD_REC_ADDR;
    param.specular = 0;
    param.unused0A = 0;
    param.geometry.normals = 0;
    param.geometry.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.drawParams = 0;
    param.matrix = viewMatrix;
    param.secondMatrix = placementMatrix;
    param.localMatrix = 0;
    param.lightPositions = 0;
    param.lightColors = 0;
    MMI_ZERO_MAT4(placementMatrix);
    placementMatrix[14] = 12800.0f;
    placementMatrix[15] = 1.0f;
    MMI_ZERO_MAT4(modelMatrix);
    {
        AbmWork *b2 = lpamng;
        s = (b2->pulseSine * 3.0f + 125.0f) * 0.00078125f;
        /* Copy the two position floats in one load and store. */
        *(u64 *)&modelMatrix[12] = *(u64 *)b2->lightPositions;
        mat = b2->gridToScreen;
    }
    modelMatrix[14] = 0.0f;
    modelMatrix[15] = 1.0f;
    modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
    VU0_ABM_MUL_MATRIX_SRC_FIRST(viewMatrix, mat, modelMatrix);
    op1_md_draw((OmdH *)mdl, &param);
}


typedef struct { u32 edge, core, glow, accent, unused10; } AbmLinkPalette;
extern AbmLinkPalette g_AbmapPlayerLinkPalettes[];
extern float eff_sin_t[];

/* Pick the player's active or inactive icon, then overlay the selection pulse. */
void AbmapDrawNodesEamap(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    ShapeDrawWork shapeWork;
    AbmWork *w = lpamng;
    int mask;
    int flag;
    u8 *vis;
    AbmNodeIcon *tbl;
    AbmNodeIcon *e;
    int col;
    int n;
    int cnt;
    int sel;
    u32 c;
    AbmNode *ent;
    int ang;

    ang = w->pulseFrame << 11;
    sel = w->currentPlayer;
    flag = w->nodeHighlightShown == 1;
    cnt = w->fadeFrame;
    mask = (1 << sel) & 0xFF;
    vis = w->visibleCells;
    ent = w->nodes;
    tbl = w->icons;
    col = (eff_sin_t[((ang - 0x4000) & 0xFFFF) >> 4] + 1.0f) * 24.0f + 128.0f;
    n = w->nodeCount;
    if (cnt < 16) {
        col = col * cnt / 16;
    }
    c = g_AbmapPlayerLinkPalettes[sel].core;
    /* col = (rgba of c) * col >> 7, per byte */
    MMI_ABM_COLOR_SCALE_BY(col, c);
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    shapeWork.draw.matrix = viewMatrix;
    shapeWork.draw.secondMatrix = placementMatrix;
    MMI_ZERO_MAT4(placementMatrix);
    shapeWork.draw.flags = 0x14;
    placementMatrix[14] = 16384.0f;
    placementMatrix[15] = 1.0f;
    if (n-- != 0) {
        do {
            u32 none = ABM_NO_PARAM;

            if (ent->parameterId != none && vis[ent->cell] != 0) {
                u8 *mat;
                OpShapePacket *shape;

                MMI_ZERO_MAT4(modelMatrix);
                modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = 1.0f;
                VU0_ABM_PACK_XYZ1(&modelMatrix[12], ent);
                mat = lpamng->gridToScreen;
                VU0_ABM_MUL_MATRIX_SRC_FIRST(viewMatrix, mat, modelMatrix);
                e = &tbl[ent->parameterId];
                if (ent->activatedBy & mask) {
                    shapeWork.draw.color = 0x80606060;
                    shape = e->active;
                } else {
                    shapeWork.draw.color = 0x80252424;
                    shape = e->inactive;
                }
                op_shape_draw(shape, &shapeWork.draw);
                if (flag && (ent->selectionFlags & ABM_HIGHLIGHT)) {
                    shape = e->highlight;
                    shapeWork.draw.color = col;
                    op_shape_draw(shape, &shapeWork.draw);
                }
            }
            ent++;
        } while (n-- != 0);
    }
}


extern u8 g_AbmapNodeHaloModel[];
extern u8 g_AbmapNodeMarkerModel[];
extern u32 g_AbmapNodeMarkerLitColors[];
extern u32 g_AbmapNodeMarkerUnlitColors[];
extern s32 g_AbmapNodeMarkerPulseBright;

/* Distance from the cursor sets halo brightness. Zoom controls the player marks. */
void AbmapDrawNodeHalos(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    OpMdDrawReq param;
    int alpha;
    int ang;
    u8 *tbl;
    int alpha8;
    AbmWork *w = lpamng;
    AbmNode *rec;
    int n;
    float r2, rinv;
    int peakBrightness = 0x60;
    s32 *dp = &g_AbmapNodeMarkerPulseBright;
    tbl = w->visibleCells;
    rec = w->nodes;
    n = w->nodeCount;
    if (dpcmp(fptodp(w->scale[0]), 0.5) >= 0) {
        alpha = 0x80;
    } else if (w->scale[0] <= 0.375f) {
        alpha = 0;
    } else {
        alpha = (w->scale[0] - 0.375f) * 8.0f * 128.0f;
    }
    alpha8 = (alpha << 8) & 0xFFFF;
    ang = lpamng->frameCounter << 11;
    param.workBuffer = (void *)TO_BUF_CMD_REC_ADDR;
    param.specular = 0;
    param.unused0A = 0;
    param.geometry.normals = 0;
    param.geometry.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.drawParams = 0;
    param.matrix = viewMatrix;
    param.secondMatrix = placementMatrix;
    param.lightPositions = 0;
    param.lightColors = 0;
    param.localMatrix = modelMatrix;
    MMI_SQ_ZERO(0x0, placementMatrix);
    MMI_SQ_ZERO(0x10, placementMatrix);
    MMI_SQ_ZERO(0x20, placementMatrix);
    MMI_SQ_ZERO(0x30, placementMatrix);
    placementMatrix[15] = 1.0f;
    {
        AbmWork *b = lpamng;
        float f = b->lightRadius;
        param.lightPositions = b->lightPositions;
        r2 = f * f;
        rinv = 65536.0f / f;
        param.lightColors = b->lightColors;
    }
    if (n-- != 0) {
        do {
            if (rec->parameterId != ABM_NO_PARAM && tbl[rec->cell] != 0) {
                AbmNodeIcon *obj = &lpamng->icons[rec->parameterId];
                float s;
                float dist2;
                int d;
                u32 mask;
                AbmOffset *offs;
                s = obj->scale;
                MMI_ZERO_MAT4(modelMatrix);
                modelMatrix[10] = s;
                modelMatrix[5] = s;
                modelMatrix[0] = s;
                VU0_ABM_PACK_XYZ1(&modelMatrix[12], rec);
                {
                    Vec4 *c = lpamng->lightPositions;
                    VU0_ABM_DIST2(dist2, &modelMatrix[12], c);
                }
                if (dist2 < r2) {
                    float q;
                    float l;

                    param.flags = 0x44;
                    VU0_ABM_SQRT(q, dist2);
                    l = q * rinv;
                    VU0_ABM_FTOI0(d, l);
                    if (d >= 0x4000 || (d = 0x14000 - (d << 2)) <= 0xFFFF) {
                        int e;
                        u8 *mat;

                        d = 0x10000 - d;
                        e = (peakBrightness * d) >> 16;
                        param.alphaBlend = 0x48;
                        param.color.packed = 0x80808080;
                        d = e & 0xFF;
                        placementMatrix[14] = 16896.0f;
                        param.lightLevel = d;
                        param.color.channel[3] = (u32)d >> 1;
                        param.baseLevel = 0;
                        mat = lpamng->gridToScreen;
                        VU0_ABM_MUL_MATRIX(viewMatrix, mat, modelMatrix);
                        {
                            OpMdDrawReq *req = &param;

                            {
                                /* Keep the request in a1 before loading the model address.
                                 * A direct call reorders the argument loads. */
                                register OpMdDrawReq *request EE_ONLY(__asm__("$5")) = req;

                                __asm__("" : "=r"(request) : "0"(request));
                                op1_md_draw((OmdH *)g_AbmapNodeHaloModel, request);
                            }
                        }
                    }
                } else {
                    param.lightLevel = 0;
                }
                if (alpha != 0 && obj->offsets[0].x != ABM_NO_PLAYER_MARKS) {
                    int j;
                    u_long128 bright;

                    mask = rec->activatedBy & lpamng->joinedMask;
                    offs = obj->offsets;
                    if (mask != 0) {
                        int k = peakBrightness;
                        int v;

                        v = (int)((float)*dp * (eff_sin_t[((u32)(ang + rec->reversedIndex) >> 4) & 0xFFF] * 0.15f));
                        v += 0x60;
                        v += k >> 3;
                        MMI_ABM_SPLAT(bright, v, v);
                    }
                    param.alphaBlend = alpha8 | 0x64;
                    for (j = 0; j < BTL_MAIN_PARTY; j++, offs++, mask >>= 1) {
                        if (mask & 1) {
                            u32 c;
                            MMI_ABM_COLOR_SCALE(c, &g_AbmapNodeMarkerLitColors[j], bright);
                            param.color.packed = c;
                            param.color.channel[3] = 0x80;
                            param.flags = 0x2C;
                            placementMatrix[14] = 28928.0f;
                        } else {
                            param.flags = 0x24;
                            param.color.packed = g_AbmapNodeMarkerUnlitColors[j];
                            placementMatrix[14] = 12544.0f;
                        }
                        s = obj->scale;
                        MMI_ZERO_MAT4(modelMatrix);
                        modelMatrix[10] = s;
                        modelMatrix[5] = s;
                        modelMatrix[0] = s;
                        VU0_ABM_PACK_XYZ1(&modelMatrix[12], rec);
                        MMI_ZERO_MAT4(modelMatrix);
                        modelMatrix[10] = 0.0008f;
                        modelMatrix[5] = 0.0008f;
                        modelMatrix[0] = 0.0008f;
                        VU0_ABM_PACK_XY_OFS(&modelMatrix[12], rec, offs);
                        {
                            u8 *mat = lpamng->gridToScreen;
                            VU0_ABM_MUL_MATRIX(viewMatrix, mat, modelMatrix);
                        }
                        op1_md_draw((OmdH *)g_AbmapNodeMarkerModel, &param);
                    }
                }
            }
            rec++;
        } while (n-- != 0);
    }
}


AbmDrawWork *abmap_alloc_draw_work(int primitive, int depth)
{
    AbmDrawWork *w = (AbmDrawWork *)op_spr_alloc(sizeof(AbmDrawWork));

    abmap_alloc_gif_buffers();
    w->lit.primitive = primitive;
    w->lit.z = depth;
    w->lit.input[0][2] = w->lit.input[1][2] = w->lit.input[2][2] = 0.0f;
    w->lit.input[0][3] = w->lit.input[1][3] = w->lit.input[2][3] = 1.0f;
    return w;
}

void abmap_free_draw_work(void) {
    abmap_free_gif_buffers();
    op_spr_free(sizeof(AbmDrawWork));
}

/* Each link line joins two consecutive samples with the same color. */
typedef struct {
    s64 col, colorReg;
    s64 xy;
    int z, f;
    s64 xy2;
    int z2, f2;
} AbmStripVtx;
typedef struct { s64 tag[2]; AbmStripVtx v[5]; } AbmStrip5Pkt;
typedef struct { s64 tag[2]; AbmStripVtx v[7]; } AbmStripPkt;

/* one doubling step along an edge: the edge vector is doubled, the point becomes an offset from point 0 */
#define STEP_LINK_EDGE(o, d, base) \
    (o)[0] += (o)[0]; (d).x += (base).x; (d).y += (base).y; (o)[1] += (o)[1]

/* Both strip paths copy a packed pair of floats into XY, preserving Z and W.
 * The five-line path uses direct doubleword and quadword transfers because
 * the union used for seven lines changes the register allocation here. */
void AbmapDrawLink(AbmPlainStrip *w, AbmLinkSample *src, int n)
{
    float qa, qb;
    u32 flag;
    u64 c;
    AbmStrip5Pkt *p;
    int k;
    int i;
    int cnt;
    int x;
    u_long128 t0, t1, t2, t3, t4;
    AbmLinkSample *s;

    *(u64 *)w->input[0] = src->pairs[0];
    w->input[0][2] = 0.0f;
    w->input[0][3] = 1.0f;
    {
        u8 *mat = lpamng->gridToScreen;
        VU0_ABM_APPLY_POINT(w->projected[0], mat, w);
    }
    qa = w->projected[0][3];
    if (qa <= 0.0f) {
        return;
    }
    VU0_ABM_PERSP_DIV_TO(w->projected[0], w->projected[0], qa);
    VU0_ABM_CLEAR_LOW();
    c = ABM_XY_LIMIT;
    VU0_ABM_CLIP_XY(flag, w->projected[0], c);
    if (flag & ABM_CLIP_XY) {
        return;
    }
    *(u64 *)w->input[1] = src->pairs[1];
    w->input[1][2] = 0.0f;
    w->input[1][3] = 1.0f;
    {
        u8 *mat = lpamng->gridToClip;
        VU0_ABM_APPLY_POINT(w->projected[1], mat, w->input[1]);
    }
    VU0_ABM_PERSP_DIV_TO(w->projected[1], w->projected[1], w->projected[0][3]);
    *(u64 *)w->input[2] = src->pairs[2];
    w->input[2][2] = 0.0f;
    w->input[2][3] = 1.0f;
    {
        u8 *mat = lpamng->gridToClip;
        VU0_ABM_APPLY_POINT(w->projected[2], mat, w->input[2]);
    }
    VU0_ABM_PERSP_DIV_TO(w->projected[2], w->projected[2], w->projected[0][3]);
    VU0_ABM_FTOI4_XY(&w->previous[0], w->projected[0]);
    VU0_ABM_FTOI4_XY(&w->previous[1], w->projected[1]);
    STEP_LINK_EDGE(w->projected[1], w->previous[1], w->previous[0]);
    VU0_ABM_FTOI4_XY(&w->previous[3], w->projected[1]);
    w->previous[3].x += w->previous[0].x;
    w->previous[3].y += w->previous[0].y;
    VU0_ABM_FTOI4_XY(&w->previous[2], w->projected[2]);
    STEP_LINK_EDGE(w->projected[2], w->previous[2], w->previous[0]);
    VU0_ABM_FTOI4_XY(&w->previous[4], w->projected[2]);
    w->previous[4].x += w->previous[0].x;
    w->previous[4].y += w->previous[0].y;
    cnt = n - 1;
    s = src + 1;
    while (GIF_CHCR & ABM_DMA_START) {
    }
    for (k = 2; k != 0; ) {
        g_AbmapPacketBufIndex ^= 1;
        p = (AbmStrip5Pkt *)g_AbmapGifPackets[g_AbmapPacketBufIndex];
        k--;
        p->tag[0] = SCE_GIF_SET_TAG(5, 1, 1, w->primitive, 0, 3);
        p->tag[1] = GIF_REGS3(GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_XYZ2);
        p->v[0].col = w->colors[0];
        p->v[1].col = w->colors[1];
        p->v[2].col = w->colors[2];
        p->v[3].col = w->colors[3];
        p->v[4].col = w->colors[4];
        p->v[0].colorReg = GS_REG_RGBAQ;
        p->v[1].colorReg = GS_REG_RGBAQ;
        p->v[2].colorReg = GS_REG_RGBAQ;
        p->v[3].colorReg = GS_REG_RGBAQ;
        p->v[4].colorReg = GS_REG_RGBAQ;
        p->v[0].z = w->z;
        p->v[0].f = 0x8000;
        p->v[0].z2 = w->z;
        p->v[0].f2 = 0;
        p->v[1].z = w->z;
        p->v[1].f = 0;
        p->v[1].z2 = w->z;
        p->v[1].f2 = 0;
        p->v[2].z = w->outerZ;
        p->v[2].f = 0;
        p->v[2].z2 = w->outerZ;
        p->v[2].f2 = 0;
        p->v[3].z = w->outerZ;
        p->v[3].f = 0;
        p->v[3].z2 = w->outerZ;
        p->v[3].f2 = 0;
        p->v[4].z = w->z;
        p->v[4].f = 0;
        p->v[4].z2 = w->z;
        p->v[4].f2 = 0;
    }
    /* A tail increment lets ee-gcc hoist loads and enlarges the sample loop. */
    goto enter;
    do {
        s++;
    enter:
        *(u64 *)w->input[0] = s->pairs[0];
        {
            u8 *mat = lpamng->gridToScreen;
            VU0_ABM_APPLY_POINT(w->projected[0], mat, w);
        }
        qb = w->projected[0][3];
        if (qb <= 0.0f) {
            return;
        }
        VU0_ABM_PERSP_DIV_TO(w->projected[0], w->projected[0], qb);
        VU0_ABM_CLEAR_LOW();
    c = ABM_XY_LIMIT;
    VU0_ABM_CLIP_XY(flag, w->projected[0], c);
        if (flag & ABM_CLIP_XY) {
            return;
        }
        *(u64 *)w->input[1] = s->pairs[1];
        {
            u8 *mat = lpamng->gridToClip;
            VU0_ABM_APPLY_POINT(w->projected[1], mat, w->input[1]);
        }
        VU0_ABM_PERSP_DIV_TO(w->projected[1], w->projected[1], w->projected[0][3]);
        *(u64 *)w->input[2] = s->pairs[2];
        {
            u8 *mat = lpamng->gridToClip;
            VU0_ABM_APPLY_POINT(w->projected[2], mat, w->input[2]);
        }
        VU0_ABM_PERSP_DIV_TO(w->projected[2], w->projected[2], w->projected[0][3]);
        VU0_ABM_FTOI4_XY(&w->current[0], w->projected[0]);
        VU0_ABM_FTOI4_XY(&w->current[1], w->projected[1]);
        STEP_LINK_EDGE(w->projected[1], w->current[1], w->current[0]);
        VU0_ABM_FTOI4_XY(&w->current[3], w->projected[1]);
        w->current[3].x += w->current[0].x;
        w->current[3].y += w->current[0].y;
        VU0_ABM_FTOI4_XY(&w->current[2], w->projected[2]);
        STEP_LINK_EDGE(w->projected[2], w->current[2], w->current[0]);
        VU0_ABM_FTOI4_XY(&w->current[4], w->projected[2]);
        x = g_AbmapPacketBufIndex ^ 1;
        p = (AbmStrip5Pkt *)g_AbmapGifPackets[x];
        i = 0x10;
        w->current[4].x += w->current[0].x;
        w->current[4].y += w->current[0].y;
        p->v[0].xy = *(s64 *)&w->previous[1];
        p->v[0].xy2 = *(s64 *)&w->current[1];
        p->v[1].xy = *(s64 *)&w->previous[2];
        p->v[1].xy2 = *(s64 *)&w->current[2];
        p->v[2].xy = *(s64 *)&w->previous[3];
        p->v[2].xy2 = *(s64 *)&w->current[3];
        p->v[3].xy = *(s64 *)&w->previous[4];
        p->v[3].xy2 = *(s64 *)&w->current[4];
        p->v[4].xy = *(s64 *)&w->previous[0];
        p->v[4].xy2 = *(s64 *)&w->current[0];
        g_AbmapPacketBufIndex = x;
        cnt--;
        t0 = *(u_long128 *)&w->current[0];
        t1 = *(u_long128 *)&w->current[1];
        t2 = *(u_long128 *)&w->current[2];
        t3 = *(u_long128 *)&w->current[3];
        t4 = *(u_long128 *)&w->current[4];
        while (GIF_CHCR & ABM_DMA_START) {
        }
        DMA_STATUS = DMA_GIF_COMPLETE;
        DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
        DMA_GIF_QWC = i;
        GIF_CHCR = ABM_DMA_START;
        *(u_long128 *)&w->previous[0] = t0;
        *(u_long128 *)&w->previous[1] = t1;
        *(u_long128 *)&w->previous[2] = t2;
        *(u_long128 *)&w->previous[3] = t3;
        *(u_long128 *)&w->previous[4] = t4;
    } while (cnt != 0);
}


/* Traversed link strip, seven color/position pairs per cross-section. */
void AbmapDrawLinkStrip(AbmLitStrip *w, AbmLinkSample *src, int n)
{
    float *o1, *o2;
    float qa, qb;
    u32 flag;
    u64 c;
    AbmStripPkt *p;
    int i;
    int cnt;
    int x, r, g, r6, g6, r0, g0;
    u_long128 t0, t5, t6, t1, t2, t3, t4;
    AbmLinkSample *s;

    *(u64 *)w->input[0] = src->pairs[0];
    w->input[0][2] = 0.0f;
    w->input[0][3] = 1.0f;
    {
        u8 *mat = lpamng->gridToScreen;
        VU0_ABM_APPLY_POINT_SRC_FIRST(w->projected[0], mat, w);
    }
    qa = w->projected[0][3];
    if (qa <= 0.0f) {
        return;
    }
    VU0_ABM_PERSP_DIV_TO(w->projected[0], w->projected[0], qa);
    VU0_ABM_CLEAR_LOW();
    c = ABM_XY_LIMIT;
    VU0_ABM_CLIP_XY(flag, w->projected[0], c);
    if (flag & ABM_CLIP_XY) {
        return;
    }
    *(u64 *)w->input[1] = src->pairs[1];
    w->input[1][2] = 0.0f;
    w->input[1][3] = 1.0f;
    o1 = w->projected[1];
    {
        u8 *mat = lpamng->gridToClip;
        VU0_ABM_APPLY_POINT_SRC_FIRST(o1, mat, w->input[1]);
    }
    VU0_ABM_PERSP_DIV_TO(o1, o1, w->projected[0][3]);
    *(u64 *)w->input[2] = src->pairs[2];
    o2 = w->projected[2];
    w->input[2][2] = 0.0f;
    w->input[2][3] = 1.0f;
    {
        u8 *mat = lpamng->gridToClip;
        VU0_ABM_APPLY_POINT_SRC_FIRST(o2, mat, w->input[2]);
    }
    VU0_ABM_PERSP_DIV_TO(o2, o2, w->projected[0][3]);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[0], w->projected[0]);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[1], o1);
    STEP_LINK_EDGE(w->projected[1], w->previous[1].pos, w->previous[0].pos);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[3], o1);
    STEP_LINK_EDGE(w->projected[1], w->previous[3].pos, w->previous[0].pos);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[5], o1);
    w->previous[5].pos.x += w->previous[0].pos.x;
    w->previous[5].pos.y += w->previous[0].pos.y;
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[2], o2);
    STEP_LINK_EDGE(w->projected[2], w->previous[2].pos, w->previous[0].pos);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[4], o2);
    STEP_LINK_EDGE(w->projected[2], w->previous[4].pos, w->previous[0].pos);
    VU0_ABM_FTOI4_XY_SRC_FIRST(&w->previous[6], o2);
    w->previous[6].pos.x += w->previous[0].pos.x;
    w->previous[6].pos.y += w->previous[0].pos.y;
    cnt = n - 1;
    s = src + 1;
    while (GIF_CHCR & ABM_DMA_START) {
    }
    for (i = 2; i != 0; ) {
        g_AbmapPacketBufIndex ^= 1;
        p = (AbmStripPkt *)g_AbmapGifPackets[g_AbmapPacketBufIndex];
        i--;
        p->tag[0] = SCE_GIF_SET_TAG(7, 1, 1, w->primitive, 0, 3);
        p->tag[1] = GIF_REGS3(GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_XYZ2);
        p->v[0].col = w->colors[0];
        p->v[1].col = w->colors[1];
        p->v[2].col = w->colors[2];
        p->v[3].col = w->colors[3];
        p->v[4].col = w->colors[4];
        p->v[5].col = w->colors[5];
        p->v[6].col = w->colors[6];
        p->v[0].colorReg = GS_REG_RGBAQ;
        p->v[1].colorReg = GS_REG_RGBAQ;
        p->v[2].colorReg = GS_REG_RGBAQ;
        p->v[3].colorReg = GS_REG_RGBAQ;
        p->v[4].colorReg = GS_REG_RGBAQ;
        p->v[5].colorReg = GS_REG_RGBAQ;
        p->v[6].colorReg = GS_REG_RGBAQ;
        p->v[0].z = w->z;
        p->v[0].f = 0x8000;
        p->v[0].z2 = w->z;
        p->v[0].f2 = 0;
        p->v[1].z = w->z;
        p->v[1].f = 0;
        p->v[1].z2 = w->z;
        p->v[1].f2 = 0;
        p->v[2].z = w->outerZ;
        p->v[2].f = 0;
        p->v[2].z2 = w->outerZ;
        p->v[2].f2 = 0;
        p->v[3].z = w->outerZ;
        p->v[3].f = 0;
        p->v[3].z2 = w->outerZ;
        p->v[3].f2 = 0;
        p->v[4].z = w->outerZ;
        p->v[4].f = 0;
        p->v[4].z2 = w->outerZ;
        p->v[4].f2 = 0;
        p->v[5].z = w->outerZ;
        p->v[5].f = 0;
        p->v[5].z2 = w->outerZ;
        p->v[5].f2 = 0;
        p->v[6].z = w->z;
        p->v[6].f = 0;
        p->v[6].z2 = w->z;
        p->v[6].f2 = 0;
    }
    /* As in AbmapDrawLink, enter past the increment to keep loads inside the loop. */
    goto enter;
    do {
        s++;
    enter:
        *(u64 *)w->input[0] = s->pairs[0];
        {
            u8 *mat = lpamng->gridToScreen;
            VU0_ABM_APPLY_POINT_SRC_FIRST(w->projected[0], mat, w);
        }
        qb = w->projected[0][3];
        if (qb <= 0.0f) {
            return;
        }
        VU0_ABM_PERSP_DIV_TO(w->projected[0], w->projected[0], qb);
        VU0_ABM_CLEAR_LOW();
        c = ABM_XY_LIMIT;
        VU0_ABM_CLIP_XY(flag, w->projected[0], c);
        if (flag & ABM_CLIP_XY) {
            return;
        }
        *(u64 *)w->input[1] = s->pairs[1];
        {
            u8 *mat = lpamng->gridToClip;
            VU0_ABM_APPLY_POINT_SRC_FIRST(o1, mat, w->input[1]);
        }
        VU0_ABM_PERSP_DIV_TO(o1, o1, w->projected[0][3]);
        *(u64 *)w->input[2] = s->pairs[2];
        {
            u8 *mat = lpamng->gridToClip;
            VU0_ABM_APPLY_POINT_SRC_FIRST(o2, mat, w->input[2]);
        }
        VU0_ABM_PERSP_DIV_TO(o2, o2, w->projected[0][3]);
        VU0_ABM_FTOI4_XY_SRC_FIRST(&w->current[0], w->projected[0]);
        VU0_ABM_FTOI4_XY_SRC_FIRST(&w->current[1], o1);
        STEP_LINK_EDGE(w->projected[1], w->current[1].pos, w->current[0].pos);
        VU0_ABM_FTOI4_XY_SRC_FIRST(&w->current[3], o1);
        STEP_LINK_EDGE(w->projected[1], w->current[3].pos, w->current[0].pos);
        VU0_ABM_FTOI4_XY_SRC_FIRST(&w->current[5], o1);
        w->current[5].pos.x += w->current[0].pos.x;
        w->current[5].pos.y += w->current[0].pos.y;
        VU0_ABM_FTOI4_XY_SRC_FIRST(&w->current[2], o2);
        STEP_LINK_EDGE(w->projected[2], w->current[2].pos, w->current[0].pos);
        {
            AbmStripPoint *d = &w->current[4];
            VU0_ABM_FTOI4_XY_SRC_FIRST(d, o2);
            STEP_LINK_EDGE(w->projected[2], w->current[4].pos, w->current[0].pos);
            d = &w->current[6];
            VU0_ABM_FTOI4_XY_SRC_FIRST(d, o2);
        }
        x = g_AbmapPacketBufIndex ^ 1;
        p = (AbmStripPkt *)g_AbmapGifPackets[x];
        g6 = w->current[6].pos.y;
        r6 = w->current[6].pos.x;
        r0 = w->current[0].pos.x;
        g0 = w->current[0].pos.y;
        r = r6 + r0;
        g = g6 + g0;
        p->v[0].xy = w->previous[1].xy;
        cnt--;
        w->current[6].pos.x = r;
        w->current[6].pos.y = g;
        p->v[0].xy2 = w->current[1].xy;
        g_AbmapPacketBufIndex = x;
        p->v[1].xy = w->previous[2].xy;
        p->v[1].xy2 = w->current[2].xy;
        p->v[2].xy = w->previous[3].xy;
        p->v[2].xy2 = w->current[3].xy;
        p->v[3].xy = w->previous[4].xy;
        p->v[3].xy2 = w->current[4].xy;
        p->v[4].xy = w->previous[5].xy;
        p->v[4].xy2 = w->current[5].xy;
        p->v[5].xy = w->previous[6].xy;
        p->v[5].xy2 = w->current[6].xy;
        p->v[6].xy = w->previous[0].xy;
        t0 = w->current[0].quad;
        t1 = w->current[1].quad;
        t2 = w->current[2].quad;
        t3 = w->current[3].quad;
        t4 = w->current[4].quad;
        t5 = w->current[5].quad;
        t6 = w->current[6].quad;
        p->v[6].xy2 = w->current[0].xy;
        abmap_SendGif(p, 0x16);
        /* The first quadword store precedes the GIF kick only with a direct store. */
        *(u_long128 *)&w->previous[0] = t0;
        w->previous[1].quad = t1;
        w->previous[2].quad = t2;
        w->previous[3].quad = t3;
        w->previous[4].quad = t4;
        w->previous[5].quad = t5;
        w->previous[6].quad = t6;
    } while (cnt != 0);
}
#undef STEP_LINK_EDGE


/* x = x + (((y - x) * fac) >> 7) on each colour byte (fac = four copies of the 0..128 blend weight) */
#define BLEND_LINK_COLOR(x, y) MMI_ABM_LERP_COLOR(x, y, fac)

/* The blend weight in s3 spans calls to both strip emitters. This declaration
 * also selects quadword saves for subsequent users of s3 in this unit. */
void AbmapDrawLinks(void) __attribute__((register_precision(s3, 128)));
void AbmapDrawLinks(void)
{
    AbmDrawWork *w = abmap_alloc_draw_work(GS_PRIM_LINE, 0x1000);
    AbmWork *base = lpamng;
    AbmWork *b2;
    u8 *flag;
    AbmLink *ent;
    int mask;
    int n;
    u_long128 fac;
    int t;
    u32 v;
    float f;
    long a, b;

    t = base->moveProgress * 128.0f;
    flag = base->visibleCells;
    mask = (1 << base->currentPlayer) & 0xFF;
    n = base->linkCount;
    ent = base->links;
    MMI_ABM_SPLAT_V(fac, t);
    w->lit.outerZ = 0x3000;
    abmap_send_gs_reg(ABM_ZBUF(0), GS_REG_ZBUF_1);
    abmap_send_gs_reg(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    abmap_send_gs_reg(ABM_ALPHA_BLEND, GS_REG_ALPHA_1);
    w->lit.unvisited[0].w[0] = w->lit.unvisited[0].w[1] = 0x80131313;
    w->lit.unvisited[0].w[2] = w->lit.unvisited[0].w[3] = 0x80181818;
    w->lit.unvisited[1].w[0] = 0x80090909;
    w->lit.alternate[0].w[0] = w->lit.alternate[0].w[1] = 0x80131313;
    w->lit.alternate[0].w[2] = w->lit.alternate[0].w[3] = 0x80181818;
    w->lit.alternate[1].w[0] = w->lit.alternate[1].w[1] = 0x800C0C0C;
    w->lit.alternate[1].w[2] = 0x80090909;
    b2 = lpamng;
    w->lit.traversed[0].w[0] = w->lit.traversed[0].w[1] = g_AbmapPlayerLinkPalettes[b2->currentPlayer].edge;
    w->lit.traversed[0].w[2] = w->lit.traversed[0].w[3] = g_AbmapPlayerLinkPalettes[b2->currentPlayer].core;
    v = g_AbmapPlayerLinkPalettes[b2->currentPlayer].glow;
    w->lit.traversed[1].w[1] = v;
    w->lit.traversed[1].w[0] = v;
    w->lit.traversed[1].w[3] = v & 0xFFFFFF;
    w->lit.traversed[1].w[2] = g_AbmapPlayerLinkPalettes[b2->currentPlayer].accent;
    f = (eff_sin_t[((b2->frameCounter << 12) & 0xFFFF) >> 4] + 1.0f) * 48.0f + 64.0f;
    a = (int)(f - f * 0.2f);
    b = (int)(f - f * 0.0f);
    w->lit.pulse.w[0] = w->lit.pulse.w[1] = a | (a << 8) | (a << 16) | 0x80000000;
    w->lit.pulse.w[2] = w->lit.pulse.w[3] = b | (b << 8) | (b << 16) | 0x80000000;
    for (; n-- != 0; ent++) {
        if (flag[ent->cellA] | flag[ent->cellB]) {
            if (ent->traversedMask & mask) {
                if (ent == lpamng->animatingLink) {
                    w->lit.primitive = GS_PRIM_LINE | GS_PRIM_BLEND;
                    {
                        int x = w->lit.unvisited[0].w[0];
                        int y = w->lit.traversed[0].w[0];

                        BLEND_LINK_COLOR(x, y);
                        w->lit.colors[1] = w->lit.colors[0] = x;
                    }
                    {
                        int x = w->lit.unvisited[0].w[2];
                        int y = w->lit.traversed[0].w[2];

                        BLEND_LINK_COLOR(x, y);
                        w->lit.colors[3] = w->lit.colors[2] = x;
                    }
                    {
                        int x = w->lit.traversed[1].w[3];
                        int y = w->lit.traversed[1].w[0];

                        BLEND_LINK_COLOR(x, y);
                        w->lit.colors[5] = w->lit.colors[4] = x;
                    }
                    {
                        int x = w->lit.unvisited[1].w[0];
                        int y = w->lit.traversed[1].w[2];

                        BLEND_LINK_COLOR(x, y);
                        w->lit.colors[6] = x;
                    }
                    AbmapDrawLinkStrip(&w->lit, ent->samples, ent->sampleCount);
                    w->lit.primitive = GS_PRIM_LINE;
                } else {
                    w->packed.colors[0].q = w->lit.traversed[0].q;
                    w->packed.colors[1].q = w->lit.traversed[1].q;
                    AbmapDrawLinkStrip(&w->lit, ent->samples, ent->sampleCount);
                }
            } else {
                w->packed.colors[0].q = w->lit.unvisited[0].q;
                w->packed.colors[1].q = w->lit.unvisited[1].q;
                AbmapDrawLink(&w->plain, ent->samples, ent->sampleCount);
            }
        }
    }
    abmap_free_draw_work();
}
#undef BLEND_LINK_COLOR

/* A cell is visible if any of its four projected corners is on screen. */
void AbmapProjectGrid(void)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    u8 clip[(ABM_GRID_ROWS + 1) * ABM_GRID_STRIDE];
    AbmGridVtx *dst;
    u8 *clip0;
    u8 *out;
    float *v1p;
    float z0;
    int y;
    int x;
    u8 *cp;

    v0[2] = 0.0f;
    v0[3] = 1.0f;
    z0 = v0[2];
    dst = lpamng->gridVertices;
    cp = clip;
    clip0 = cp;
    v1p = v1;
    for (v0[1] = ABM_GRID_TOP; v0[1] <= 2080.0f; v0[1] += ABM_CELL_SIZE) {
        for (v0[0] = ABM_GRID_LEFT; v0[0] <= -ABM_GRID_LEFT; v0[0] += ABM_CELL_SIZE) {
            u8 *mtx = lpamng->gridToScreen;
            VU0_ABM_APPLY_POINT_SRC_FIRST(v1p, mtx, v0);
            if (v1[3] > z0) {
                u32 flag;
                float q;
                u64 c;

                VU0_ABM_PERSP_DIV_Q(v1p, v1[3], q);
                VU0_ABM_ON_SCREEN(flag, v1p, c);
                *cp++ = flag & ABM_CLIP_XY;
                VU0_ABM_FTOI4XY(dst, v1p);
                dst->q = q;
            } else {
                *cp++ = 0xFF;
            }
            dst++;
        }
    }
    out = lpamng->visibleCells;
    cp = clip0;
    for (y = 0; y < ABM_GRID_ROWS; y++) {
        u8 *p = cp;
        cp = p + ABM_GRID_STRIDE;
        for (x = 0; x < ABM_GRID_COLS; x++, out++, p++) {
            if (p[0] == 0 || p[1] == 0 || p[ABM_GRID_STRIDE] == 0 || p[ABM_GRID_STRIDE + 1] == 0) {
                *out = 1;
            } else {
                *out = 0;
            }
        }
    }
}

/* Draw one textured GS quad with four STQ/RGBAQ/XYZ2 vertices per visible cell. */
typedef struct { s64 tag[2]; AbmGsVtx v[4]; } AbmGsQuadPkt;
extern ShapeAnimation *g_AbmapGridTexTable[];

void AbmapDrawGridCells(void)
{
    int col[4] __attribute__((aligned(16)));
    u8 *flag;
    ShapeAnimation *tex;
    OpShapePacket *shape;
    AbmGridVtx *row, *v;
    AbmGridVtx *v1, *v2, *v3;
    AbmGsQuadPkt *p;
    int i, j;

    flag = lpamng->visibleCells;
    tex = g_AbmapGridTexTable[lpamng->backgroundIndex];
    shape = shapePacketAt(tex, tex->frames[0].offset);
    col[0] = col[1] = col[2] = col[3] = 0x40;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(ABM_ZBUF(0), GS_REG_ZBUF_1);
    abmap_send_gs_reg(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3), GS_REG_TEST_1);
    abmap_send_gs_reg(ABM_ALPHA_BLEND, GS_REG_ALPHA_1);
    abmap_send_gs_reg(shape->tex0.value, GS_REG_TEX0_1);
    row = lpamng->gridVertices;
    for (i = 0; i < ABM_GRID_ROWS; i++, row += ABM_GRID_STRIDE) {
        v = row;
        for (j = 0; j < ABM_GRID_COLS; j++, v++) {
            if (*flag++ != 0) {
                v1 = v + 1;
                v2 = v + ABM_GRID_STRIDE;
                v3 = v + ABM_GRID_STRIDE + 1;
                g_AbmapPacketBufIndex ^= 1;
                p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
                p->tag[0] = SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED, 0, 3);
                p->tag[1] = ABM_VERTEX_REGS;
                p->v[0].x = v->x;
                p->v[0].y = v->y;
                p->v[0].z = 0x2100;
                p->v[0].f = 0x8000;
                p->v[1].x = v1->x;
                p->v[1].y = v1->y;
                p->v[1].z = 0x2100;
                p->v[1].f = 0;
                p->v[2].x = v2->x;
                p->v[2].y = v2->y;
                p->v[2].z = 0x2100;
                p->v[2].f = 0;
                p->v[3].x = v3->x;
                p->v[3].y = v3->y;
                p->v[3].z = 0x2100;
                p->v[3].f = 0;
                p->v[0].s = p->v[0].t = 0.0f;
                p->v[0].q = v->q;
                p->v[0].w = 0.0f;
                p->v[1].t = 0.0f;
                p->v[1].s = p->v[1].q = v1->q;
                p->v[1].w = 0.0f;
                p->v[2].s = 0.0f;
                p->v[2].t = p->v[2].q = v2->q;
                p->v[2].w = 0.0f;
                p->v[3].s = p->v[3].t = p->v[3].q = v3->q;
                p->v[3].w = 0.0f;
                p->v[0].rgba = p->v[1].rgba = p->v[2].rgba = p->v[3].rgba = ABM_QUAD(col);
                abmap_SendGif(p, 13);
            }
        }
    }
    abmap_free_gif_buffers();
}


/* Scrolling overlay on the 20x17 background grid: two textured GS quads per visible cell (STQ scaled by the vertex q on VU0). */
typedef struct { AbmGsQuadPkt a, b; } AbmGsQuad2Pkt;
extern ShapeAnimation g_AbmapGridShapeData;

void AbmapDrawGridMarks(void)
{
    int col[4] __attribute__((aligned(16)));
    float st[8][4] __attribute__((aligned(16)));
    u8 *flag;
    OpShapePacket *shape;
    float a, b, c;
    AbmGridVtx *row, *v;
    AbmGridVtx *v1, *v2, *v3;
    AbmGsQuad2Pkt *p;
    int i, j;

    flag = lpamng->visibleCells;
    {
        ShapeAnimation *base = &g_AbmapGridShapeData;
        shape = shapePacketAt(base, base->frames[0].offset);
    }
    col[0] = col[1] = col[2] = col[3] = 0x40;
    a = (float)(lpamng->frameCounter & 0x1FF) * (1.0f / 256.0f) - 1.0f;
    st[0][0] = a;
    st[0][1] = a;
    st[1][0] = a + 2.0f;
    st[1][1] = a;
    st[2][0] = a;
    st[2][1] = a + 2.0f;
    st[3][0] = a + 2.0f;
    st[3][1] = a + 2.0f;
    st[0][2] = st[1][2] = st[2][2] = st[3][2] = 1.0f;
    st[0][3] = st[1][3] = st[2][3] = st[3][3] = 0.0f;
    b = 1.0f - a;
    c = b + 0.5f;
    st[4][0] = b;
    st[4][1] = c;
    st[5][0] = b + 2.0f;
    st[5][1] = c;
    st[6][0] = b;
    st[6][1] = c + 2.0f;
    st[7][0] = b + 2.0f;
    st[7][1] = c + 2.0f;
    st[4][2] = st[5][2] = st[6][2] = st[7][2] = 1.0f;
    st[4][3] = st[5][3] = st[6][3] = st[7][3] = 0.0f;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(ABM_ZBUF(1), GS_REG_ZBUF_1);
    abmap_send_gs_reg(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3), GS_REG_TEST_1);
    abmap_send_gs_reg(SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), GS_REG_ALPHA_1);
    abmap_send_gs_reg(shape->tex0.value, GS_REG_TEX0_1);
    row = lpamng->gridVertices;
    for (i = 0; i < ABM_GRID_ROWS; i++, row += ABM_GRID_STRIDE) {
        v = row;
        for (j = 0; j < ABM_GRID_COLS; j++, v++) {
            if (*flag++ != 0) {
                v1 = v + 1;
                v2 = v + ABM_GRID_STRIDE;
                v3 = v + ABM_GRID_STRIDE + 1;
                g_AbmapPacketBufIndex ^= 1;
                p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
                p->a.tag[0] = SCE_GIF_SET_TAG(4, 0, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 3);
                p->a.tag[1] = ABM_VERTEX_REGS;
                p->a.v[0].x = p->b.v[0].x = v->x;
                p->a.v[0].y = p->b.v[0].y = v->y;
                p->a.v[0].z = p->b.v[0].z = 0x2000;
                p->a.v[0].f = p->b.v[0].f = 0;
                p->b.tag[0] = SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 3);
                p->b.tag[1] = ABM_VERTEX_REGS;
                p->a.v[1].x = p->b.v[1].x = v1->x;
                p->a.v[1].y = p->b.v[1].y = v1->y;
                p->a.v[1].z = p->b.v[1].z = 0x2000;
                p->a.v[1].f = p->b.v[1].f = 0;
                p->a.v[2].x = p->b.v[2].x = v2->x;
                p->a.v[2].y = p->b.v[2].y = v2->y;
                p->a.v[2].z = p->b.v[2].z = 0x2000;
                p->a.v[2].f = p->b.v[2].f = 0;
                p->a.v[3].x = p->b.v[3].x = v3->x;
                p->a.v[3].y = p->b.v[3].y = v3->y;
                p->a.v[3].z = p->b.v[3].z = 0x2000;
                p->a.v[3].f = p->b.v[3].f = 0;
                VU0_ABM_SCALE_ST(&p->a.v[0], st[0], v->q);
                VU0_ABM_SCALE_ST(&p->a.v[1], st[1], v1->q);
                VU0_ABM_SCALE_ST(&p->a.v[2], st[2], v2->q);
                VU0_ABM_SCALE_ST(&p->a.v[3], st[3], v3->q);
                VU0_ABM_SCALE_ST(&p->b.v[0], st[4], v->q);
                VU0_ABM_SCALE_ST(&p->b.v[1], st[5], v1->q);
                VU0_ABM_SCALE_ST(&p->b.v[2], st[6], v2->q);
                VU0_ABM_SCALE_ST(&p->b.v[3], st[7], v3->q);
                p->a.v[0].rgba = p->a.v[1].rgba = p->a.v[2].rgba = p->a.v[3].rgba =
                    p->b.v[0].rgba = p->b.v[1].rgba = p->b.v[2].rgba = p->b.v[3].rgba = ABM_QUAD(col);
                abmap_SendGif(p, 26);
            }
        }
    }
    abmap_free_gif_buffers();
}

void AbmapDrawBoard(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    OpMdDrawReq param;
    float *view;
    uptr modelWork;
#if !defined(FFX_ABM_FOUR_LINKS) || defined(FFX_TARGET_JP)
    AbmWork **manager = &lpamng;
#endif
#ifndef FFX_TARGET_JP
    SaveMenu *menu = MsGetSaveMenu();
#endif

    param.flags = 0x34;
#ifdef FFX_ABM_FOUR_LINKS
#ifdef FFX_TARGET_JP
    param.color.packed = 0x40808080;
#else
    if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) != ABM_GRID_TYPE_2) {
        param.color.packed = 0x40808080;
    } else {
#ifdef FFX_ABM_FIXED_TAGS
        param.color.packed = 0x50808080;
#else
        param.color.packed = 0x28808080;
#endif
    }
#endif
    param.alphaBlend = 0x44;
    modelWork = TO_BUF_CMD_REC_ADDR;
    view = viewMatrix;
#else
    modelWork = TO_BUF_CMD_REC_ADDR;
    view = viewMatrix;
    param.color.packed = 0x40808080;
#endif
    param.workBuffer = (void *)modelWork;
    param.secondMatrix = placementMatrix;
    param.specular = 0;
    param.unused0A = 0;
    param.geometry.normals = 0;
    param.geometry.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.drawParams = 0;
    param.matrix = view;
    param.lightPositions = 0;
    param.lightColors = 0;
    param.localMatrix = modelMatrix;
    MMI_ZERO_MAT4(placementMatrix);
    placementMatrix[14] = 16640.0f;
    placementMatrix[15] = 1.0f;
    sceVu0UnitMatrix(modelMatrix);
#if defined(FFX_ABM_FOUR_LINKS) && !defined(FFX_TARGET_JP)
    sceVu0MulMatrix(view, lpamng->gridToScreen, modelMatrix);
#else
    sceVu0MulMatrix(view, (*manager)->gridToScreen, modelMatrix);
#endif
#ifdef FFX_ABM_FOUR_LINKS
    op1_md_draw((OmdH *)g_AbmapMapBoardModel, &param);
#else
    if (((menu->options.flags >> SAVE_OPTION_SPHERE_GRID) & SAVE_OPTION_SPHERE_GRID_MASK) != ABM_GRID_TYPE_2) {
        param.alphaBlend = 0x44;
        op1_md_draw((OmdH *)g_AbmapMapBoardModel, &param);
    } else {
        param.alphaBlend = 0x48;
        op1_md_draw((OmdH *)g_AbmapMapBoardModelAlt, &param);
    }
#endif
}

typedef struct { int x, y, pad, valid; } AbmLabelPos;
typedef struct { s64 tag[2]; int v[8][4]; } AbmLabelLinePkt;
extern u32 g_AbmapChrRingColorTable[];
extern u8 g_AbmapChrRingModel[];
#define QUAD(A0, A1, R0, R1) \
    p->v[3][0] = (A0); \
    p->v[3][1] = y0; \
    p->v[5][0] = (R0); \
    p->v[5][1] = (A1); \
    p->v[7][0] = (R1); \
    p->v[7][1] = (A1); \

void abmap_draw_chr_rings_and_labels(void)
{
    AbmLabelPos pos[ABM_POINT_COUNT];
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    OpMdDrawReq param;
#ifdef FFX_ABM_FIXED_TAGS
    float tagMatrix[16] __attribute__((aligned(16)));
    float tagPlacement[16] __attribute__((aligned(16)));
    ShapeDrawWork tag;
#else
    u8 pad[0x80]; /* Keep the two matrix slots used for labels in earlier builds. */
#endif
    AbmPlainStrip *w;
    AbmGridPoint *e;
    AbmLabelPos *pp;
    int currentNode;
#ifdef FFX_TARGET_JP
    float *tagView, *tagPosition, *vp;
#elif defined(FFX_ABM_FIXED_TAGS)
    float *tagPosition, *vp, *tagView;
#else
    float *vp;
#endif
    u32 *tblp;
    u32 ang;
    u32 ang0;
    int i, n;
    int cursor;
    float z4;
    int alpha;

    w = &abmap_alloc_draw_work(0xC1, 0x7000)->plain;
    ang0 = (u16)(lpamng->frameCounter << 11);
    e = lpamng->points;
    currentNode = lpamng->points[lpamng->currentPlayer].nodeIndex;
    param.specular = 0;
    param.alphaBlend = 0x48;
    param.unused0A = 0;
    param.geometry.normals = 0;
    param.geometry.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.workBuffer = (void *)TO_BUF_CMD_REC_ADDR;
    param.drawParams = 0;
    param.matrix = viewMatrix;
    param.secondMatrix = placementMatrix;
    param.localMatrix = 0;
    param.lightPositions = 0;
    param.lightColors = 0;
#ifdef FFX_ABM_FIXED_TAGS
    MMI_ZERO_32(placementMatrix);
#else
    MMI_SQ_ZERO(0x0, placementMatrix);
    MMI_SQ_ZERO(0x10, placementMatrix);
#endif
    MMI_SQ_ZERO(0x20, placementMatrix);
    MMI_SQ_ZERO(0x30, placementMatrix);
    placementMatrix[14] = 28672.0f;
    placementMatrix[15] = 1.0f;
    MMI_ZERO_MAT4(modelMatrix);
    modelMatrix[14] = 0.0f;
    modelMatrix[15] = 1.0f;
    vp = w->projected[0];
#ifdef FFX_ABM_FIXED_TAGS
    tagView = tagMatrix;
    tagPosition = tagPlacement;
#endif
    param.flags = 0x24;
    ang = ang0;
    tblp = g_AbmapChrRingColorTable;
    cursor = ABM_CURSOR; /* Comparing to the constant directly changes register allocation. */
    for (n = 0; n < ABM_POINT_COUNT; n++, e++, ang += 0x2000, tblp++) {
        if (e->radius > 0.0f) {
            u8 *mat;
            float s;
            int a;
            float f;

            if (currentNode == e->nodeIndex) {
                if (n != lpamng->currentPlayer && n != cursor) {
                    continue;
                }
            }
            param.color.packed = *tblp;
            a = (int)((eff_sin_t[(ang >> 4) & 0xFFF] + 1.0f) * 16.0f) + 0x60;
            param.color.channel[3] = a;
            f = lpamng->labelLevel;
            if (f < 1.0f) {
                param.color.channel[3] = (int)((float)(a & 0xFF) * f);
            }
            s = e->radius * 0.00125f;
            mat = lpamng->gridToScreen;
            *(u64 *)&modelMatrix[12] = *(u64 *)&e->x; /* DEBT(CAST): Copy the two position floats in one 64-bit transfer. */
            modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
#ifdef FFX_ABM_FIXED_TAGS
            VU0_ABM_MUL_MATRIX_PAIRED_XY(viewMatrix, mat, modelMatrix);
#else
            VU0_ABM_MUL_MATRIX_SPLIT(viewMatrix, mat, modelMatrix);
#endif
            op1_md_draw((OmdH *)g_AbmapChrRingModel, &param);
        }
    }
    abmap_send_gs_reg(0x3F80000080FFFFFF, GS_REG_RGBAQ);
    {

        float *v2;

        pp = pos;
        v2 = vp;
        e = lpamng->points;
        for (n = BTL_MAIN_PARTY; n != 0; pp++, e++, n--) {
            u8 *mat = lpamng->gridToScreen;
            float *v = e->labelPos;
            float f;

            VU0_ABM_APPLY_POINT(v2, mat, v);
            f = e->radius;
            pp->valid = 0;
            if (f > 0.0f) {
                if (w->projected[0][3] > 0.0f) {
                    u32 cflag;
                    u64 c;

                    VU0_ABM_PERSP_DIV_TO(v2, v2, w->projected[0][3]);
                    VU0_ABM_ON_SCREEN(cflag, v2, c);
                    if ((cflag & ABM_CLIP_XY) == 0) {
                        VU0_ABM_FTOI4XY(w->previous, v2);
                        pp->x = (w->previous[0].x + e->labelOffsetX16) >> 4;
                        pp->y = (w->previous[0].y + e->labelOffsetY16) >> 4;
                        pp->valid = 1;
                    }
                }
            }
        }
    }
#ifdef FFX_ABM_FIXED_TAGS
    __builtin_memset(&tag.draw.params, 0, sizeof(ShapeParams));
    tag.draw.field18 = 0;
    tag.draw.matrix = tagView;
    tag.draw.secondMatrix = tagPosition;
    MMI_ZERO_MAT4(tagPlacement);
    tagPlacement[14] = 28672.0f;
    tagPlacement[15] = 1.0f;
    tag.draw.flags = 0x14;
    tag.draw.color = 0x80808080;
    if (lpamng->labelLevel < 1.0f) {
        SHAPE_RGBA(tag.draw)[3] = (int)(lpamng->labelLevel * 128.0f);
    }
    e = lpamng->points;
    n = BTL_MAIN_PARTY;
    pp = pos;
    for (; n != 0; pp++, e++, n--) {
        if (e->radius > 0.0f && pp->valid != 0) {
            VU0_UNIT_MATRIX_VF4(tagMatrix);
            tagMatrix[12] = pp->x;
            tagMatrix[13] = pp->y;
            op_shape_draw(e->labelShape, &tag.draw);
        }
    }
#else
    alpha = (int)(lpamng->labelLevel * 128.0f) & 0xFF;
    e = lpamng->points;
    pp = pos;
    n = BTL_MAIN_PARTY;
    i = 0;
    abmap_send_gs_reg(ABM_ALPHA_BLEND, GS_REG_ALPHA_1);
    for (; n != 0; pp++, e++, i++, n--) {
        if (e->radius > 0.0f && pp->valid != 0) {
            AbmLabelLinePkt *p;
            int x, y, x0, y0, dx, dw, dh;
            u8 *q;
            int qwc;

            p = g_AbmapGifPackets[g_AbmapPacketBufIndex ^= 1];
            p->tag[0] = SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 2);
            p->tag[1] = GIF_REGS2(GIF_REG_RGBAQ, GIF_REG_XYZ2);
            q = (u8 *)p->v[1];
            VU0_ABM_FTOI4XY(q, vp);
            x = p->v[1][0];
            y = p->v[1][1];
            p->v[3][0] = x + e->labelOffsetX16;
            p->v[3][1] = y + e->labelOffsetY16;
            p->v[5][0] = x;
            p->v[5][1] = y + 0x10;
            p->v[7][0] = x + e->labelOffsetX16;
            p->v[7][1] = y + e->labelOffsetY16 + 0x10;
            p->v[1][2] = p->v[3][2] = p->v[5][2] = p->v[7][2] = 0x7000;
            p->v[1][3] = p->v[3][3] = p->v[5][3] = p->v[7][3] = 0;
            p->v[0][3] = p->v[2][3] = p->v[4][3] = p->v[6][3] = alpha;
            if (i == lpamng->currentPlayer) {
                p->v[0][0] = p->v[4][0] = 0xA0;
                p->v[0][1] = p->v[4][1] = 0x50;
                p->v[0][2] = p->v[4][2] = 0;
                p->v[2][0] = p->v[6][0] = 0x28;
                p->v[2][1] = p->v[6][1] = 0x14;
                p->v[2][2] = p->v[6][2] = 0;
            } else {
                p->v[0][0] = p->v[4][0] = 0x28;
                p->v[0][1] = p->v[4][1] = 0;
                p->v[0][2] = p->v[4][2] = 0xA0;
                p->v[2][0] = p->v[6][0] = 0x14;
                p->v[2][1] = p->v[6][1] = 0;
                p->v[2][2] = p->v[6][2] = 0x28;
            }
            x0 = pp->x << 4;
            dx = (e->nameWidth + e->labelPadding) << 4;
            dw = e->halfLabelHeight << 4;
            dh = e->labelHeight << 4;
            p->v[1][0] = x0;
            y0 = pp->y << 4;
            p->v[1][1] = y0;
            switch (e->placement & ABM_TAG_SIDE_MASK) {
            case ABM_TAG_UPPER_RIGHT:
                QUAD(x0 + dx, y0 - dh, x0 + dw, x0 + dx + dw);
                break;
            case ABM_TAG_UPPER_LEFT:
                QUAD(x0 - dx, y0 - dh, x0 - dw, x0 - dx - dw);
                break;
            case ABM_TAG_LOWER_LEFT:
                QUAD(x0 - dx, y0 + dh, x0 - dw, x0 - dx - dw);
                break;
            case ABM_TAG_LOWER_RIGHT:
                QUAD(x0 + dx, y0 + dh, x0 + dw, x0 + dx + dw);
                break;
            }
            qwc = 9;
            while (GIF_CHCR & ABM_DMA_START) {
            }
            {
                volatile u32 *madr = &DMA_GIF_MADR; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
                DMA_STATUS = DMA_GIF_COMPLETE;
                *madr = DMA_SCRATCHPAD_ADDR(p);
            }
            DMA_GIF_QWC = qwc;
            GIF_CHCR = ABM_DMA_START;
        }
    }
#endif
    e = lpamng->points;
    z4 = 0.0f;
    n = BTL_MAIN_PARTY;
    pp = pos;
    for (; n != 0; pp++, e++, n--) {
        if (e->radius > z4 && pp->valid != 0) {
#ifdef FFX_TARGET_JP
            abmap_draw_mes_font1612_wot(e->name, pp->x + e->textOffsetX - ABM_SCREEN_X, pp->y + e->textOffsetY - ABM_SCREEN_Y);
#else
#ifdef FFX_ABM_FIXED_TAGS
            if (FFXGetLang() == 0) {
#else
            if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
#endif
                abmap_draw_mes_font1612_wot(e->name, pp->x + e->textOffsetX - ABM_SCREEN_X, pp->y + e->textOffsetY - ABM_SCREEN_Y);
            } else {
                abmap_draw_mes_font_wot(e->name, pp->x + e->textOffsetX - ABM_SCREEN_X, pp->y + e->textOffsetY - ABM_SCREEN_Y);
            }
#endif
        }
    }
    abmap_free_draw_work();
}

#undef QUAD


extern u64 g_GsEnvScissorEntry;
extern u8 g_AbmapChrPanelShapePrimary[];
extern u8 g_AbmapChrPanelShapeSecondary[];
void abmap_draw_window_bg(int x0, int y0, int x1, int y1);
void abmap_draw_shape(void *data, float x, float y, float z);
void abmap_draw_value_right(int val, int x, int y, int z);

void AbmapDrawChrFace(int x, int y)
{
    u8 mode;
    int off;
    u8 *p;

    abmap_packet_add_gs_reg(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0), GS_REG_ALPHA_1);
    mode = lpamng->portraitSlideMode;
    if (mode == ABM_PORTRAIT_PREVIOUS) {
        off = (lpamng->portraitSlideStep * 0x5B) / 4 - 0x50;
    anim:
        if (++lpamng->portraitSlideStep >= 5) {
            lpamng->portraitSlideMode = ABM_PORTRAIT_IDLE;
        } else {
            int x0 = (x >= 0) ? x : 0;
            int x1 = (x + 0x5C < 0x200) ? (x + 0x5C) : 0x1FF;
            u64 sc = SCE_GS_SET_SCISSOR(x0, x1, y, y + 0x61);

            abmap_packet_add_gs_reg(sc, GS_REG_SCISSOR_1);
            p = g_pppPacketPtr;
            g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->previousPlayer, x, y, 0x80, 0x80, 0x80, lpamng->textAlpha);
            op_packet_add_ot_after_ppp((OpChain10 *)p, (g_pppPacketPtr - p) >> 4, 1, 0);
            p = g_pppPacketPtr;
            g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->currentPlayer, x + off, y, 0x80, 0x80, 0x80, lpamng->textAlpha);
            op_packet_add_ot_after_ppp((OpChain10 *)p, (g_pppPacketPtr - p) >> 4, 1, 0);
            abmap_packet_add_gs_reg(g_GsEnvScissorEntry, GS_REG_SCISSOR_1);
            return;
        }
    } else if (mode == ABM_PORTRAIT_NEXT) {
        off = -(lpamng->portraitSlideStep * 0x5B) / 4 + 0x50;
        goto anim; /* Combining the two modes removes a branch and its delay slot. */
    }
    p = g_pppPacketPtr;
    g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->currentPlayer, x, y, 0x80, 0x80, 0x80, lpamng->textAlpha);
    op_packet_add_ot_after_ppp((OpChain10 *)p, (g_pppPacketPtr - p) >> 4, 1, 0);
}

static __inline__ u8 *abmap_panel_chr_name(int player)
{
#ifdef FFX_ABM_FIXED_TAGS
    return (u8 *)MsGetSaveChrName(player);
#else
    return TOGetSaveChrName(player);
#endif
}

void AbmapDrawChrPanel(void)
{
#ifndef FFX_ABM_FOUR_LINKS
    int w;
    int h;
#endif
    int pos;

    if (lpamng->windowSliding != 0) {
        if (lpamng->windowSide == ABM_WINDOWS_LEFT) {
            pos = lpamng->windowSlideStep * 0x28 + 0x20;
        } else {
            pos = (3 - lpamng->windowSlideStep) * 0x28 + 0x20;
        }
        if (++lpamng->windowSlideStep >= 4) {
            AbmWork *p = lpamng;
            p->windowSliding = 0;
            p->windowSlideStep = 0;
        }
    } else {
        pos = (lpamng->windowSide != ABM_WINDOWS_LEFT) ? 0 : 0xA0;
    }
    if (pos > 0) {
        u8 *name;
        int x = pos - 2;
        int x2 = pos - 0xD;

        abmap_draw_window_bg(0, 0x33, x2, 0x58);
        abmap_draw_window_bg(0, 0xBF, x2, 0xE3);
        abmap_draw_shape(g_AbmapChrPanelShapePrimary, (float)x, 151.0f, 29440.0f);
        AbmapDrawChrFace(pos - 0x82, 0x5A);
        name = abmap_panel_chr_name(lpamng->currentPlayer);
#ifdef FFX_ABM_FOUR_LINKS
        abmap_draw_mes_font_default(name, pos - 0x7B, 0x3B);
#else
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 + 0x50;
            abmap_draw_mes_font_default(name, x - hw, 0x3B);
        }
#endif
        abmap_draw_value_right(MsGetSaveSP(lpamng->currentPlayer) - lpamng->moveCost, pos - 0x16, 0xC6, 0);
    }
    if (pos < 0xA0) {
        u8 *name;
        int x = pos + 0x169;
        int x2 = pos + 0x174;

        abmap_draw_window_bg(x2, 0x33, 0x200, 0x58);
        abmap_draw_window_bg(x2, 0xBF, 0x200, 0xE3);
        abmap_draw_shape(g_AbmapChrPanelShapeSecondary, (float)x, 151.0f, 29440.0f);
        AbmapDrawChrFace(pos + 0x18E, 0x5A);
        name = abmap_panel_chr_name(lpamng->currentPlayer);
#ifdef FFX_ABM_FOUR_LINKS
        abmap_draw_mes_font_default(name, pos + 0x187, 0x3B);
#else
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 - 0x52;
            abmap_draw_mes_font_default(name, x - hw, 0x3B);
        }
#endif
        abmap_draw_value_right(MsGetSaveSP(lpamng->currentPlayer) - lpamng->moveCost, pos + 0x1E9, 0xC6, 0);
    }
}

void abmap_send_gs_env(void)
{
    g_AbmapGsEnvPacket = g_GsEnvInitPacket;
    op_packet_add_wot(&g_AbmapGsEnvPacket.dma, 11, 1, 0);
}

typedef struct {
    u_long128 dmatag;
    u64 giftag;
    u64 regs;
    u64 zbuf_data;
    u64 zbuf_reg;
    u64 test_data;
    u64 test_reg;
} AbmGsZbufPkt;

extern AbmGsZbufPkt g_AbmapGsZbufPacket;

void abmap_send_zbuf_packet(void)
{
    AbmGsZbufPkt *p = &g_AbmapGsZbufPacket;

    p->dmatag = DMA_TAG_END(3);
    p->giftag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    p->regs = GIF_REGS2(GIF_REG_AD, GIF_REG_AD);
    p->zbuf_data = ABM_ZBUF(1);
    p->zbuf_reg = GS_REG_ZBUF_1;
    p->test_data = 0;
    p->test_reg = GS_REG_TEST_1;
    op_packet_add_wot((OpChain10 *)p, 4, 1, 0);
}

void abmap_push_gs_env(void)
{
    GsEnvPacket *p = (GsEnvPacket *)g_pppPacketPtr;

    g_pppPacketPtr += sizeof(GsEnvPacket);
    *p = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(&p->dma, 11, 1, 0);
}

void abmap_push_zbuf_packet(void)
{
    AbmGsZbufPkt *p = (AbmGsZbufPkt *)g_pppPacketPtr;

    g_pppPacketPtr += sizeof(AbmGsZbufPkt);
    p->dmatag = DMA_TAG_END(3);
    p->giftag = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    p->regs = GIF_REGS2(GIF_REG_AD, GIF_REG_AD);
    p->zbuf_data = ABM_ZBUF(1);
    p->zbuf_reg = GS_REG_ZBUF_1;
    p->test_data = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    p->test_reg = GS_REG_TEST_1;
    op_packet_add_ot_after_ppp((OpChain10 *)p, 4, 1, 0);
}

/* Fade the entire 512 by 416 grid view with a translucent black sprite. */
void AbmapDrawGridTexture(int alpha, int depth)
{
    s64 *p;
    int *w;
    int qwc;

    abmap_alloc_gif_buffers();
    g_AbmapPacketBufIndex ^= 1;
    p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
    w = (int *)p;
    p[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_BLEND, 0, 6);
    p[1] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD, GIF_REG_AD)
           | (GIF_REGS2(GIF_REG_XYZ2, GIF_REG_XYZ2) << 16);
    p[2] = ABM_ZBUF(0);
    p[3] = GS_REG_ZBUF_1;
    p[4] = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
    p[5] = GS_REG_TEST_1;
    p[6] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    p[7] = GS_REG_ALPHA_1;
    p[8] = (s64)alpha << 24;
    p[9] = GS_REG_RGBAQ;
    w[20] = ABM_X16;
    w[21] = ABM_Y16;
    w[24] = ABM_X16 + (512 << 4);
    w[25] = ABM_Y16 + (416 << 4);
    w[26] = w[22] = depth;
    w[23] = 0;
    w[27] = 0;
    qwc = 7;
    while (GIF_CHCR & ABM_DMA_START) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
    DMA_GIF_QWC = qwc;
    GIF_CHCR = ABM_DMA_START;
    abmap_free_gif_buffers();
}

void abmap_draw_fade_overlay(void) {
    float f = lpamng->fadeInLevel;

    if (f != 1.0f) {
        AbmapDrawGridTexture((int)((1.0f - f) * 128.0f), 0x4300);
    }
}

void eiAbmDrawImmediate(void)
{
    g_pppPacketPtr = (u8 *)(TO_BUF_CMD_REC_ADDR + ABM_PACKET_OFFSET);
    abmap_send_gs_env();
    abmap_send_zbuf_packet();
    AbmapProjectGrid();
    AbmapDrawGridCells();
    op_oef2_tex_clut_cue_multi(g_AbmapOef, 0, 1, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    AbmapDrawMap();
    op_oef2_tex_clut_cue_multi(g_AbmapOef, 2, 2, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    AbmapDrawNodesEamap();
    AbmapDrawBoard();
    AbmapDrawLinks();
    AbmapDrawGridMarks();
    AbmapDrawNodeHalos();
    abmap_draw_cursor_ring();
    abmap_draw_fade_overlay();
    AbmapDrawChrPanel();
    abmap_draw_chr_rings_and_labels();
    if (g_AbmapMenuState->activeSlot < 0) {
        abmap_call_active_draw();
    }
    AbmapDrawPanels();
}

#ifndef FFX_PARTIAL_EE
/* The textures themselves remain in the disc split. */
extern ShapeAnimation g_AbmapMapTex0, g_AbmapMapTex1, g_AbmapMapTex2, g_AbmapMapTex3;
extern ShapeAnimation g_AbmapMapTex4, g_AbmapMapTex5, g_AbmapMapTex6, g_AbmapMapTex7, g_AbmapGridTex0;
ShapeAnimation *g_AbmapMapTexTable[8] PAL_DATA("map_textures") = {
    &g_AbmapMapTex0, &g_AbmapMapTex1, &g_AbmapMapTex2, &g_AbmapMapTex3,
    &g_AbmapMapTex4, &g_AbmapMapTex5, &g_AbmapMapTex6, &g_AbmapMapTex7
};
ShapeAnimation *g_AbmapGridTexTable[1] PAL_DATA("grid_textures") = { &g_AbmapGridTex0 };
#endif

#ifndef FFX_PARTIAL_EE
/* Draw parameters indexed by the current party member. The final word
 * in each AbmLinkPalette is unused. */
AbmLinkPalette g_AbmapPlayerLinkPalettes[7] PAL_DATA("link_colors") = {
    { 0x80664C19, 0x80806020, 0x80403010, 0x8033260C },
    { 0x80664C4C, 0x80806060, 0x80403030, 0x80332626 },
    { 0x80001966, 0x80002080, 0x80001040, 0x80000C33 },
    { 0x80661919, 0x80802020, 0x80401010, 0x80330C0C },
    { 0x80194C66, 0x80206080, 0x80103040, 0x800C2633 },
    { 0x8066194C, 0x80802060, 0x80401030, 0x80330C26 },
    { 0x80196619, 0x80208020, 0x80104010, 0x800C330C }
};
#endif

#ifndef FFX_PARTIAL_EE
/* The marker and cursor draw requests carry one packed color per player.
 * The eighth ring in abmap_draw_chr_rings_and_labels is the cursor. */
#define ABM_RGBA(r, g, b, a) ((r) | ((g) << 8) | ((b) << 16) | ((u32)(a) << 24))
u32 g_AbmapPlayerCursorRingColors[7] PAL_DATA("cursor_colors") = {
    ABM_RGBA(0x50, 0x70, 0x80, 0x40), ABM_RGBA(0x70, 0x70, 0x80, 0x40),
    ABM_RGBA(0x80, 0x50, 0x40, 0x40), ABM_RGBA(0x50, 0x50, 0x80, 0x40),
    ABM_RGBA(0x80, 0x70, 0x50, 0x40), ABM_RGBA(0x70, 0x50, 0x80, 0x40),
    ABM_RGBA(0x50, 0x80, 0x50, 0x40)
};
u32 g_AbmapNodeMarkerLitColors[7] PAL_DATA("marker_lit") = {
    ABM_RGBA(0x30, 0x90, 0xc0, 0x80), ABM_RGBA(0x90, 0x90, 0xc0, 0x80),
    ABM_RGBA(0xc0, 0x30, 0x00, 0x80), ABM_RGBA(0x30, 0x30, 0xc0, 0x80),
    ABM_RGBA(0xc0, 0x90, 0x30, 0x80), ABM_RGBA(0x90, 0x30, 0xc0, 0x80),
    ABM_RGBA(0x30, 0xc0, 0x30, 0x80)
};
u32 g_AbmapNodeMarkerUnlitColors[7] PAL_DATA("marker_unlit") = {
    ABM_RGBA(0x1e, 0x2b, 0x31, 0x80), ABM_RGBA(0x2b, 0x2b, 0x31, 0x80),
    ABM_RGBA(0x31, 0x1e, 0x18, 0x80), ABM_RGBA(0x1e, 0x1e, 0x31, 0x80),
    ABM_RGBA(0x31, 0x2b, 0x1e, 0x80), ABM_RGBA(0x2b, 0x1e, 0x31, 0x80),
    ABM_RGBA(0x1e, 0x31, 0x1e, 0x80)
};
u32 g_AbmapChrRingColorTable[8] PAL_DATA("chr_ring_colors") = {
    ABM_RGBA(0x30, 0x90, 0xc0, 0x60), ABM_RGBA(0x90, 0x90, 0xc0, 0x60),
    ABM_RGBA(0xc0, 0x30, 0x00, 0x60), ABM_RGBA(0x30, 0x30, 0xc0, 0x60),
    ABM_RGBA(0xc0, 0x90, 0x30, 0x60), ABM_RGBA(0x90, 0x30, 0xc0, 0x60),
    ABM_RGBA(0x30, 0xc0, 0x30, 0x60), ABM_RGBA(0xc0, 0xc0, 0xc0, 0x60)
};
#undef ABM_RGBA
#endif
