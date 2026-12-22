/* tu_283 0x25aeb0-0x260a70: low; unk_25AEB0 (config/tu_map.tsv) */
#define AbmapDrawScrollBar _hdr_AbmapDrawScrollBar
#include "common.h"
#include "ffx/menu_sound.h"
#include "ffx/dma_channel.h"
#include "ffx/oef2_range.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#undef AbmapDrawScrollBar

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
    w->bounds.width = cols << 4;
    if (wide) {
        w->bounds.x = x + 0x20;
        w->bounds.width = (cols << 4) + 0x20;
    }
    w->start.x = w->bounds.x;
    w->bounds.height = rows * 20;
    w->start.y = w->bounds.y;
    w->rows = rows;
    w->start.width = w->bounds.width;
    w->columns = cols;
    w->entryCount = 0;
    w->start.height = rows * 20;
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

void abmap_menu_show_window(int i) {
    AbmMenuWindow *w = g_AbmapMenuState->windows + i;

    w->visible = 1;
}

void abmap_menu_hide_window(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    chr->visible = 0;
}

AbmMenuEntry *abmap_menu_get_selected_entry(int slot)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    return &chr->entries[chr->selection];
}

AbmMenuWindow *abmap_menu_activate_window(int slot, AbmMenuReqFn fn)
{
    AbmMenuWindow *chr = &g_AbmapMenuState->windows[slot];

    chr->visible = 1;
    chr->showCursor = 1;
    chr->inputFlags = 3;
    g_AbmapMenuState->activeSlot = slot;
    g_AbmapMenuState->onChoice = fn;
    return chr;
}

AbmMenuEntry *addMenuPrim(int slot, AbmRowLabel label, int arg)
{
    AbmMenuWindow *w = &g_AbmapMenuState->windows[slot];
    AbmMenuEntry *e;

    if (w->entryCount >= ABM_MENU_CAPACITY) {
        func_002EF240(g_AbmapMenuPrimOverErrMsg, 64);
        func_002EA328(0);
    } else {
        e = &w->entries[w->entryCount++];
        if ((s16)w->rows * w->itemsPerRow < w->entryCount) {
            w->showScrollbar = 1;
        } else {
            w->showScrollbar = 0;
        }
        e->label = label;
        e->arg.word = arg;
        e->disabled = 0;
        return e;
    }
}

void abmap_menu_update_windows(void)
{
    AbmMenuWindow *chr = g_AbmapMenuState->windows;
    int n = ABM_MENU_COUNT;

    do {
        if (chr->update != 0) {
            chr->update(chr);
        }
        chr++;
    } while (--n != 0);
}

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
            if (pad & 1) {
                if (w->topRow > 0) {
                    PLAY_SE(0x80000001);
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
            } else if (pad & 2) {
                if (w->topRow < count - rows) {
                    PLAY_SE(0x80000001);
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
    if (pad & 0x1000) {
        if (w->selection > 0) {
            PLAY_SE(0x80000001);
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
    } else if (pad & 0x4000) {
        if (w->selection < w->entryCount - 1) {
            PLAY_SE(0x80000001);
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
    if (lpamng->input.pressed & 0x20) {
        AbmMenuEntry *sub = &w->entries[w->selection];
        if (sub->disabled == 0) {
            if (!(w->inputFlags & ABM_MENU_SILENT_CONFIRM)) {
                PLAY_SE(0x80000001);
            }
            w->visible = 0;
            g_AbmapMenuState->activeSlot = -1;
            g_AbmapMenuState->onChoice(w, sub, w->selection, 1);
        } else {
            PLAY_SE(0x80000003);
        }
    } else if (lpamng->input.pressed & 0x40) {
        if (w->inputFlags & (ABM_MENU_ALLOW_CANCEL | ABM_MENU_CANCEL_SELECT_SECOND)) {
            if (w->inputFlags & ABM_MENU_CANCEL_SELECT_SECOND) {
                PLAY_SE(0x80000001);
                w->selection = 1;
            } else {
                PLAY_SE(0x80000004);
                w->visible = 0;
                g_AbmapMenuState->activeSlot = -1;
                g_AbmapMenuState->onChoice(w, &w->entries[w->selection], w->selection, 0);
            }
        } else {
            PLAY_SE(0x80000003);
        }
    }
}

void AbmapDrawPadArrow(AbmMenuWindow *w, int top, int ofs)
{
    u8 *start = g_pppPacketPtr;
    u8 *end;

    ofs += 12;
    end = TOAdpShapeCursorId8Id9(start + 0x10, 0, w->bounds.x + ofs, w->bounds.y + (w->selection - top) * 20 + 8);
    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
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
            if (++col >= w->itemsPerRow) {
                col = 0;
                curX = baseX;
                curY += 20;
            }
        }
        break;
    }
    case ABM_SCROLL_ROW_UP: {
        int idx = top;
        AbmMenuEntry *sub = &w->entries[idx];
        u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
               | ((u64)w->bounds.y << 32) | ((u64)(w->bounds.y + w->bounds.height - 1) << 48);

        abmap_packet_add_gs_reg(sc, 0x40);
        curY += (w->scrollProgress >> 3) - 20;
        for (i = 0; i < (s16)w->rows + 1; i++, curY += 20, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
        }
        w->scrollProgress += 0x35;
        if (w->scrollProgress >= 0x8C) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_ROW_DOWN: {
        int idx = top - 1;
        AbmMenuEntry *sub = &w->entries[idx];
        u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
               | ((u64)w->bounds.y << 32) | ((u64)(w->bounds.y + w->bounds.height - 1) << 48);

        abmap_packet_add_gs_reg(sc, 0x40);
        curY -= (w->scrollProgress >> 3);
        for (i = 0; i < (s16)w->rows + 1; i++, curY += 20, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
        }
        w->scrollProgress += 0x35;
        if (w->scrollProgress >= 0x8C) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_PAGE_UP: {
        int idx = w->previousTopRow;
        AbmMenuEntry *sub = &w->entries[idx];
        int dy;

        if (++w->scrollProgress >= 8) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        dy = (w->scrollProgress * w->bounds.height) / 8;
        if (w->scrollMode != ABM_SCROLL_IDLE) {
            u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
                   | ((u64)(w->bounds.y + dy) << 32) | ((u64)(w->bounds.y + w->bounds.height - 1) << 48);

            abmap_packet_add_gs_reg(sc, 0x40);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->drawEntry(w, sub, idx, baseX, curY);
                curY += 20;
            }
        }
        {
            u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
                   | ((u64)w->bounds.y << 32) | ((u64)(w->bounds.y + w->bounds.height - 1) << 48);

            abmap_packet_add_gs_reg(sc, 0x40);
        }
        idx = top;
        sub = &w->entries[idx];
        curY = w->bounds.y + dy - w->bounds.height;
        for (i = 0; i < total; i++, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
            curY += 20;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    case ABM_SCROLL_PAGE_DOWN: {
        int idx = w->previousTopRow;
        AbmMenuEntry *sub = &w->entries[idx];
        int dy;

        if (++w->scrollProgress >= 8) {
            w->scrollMode = ABM_SCROLL_IDLE;
        }
        dy = w->bounds.height - (w->scrollProgress * w->bounds.height) / 8;
        if (w->scrollMode != ABM_SCROLL_IDLE) {
            u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
                   | ((u64)w->bounds.y << 32) | ((u64)(w->bounds.y + dy - 1) << 48);

            abmap_packet_add_gs_reg(sc, 0x40);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->drawEntry(w, sub, idx, baseX, curY);
                curY += 20;
            }
        }
        {
            u64 sc = (u64)x | ((u64)(x + w->bounds.width - 1) << 16)
                   | ((u64)w->bounds.y << 32) | ((u64)(w->bounds.y + w->bounds.height - 1) << 48);

            abmap_packet_add_gs_reg(sc, 0x40);
        }
        idx = top;
        sub = &w->entries[idx];
        curY = w->bounds.y + dy;
        for (i = 0; i < total; i++, idx++, sub++) {
            w->drawEntry(w, sub, idx, baseX, curY);
            curY += 20;
        }
        abmap_packet_add_gs_reg(g_GsEnvInitPacket.scissor.ad.data, GS_REG_SCISSOR_1);
        break;
    }
    }
    if (w->showCursor != 0) {
        AbmapDrawPadArrow(w, top, ofs);
    }
}


void AbmapDrawPanels(void)
{
    int z; /* slide distance of window 8, used like x/y: set before the loop so 0x8F / 5 is not folded */
    AbmMenuWindow *w = g_AbmapMenuState->windows;
    int t0;
    int t1;
    int t2;
    int t3;
    int wrap0;
    int wrap1;
    int i;
    int v;
    int x;
    int y;

    if (g_AbmapCjkText != 0) {
        t0 = 0x52;
        t1 = 0x76;
        t2 = 0xFD;
        t3 = 0x119;
    } else {
        t0 = 0x3F;
        t1 = 0x5F;
        t2 = 0x14E;
        t3 = 0x15A;
    }
    x = t0;
    y = t1;
    z = 0x8F;
    wrap0 = (0x200 - x) - x;
    wrap1 = (0x200 - y) - y;
    for (i = 0; i < ABM_MENU_COUNT; i++, w++) {
        if (w->visible == 0) {
            continue;
        }
        if (i == 7) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == 0) {
                    v = (lpamng->windowSlideStep * x) / 4 + x / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * x) / 4 + x / 5;
                }
            } else {
                v = t0;
                if (lpamng->windowSide != 0) v = 0;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - t0);
            }
            if (v < t0) {
                AbmapPadDrawList(w, wrap0 + v);
            }
        } else if (i == 8) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == 0) {
                    v = (lpamng->windowSlideStep * z) / 4 + z / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * z) / 4 + z / 5;
                }
            } else {
                v = (lpamng->windowSide != 0) ? 0 : 0x8F;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - 0x8F);
            }
            if (v < 0x8F) {
                AbmapPadDrawList(w, v + 0xE2);
            }
        } else if (i == 6) {
            if (lpamng->windowSliding != 0) {
                if (lpamng->windowSide == 0) {
                    v = (lpamng->windowSlideStep * y) / 4 + y / 5;
                } else {
                    v = ((3 - lpamng->windowSlideStep) * y) / 4 + y / 5;
                }
            } else {
                v = t1;
                if (lpamng->windowSide != 0) v = 0;
            }
            if (v > 0) {
                AbmapPadDrawList(w, v - t1);
            }
            if (v < t1) {
                AbmapPadDrawList(w, wrap1 + v);
            }
        } else if (i == 9) {
            AbmapPadDrawList(w, (lpamng->windowSide != 0) ? t2 : 0);
        } else if (i == 10) {
            v = 0;
            if (lpamng->windowSide != 0) {
                if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                    v = 0x129;
                } else {
                    v = t3;
                }
            }
            AbmapPadDrawList(w, v);
        } else if (i == 11) {
            v = 0x177;
            AbmapPadDrawList(w, (lpamng->windowSide != 0) ? v : 0);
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
    AbmNodeParam *t = abmap_get_node_param(lpamng->ents[lpamng->points[7].nodeIndex].parameterId, &out);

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

extern u8 *g_AbmapMapTexTable[];
void abmap_send_gs_reg(s64 a, s64 b);
typedef union { struct { int r, g, b, a; } c; u_long128 q; } Col25C350;
typedef struct { s64 tag[2]; s64 tex0; s64 reg; struct { float st[4]; u_long128 rgba; int x, y, z, f; } v[4]; } Pkt25C350;



#define XF_25C350(src, dstp) VU0_ABM_XFORM_XY4(dstp, src)

#define DIV_25C350(w, p, q) \
    /* DEBT(FAKE): Explicit MIPS_MFC1 forces mfc1 before lqc2 $vf4 (direct float "r" shifts register/schedule). */ \
    MIPS_MFC1(bits, w); \
    VU0_LQC2(4, 0x0, p); \
    VU0_QMTC2_NI(5, bits); \
    VU0_OP("vdiv Q, $vf0w, $vf5x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyzw $vf4, $vf4, Q"); \
    VU0_OP("vaddq.x $vf10, $vf0, Q"); \
    VU0_QMFC2_NI(q, 10); \
    VU0_SQC2(4, 0x0, p)

#define CLIP_25C350(p) \
    c1 = 0x44E0000044D80000ULL; \
    VU0_QMTC2_NI(4, c1); \
    c1 = 0x4510000045140000ULL; \
    VU0_LQC2(7, 0x0, p); \
    VU0_QMTC2_NI(5, c1); \
    VU0_CTC2_NI_ZERO(16); \
    VU0_OP("vsub.xy $vf6, $vf7, $vf4"); \
    VU0_OP("vsub.xy $vf6, $vf5, $vf7"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_CFC2_NI(cflag, 16)

/* Draws the map marker quads: each entry is transformed, perspective-divided, clip-tested and sent as one GS quad over GIF DMA. */
void AbmapDrawMap(void)
{
    float model[16] __attribute__((aligned(16)));
    float pad40[16] __attribute__((aligned(16))); /* DEBT(PADDING): unused 0x40 bytes of the original frame */
    float v[4][4] __attribute__((aligned(16)));
    float uv[4][4] __attribute__((aligned(16)));
    float lo[4] __attribute__((aligned(16)));
    float hi[4] __attribute__((aligned(16)));
    Col25C350 col;
    AbmMarker *ent;
    int n;
    float z;
    s64 tag;

    z = 0.0f;
    tag = 0xD00A400000008001LL;
    ent = lpamng->markers;
    n = lpamng->markerCount;
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    lo[0] = 1728.0f; lo[1] = 1792.0f; lo[2] = lo[3] = z;
    hi[0] = 2368.0f; hi[1] = 2304.0f; hi[2] = hi[3] = z;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(0x31000108, 0x4E);
    abmap_send_gs_reg(0x3000D, 0x47);
    abmap_send_gs_reg(0x8000000044, 0x42);
    for (; n-- != 0; ent++) {
        u8 *tex;
        u8 *hd;
        u8 *vt;
        float *p1, *p2, *p3;
        float *q1, *q2, *q3;
        u32 bits;
        u32 qa;
        /* DEBT(REG): Retain vertex B reciprocal W in the register used by the packing sequence. */
        register u32 qb __asm__("$25");
        /* DEBT(REG): Retain vertex C reciprocal W in the register used by the packing sequence. */
        register u32 qc __asm__("$18");
        /* DEBT(REG): Retain vertex D reciprocal W in the register used by the packing sequence. */
        register u32 qd __asm__("$19");
        u32 cflag;
        u8 *mat;
        int *d1, *d2, *d3;
        float *d4;
        float *uv0, *uv3;
        Pkt25C350 *pkt;
        u_long128 c;
        int qwc;

        tex = g_AbmapMapTexTable[ent->sizeIndex];
        hd = tex + *(s16 *)(tex + 0x10);
        vt = 0x20 + hd;
        /* DEBT(FAKE): Give hd priority over the vertex pointers during register allocation. */
        MMI_ZERO_MAT4(model);
        model[0] = model[5] = model[10] = 1.0f;
        VU0_ABM_PACK_XYZ1(&model[12], ent);
        mat = lpamng->m113D0;
        __asm__ volatile("lqc2     $vf24, 0(%0)\n"
                         "lqc2     $vf25, 0x10(%0)\n"
                         "lqc2     $vf26, 0x20(%0)\n"
                         "lqc2     $vf27, 0x30(%0)\n"
                         "lqc2     $vf28, 0(%1)\n"
                         "lqc2     $vf29, 0x10(%1)\n"
                         "lqc2     $vf30, 0x20(%1)\n"
                         "lqc2     $vf31, 0x30(%1)\n"
                         "vmulax.xyzw ACC, $vf24, $vf28x\n"
                         "vmadday.xyzw ACC, $vf25, $vf28y\n"
                         "vmaddaz.xyzw ACC, $vf26, $vf28z\n"
                         "vmaddw.xyzw $vf28, $vf27, $vf28w\n"
                         "vmulax.xyzw ACC, $vf24, $vf29x\n"
                         "vmadday.xyzw ACC, $vf25, $vf29y\n"
                         "vmaddaz.xyzw ACC, $vf26, $vf29z\n"
                         "vmaddw.xyzw $vf29, $vf27, $vf29w\n"
                         "vmulax.xyzw ACC, $vf24, $vf30x\n"
                         "vmadday.xyzw ACC, $vf25, $vf30y\n"
                         "vmaddaz.xyzw ACC, $vf26, $vf30z\n"
                         "vmaddw.xyzw $vf30, $vf27, $vf30w\n"
                         "vmulax.xyzw ACC, $vf24, $vf31x\n"
                         "vmadday.xyzw ACC, $vf25, $vf31y\n"
                         "vmaddaz.xyzw ACC, $vf26, $vf31z\n"
                         "vmaddw.xyzw $vf31, $vf27, $vf31w"
                         :
                         : "r"(mat), "r"(model)
                         : "memory");
        {
            u8 *s;

            XF_25C350(vt, v[0]);
            if (v[0][3] <= 0.0f) continue;
            q1 = v[1];
            s = hd + 0x24;
            p1 = q1;
            XF_25C350(s, p1);
            if (v[1][3] <= 0.0f) continue;
            q2 = v[2];
            s = hd + 0x28;
            p2 = q2;
            XF_25C350(s, p2);
            if (v[2][3] <= 0.0f) continue;
            q3 = v[3];
            s = hd + 0x2C;
            p3 = q3;
            XF_25C350(s, p3);
            if (v[3][3] <= 0.0f) continue;
        }
        {
            register float w __asm__("$f1"); /* DEBT(REG) */
            DIV_25C350(v[0][3], v[0], qa);
            w = v[1][3];
            DIV_25C350(w, q1, qb);
            DIV_25C350(v[2][3], q2, qc);
            w = v[3][3];
            DIV_25C350(w, q3, qd);
        }
        {
            u64 c1;

            {
                float *plo = lo;
                __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                                 "lqc2     $vf5, 0x0(%1)"
                                 :
                                 : "r"(plo), "r"(hi)
                                 : "memory");
            }
            CLIP_25C350(v[0]);
            if (cflag & 0xC0) {
                CLIP_25C350(q1);
                if (cflag & 0xC0) {
                    CLIP_25C350(q2);
                    if (cflag & 0xC0) {
                        CLIP_25C350(q3);
                        if (cflag & 0xC0) continue;
                    }
                }
            }
            __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
            c1 = 0x4580000045800000ULL;
            __asm__ volatile("lqc2     $vf7, 0x0(%1)\n"
                             "lqc2     $vf8, 0x0(%2)\n"
                             "lqc2     $vf9, 0x0(%3)\n"
                             "lqc2     $vf10, 0x0(%4)\n"
                             "qmtc2.ni %5, $vf5\n"
                             "ctc2.ni  $0, $vi16\n"
                             "vsub.xy  $vf6, $vf7, $vf4\n"
                             "vsub.xy  $vf6, $vf5, $vf7\n"
                             "vsub.xy  $vf6, $vf8, $vf4\n"
                             "vsub.xy  $vf6, $vf5, $vf8\n"
                             "vsub.xy  $vf6, $vf9, $vf4\n"
                             "vsub.xy  $vf6, $vf5, $vf9\n"
                             "vsub.xy  $vf6, $vf10, $vf4\n"
                             "vsub.xy  $vf6, $vf5, $vf10\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "vnop\n"
                             "cfc2.ni  %0, $vi16"
                             : "=r"(cflag)
                             : "r"(v[0]), "r"(p1), "r"(p2), "r"(p3), "r"(c1)
                             : "memory");
            if (cflag & 0xC0) continue;
        }
        {
            u8 *s;
            u8 *s2;

            uv0 = uv[0];
            s = vt + 0x10;
            VU0_ABM_PACK_XY_FIX12(uv0, s);
            s2 = vt + 0x14;
            uv3 = uv[3];
            VU0_ABM_PACK_XY_FIX12(uv3, s2);
        }
        g_AbmapPacketBufIndex ^= 1;
        pkt = g_AbmapGifPackets[g_AbmapPacketBufIndex];
        pkt->tag[1] = 0x000512512512512ELL;
        pkt->tag[0] = tag;
        uv[0][2] = uv[1][2] = uv[2][2] = uv[3][2] = 1.0f;
        uv[0][3] = uv[1][3] = uv[2][3] = uv[3][3] = 0.0f;
        uv[3][0] += uv[0][0];
        uv[3][1] += uv[0][1];
        uv[1][0] = uv[3][0];
        uv[1][1] = uv[0][1];
        uv[2][0] = uv[0][0];
        uv[2][1] = uv[3][1];
        pkt->tex0 = *(s64 *)(hd + 0x10);
        pkt->reg = 6;
        {
            int *d = &pkt->v[0].x;
            __asm__ volatile("lqc2     $vf8, 0x0(%0)\n"
                             "vftoi4.xy $vf7, $vf8\n"
                             "sqc2     $vf7, 0x0(%1)"
                             :
                             : "r"(v[0]), "r"(d)
                             : "memory");
        }
        pkt->v[0].z = 0x3000;
        d1 = &pkt->v[1].x;
        pkt->v[0].f = 0x8000;
        {
            __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                             "vftoi4.xy $vf7, $vf8\n"
                             "sqc2     $vf7, 0x0(%1)"
                             :
                             : "r"(q1), "r"(d1)
                             : "memory");
        }
        pkt->v[1].z = 0x3000;
        d2 = &pkt->v[2].x;
        pkt->v[1].f = 0;
        {
            __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                             "vftoi4.xy $vf7, $vf8\n"
                             "sqc2     $vf7, 0x0(%1)"
                             :
                             : "r"(q2), "r"(d2)
                             : "memory");
        }
        pkt->v[2].z = 0x3000;
        d3 = &pkt->v[3].x;
        pkt->v[2].f = 0;
        {
            __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                             "vftoi4.xy $vf7, $vf8\n"
                             "sqc2     $vf7, 0x0(%1)"
                             :
                             : "r"(q3), "r"(d3)
                             : "memory");
        }
        pkt->v[3].z = 0x3000;
        d4 = pkt->v[0].st;
        pkt->v[3].f = 0;
        {
            __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                             "qmtc2.ni %2, $vf5\n"
                             "vmulx.xyz $vf4, $vf4, $vf5x\n"
                             "sqc2     $vf4, 0x0(%1)"
                             :
                             : "r"(uv0), "r"(d4), "r"(qa)
                             : "memory");
        }
        {
            float *d = pkt->v[1].st;
            float *u = uv[1];
            __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                             "qmtc2.ni %1, $vf5\n"
                             "vmulx.xyz $vf4, $vf4, $vf5x\n"
                             "sqc2     $vf4, 0x0(%2)"
                             :
                             : "r"(u), "r"(qb), "r"(d)
                             : "memory");
        }
        {
            float *d = pkt->v[2].st;
            float *u = uv[2];
            __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                             "qmtc2.ni %1, $vf5\n"
                             "vmulx.xyz $vf4, $vf4, $vf5x\n"
                             "sqc2     $vf4, 0x0(%2)"
                             :
                             : "r"(u), "r"(qc), "r"(d)
                             : "memory");
        }
        {
            __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                             "qmtc2.ni %1, $vf5\n"
                             "vmulx.xyz $vf4, $vf4, $vf5x\n"
                             "sqc2     $vf4, 0x0(%2)"
                             :
                             : "r"(uv3), "r"(qd), "r"(pkt->v[3].st)
                             : "memory");
        }
        c = col.q;
        pkt->v[3].rgba = c;
        pkt->v[2].rgba = c;
        pkt->v[1].rgba = c;
        pkt->v[0].rgba = c;
        qwc = 14;
        while (GIF_CHCR & 0x100) {
        }
        DMA_STATUS = DMA_GIF_COMPLETE;
        DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(pkt);
        DMA_GIF_QWC = qwc;
        GIF_CHCR = 0x100;
    }
    abmap_free_gif_buffers();
}
#undef XF_25C350
#undef DIV_25C350
#undef CLIP_25C350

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
    u8 *base = (u8 *)lpamng;
    u8 *mdl = g_AbmapCursorRingModel;
    u8 *mat;
    float s;

    param.flags = 4;
    param.color.packed = g_AbmapPlayerCursorRingColors[((GlobalWork *)base)->currentPlayer];
    param.color.channel[3] = *(u8 *)(base + 0x11575) >> 1;
    param.drawId = 0x48;
    param.workBuffer = (void *)0x01F00000;
    param.specular = 0;
    param.x0A = 0;
    param.geometry.tables.normals = 0;
    param.geometry.tables.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.x40 = 0;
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
        GlobalWork *b2 = lpamng;
        s = (b2->pulseSine * 3.0f + 125.0f) * 0.00078125f;
        *(u64 *)&modelMatrix[12] = *(u64 *)b2->lightPositions;
        mat = b2->m113D0;
    }
    modelMatrix[14] = 0.0f;
    modelMatrix[15] = 1.0f;
    modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
    __asm__ volatile("lqc2     $vf28, 0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)\n"
                     "lqc2     $vf24, 0(%1)\n"
                     "lqc2     $vf25, 0x10(%1)\n"
                     "lqc2     $vf26, 0x20(%1)\n"
                     "lqc2     $vf27, 0x30(%1)\n"
                     "vmulax.xyzw ACC, $vf28, $vf24x\n"
                     "vmadday.xyzw ACC, $vf29, $vf24y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf24z\n"
                     "vmaddw.xyzw $vf24, $vf31, $vf24w\n"
                     "vmulax.xyzw ACC, $vf28, $vf25x\n"
                     "vmadday.xyzw ACC, $vf29, $vf25y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf25z\n"
                     "vmaddw.xyzw $vf25, $vf31, $vf25w\n"
                     "vmulax.xyzw ACC, $vf28, $vf26x\n"
                     "vmadday.xyzw ACC, $vf29, $vf26y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf26z\n"
                     "vmaddw.xyzw $vf26, $vf31, $vf26w\n"
                     "vmulax.xyzw ACC, $vf28, $vf27x\n"
                     "vmadday.xyzw ACC, $vf29, $vf27y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                     "vmaddw.xyzw $vf27, $vf31, $vf27w\n"
                     "sqc2     $vf24, 0(%2)\n"
                     "sqc2     $vf25, 0x10(%2)\n"
                     "sqc2     $vf26, 0x20(%2)\n"
                     "sqc2     $vf27, 0x30(%2)"
                     :
                     : "r"(mat), "r"(modelMatrix), "r"(viewMatrix)
                     : "memory");
    op1_md_draw((OmdH *)mdl, &param);
}


typedef struct { u32 edge, core, glow, accent, unused10; } AbmLinkPalette;
extern AbmLinkPalette g_AbmapPlayerLinkPalettes[];
extern float eff_sin_t[];

void AbmapDrawNodesEamap(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    ShapeDrawWork shapeWork;
    u8 *base = (u8 *)lpamng;
    int mask;
    int flag;
    u8 *vis;
    AbmNodeIcon *tbl;
    AbmNodeIcon *e;
    float *view;
    float *placement;
    float *trans;
    register int col __asm__("$23"); /* DEBT(REG): Keep col in s7 so loop invariants take s3..s6. */
    u32 off;
    u32 c1;
    u32 c2;
    int n;
    int cnt;
    int sel;
    u32 c;
    WorkEnt *ent;
    int ang;

    ang = ((GlobalWork *)base)->pulseFrame << 11;
    sel = ((GlobalWork *)base)->currentPlayer;
    flag = *(u8 *)(base + 0x11573) == 1;
    cnt = ((GlobalWork *)base)->fadeFrame;
    mask = (1 << sel) & 0xFF;
    vis = ((GlobalWork *)base)->visibleCells;
    ent = ((GlobalWork *)base)->ents;
    tbl = ((GlobalWork *)base)->icons;
    {
        int col0 = (eff_sin_t[((ang - 0x4000) & 0xFFFF) >> 4] + 1.0f) * 24.0f + 128.0f;
        n = *(s16 *)(base + 2);
        if (cnt < 16) {
            col0 = col0 * cnt / 16;
        }
        col = col0;
    }
    c = g_AbmapPlayerLinkPalettes[sel].core;
    __asm__(""); /* DEBT(ORDER): keep the table load ahead of the MMI colour scaling */
    /* col = (rgba of c) * col >> 7, per byte */
    __asm__("pextlw %0, %1, %2" : "=r"(col) : "r"(col), "r"(col));
    __asm__("pextlw %0, %1, %2" : "=r"(col) : "r"(col), "r"(col));
    __asm__ volatile("pextlb %0, $0, %1" : "=r"(c) : "r"(c));
    __asm__ volatile("pextlb %0, $0, %1" : "=r"(c) : "r"(c));
    __asm__("pmulth %0, %1, %2" : "=r"(col) : "r"(c), "r"(col));
    __asm__("psrlw %0, %1, 7" : "=r"(col) : "r"(col));
    __asm__ volatile("ppacb %0, $0, %1" : "=r"(col) : "r"(col));
    __asm__ volatile("ppacb %0, $0, %1" : "=r"(col) : "r"(col));
    view = viewMatrix;
    placement = placementMatrix;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    shapeWork.draw.matrix = view;
    shapeWork.draw.secondMatrix = placement;
    MMI_ZERO_MAT4(placement);
    shapeWork.draw.flags = 0x14;
    placementMatrix[14] = 16384.0f;
    placementMatrix[15] = 1.0f;
    if (n-- != 0) {
        trans = &modelMatrix[12];
        off = 0x113D0;
        c1 = 0x80606060;
        c2 = 0x80252424;
        do {
            u32 none = 0xFFFF;

            if (ent->parameterId != none && vis[ent->cell] != 0) {
                u8 *mat;
                OpShapePacket *a0;

                MMI_ZERO_MAT4(modelMatrix);
                modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = 1.0f;
                __asm__ volatile(
                    "addiu    $11, $0, 1\n\t"
                    "lh       $8, 0(%0)\n\t"
                    "lh       $9, 2(%0)\n\t"
                    "lh       $10, 4(%0)\n\t"
                    "pextlw   $8, $10, $8\n\t"
                    "pextlw   $10, $11, $9\n\t"
                    "pextlw   $8, $10, $8\n\t"
                    "qmtc2.ni $8, $vf4\n\t"
                    "vitof0.xyzw $vf4, $vf4\n\t"
                    "sqc2     $vf4, 0(%1)"
                    :
                    : "r"(ent), "r"(trans)
                    : "$8", "$9", "$10", "$11", "memory");
                mat = (u8 *)lpamng + off;
                /* view = lpamng matrix (0x113D0) * model */
                __asm__ volatile("lqc2     $vf28, 0(%0)\n"
                                 "lqc2     $vf29, 0x10(%0)\n"
                                 "lqc2     $vf30, 0x20(%0)\n"
                                 "lqc2     $vf31, 0x30(%0)\n"
                                 "lqc2     $vf24, 0(%1)\n"
                                 "lqc2     $vf25, 0x10(%1)\n"
                                 "lqc2     $vf26, 0x20(%1)\n"
                                 "lqc2     $vf27, 0x30(%1)\n"
                                 "vmulax.xyzw ACC, $vf28, $vf24x\n"
                                 "vmadday.xyzw ACC, $vf29, $vf24y\n"
                                 "vmaddaz.xyzw ACC, $vf30, $vf24z\n"
                                 "vmaddw.xyzw $vf24, $vf31, $vf24w\n"
                                 "vmulax.xyzw ACC, $vf28, $vf25x\n"
                                 "vmadday.xyzw ACC, $vf29, $vf25y\n"
                                 "vmaddaz.xyzw ACC, $vf30, $vf25z\n"
                                 "vmaddw.xyzw $vf25, $vf31, $vf25w\n"
                                 "vmulax.xyzw ACC, $vf28, $vf26x\n"
                                 "vmadday.xyzw ACC, $vf29, $vf26y\n"
                                 "vmaddaz.xyzw ACC, $vf30, $vf26z\n"
                                 "vmaddw.xyzw $vf26, $vf31, $vf26w\n"
                                 "vmulax.xyzw ACC, $vf28, $vf27x\n"
                                 "vmadday.xyzw ACC, $vf29, $vf27y\n"
                                 "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                                 "vmaddw.xyzw $vf27, $vf31, $vf27w\n"
                                 "sqc2     $vf24, 0(%2)\n"
                                 "sqc2     $vf25, 0x10(%2)\n"
                                 "sqc2     $vf26, 0x20(%2)\n"
                                 "sqc2     $vf27, 0x30(%2)"
                                 :
                                 : "r"(mat), "r"(modelMatrix), "r"(view)
                                 : "memory");
                {
                    int k = sizeof(AbmNodeIcon); /* DEBT(FAKE): size loaded before the index (register order) */

                    e = (AbmNodeIcon *)((u8 *)tbl + ent->parameterId * k);
                }
                if (ent->flags & mask) {
                    shapeWork.draw.color.word = c1;
                    a0 = e->active;
                } else {
                    shapeWork.draw.color.word = c2;
                    a0 = e->inactive;
                }
                op_shape_draw(a0, &shapeWork.draw);
                if (flag && (ent->selectionFlags & 2)) {
                    a0 = e->highlight;
                    shapeWork.draw.color.word = col;
                    op_shape_draw(a0, &shapeWork.draw);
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
    float *view;
    int matoff;
    OpMdDrawReq *pp;
    u_long128 bright;
    u8 *base = (u8 *)lpamng;
    u8 *hi = base + 0x10000;
    WorkEnt *rec;
    int n;
    float r2, rinv;
    float *placement;
    int k60 = 0x60;
    int k10000 = 0x10000;
    s32 *dp = &g_AbmapNodeMarkerPulseBright;
    tbl = ((GlobalWork *)base)->visibleCells;
    rec = ((GlobalWork *)base)->ents;
    n = *(s16 *)(base + 2);
    if (func_002EC198(func_002ED038(*(float *)(hi + 0x1340)), 0.5) >= 0) {
        alpha = 0x80;
    } else if (*(float *)(hi + 0x1340) <= 0.375f) {
        alpha = 0;
    } else {
        alpha = (*(float *)(hi + 0x1340) - 0.375f) * 8.0f * 128.0f;
    }
    alpha8 = (alpha << 8) & 0xFFFF;
    ang = lpamng->frameCounter << 11;
    param.workBuffer = (void *)0x01F00000;
    view = viewMatrix;
    placement = placementMatrix;
    param.specular = 0;
    param.x0A = 0;
    param.geometry.tables.normals = 0;
    param.geometry.tables.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.x40 = 0;
    param.matrix = view;
    param.secondMatrix = placement;
    param.lightPositions = 0;
    param.lightColors = 0;
    param.localMatrix = modelMatrix;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    placementMatrix[15] = 1.0f;
    {
        GlobalWork *b = lpamng;
        float f = b->lightRadius;
        param.lightPositions = b->lightPositions;
        r2 = f * f;
        rinv = 65536.0f / f;
        param.lightColors = b->lightColors;
    }
    if (n-- != 0) {
        matoff = 0x113D0;
        do {
            if (rec->parameterId != 0xFFFF && tbl[rec->cell] != 0) {
                AbmNodeIcon *obj = &lpamng->icons[rec->parameterId];
                register float *pos __asm__("$20"); /* DEBT(REG) */
                float s;
                int bits;
                int d;
                u32 mask;
                register AbmOffset *offs __asm__("$22"); /* DEBT(REG) */
                s = obj->scale;
                MMI_SQ_ZERO(0x0, modelMatrix);
                MMI_SQ_ZERO(0x10, modelMatrix);
                MMI_SQ_ZERO(0x20, modelMatrix);
                MMI_SQ_ZERO(0x30, modelMatrix);
                pos = &modelMatrix[12];
                modelMatrix[10] = s;
                modelMatrix[5] = s;
                modelMatrix[0] = s;
                VU0_ABM_PACK_XYZ1(pos, rec);
                {
                    Vec4 *c = lpamng->lightPositions;
                    VU0_ABM_DIST2(bits, pos, c);
                }
                if (*(float *)&bits < r2) {
                    int q;
                    float l;

                    param.flags = 0x44;
                    VU0_ABM_SQRT(q, bits);
                    l = *(float *)&q;
                    l *= rinv;
                    VU0_ABM_FTOI0(d, l);
                    if (d < 0x4000) {
                        register int k14 __asm__("$2") = 0x14000; /* DEBT(REG) */
                        d = k14 - (d << 2);
                        if (d > 0xFFFF) {
                            goto skip; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        __asm__("" : : "r"(k14));
                    }
                    {
                        int e;

                        d = k10000 - d;
                        e = (k60 * d) >> 16;
                        param.drawId = 0x48;
                        param.color.packed = 0x80808080;
                        d = e & 0xFF;
                        placementMatrix[14] = 16896.0f;
                        param.lightLevel = d;
                        param.color.channel[3] = (u32)d >> 1;
                    }
                    param.baseLevel = 0;
                    {
                        u8 *mat = (u8 *)lpamng + matoff;
                        VU0_ABM_MUL_MATRIX(view, mat, modelMatrix);
                    }
                    pp = &param;
                    {
                        register OpMdDrawReq *arg __asm__("$5") = pp; /* DEBT(REG): keep the request in a1 while preparing the model argument */

                        /* DEBT(ORDER): no instruction (arg = arg); makes the scheduler load the argument before
                         * the model address, as in the original */
                        __asm__("" : "=r"(arg) : "0"(arg));
                        op1_md_draw((OmdH *)g_AbmapNodeHaloModel, arg);
                    }
                } else {
                    param.lightLevel = 0;
                }
            skip:
                if (alpha != 0 && obj->offsets[0].x != 0x1000) {
                    int j;
                    int k80, k2c, k24;
                    float fa, fb, fc;

                    {
                        u32 ma = rec->flags;
                        u32 mb = ((u8 *)lpamng + k10000)[0x1579];

                        mask = ma & mb;
                    }
                    offs = obj->offsets;
                    if (mask != 0) {
                        int k = k60;
                        int v;

                        v = (int)((float)*dp * (eff_sin_t[((u32)(ang + rec->reversedIndex) >> 4) & 0xFFF] * 0.15f));
                        v += 0x60;
                        v += k >> 3;
                        __asm__("pextlw %0, %1, %2" : "=r"(v) : "r"(v), "r"(v));
                        __asm__("pextlw %0, %1, %2" : "=r"(bright) : "r"(v), "r"(v));
                    }
                    param.drawId = alpha8 | 0x64;
                    fc = 0.0008f;
                    fa = 28928.0f;
                    fb = 12544.0f;
                    for (j = 0; j < 7; j++, offs++, mask >>= 1) {
                        k80 = 0x80;
                        k2c = 0x2C;
                        k24 = 0x24;
                        if (mask & 1) {
                            u32 c;
                            MMI_ABM_COLOR_SCALE(c, &g_AbmapNodeMarkerLitColors[j], bright);
                            param.color.packed = c;
                            param.color.channel[3] = k80;
                            param.flags = k2c;
                            placementMatrix[14] = fa;
                        } else {
                            param.flags = k24;
                            param.color.packed = g_AbmapNodeMarkerUnlitColors[j];
                            placementMatrix[14] = fb;
                        }
                        s = obj->scale;
                        MMI_SQ_ZERO(0x0, modelMatrix);
                        MMI_SQ_ZERO(0x10, modelMatrix);
                        MMI_SQ_ZERO(0x20, modelMatrix);
                        MMI_SQ_ZERO(0x30, modelMatrix);
                        modelMatrix[10] = s;
                        modelMatrix[5] = s;
                        modelMatrix[0] = s;
                        VU0_ABM_PACK_XYZ1(pos, rec);
                        MMI_SQ_ZERO(0x0, modelMatrix);
                        MMI_SQ_ZERO(0x10, modelMatrix);
                        MMI_SQ_ZERO(0x20, modelMatrix);
                        MMI_SQ_ZERO(0x30, modelMatrix);
                        modelMatrix[10] = fc;
                        modelMatrix[5] = fc;
                        modelMatrix[0] = fc;
                        VU0_ABM_PACK_XY_OFS(pos, rec, offs);
                        {
                            u8 *mat = (u8 *)lpamng + matoff;
                            VU0_ABM_MUL_MATRIX(view, mat, modelMatrix);
                        }
                        op1_md_draw((OmdH *)g_AbmapNodeMarkerModel, &param);
                    }
                }
            }
            rec++;
        } while (n-- != 0);
    }
}


T6_AbmDrawWork *abmap_alloc_draw_work(int abe, int z)
{
    T6_AbmDrawWork *w = (T6_AbmDrawWork *)op_spr_alloc(sizeof(T6_AbmDrawWork));

    abmap_alloc_gif_buffers();
    w->lit.abe = abe;
    w->lit.z = z;
    w->lit.input[0][2] = w->lit.input[1][2] = w->lit.input[2][2] = 0.0f;
    w->lit.input[0][3] = w->lit.input[1][3] = w->lit.input[2][3] = 1.0f;
    return w;
}

void abmap_free_draw_work(void) {
    abmap_free_gif_buffers();
    op_spr_free(sizeof(T6_AbmDrawWork));
}

/* Unvisited link strip, five color/position pairs per cross-section. */
typedef struct { s64 col; s64 one; s64 xy; int z; int f; s64 xy2; int z2; int f2; } AbmStrip5Vtx;
typedef struct { s64 tag[2]; AbmStrip5Vtx v[5]; } AbmStrip5Pkt;

/* Tier 1.5 (docs/ASM_POLICY.md): the inline VU0 helpers of this function, one straight-line block per operation.
 *   VU0_ABM_PERSP_DIV_TO(dst, src, w)  dst = (src.xyz / w, src.w), w a float
 *   VU0_ABM_CLIP_XY(flag, p, lim)      VU0 status flags of p.xy against 0 ($vf4 must hold 0) and the limit pair lim
 *   VU0_ABM_FTOI4_XY(dst, src)         dst.xy = 28.4 fixed point of src.xy */
#define VU0_ABM_PERSP_DIV_TO(dst, src, w) \
    __asm__ volatile( \
        "lqc2 $vf4, 0x0(%1)\n" \
        "qmtc2.ni %2, $vf5\n" \
        "vdiv Q, $vf0w, $vf5x\n" \
        "vwaitq\n" \
        "vmulq.xyz $vf4, $vf4, Q\n" \
        "sqc2 $vf4, 0x0(%0)" \
        : : "r"(dst), "r"(src), "r"(w) : "memory")
#define VU0_ABM_CLIP_XY(flag, p, lim) \
    __asm__ volatile( \
        "lqc2 $vf7, 0x0(%1)\n" \
        "qmtc2.ni %2, $vf6\n" \
        "ctc2.ni $0, $vi16\n" \
        "vsub.xyw $vf5, $vf7, $vf4\n" \
        "vsub.xy $vf5, $vf6, $vf7\n" \
        "vnop\n" \
        "vnop\n" \
        "vnop\n" \
        "vnop\n" \
        "vnop\n" \
        "cfc2.ni %0, $vi16" \
        : "=r"(flag) : "r"(p), "r"(lim) : "memory")
#define VU0_ABM_FTOI4_XY(dst, src) \
    __asm__ volatile( \
        "lqc2 $vf8, 0x0(%1)\n" \
        "vftoi4.xy $vf7, $vf8\n" \
        "sqc2 $vf7, 0x0(%0)" \
        : : "r"(dst), "r"(src) : "memory")
/* one doubling step along an edge: the edge vector is doubled, the point becomes an offset from point 0 */
#define STEP_25D7E8(o, d, base) \
    (o)[0] += (o)[0]; (d).x += (base).x; (d).y += (base).y; (o)[1] += (o)[1]

void AbmapDrawLink(AbmPlainStrip *w, AbmLinkSample *src, int n)
{
    float *o0 = w->projected[0];
    float *o0b = o0;
    float *o1;
    float *o2;
    float *v1;
    float *v2;
    float z;
    float qa, qb;
    float one = 1.0f;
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
    w->input[0][3] = one;
    {
        u8 *mat = lpamng->m113D0;
        VU0_ABM_APPLY_POINT(o0b, mat, w);
    }
    qa = w->projected[0][3];
    z = 0.0f;
    if (qa <= z) {
        return;
    }
    VU0_ABM_PERSP_DIV_TO(o0, o0, qa);
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    c = 0x4580000045800000ULL;
    VU0_ABM_CLIP_XY(flag, o0, c);
    if (flag & 0xC0) {
        return;
    }
    *(u64 *)w->input[1] = src->pairs[1];
    w->input[1][2] = z;
    w->input[1][3] = one;
    o1 = w->projected[1];
    v1 = w->input[1];
    {
        u8 *mat = lpamng->m11490;
        VU0_ABM_APPLY_POINT(o1, mat, v1);
    }
    VU0_ABM_PERSP_DIV_TO(o1, o1, w->projected[0][3]);
    *(u64 *)w->input[2] = src->pairs[2];
    o2 = w->projected[2];
    v2 = w->input[2];
    w->input[2][2] = z;
    w->input[2][3] = one;
    {
        u8 *mat = lpamng->m11490;
        VU0_ABM_APPLY_POINT(o2, mat, v2);
    }
    VU0_ABM_PERSP_DIV_TO(o2, o2, w->projected[0][3]);
    VU0_ABM_FTOI4_XY(&w->previous[0], o0);
    VU0_ABM_FTOI4_XY(&w->previous[1], o1);
    STEP_25D7E8(w->projected[1], w->previous[1], w->previous[0]);
    VU0_ABM_FTOI4_XY(&w->previous[3], o1);
    w->previous[3].x += w->previous[0].x;
    w->previous[3].y += w->previous[0].y;
    VU0_ABM_FTOI4_XY(&w->previous[2], o2);
    STEP_25D7E8(w->projected[2], w->previous[2], w->previous[0]);
    VU0_ABM_FTOI4_XY(&w->previous[4], o2);
    w->previous[4].x += w->previous[0].x;
    w->previous[4].y += w->previous[0].y;
    cnt = n - 1;
    s = src + 1;
    while (GIF_CHCR & 0x100) {
    }
    for (k = 2; k != 0; ) {
        g_AbmapPacketBufIndex ^= 1;
        p = (AbmStrip5Pkt *)g_AbmapGifPackets[g_AbmapPacketBufIndex];
        k--;
        p->tag[0] = ((s64)w->abe << 47) | 0x3000400000008005;
        p->tag[1] = 0x55E;
        p->v[0].col = w->colors[0];
        p->v[1].col = w->colors[1];
        p->v[2].col = w->colors[2];
        p->v[3].col = w->colors[3];
        p->v[4].col = w->colors[4];
        p->v[0].one = 1;
        p->v[1].one = 1;
        p->v[2].one = 1;
        p->v[3].one = 1;
        p->v[4].one = 1;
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
    goto enter; /* DEBT(FAKE): loop entered past its increment, as in the original (the loop is not loop-optimised) */ /* DEBT(GOTO): preserve ee-gcc CFG */
    do {
        s++;
    enter:
        *(u64 *)w->input[0] = s->pairs[0];
        {
            u8 *mat = lpamng->m113D0;
            VU0_ABM_APPLY_POINT(o0b, mat, w);
        }
        qb = w->projected[0][3];
        if (qb <= 0.0f) {
            return;
        }
        VU0_ABM_PERSP_DIV_TO(o0, o0, qb);
        __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    c = 0x4580000045800000ULL;
    VU0_ABM_CLIP_XY(flag, o0b, c);
        if (flag & 0xC0) {
            return;
        }
        *(u64 *)w->input[1] = s->pairs[1];
        {
            u8 *mat = lpamng->m11490;
            VU0_ABM_APPLY_POINT(o1, mat, v1);
        }
        VU0_ABM_PERSP_DIV_TO(o1, o1, w->projected[0][3]);
        *(u64 *)w->input[2] = s->pairs[2];
        {
            u8 *mat = lpamng->m11490;
            VU0_ABM_APPLY_POINT(o2, mat, v2);
        }
        VU0_ABM_PERSP_DIV_TO(o2, o2, w->projected[0][3]);
        VU0_ABM_FTOI4_XY(&w->current[0], o0);
        VU0_ABM_FTOI4_XY(&w->current[1], o1);
        STEP_25D7E8(w->projected[1], w->current[1], w->current[0]);
        VU0_ABM_FTOI4_XY(&w->current[3], o1);
        w->current[3].x += w->current[0].x;
        w->current[3].y += w->current[0].y;
        VU0_ABM_FTOI4_XY(&w->current[2], o2);
        STEP_25D7E8(w->projected[2], w->current[2], w->current[0]);
        VU0_ABM_FTOI4_XY(&w->current[4], o2);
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
        while (GIF_CHCR & 0x100) {
        }
        DMA_STATUS = DMA_GIF_COMPLETE;
        DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
        DMA_GIF_QWC = i;
        GIF_CHCR = 0x100;
        *(u_long128 *)&w->previous[0] = t0;
        *(u_long128 *)&w->previous[1] = t1;
        *(u_long128 *)&w->previous[2] = t2;
        *(u_long128 *)&w->previous[3] = t3;
        *(u_long128 *)&w->previous[4] = t4;
    } while (cnt != 0);
}
#undef STEP_25D7E8


/* Traversed link strip, seven color/position pairs per cross-section. */
typedef struct { s64 col; s64 one; s64 xy; int z; int f; s64 xy2; int z2; int f2; } AbmStripVtx;
typedef struct { s64 tag[2]; AbmStripVtx v[7]; } AbmStripPkt;

#define XFORM1_25DFD0(src, mat, dst) \
    __asm__ volatile("lqc2     $vf27, 0(%0)\n" \
                     "lqc2     $vf28, 0(%1)\n" \
                     "lqc2     $vf29, 0x10(%1)\n" \
                     "lqc2     $vf30, 0x20(%1)\n" \
                     "lqc2     $vf31, 0x30(%1)\n" \
                     "vmulax.xyzw ACC, $vf28, $vf27x\n" \
                     "vmadday.xyzw ACC, $vf29, $vf27y\n" \
                     "vmaddaz.xyzw ACC, $vf30, $vf27z\n" \
                     "vmaddw.xyzw $vf26, $vf31, $vf0w\n" \
                     "sqc2     $vf26, 0(%2)" \
                     : : "r"(src), "r"(mat), "r"(dst) : "memory")
#define XFORM3_25DFD0(src, mat, dst) XFORM1_25DFD0(src, mat, dst)
#define XFORM2_25DFD0(src, mat, dst) XFORM1_25DFD0(src, mat, dst)
#define PDIV_25DFD0(qv, p, R) { \
    float q_ = (qv); \
    __asm__ volatile("lqc2     $vf4, 0(%0)\n" \
                     "qmtc2.ni %1, $vf5\n" \
                     "vdiv     Q, $vf0w, $vf5x\n" \
                     "vwaitq\n" \
                     "vmulq.xyz $vf4, $vf4, Q\n" \
                     "sqc2     $vf4, 0(%0)" \
                     : : "r"(p), "r"(q_) : "memory"); }
#define CLIP_25DFD0(c, p, flag) \
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0"); \
    c = 0x4580000045800000ULL; \
    __asm__ volatile("lqc2     $vf7, 0(%1)\n" \
                     "qmtc2.ni %2, $vf6\n" \
                     "ctc2.ni  $0, $vi16\n" \
                     "vsub.xyw $vf5, $vf7, $vf4\n" \
                     "vsub.xy  $vf5, $vf6, $vf7\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "cfc2.ni  %0, $vi16" \
                     : "=r"(flag) : "r"(p), "r"(c) : "memory")
#define FTOI_25DFD0(src, dst) \
    __asm__ volatile("lqc2     $vf8, 0(%0)\n" \
                     "vftoi4.xy $vf7, $vf8\n" \
                     "sqc2     $vf7, 0(%1)" \
                     : : "r"(src), "r"(dst) : "memory")

#define STEP_25DFD0(o, d, base) \
    (o)[0] += (o)[0]; (d).pos.x += (base).pos.x; (d).pos.y += (base).pos.y; (o)[1] += (o)[1]

void AbmapDrawLinkStrip(AbmLitStrip *w, AbmLinkSample *src, int n)
{
    float *o0 = w->projected[0];
    float *o0b = o0;
    float *o1, *o2, *v1, *v2;
    float z;
    float qa, qb;
    float one = 1.0f;
    u32 flag;
    u64 c;
    AbmStripPkt *p;
    register int i __asm__("$18"); /* DEBT(REG): setup pass counter, then the DMA QWC */
    register int r2 __asm__("$2"); /* DEBT(REG): reuse v0 for matrix offset and GIF_CHCR start bit */
    int cnt;
    s64 e;
    int x, r, g, r6, g6, r0, g0;
    u_long128 t0, t5, t6, t1, t2, t3, t4;
    AbmLinkSample *s;

    *(u64 *)w->input[0] = src->pairs[0];
    w->input[0][2] = 0.0f;
    w->input[0][3] = one;
    {
        u8 *mat;
        r2 = 0x113D0;
        mat = (u8 *)lpamng + r2;
        XFORM1_25DFD0(w, mat, o0b);
    }
    qa = w->projected[0][3];
    z = 0.0f;
    if (qa <= z) {
        return;
    }
    PDIV_25DFD0(qa, o0, "$f0")
    CLIP_25DFD0(c, o0, flag);
    if (flag & 0xC0) {
        return;
    }
    *(u64 *)w->input[1] = src->pairs[1];
    w->input[1][2] = z;
    w->input[1][3] = one;
    o1 = w->projected[1];
    v1 = w->input[1];
    {
        u8 *mat = lpamng->m11490;
        XFORM2_25DFD0(v1, mat, o1);
    }
    PDIV_25DFD0(w->projected[0][3], o1, "$f0")
    *(u64 *)w->input[2] = src->pairs[2];
    o2 = w->projected[2];
    v2 = w->input[2];
    w->input[2][2] = z;
    w->input[2][3] = one;
    {
        u8 *mat = lpamng->m11490;
        XFORM2_25DFD0(v2, mat, o2);
    }
    PDIV_25DFD0(w->projected[0][3], o2, "$f0")
    FTOI_25DFD0(o0, &w->previous[0]);
    FTOI_25DFD0(o1, &w->previous[1]);
    STEP_25DFD0(w->projected[1], w->previous[1], w->previous[0]);
    FTOI_25DFD0(o1, &w->previous[3]);
    STEP_25DFD0(w->projected[1], w->previous[3], w->previous[0]);
    FTOI_25DFD0(o1, &w->previous[5]);
    w->previous[5].pos.x += w->previous[0].pos.x;
    w->previous[5].pos.y += w->previous[0].pos.y;
    FTOI_25DFD0(o2, &w->previous[2]);
    STEP_25DFD0(w->projected[2], w->previous[2], w->previous[0]);
    FTOI_25DFD0(o2, &w->previous[4]);
    STEP_25DFD0(w->projected[2], w->previous[4], w->previous[0]);
    FTOI_25DFD0(o2, &w->previous[6]);
    w->previous[6].pos.x += w->previous[0].pos.x;
    w->previous[6].pos.y += w->previous[0].pos.y;
    cnt = n - 1;
    s = src + 1;
    while (GIF_CHCR & 0x100) {
    }
    for (i = 2; i != 0; ) {
        g_AbmapPacketBufIndex ^= 1;
        p = (AbmStripPkt *)g_AbmapGifPackets[g_AbmapPacketBufIndex];
        i--;
        p->tag[0] = ((s64)w->abe << 47) | 0x3000400000008007;
        p->tag[1] = 0x55E;
        p->v[0].col = w->colors[0];
        p->v[1].col = w->colors[1];
        p->v[2].col = w->colors[2];
        p->v[3].col = w->colors[3];
        p->v[4].col = w->colors[4];
        p->v[5].col = w->colors[5];
        p->v[6].col = w->colors[6];
        p->v[0].one = 1;
        p->v[1].one = 1;
        p->v[2].one = 1;
        p->v[3].one = 1;
        p->v[4].one = 1;
        p->v[5].one = 1;
        p->v[6].one = 1;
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
    goto enter; /* DEBT(FAKE): loop entered past its increment, as in the original (the loop is not loop-optimised) */ /* DEBT(GOTO): preserve ee-gcc CFG */
    do {
        s++;
    enter:
        *(u64 *)w->input[0] = s->pairs[0];
        {
            u8 *mat = lpamng->m113D0;
            XFORM1_25DFD0(w, mat, o0b);
        }
        qb = w->projected[0][3];
        if (qb <= 0.0f) {
            return;
        }
        PDIV_25DFD0(qb, o0, "$f1")
        CLIP_25DFD0(c, o0b, flag);
        if (flag & 0xC0) {
            return;
        }
        *(u64 *)w->input[1] = s->pairs[1];
        {
            u8 *mat = lpamng->m11490;
            XFORM3_25DFD0(v1, mat, o1);
        }
        PDIV_25DFD0(w->projected[0][3], o1, "$f0")
        *(u64 *)w->input[2] = s->pairs[2];
        {
            u8 *mat = lpamng->m11490;
            XFORM3_25DFD0(v2, mat, o2);
        }
        PDIV_25DFD0(w->projected[0][3], o2, "$f0")
        FTOI_25DFD0(o0, &w->current[0]);
        FTOI_25DFD0(o1, &w->current[1]);
        STEP_25DFD0(w->projected[1], w->current[1], w->current[0]);
        FTOI_25DFD0(o1, &w->current[3]);
        STEP_25DFD0(w->projected[1], w->current[3], w->current[0]);
        FTOI_25DFD0(o1, &w->current[5]);
        w->current[5].pos.x += w->current[0].pos.x;
        w->current[5].pos.y += w->current[0].pos.y;
        FTOI_25DFD0(o2, &w->current[2]);
        STEP_25DFD0(w->projected[2], w->current[2], w->current[0]);
        {
            AbmScreenPoint *d = &w->current[4];
            FTOI_25DFD0(o2, d);
            STEP_25DFD0(w->projected[2], w->current[4], w->current[0]);
            d = &w->current[6];
            FTOI_25DFD0(o2, d);
        }
        x = g_AbmapPacketBufIndex ^ 1;
        p = (AbmStripPkt *)g_AbmapGifPackets[x];
        i = 0x16;
        g6 = w->current[6].pos.y;
        r6 = w->current[6].pos.x;
        r0 = w->current[0].pos.x;
        g0 = w->current[0].pos.y;
        r = r6 + r0;
        g = g6 + g0;
        p->v[0].xy = *(s64 *)&w->previous[1];
        cnt--;
        w->current[6].pos.x = r;
        w->current[6].pos.y = g;
        p->v[0].xy2 = *(s64 *)&w->current[1];
        g_AbmapPacketBufIndex = x;
        p->v[1].xy = *(s64 *)&w->previous[2];
        p->v[1].xy2 = *(s64 *)&w->current[2];
        p->v[2].xy = *(s64 *)&w->previous[3];
        p->v[2].xy2 = *(s64 *)&w->current[3];
        p->v[3].xy = *(s64 *)&w->previous[4];
        p->v[3].xy2 = *(s64 *)&w->current[4];
        p->v[4].xy = *(s64 *)&w->previous[5];
        p->v[4].xy2 = *(s64 *)&w->current[5];
        p->v[5].xy = *(s64 *)&w->previous[6];
        p->v[5].xy2 = *(s64 *)&w->current[6];
        p->v[6].xy = *(s64 *)&w->previous[0];
        t0 = w->current[0].q;
        t1 = w->current[1].q;
        t2 = w->current[2].q;
        t3 = w->current[3].q;
        t4 = w->current[4].q;
        t5 = w->current[5].q;
        t6 = w->current[6].q;
        e = *(s64 *)&w->current[0];
        p->v[6].xy2 = e;
        /* DEBT(FAKE): empty asm (no instruction); gives the QWC constant a dependent so it is scheduled ahead of the hoisted GIF_CHCR address */
        __asm__("" : "+r"(i) : "r"(e));
        {
            while (GIF_CHCR & 0x100) {
            }
            DMA_STATUS = DMA_GIF_COMPLETE;
            DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
            DMA_GIF_QWC = i;
            r2 = 0x100;
            w->previous[0].q = t0;
            GIF_CHCR = r2;
            w->previous[1].q = t1;
            w->previous[2].q = t2;
            w->previous[3].q = t3;
            w->previous[4].q = t4;
            w->previous[5].q = t5;
            w->previous[6].q = t6;
        }
    } while (cnt != 0);
}
#undef XFORM1_25DFD0
#undef XFORM2_25DFD0
#undef XFORM3_25DFD0
#undef PDIV_25DFD0
#undef CLIP_25DFD0
#undef STEP_25DFD0
#undef FTOI_25DFD0

void abmap_send_gs_reg(s64 a, s64 b);


/* x = x + (((y - x) * fac) >> 7) on each colour byte (fac = four copies of the 0..128 blend weight) */
#define ABM950_LERP(x, y) MMI_ABM_LERP_COLOR(x, y, fac)

void AbmapDrawLinks(void) __attribute__((register_precision(s3, 128)));
void AbmapDrawLinks(void)
{
    T6_AbmDrawWork *w = abmap_alloc_draw_work(1, 0x1000);
    GlobalWork *base = lpamng;
    GlobalWork *b2;
    u8 *flag;
    WorkEnt2 *ent;
    int mask;
    int n;
    int fac;
    int t;
    u32 v;
    float f;
    long a, b;

    t = base->moveProgress * 128.0f;
    flag = base->visibleCells;
    mask = (1 << base->currentPlayer) & 0xFF;
    n = base->count2;
    ent = base->ents2;
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(fac) : "r"(t), "r"(t));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(fac) : "r"(fac), "r"(fac));
    {
        register int k __asm__("$3") = 0x3000; /* DEBT(REG) */

        w->lit.outerZ = k;
    }
    abmap_send_gs_reg(0x31000108, 0x4E);
    abmap_send_gs_reg(0x30000, 0x47);
    abmap_send_gs_reg(0x8000000044, 0x42);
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
                    w->lit.abe = 0x41;
                    {
                        int x = w->lit.unvisited[0].w[0];
                        int y = w->lit.traversed[0].w[0];

                        ABM950_LERP(x, y);
                        w->lit.colors[1] = w->lit.colors[0] = x;
                    }
                    {
                        int x = w->lit.unvisited[0].w[2];
                        int y = w->lit.traversed[0].w[2];

                        ABM950_LERP(x, y);
                        w->lit.colors[3] = w->lit.colors[2] = x;
                    }
                    {
                        int x = w->lit.traversed[1].w[3];
                        int y = w->lit.traversed[1].w[0];

                        ABM950_LERP(x, y);
                        w->lit.colors[5] = w->lit.colors[4] = x;
                    }
                    {
                        int x = w->lit.unvisited[1].w[0];
                        int y = w->lit.traversed[1].w[2];

                        ABM950_LERP(x, y);
                        w->lit.colors[6] = x;
                    }
                    AbmapDrawLinkStrip(&w->lit, ent->samples, ent->sampleCount);
                    w->lit.abe = 1;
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
#undef ABM950_LERP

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
    z0 = *(float *)&v0[2];
    dst = lpamng->gridVertices;
    cp = clip;
    clip0 = cp;
    v1p = v1;
    for (v0[1] = -2336.0f; v0[1] <= 2080.0f; v0[1] += 256.0f) {
        for (v0[0] = -2560.0f; v0[0] <= 2560.0f; v0[0] += 256.0f) {
            u8 *mtx = lpamng->m113D0;
            __asm__ volatile("lqc2     $vf27, 0x0(%0)\n"
                             "lqc2     $vf28, 0x0(%1)\n"
                             "lqc2     $vf29, 0x10(%1)\n"
                             "lqc2     $vf30, 0x20(%1)\n"
                             "lqc2     $vf31, 0x30(%1)\n"
                             "vmulax.xyzw ACC, $vf28, $vf27x\n"
                             "vmadday.xyzw ACC, $vf29, $vf27y\n"
                             "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                             "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                             "sqc2     $vf26, 0x0(%2)"
                             :
                             : "r"(v0), "r"(mtx), "r"(v1p)
                             : "memory");
            if (v1[3] > z0) {
                u32 bits;
                u32 qbits;
                u32 cflag;
                float qf;
                u64 c;

                /* DEBT(FAKE): Explicit MIPS_MFC1 keeps mfc1 in v0 instead of t3 for v1[3] perspective divide. */
                MIPS_MFC1(bits, v1[3]);
                __asm__ volatile("lqc2 $vf4, 0x0(%0)" : : "r"(v1p) : "memory");
                __asm__ volatile("qmtc2.ni %0, $vf5" : : "r"(bits));
                __asm__ volatile("vdiv Q, $vf0w, $vf5x");
                __asm__ volatile("vwaitq");
                __asm__ volatile("vmulq.xyzw $vf4, $vf4, Q");
                __asm__ volatile("vaddq.x $vf10, $vf0, Q");
                __asm__ volatile("qmfc2.ni %0, $vf10" : "=r"(qbits));
                __asm__ volatile("sqc2 $vf4, 0x0(%0)" : : "r"(v1p) : "memory");
                __asm__("mtc1 %1, %0" : "=f"(qf) : "r"(qbits));
                c = 0x44E0000044D80000ULL;
                __asm__ volatile("qmtc2.ni %0, $vf4" : : "r"(c));
                c = 0x4510000045140000ULL;
                __asm__ volatile("lqc2     $vf7, 0x0(%1)\n"
                                 "qmtc2.ni %2, $vf5\n"
                                 "ctc2.ni  $0, $vi16\n"
                                 "vsub.xy  $vf6, $vf7, $vf4\n"
                                 "vsub.xy  $vf6, $vf5, $vf7\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "vnop\n"
                                 "cfc2.ni  %0, $vi16"
                                 : "=r"(cflag)
                                 : "r"(v1p), "r"(c)
                                 : "memory");
                *cp++ = cflag & 0xC0;
                __asm__ volatile("lqc2     $vf8, 0x0(%0)\n"
                                 "vftoi4.xy $vf7, $vf8\n"
                                 "vftoi0.zw $vf7, $vf8\n"
                                 "sqc2     $vf7, 0x0(%1)"
                                 :
                                 : "r"(v1p), "r"(dst)
                                 : "memory");
                dst->q = qf;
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

/* Draws the 20x17 background grid: one textured GS quad (4 STQ/RGBAQ/XYZF2 vertices) per visible cell, sent over GIF DMA. */
typedef union { struct { int r, g, b, a; } c; u_long128 q; } AbmIVec;
typedef struct { float s, t, q, w; AbmIVec rgba; int x, y, z, f; } AbmGsVtx;
typedef struct { s64 tag[2]; AbmGsVtx v[4]; } AbmGsQuadPkt;
extern u8 *g_AbmapGridTexTable[];
void abmap_send_gs_reg(s64 a, s64 b);

void AbmapDrawGridCells(void) __attribute__((register_precision(s3, 128)));
void AbmapDrawGridCells(void)
{
    AbmIVec col;
    u8 *flag;
    u8 *tex;
    AbmGridVtx *row;
    int i, j;

    flag = lpamng->visibleCells;
    tex = g_AbmapGridTexTable[lpamng->backgroundIndex];
    tex += *(s16 *)(tex + 0x10);
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(0x31000108, 0x4E);
    abmap_send_gs_reg(0x70000, 0x47);
    abmap_send_gs_reg(0x8000000044, 0x42);
    abmap_send_gs_reg(*(s64 *)(tex + 0x10), 6);
    row = lpamng->gridVertices;
    for (i = 0; i < 17; i++) {
        AbmGridVtx *v = row;
        for (j = 0; j < 20; j++) {
            if (*flag++ != 0) {
                AbmGridVtx *v1 = v + 1;
                AbmGridVtx *v2 = v + 21;
                AbmGridVtx *v3 = v + 22;
                AbmGsQuadPkt *p;
                int qwc;
                float z;
                float fq1, fq2, fq3;
                u_long128 c;

                z = 0.0f;
                g_AbmapPacketBufIndex ^= 1;
                p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
                p->tag[0] = 0x300A400000008004;
                p->tag[1] = 0x512;
                p->v[0].x = v->x;
                p->v[0].y = v->y;
                p->v[0].z = 0x2100;
                p->v[0].f = 0x8000;
                p->v[0].t = z;
                p->v[0].s = z;
                p->v[1].x = v1->x;
                p->v[0].q = v->q;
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
                p->v[0].w = z;
                p->v[1].t = z;
                c = col.q;
                fq1 = v1->q;
                p->v[1].w = z;
                p->v[1].q = fq1;
                p->v[1].s = fq1;
                p->v[2].s = z;
                p->v[0].rgba.q = c;
                fq2 = v2->q;
                p->v[2].w = z;
                p->v[2].q = fq2;
                p->v[2].t = fq2;
                p->v[3].rgba.q = c;
                fq3 = v3->q;
                p->v[3].w = z;
                p->v[3].q = fq3;
                p->v[3].t = fq3;
                p->v[3].s = fq3;
                /* DEBT(FAKE): empty asm (no instruction) keeps the last two colour stores behind the
                 * vertex 3 ST stores; the scheduler otherwise hoists the store that ends c's life. */
                __asm__("" : "+r"(p));
                p->v[1].rgba.q = c;
                p->v[2].rgba.q = c;
                qwc = 13;
                while (GIF_CHCR & 0x100) {
                }
                DMA_STATUS = DMA_GIF_COMPLETE;
                DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
                DMA_GIF_QWC = qwc;
                GIF_CHCR = 0x100;
            }
            v++;
        }
        row += 21;
    }
    abmap_free_gif_buffers();
}


/* Scrolling overlay on the 20x17 background grid: two textured GS quads per visible cell (STQ scaled by the vertex q on VU0). */
typedef struct { s64 tag[2]; AbmGsVtx v[4]; } AbmGsQuad;
typedef struct { AbmGsQuad a, b; } AbmGsQuad2Pkt;
extern u8 g_AbmapGridShapeData[];

void AbmapDrawGridMarks(void) __attribute__((register_precision(s3, 128)));
void AbmapDrawGridMarks(void)
{
    AbmIVec col;
    float st[8][4] __attribute__((aligned(16)));
    u8 *flag;
    u8 *tex;
    AbmGridVtx *row;
    int i, j;
    int ni;
    AbmGridVtx *next;
    s64 ta, tb;
    int zf;
    float a, b, c, a2, b2, c2;
    float *s0, *s1, *s2, *s3, *s4, *s5, *s6, *s7;

    flag = lpamng->visibleCells;
    {
        u8 *base = g_AbmapGridShapeData;
        tex = base + *(s16 *)(base + 0x10);
    }
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    a = (float)(lpamng->frameCounter & 0x1FF) * (1.0f / 256.0f) - 1.0f;
    st[0][0] = a;
    st[0][1] = a;
    a2 = a + 2.0f;
    st[1][0] = a2;
    st[1][1] = a;
    st[2][0] = a;
    st[2][1] = a2;
    st[3][0] = a2;
    st[3][1] = a2;
    st[0][2] = st[1][2] = st[2][2] = st[3][2] = 1.0f;
    st[0][3] = st[1][3] = st[2][3] = st[3][3] = 0.0f;
    b = 1.0f - a;
    c = b + 0.5f;
    st[4][0] = b;
    st[4][1] = c;
    b2 = b + 2.0f;
    st[5][0] = b2;
    st[5][1] = c;
    st[6][0] = b;
    c2 = c + 2.0f;
    st[6][1] = c2;
    st[7][0] = b2;
    st[7][1] = c2;
    st[4][2] = st[5][2] = st[6][2] = st[7][2] = 1.0f;
    st[4][3] = st[5][3] = st[6][3] = st[7][3] = 0.0f;
    abmap_alloc_gif_buffers();
    abmap_send_gs_reg(0x131000108, 0x4E);
    abmap_send_gs_reg(0x70000, 0x47);
    abmap_send_gs_reg(0x8000000068, 0x42);
    abmap_send_gs_reg(*(s64 *)(tex + 0x10), 6);
    row = lpamng->gridVertices;
    /* DEBT(ORDER): the GIF tags, the Z value and the eight ST vector addresses are loop invariants the original kept
     * in registers (or rematerialised) across both loops; with one macro per VU0 instruction the loop is too long
     * for the loop optimiser to hoist them itself, so they are named here. */
    ta = 0x302A400000000004;
    tb = 0x302A400000008004;
    zf = 0x2000;
    s0 = st[0];
    s1 = st[1];
    s2 = st[2];
    s3 = st[3];
    s4 = st[4];
    s5 = st[5];
    s6 = st[6];
    s7 = st[7];
    for (i = 0; i < 17; ) {
        AbmGridVtx *v = row;

        ni = i + 1;
        next = row + 21;
        for (j = 0; j < 20; j++) {
            if (*flag++ != 0) {
                AbmGridVtx *v1 = v + 1;
                AbmGridVtx *v2 = v + 21;
                AbmGridVtx *v3 = v + 22;
                AbmGsQuad2Pkt *p;
                int qwc;
                float fa;
                /* DEBT(REG): q is loaded into $f1 for the first and third vertex of the second quad */
                register float fb __asm__("$f1");
                AbmGsVtx *d0, *d1, *d2, *d3, *d4, *d5, *d6, *d7;

                g_AbmapPacketBufIndex ^= 1;
                p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
                p->a.tag[0] = ta;
                p->a.tag[1] = 0x512;
                p->a.v[0].x = p->b.v[0].x = v->x;
                p->a.v[0].y = p->b.v[0].y = v->y;
                p->a.v[0].z = p->b.v[0].z = zf;
                p->a.v[0].f = p->b.v[0].f = 0;
                p->b.tag[0] = tb;
                p->b.tag[1] = 0x512;
                p->a.v[1].x = p->b.v[1].x = v1->x;
                p->a.v[1].y = p->b.v[1].y = v1->y;
                p->a.v[1].z = p->b.v[1].z = zf;
                p->a.v[1].f = p->b.v[1].f = 0;
                p->a.v[2].x = p->b.v[2].x = v2->x;
                p->a.v[2].y = p->b.v[2].y = v2->y;
                p->a.v[2].z = p->b.v[2].z = zf;
                p->a.v[2].f = p->b.v[2].f = 0;
                p->a.v[3].x = p->b.v[3].x = v3->x;
                p->a.v[3].y = p->b.v[3].y = v3->y;
                p->a.v[3].z = p->b.v[3].z = zf;
                p->a.v[3].f = p->b.v[3].f = 0;

                fa = v->q;
                d0 = &p->a.v[0];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5\n"
                                 "vmulx.xyz $vf4, $vf4, $vf5x"
                                 :
                                 : "r"(s0), "r"(fa)
                                 : "memory");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d0) : "memory");
                fa = v1->q;
                d1 = &p->a.v[1];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s1), "r"(fa)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d1) : "memory");
                fa = v2->q;
                d2 = &p->a.v[2];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s2), "r"(fa)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d2) : "memory");
                fa = v3->q;
                d3 = &p->a.v[3];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s3), "r"(fa)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d3) : "memory");
                fb = v->q;
                d4 = &p->b.v[0];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s4), "r"(fb)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d4) : "memory");
                fa = v1->q;
                d5 = &p->b.v[1];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s5), "r"(fa)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d5) : "memory");
                fb = v2->q;
                d6 = &p->b.v[2];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s6), "r"(fb)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d6) : "memory");
                fa = v3->q;
                d7 = &p->b.v[3];
                __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                                 "qmtc2.ni %1, $vf5"
                                 :
                                 : "r"(s7), "r"(fa)
                                 : "memory");
                __asm__ volatile("vmulx.xyz $vf4, $vf4, $vf5x");
                __asm__ volatile("sqc2     $vf4, 0(%0)" : : "r"(d7) : "memory");

                p->a.v[0].rgba.q = p->a.v[1].rgba.q = p->a.v[2].rgba.q = p->a.v[3].rgba.q =
                    p->b.v[0].rgba.q = p->b.v[1].rgba.q = p->b.v[2].rgba.q = p->b.v[3].rgba.q = col.q;
                qwc = 26;
                while (GIF_CHCR & 0x100) {
                }
                /* DEBT(ORDER): addresses and constants are named before the stores so that the same ones as in the
                 * original stay in registers across the loops */
                {
                    volatile u32 *stat = &DMA_STATUS; /* volatile: DMA D_STAT (HW MMIO) */
                    volatile u32 *madr = &DMA_GIF_MADR; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
                    volatile u32 *cp = &GIF_CHCR; /* volatile: DMA D2_CHCR (GIF) (HW MMIO) */
                    volatile u32 *qp = &DMA_GIF_QWC; /* volatile: DMA D2_QWC (GIF) (HW MMIO) */
                    u32 hi = 0x80000000;
                    u32 four = 4;

                    *stat = four;
                    *madr = (u32)p | hi;
                    *qp = qwc;
                    *cp = 0x100;
                }
            }
            v++;
        }
        i = ni;
        row = next;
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
    int flags;
    GlobalWork **manager = &lpamng;
    SaveMenu *menu = MsGetSaveMenu();

    param.flags = 0x34;
    flags = 0x01F00000;
    view = viewMatrix;
    param.color.packed = 0x40808080;
    param.workBuffer = (void *)flags;
    param.secondMatrix = placementMatrix;
    param.specular = 0;
    param.x0A = 0;
    param.geometry.tables.normals = 0;
    param.geometry.tables.points = 0;
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.x40 = 0;
    param.matrix = view;
    param.lightPositions = 0;
    param.lightColors = 0;
    param.localMatrix = modelMatrix;
    MMI_ZERO_MAT4(placementMatrix);
    placementMatrix[14] = 16640.0f;
    placementMatrix[15] = 1.0f;
    sceVu0UnitMatrix(modelMatrix);
    sceVu0MulMatrix(view, (u8 *)(*manager) + 0x113D0, modelMatrix);
    if (((menu->options.flags >> 14) & 3) != 2) {
        param.drawId = 0x44;
        op1_md_draw((OmdH *)g_AbmapMapBoardModel, &param);
    } else {
        param.drawId = 0x48;
        op1_md_draw((OmdH *)g_AbmapMapBoardModelAlt, &param);
    }
}

typedef struct { int x, y, pad, valid; } Pos25F898;
typedef struct { s64 tag[2]; int v[8][4]; } Pkt25F898;
extern u32 g_AbmapChrRingColorTable[];
extern u8 g_AbmapChrRingModel[];
int MsGetSaveConfigEnglish(void);

#define QUAD(A0, A1, R0, R1) \
    p->v[3][0] = (A0); \
    p->v[3][1] = y0; \
    p->v[5][0] = (R0); \
    p->v[5][1] = (A1); \
    p->v[7][0] = (R1); \
    p->v[7][1] = (A1); \

void abmap_draw_chr_rings_and_labels(void) __attribute__((register_precision(s3, 128)));
void abmap_draw_chr_rings_and_labels(void)
{
    Pos25F898 pos[8];
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    OpMdDrawReq param;
    u8 pad[0x80];
    AbmPlainStrip *w;
    u8 *base;
    AbmGridPoint *e;
    Pos25F898 *pp;
    register float *view __asm__("$23"); /* DEBT(REG): preserve the view matrix across model draws */
    register float *model __asm__("$21"); /* DEBT(REG): keep the model matrix base live across draws */
    float *placement;
    int key;
    float *vp;
    u32 *tblp;
    u32 ang;
    u32 ang0;
    register int flags __asm__("$6"); /* DEBT(REG): materialize the work buffer address before packet setup */
    int k = sizeof(AbmGridPoint);
    int i, n;
    float z;
    float z4;
    register u32 hi16 __asm__("$22"); /* DEBT(REG): reuse the high offset across both rendering passes */
    int alpha;

    w = &abmap_alloc_draw_work(0xC1, 0x7000)->plain;
    base = (u8 *)lpamng;
    {
        u8 *record = base + lpamng->currentPlayer * k;
        key = ((AbmGridPoint *)(record + offsetof(GlobalWork, points)))->nodeIndex;
    }
    flags = 0x01F00000;
    param.workBuffer = (void *)flags;
    param.specular = 0;
    ang0 = (*(u16 *)(base + offsetof(GlobalWork, frameCounter)) << 11) & 0xFFFF;
    e = lpamng->points;
    {
        void **normals = &param.geometry.tables.normals;
        *normals = 0;
    }
    view = viewMatrix;
    param.drawId = 0x48;
    placement = placementMatrix;
    param.x0A = 0;
    {
        T6_LtPt **points = &param.geometry.tables.points;
        *points = 0;
    }
    param.textureOffsets.packed = 0;
    param.uv.packed = 0;
    param.x40 = 0;
    param.matrix = view;
    param.secondMatrix = placement;
    param.localMatrix = 0;
    param.lightPositions = 0;
    param.lightColors = 0;
    MMI_ZERO_MAT4(placement);
    placementMatrix[14] = 28672.0f;
    placementMatrix[15] = 1.0f;
    model = modelMatrix;
    MMI_ZERO_MAT4(model);
    modelMatrix[14] = 0.0f;
    {
        register float *x __asm__("$2"); /* DEBT(REG): hold the projected vertex address during flag setup */
        int c;
        u32 thi;

        x = w->projected[0];
        c = 0x24;
        __asm__("" :  : "r"(x), "r"(c), "r"(ang)); /* DEBT(ORDER): no instruction; both temporaries are set up first */
        /* DEBT(FAKE): the original loads the two halves of the table address apart (lui here, addiu before the loop) */
        __asm__("lui %0, %%hi(g_AbmapChrRingColorTable)" : "=r"(thi));
        __asm__(""); /* DEBT(ORDER): keep flags live through the split table address load */
        vp = x;
        z = 0.0f;
        hi16 = 0x10000;
        param.flags = c;
        ang = ang0;
        modelMatrix[15] = 1.0f;
        __asm__("addiu %0, %1, %%lo(g_AbmapChrRingColorTable)" : "=r"(tblp) : "r"(thi));
    }
    for (n = 0; n < 8; n++, e++, ang += 0x2000, tblp++) {
        if (e->radius > z) {
            u8 *mat;
            float s;
            int a;
            float f;

            if (key == e->nodeIndex) {
                int last = 7;

                if (n != ((u8 *)lpamng + hi16)[0x156C] && n != last) {
                    continue;
                }
            }
            param.color.packed = *tblp;
            a = (int)((eff_sin_t[(ang >> 4) & 0xFFF] + 1.0f) * 16.0f) + 0x60;
            param.color.channel[3] = a;
            f = *(float *)((u8 *)lpamng + hi16 + 0x15A4);
            if (f < 1.0f) {
                param.color.channel[3] = (int)((float)(a & 0xFF) * f);
            }
            s = e->radius * 0.00125f;
            mat = lpamng->m113D0;
            *(u64 *)&modelMatrix[12] = *(u64 *)&e->x; /* DEBT(CAST): Copy the two position floats in one 64-bit transfer. */
            modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
            __asm__ volatile("lqc2 $vf28, 0(%0)" : : "r"(mat) : "memory");
            __asm__ volatile("lqc2 $vf29, 0x10(%0)" : : "r"(mat) : "memory");
            __asm__ volatile("lqc2 $vf30, 0x20(%0)" : : "r"(mat) : "memory");
            __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(mat) : "memory");
            __asm__ volatile("lqc2 $vf24, 0(%0)" : : "r"(model) : "memory");
            __asm__ volatile("lqc2 $vf25, 0x10(%0)" : : "r"(model) : "memory");
            __asm__ volatile("lqc2 $vf26, 0x20(%0)" : : "r"(model) : "memory");
            __asm__ volatile("lqc2 $vf27, 0x30(%0)" : : "r"(model) : "memory");
            __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf24x");
            __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf24y");
            __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf24z");
            __asm__ volatile("vmaddw.xyzw $vf24, $vf31, $vf24w");
            __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf25x");
            __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf25y");
            __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf25z");
            __asm__ volatile("vmaddw.xyzw $vf25, $vf31, $vf25w");
            __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf26x");
            __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf26y");
            __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf26z");
            __asm__ volatile("vmaddw.xyzw $vf26, $vf31, $vf26w");
            __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf27x");
            __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf27y");
            __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf27z");
            __asm__ volatile("vmaddw.xyzw $vf27, $vf31, $vf27w");
            __asm__ volatile("sqc2 $vf24, 0(%0)" : : "r"(view) : "memory");
            __asm__ volatile("sqc2 $vf25, 0x10(%0)" : : "r"(view) : "memory");
            __asm__ volatile("sqc2 $vf26, 0x20(%0)" : : "r"(view) : "memory");
            __asm__ volatile("sqc2 $vf27, 0x30(%0)" : : "r"(view) : "memory");
            op1_md_draw((OmdH *)g_AbmapChrRingModel, &param);
        }
    }
    abmap_send_gs_reg(0x3F80000080FFFFFF, 1);
    {

        float *v2;

        pp = pos;
        v2 = vp;
        e = lpamng->points;
        for (n = 7; n != 0; pp++, e++, n--) {
            u8 *mat = lpamng->m113D0;
            float *v = e->v10;
            float f;

            __asm__("" : : "r"(view), "r"(model), "r"(hi16), "r"(w), "r"(w)); /* DEBT(ORDER): keep both matrix bases and the scratch buffer live across projection */
            VU0_ABM_APPLY_POINT(v2, mat, v);
            f = e->radius;
            pp->valid = 0;
            if (f > 0.0f) {
                if (w->projected[0][3] > 0.0f) {
                    u32 cflag;
                    u64 c;

                    __asm__ volatile("mfc1     $3, %1\n"
                                     "lqc2     $vf4, 0(%0)\n"
                                     "qmtc2.ni $3, $vf5\n"
                                     "vdiv     Q, $vf0w, $vf5x\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf4, $vf4, Q\n"
                                     "sqc2     $vf4, 0(%0)"
                                     :
                                     : "r"(v2), "f"(w->projected[0][3])
                                     : "$3", "memory");
                    c = 0x44E0000044D80000ULL;
                    __asm__ volatile("qmtc2.ni %0, $vf4" : : "r"(c));
                    c = 0x4510000045140000ULL;
                    __asm__ volatile("lqc2     $vf7, 0(%1)\n"
                                     "qmtc2.ni %2, $vf5\n"
                                     "ctc2.ni  $0, $vi16\n"
                                     "vsub.xy  $vf6, $vf7, $vf4\n"
                                     "vsub.xy  $vf6, $vf5, $vf7\n"
                                     "vnop\n"
                                     "vnop\n"
                                     "vnop\n"
                                     "vnop\n"
                                     "vnop\n"
                                     "cfc2.ni  %0, $vi16"
                                     : "=r"(cflag)
                                     : "r"(v2), "r"(c)
                                     : "memory");
                    if ((cflag & 0xC0) == 0) {
                        VU0_ABM_FTOI4XY(w->previous, v2);
                        pp->x = (w->previous[0].x + e->labelOffsetX16) >> 4;
                        pp->y = (w->previous[0].y + e->labelOffsetY16) >> 4;
                        pp->valid = 1;
                    }
                }
            }
        }
    }
    alpha = (int)(lpamng->f115A4 * 128.0f) & 0xFF;
    e = lpamng->points;
    pp = pos;
    n = 7;
    i = 0;
    abmap_send_gs_reg(0x8000000044, 0x42);
    for (; n != 0; pp++, e++, i++, n--) {
        if (e->radius > 0.0f && pp->valid != 0) {
            Pkt25F898 *p;
            int x, y, x0, y0, dx, dw, dh;
            u8 *q;
            u8 *b2;
            int qwc;

            p = g_AbmapGifPackets[g_AbmapPacketBufIndex ^= 1];
            p->tag[0] = 0x2026400000008004;
            p->tag[1] = 0x51;
            q = (u8 *)p->v[1];
            VU0_ABM_FTOI4XY(q, vp);
            x = p->v[1][0];
            y = p->v[1][1];
            p->v[3][0] = x + e->labelOffsetX16;
            b2 = (u8 *)lpamng;
            p->v[3][1] = y + e->labelOffsetY16;
            p->v[5][0] = x;
            p->v[5][1] = y + 0x10;
            p->v[7][0] = x + e->labelOffsetX16;
            p->v[7][1] = y + e->labelOffsetY16 + 0x10;
            p->v[1][2] = p->v[3][2] = p->v[5][2] = p->v[7][2] = 0x7000;
            p->v[1][3] = p->v[3][3] = p->v[5][3] = p->v[7][3] = 0;
            p->v[0][3] = p->v[2][3] = p->v[4][3] = p->v[6][3] = alpha;
            if (i == b2[0x1156C]) {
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
            switch (e->placement & 3) {
            case 0:
                QUAD(x0 + dx, y0 - dh, x0 + dw, x0 + dx + dw);
                break;
            case 1:
                QUAD(x0 - dx, y0 - dh, x0 - dw, x0 - dx - dw);
                break;
            case 2:
                QUAD(x0 - dx, y0 + dh, x0 - dw, x0 - dx - dw);
                break;
            case 3:
                QUAD(x0 + dx, y0 + dh, x0 + dw, x0 + dx + dw);
                break;
            }
            qwc = 9;
            while (GIF_CHCR & 0x100) {
            }
            {
                volatile u32 *madr = &DMA_GIF_MADR; /* volatile: DMA D2_MADR (GIF) (HW MMIO) */
                DMA_STATUS = DMA_GIF_COMPLETE;
                *madr = DMA_SCRATCHPAD_ADDR(p);
            }
            DMA_GIF_QWC = qwc;
            GIF_CHCR = 0x100;
        }
    }
    e = lpamng->points;
    z4 = 0.0f;
    n = 7;
    pp = pos;
    for (; n != 0; pp++, e++, n--) {
        if (e->radius > z4 && pp->valid != 0) {
            if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                abmap_draw_mes_font1612_wot(e->name, pp->x + e->textOffsetX - 0x700, pp->y + e->textOffsetY - 0x730);
            } else {
                abmap_draw_mes_font_wot(e->name, pp->x + e->textOffsetX - 0x700, pp->y + e->textOffsetY - 0x730);
            }
        }
    }
    abmap_free_draw_work();
}

#undef QUAD


extern u64 g_GsEnvScissorEntry;
extern u8 g_AbmapChrPanelShapePrimary[];
extern u8 g_AbmapChrPanelShapeSecondary[];
void *TOAdpFacePlySmnSprite(void *list, int a, int b, int c, int d, int e, int f, int g);
void abmap_draw_window_bg(int x0, int y0, int x1, int y1);
void abmap_draw_shape(void *p, float x, float y, float z);
void abmap_draw_value_right(int val, int x, int y, int z);

void AbmapDrawChrFace(int x, int y) __attribute__((register_precision(s3, 128)));
void AbmapDrawChrFace(int x, int y)
{
    u8 mode;
    int off;
    u8 *p;

    abmap_packet_add_gs_reg(0x44, 0x42);
    mode = lpamng->portraitSlideMode;
    if (mode == 1) {
        off = (lpamng->portraitSlideStep * 0x5B) / 4 - 0x50;
    anim:
        if (++lpamng->portraitSlideStep >= 5) {
            lpamng->portraitSlideMode = 0;
            goto draw_normal; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        {
            int x0 = (x >= 0) ? x : 0;
            int x1 = (x + 0x5C < 0x200) ? (x + 0x5C) : 0x1FF;
            u64 sc = (u64)x0 | ((u64)x1 << 16) | ((u64)y << 32) | ((u64)(y + 0x61) << 48);

            abmap_packet_add_gs_reg(sc, 0x40);
            p = g_pppPacketPtr;
            g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->previousPlayer, x, y, 0x80, 0x80, 0x80, lpamng->f11569);
            op_packet_add_ot_after_ppp(p, (g_pppPacketPtr - p) >> 4, 1, 0);
            p = g_pppPacketPtr;
            g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->currentPlayer, x + off, y, 0x80, 0x80, 0x80, lpamng->f11569);
            op_packet_add_ot_after_ppp(p, (g_pppPacketPtr - p) >> 4, 1, 0);
            abmap_packet_add_gs_reg(g_GsEnvScissorEntry, 0x40);
            return;
        }
    } else if (mode == 2) {
        off = -(lpamng->portraitSlideStep * 0x5B) / 4 + 0x50;
        goto anim; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
draw_normal:
    p = g_pppPacketPtr;
    g_pppPacketPtr = TOAdpFacePlySmnSprite(p + 0x10, lpamng->currentPlayer, x, y, 0x80, 0x80, 0x80, lpamng->f11569);
    op_packet_add_ot_after_ppp(p, (g_pppPacketPtr - p) >> 4, 1, 0);
}

void AbmapDrawChrPanel(void) __attribute__((register_precision(s3, 128)));
void AbmapDrawChrPanel(void)
{
    int w;
    int h;
    int pos;

    if (lpamng->windowSliding != 0) {
        if (lpamng->windowSide == 0) {
            pos = lpamng->windowSlideStep * 0x28 + 0x20;
        } else {
            pos = (3 - lpamng->windowSlideStep) * 0x28 + 0x20;
        }
        if (++lpamng->windowSlideStep >= 4) {
            GlobalWork *p = lpamng;
            p->windowSliding = 0;
            p->windowSlideStep = 0;
        }
    } else {
        pos = (lpamng->windowSide != 0) ? 0 : 0xA0;
    }
    if (pos > 0) {
        u8 *name;
        int x = pos - 2;
        int x2 = pos - 0xD;

        abmap_draw_window_bg(0, 0x33, x2, 0x58);
        abmap_draw_window_bg(0, 0xBF, x2, 0xE3);
        abmap_draw_shape(g_AbmapChrPanelShapePrimary, (float)x, 151.0f, 29440.0f);
        AbmapDrawChrFace(pos - 0x82, 0x5A);
        name = TOGetSaveChrName(lpamng->currentPlayer);
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 + 0x50;
            abmap_draw_mes_font_default(name, x - hw, 0x3B);
        }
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
        name = TOGetSaveChrName(lpamng->currentPlayer);
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 - 0x52;
            abmap_draw_mes_font_default(name, x - hw, 0x3B);
        }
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

    p->dmatag = 0x70000003;
    p->giftag = 0x2000000000008001UL;
    p->regs = 0xEE;
    p->zbuf_data = 0x131000108UL;
    p->zbuf_reg = 0x4E;
    p->test_data = 0;
    p->test_reg = 0x47;
    op_packet_add_wot((OpChain10 *)p, 4, 1, 0);
}

void abmap_push_gs_env(void)
{
    GsEnvPacket *p = (GsEnvPacket *)g_pppPacketPtr;

    g_pppPacketPtr += sizeof(GsEnvPacket);
    *p = g_GsEnvInitPacket;
    op_packet_add_ot_after_ppp(p, 11, 1, 0);
}

void abmap_push_zbuf_packet(void)
{
    AbmGsZbufPkt *p = (AbmGsZbufPkt *)g_pppPacketPtr;

    g_pppPacketPtr += sizeof(AbmGsZbufPkt);
    p->dmatag = 0x70000003;
    p->giftag = 0x2000000000008001UL;
    p->regs = 0xEE;
    p->zbuf_data = 0x131000108UL;
    p->zbuf_reg = 0x4E;
    p->test_data = 0x30000;
    p->test_reg = 0x47;
    op_packet_add_ot_after_ppp(p, 4, 1, 0);
}

void AbmapDrawGridTexture(int a, int b)
{
    s64 *p;
    int *w;
    int qwc;

    abmap_alloc_gif_buffers();
    g_AbmapPacketBufIndex ^= 1;
    p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
    w = (int *)p;
    p[0] = 0x6023400000008001;
    p[1] = 0x55EEEE;
    p[2] = 0x31000108;
    p[3] = 0x4E;
    p[4] = 0x30000;
    p[5] = 0x47;
    p[6] = 0x44;
    p[7] = 0x42;
    p[8] = (s64)a << 24;
    p[9] = 1;
    w[20] = 0x7000;
    w[21] = 0x7300;
    w[24] = 0x9000;
    w[25] = 0x8D00;
    w[26] = w[22] = b;
    w[23] = 0;
    w[27] = 0;
    qwc = 7;
    while (GIF_CHCR & 0x100) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
    DMA_GIF_QWC = qwc;
    GIF_CHCR = 0x100;
    abmap_free_gif_buffers();
}

void abmap_draw_fade_overlay(void) {
    float f = lpamng->f11598;

    if (f != 1.0f) {
        AbmapDrawGridTexture((int)((1.0f - f) * 128.0f), 0x4300);
    }
}

void eiAbmDrawImmediate(void)
{
    g_pppPacketPtr = (u8 *)0x01F20000;
    abmap_send_gs_env();
    abmap_send_zbuf_packet();
    AbmapProjectGrid();
    AbmapDrawGridCells();
    op_oef2_tex_clut_cue_multi((struct Oef2Hdr *)g_AbmapOef, 0, 1, 0x100);
    op_oef2_tex_clut_cue_trans(0x100);
    AbmapDrawMap();
    op_oef2_tex_clut_cue_multi((struct Oef2Hdr *)g_AbmapOef, 2, 2, 0x100);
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
