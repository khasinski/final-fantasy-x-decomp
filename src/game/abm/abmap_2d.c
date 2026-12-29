/* tu_281 0x256098-0x258140: low; ~abmap (config/tu_map.tsv) */
/* Helpers of the Sphere Grid screen, used by the other files of abm/. Three groups: 2D drawing (GS registers,
 * rectangles, window frames, text, icons, values and the notice line), access to the data of nodes, spheres and texts
 * plus the pad reader, and the test which nodes a sphere item can be used on. It also starts the particle effects
 * shown on a node. */
#include "common.h"
#include "ffx/abmap_ids.h"
#include "ffx/battle_ids.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_sound.h"
#include "ffx/op_pad.h"
#include "ffx/particle_step.h"
#include "ffx/gs_regs.h"
#include "ffx/particle_slot.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"

#include "ffx/particle_vector.h"
#include "ffx/op_sif_ext.h"

enum {
    ABM_GIF_BUFFER_BYTES = 0x200,
    ABM_DMA_START = 0x100,
    ABM_RECT_DEPTH = 0xffff00,
    ABM_NOTICE_SLOT = 7,
    ABM_REPEAT_DELAY = 6,
    ABM_SLOW_REPEAT_PERIOD = 3
};

/* No caller found. The original passes no arguments, so both functions use what is in the registers.
 * The second one is a tail call: ee-gcc makes it only from a direct call. */
EE_ONLY(void _tail_spline_get_near_point(void) __asm__("spline_get_near_point");)
void abmap_spline_get_near_point(void)
{
    EE_ONLY(EE_PROTO(float (*)(void), spline_get_near_point_init)();)
    EE_ONLY(_tail_spline_get_near_point();)
}

void func_002560B8(void) {
}

void abmap_copy_to_save_ram_hook_stub(void) {
}

void func_002560C8(void) {
}

void abmap_start_effect_part(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    g_PppCurrentHeapMgr = g_AbmapHeapMgr;
    _pppStartPart(o, 0x1000, DISC_PTR(PppPdt, g_AbmapPppPartTable[id]), 1);
    o->pose.angles[0] = rx;
    o->pose.angles[1] = ry;
    o->pose.position.x = x;
    o->pose.angles[2] = rz;
    o->pose.position.y = y;
    o->pose.position.z = z;
    o->pose.scale[0] = sx;
    o->pose.scale[1] = sy;
    o->pose.scale[2] = sz;
    o->pose.position.w = 1.0f;
    o->slotIndex = 1;
    o->pose.angles[3] = 1;
    o->pose.scale[3] = 1.0f;
}

void abmap_run_effect_part(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
        sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
        g_PppCurrentHeapMgr = g_AbmapHeapMgr;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void func_00256278(void) {
}

extern char g_AbmapDumpMatrixFmt[];

void dumpMatrix(char *name, float *m)
{
    printf(g_AbmapDumpMatrixFmt, name,
                  m[0], m[1], m[2], m[3],
                  m[4], m[5], m[6], m[7],
                  m[8], m[9], m[10], m[11],
                  m[12], m[13], m[14], m[15]);
}

int *abmap_copy_words(int *dst, int *src, int n)
{
    while (n--) {
        *dst++ = *src++;
    }
    return dst;
}

int *abmap_fill_words(void *dst_, int val, int n)
{
    int *dst = dst_;

    while (n--) {
        *dst++ = val;
    }
    return dst;
}

int abmap_strlen(char *s)
{
    int n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}

void abmap_clear_lights(void)
{
    Vec4 *p1;
    Vec4 *p2;

    p1 = lpamng->lightColors;
    MMI_ZERO_MAT4(p1);
    p2 = lpamng->lightPositions;
    MMI_ZERO_MAT4(p2);
    lpamng->lightPositions[0].w =
    lpamng->lightPositions[1].w =
    lpamng->lightPositions[2].w =
    lpamng->lightPositions[3].w = 1.0f;
}

int abmap_get_node_cell(AbmNode *e)
{
    return (e->x - ABM_GRID_LEFT) / ABM_CELL_SIZE + (e->y - ABM_GRID_TOP) / ABM_CELL_SIZE * ABM_GRID_COLS;
}

void abmap_set_node_cell(AbmNode *e)
{
    e->cell = abmap_get_node_cell(e);
}

void abmap_set_link_cells(AbmLink *r)
{
    r->cellA = abmap_get_node_cell(&lpamng->nodes[r->nodeA]);
    r->cellB = abmap_get_node_cell(&lpamng->nodes[r->nodeB]);
}

void abmap_alloc_gif_buffers(void)
{
    g_AbmapGifPackets[0] = op_spr_alloc(ABM_GIF_BUFFER_BYTES);
    g_AbmapGifPackets[1] = op_spr_alloc(ABM_GIF_BUFFER_BYTES);
}

void abmap_free_gif_buffers(void)
{
    while (DMA_GIF_CHANNEL->chcr.word & ABM_DMA_START) {
    }
    op_spr_free(ABM_GIF_BUFFER_BYTES);
    op_spr_free(ABM_GIF_BUFFER_BYTES);
}

void abmap_send_gs_reg(s64 value, s64 reg)
{
    s64 *p;
    int qwc;

    g_AbmapPacketBufIndex ^= 1;
    p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
    p[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    p[1] = GIF_REG_AD;
    qwc = 2;
    p[2] = value;
    p[3] = reg;
    while (DMA_GIF_CHANNEL->chcr.word & ABM_DMA_START) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
    DMA_GIF_QWC = qwc;
    DMA_GIF_CHANNEL->chcr.word = ABM_DMA_START;
}

void abmap_send_line(int x0, int y0, int x1, int y1, s64 rgba)
{
    s64 *p;
    int *w;
    int qwc;

    g_AbmapPacketBufIndex ^= 1;
    p = g_AbmapGifPackets[g_AbmapPacketBufIndex];
    w = (int *)p;
    p[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_LINE, 0, 3);
    p[1] = GIF_REGS3(GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_XYZ2);
    p[2] = rgba;
    p[3] = GS_REG_RGBAQ;
    w[8] = x0;
    w[9] = y0;
    w[12] = x1;
    w[13] = y1;
    w[10] = ABM_RECT_DEPTH;
    w[14] = ABM_RECT_DEPTH;
    w[11] = 0;
    w[15] = 0;
    qwc = 4;
    while (DMA_GIF_CHANNEL->chcr.word & ABM_DMA_START) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(p);
    DMA_GIF_QWC = qwc;
    DMA_GIF_CHANNEL->chcr.word = ABM_DMA_START;
}

void abmap_draw_rect_outline(int x0, int y0, int x1, int y1, s64 color)
{
    s64 *q = (s64 *)g_pppPacketPtr;
    u32 *w = (u32 *)q;

    g_pppPacketPtr = (u8 *)(q + 18);
    q[2] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_LINE_STRIP | GS_PRIM_BLEND, 0, 7);
    q[3] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_XYZ2) |
           (GIF_REGS3(GIF_REG_XYZ2, GIF_REG_XYZ2, GIF_REG_XYZ2) << 16);
    q[4] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    q[5] = GS_REG_ALPHA_1;
    q[6] = color;
    q[7] = GS_REG_RGBAQ;
    w[32] = w[16] = (x0 << 4) + ABM_X16;
    w[33] = w[17] = (y0 << 4) + ABM_Y16;
    w[24] = (x1 << 4) + ABM_X16;
    w[25] = (y1 << 4) + ABM_Y16;
    w[20] = (x1 << 4) + ABM_X16;
    w[21] = (y0 << 4) + ABM_Y16;
    w[28] = (x0 << 4) + ABM_X16;
    w[29] = (y1 << 4) + ABM_Y16;
    w[18] = w[22] = w[26] = w[30] = w[34] = ABM_RECT_DEPTH;
    w[19] = w[23] = w[27] = w[31] = w[35] = 0;
    op_packet_add_ot_after_ppp(q, 9, 1, 0);
}

void abmap_draw_filled_rect(int x0, int y0, int x1, int y1, s64 color)
{
    s64 *q = (s64 *)g_pppPacketPtr;
    u32 *w = (u32 *)q;

    g_pppPacketPtr = (u8 *)(q + 12);
    q[2] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_BLEND, 0, 4);
    q[3] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_XYZ2);
    q[4] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    q[5] = GS_REG_ALPHA_1;
    q[6] = color;
    q[7] = GS_REG_RGBAQ;
    w[16] = (x0 << 4) + ABM_X16;
    w[17] = (y0 << 4) + ABM_Y16;
    w[18] = ABM_RECT_DEPTH;
    w[19] = 0;
    w[20] = (x1 << 4) + ABM_X16;
    w[21] = (y1 << 4) + ABM_Y16;
    w[22] = ABM_RECT_DEPTH;
    w[23] = 0;
    op_packet_add_ot_after_ppp(q, 6, 1, 0);
}

void op_packet_add_ot_model(void *p, int qwc, int priority, int unused);

void abmap_draw_gradient_rect(int x0, int y0, int x1, int y1, u64 c0, u64 c1, u64 c2, u64 c3, int z)
{
    s64 *q = (s64 *)g_pppPacketPtr;
    u32 *w = (u32 *)q;

    g_pppPacketPtr = (u8 *)(q + 22);
    q[2] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 9);
    q[3] = GIF_REG_AD | (GIF_REGS4(GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_AD, GIF_REG_XYZ2) << 4) |
           (GIF_REGS4(GIF_REG_AD, GIF_REG_XYZ2, GIF_REG_AD, GIF_REG_XYZ2) << 20);
    q[4] = SCE_GS_SET_ALPHA(2, 0, 0, 1, 0);
    q[5] = GS_REG_ALPHA_1;
    q[6] = c0;
    q[10] = c1;
    q[14] = c2;
    q[18] = c3;
    q[19] = q[15] = q[11] = q[7] = GS_REG_RGBAQ;
    w[16] = w[32] = (x0 << 4) + ABM_X16;
    w[17] = w[25] = (y0 << 4) + ABM_Y16;
    w[24] = w[40] = (x1 << 4) + ABM_X16;
    w[33] = w[41] = (y1 << 4) + ABM_Y16;
    w[18] = z << 4;
    w[19] = 1;
    w[26] = z << 4;
    w[27] = 0;
    w[34] = z << 4;
    w[35] = 0;
    w[42] = z << 4;
    w[43] = 0;
    op_packet_add_ot_model(q, 11, 0, 0);
}


void abmap_draw_shape(void *data, float x, float y, float z)
{
    float mats[3][4][4] __attribute__((aligned(16)));
    ShapeDrawWork shapeWork;
    float (*mat)[4] = mats[1];
    float (*m2)[4] = mats[2];

    shapeWork.draw.flags = 0x90;
    shapeWork.draw.color = 0x80808080;
    SHAPE_RGBA(shapeWork.draw)[3] = lpamng->textAlpha;
    shapeWork.draw.matrix = mat;
    shapeWork.draw.secondMatrix = m2;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    MMI_ZERO_MAT4(m2);
    mats[2][3][2] = z;
    mats[2][3][3] = 1.0f;
    VU0_UNIT_MATRIX_VF4(mat);
    mats[1][3][0] = x + ABM_SCREEN_X;
    mats[1][3][1] = y + ABM_SCREEN_Y;
    {
        ShapeAnimation *animation = data;
        OpShapePacket *pkt = shapePacketAt(animation, animation->frames[0].offset);
        shapeWork.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(pkt, &shapeWork.draw);
    }
}

extern u8 g_AbmapWindowFrameTopLeftShape[];
extern u8 g_AbmapWindowFrameTopRightShape[];
extern u8 g_AbmapWindowFrameBottomLeftShape[];
extern u8 g_AbmapWindowFrameBottomRightShape[];
extern u8 g_AbmapWindowFrameTopMidShape[];
extern u8 g_AbmapWindowFrameBottomMidShape[];
extern u8 g_AbmapWindowFrameLeftShape[];
extern u8 g_AbmapWindowFrameRightShape[];
void abmap_draw_window_bg(int, int, int, int);

void abmap_draw_window_frame(int x0, int y0, int x1, int y1)
{
    int ny;
    int nx;
    int w;
    int h;
    int i;
    float fx;
    float fy;
    float curx;

    ny = (y1 - y0 + 19) / 20;
    nx = (x1 - x0 + 15) / 16;
    w = nx * 16 + 1;
    h = ny * 20;
    fx = (float)x0;
    fy = (float)y0;
    abmap_draw_window_bg(x0 - 3, y0 - 7, x1 + 4, y1 + 8);
    h += 1;
    abmap_draw_shape(g_AbmapWindowFrameTopLeftShape, fx - 4.0f, fy - 8.0f, 29440.0f);
    abmap_draw_shape(g_AbmapWindowFrameTopRightShape, fx + w + 3.0f, fy - 8.0f, 29440.0f);
    abmap_draw_shape(g_AbmapWindowFrameBottomLeftShape, fx - 4.0f, fy + h + 7.0f, 29440.0f);
    abmap_draw_shape(g_AbmapWindowFrameBottomRightShape, fx + w + 3.0f, fy + h + 7.0f, 29440.0f);
    curx = fx;
    i = nx;
    while (i--) {
        abmap_draw_shape(g_AbmapWindowFrameTopMidShape, curx, fy - 8.0f, 29440.0f);
        abmap_draw_shape(g_AbmapWindowFrameBottomMidShape, curx, fy + h + 7.0f, 29440.0f);
        curx += 16.0f;
    }
    i = ny;
    while (i--) {
        abmap_draw_shape(g_AbmapWindowFrameLeftShape, fx - 4.0f, fy, 29440.0f);
        abmap_draw_shape(g_AbmapWindowFrameRightShape, fx + w + 3.0f, fy, 29440.0f);
        fy += 20.0f;
    }
}

void abmap_dump_bytes(const char *label, u8 *p, int n)
{
    int i;

    printf(g_AbmapDumpBytesHeaderFmt, label, p);
    for (i = 0; i < n; i++) {
        if ((i & 0xF) == 0xF) {
            printf(g_AbmapDumpBytesByteNewlineFmt, *p);
        } else {
            printf(g_AbmapDumpBytesByteFmt, *p);
        }
        p++;
    }
    printf(g_AbmapDumpBytesNewlineStr);
}

void abmap_dump_panel(AbmNodeParam *d) {
    printf(g_AbmapDumpPanelFmt, d->name.parts[0].offset, d->name.parts[1].offset, d->help.parts[0].offset, d->help.parts[1].offset, d->flags, d->commandId, d->amount, d->spEffect, d->icon);
}

AbmNodeParam *abmap_get_node_param(int parameterId, u8 **out)
{
    return MsGetExcelData(parameterId, g_AbmapExcelTable, out);
}

AbmSphereParam *abmap_get_sphere_param(int sphereIndex, u8 **out)
{
    return MsGetExcelData(sphereIndex, g_AbmapSphereParams, out);
}

u8 *abmap_get_text_by_hiragana(u8 *base, BattleTextOffset *tbl)
{
    return base + tbl[MsGetSaveConfigHiragana() & 1].offset;
}

u8 *abmap_get_main_mes(int row)
{
    return MsMenuGetText(MENU_TEXT_MAIN, row, MsGetSaveConfigHiragana() & 1);
}

u8 *abmap_get_main_help(int row)
{
    return MsMenuGetHelp(MENU_TEXT_MAIN, row, MsGetSaveConfigHiragana() & 1);
}

u8 *abmap_get_status_mes(int row)
{
    return MsMenuGetText(MENU_TEXT_STATUS, row, MsGetSaveConfigHiragana() & 1);
}

void abmap_packet_add_gs_reg(s64 value, s64 reg) {
    s64 *p = (s64 *)g_pppPacketPtr;

    g_pppPacketPtr = (u8 *)(p + 6);
    p[2] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    p[3] = GIF_REG_AD;
    p[4] = value;
    p[5] = reg;
    op_packet_add_ot_after_ppp(p, 3, 1, 0);
}

void abmap_draw_window_bg(int x0, int y0, int x1, int y1)
{
    u32 a = 0x30;

    if (lpamng->textAlpha != 0x80) {
        a = a * lpamng->textAlpha >> 7;
    }
    abmap_draw_gradient_rect(x0, y0, x1, y1, ((u64)a << 24) | 0x28326E, ((u64)a << 24) | 0x5C5286, ((u64)a << 24) | 0x5C5286,
                  ((u64)a << 24) | 0x4B739E, 0x7300);
}

void abmap_draw_mes_font_default(u8 *text, int x, int y)
{
    u8 *start = g_pppPacketPtr;

    if (lpamng->textAlpha != 0x80) {
        g_pppPacketPtr = TOAddPktBaseMesFontLClutRGBA(start + 0x10, ABM_NOTICE_SLOT, text, x, y, 0,
                                                      0x80, 0x80, 0x80, lpamng->textAlpha);
    } else {
        g_pppPacketPtr = TOAddPktBaseMesFontPlain(start + 0x10, text, x, y);
    }
    op_packet_add_ot_after_ppp(start, (g_pppPacketPtr - start) >> 4, 1, 0);
}

void abmap_draw_mes_font_rgba(u8 *text, s32 x, s32 y, s32 clut, s32 r, s32 g, s32 b, s32 alpha) {
    u8 *start;
    u8 *end;

    abmap_push_gs_env();
    start = g_pppPacketPtr;
    end = TOAddPktBaseMesFontLClutRGBA(start + 0x10, ABM_NOTICE_SLOT, text, x, y, clut, r, g, b, alpha);
    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_notice(u8 *fallback) {
    s16 kind;
    u8 *text;

    if (lpamng->notice.framesLeft > 0) {
        kind = lpamng->notice.kind;
        lpamng->notice.framesLeft--;
        switch (kind) {
        case ABM_NOTICE_STAT:
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 0, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 0, (sptr)lpamng->notice.firstText);
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 1, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 1, (sptr)lpamng->notice.secondText);
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 2, 1);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 2, lpamng->notice.amount);
            break;
        /* Separate calls preserve the two switch paths. Ability notices
         * name the character and skill, changes name the old and new node. */
        case ABM_NOTICE_ABILITY:
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 0, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 0, (sptr)lpamng->notice.firstText);
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 1, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 1, (sptr)lpamng->notice.secondText);
            break;
        case ABM_NOTICE_CHANGE:
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 0, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 0, (sptr)lpamng->notice.firstText);
            TOMenuSetMacroCommandType(ABM_NOTICE_SLOT, 1, 0);
            TOMenuSetMacroCommandValue(ABM_NOTICE_SLOT, 1, (sptr)lpamng->notice.secondText);
            break;
        }
        text = lpamng->notice.text;
        if (text != 0) {
            abmap_draw_mes_font_rgba(text, 0x28, 4, 0, 0x80, 0x80, 0x80, lpamng->textAlpha);
        }
    } else if (fallback != 0) {
        abmap_draw_mes_font_default(fallback, 0x28, 4);
    }
}
void abmap_draw_mes_font_clut(u8 *text, int x, int y, int clut)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAddPktBaseMesFontRGBA(start + 0x10, text, x, y, clut, 0x80, 0x80, 0x80, lpamng->textAlpha);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_str_font_mcode(u8 *text, int x, int y)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAdpStrFontMCode(start + 0x10, text, x, y, 0, 0x80, 0x80, 0x80, lpamng->textAlpha);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_mes_font1612_wot(u8 *text, int x, int y)
{
    u8 *start = g_pppPacketPtr;
#ifdef FFX_ABM_FIXED_TAGS
    u8 *end = TOAdpStrFontMCode(start + 0x10, text, x, y, 0, 0x80, 0x80, 0x80, lpamng->textAlpha);
#else
    u8 *end = TOAddPktMesFont1612(start + 0x10, text, x, y, 0, 0x80, 0x80, 0x80, lpamng->textAlpha, 1);
#endif

    g_pppPacketPtr = end;
    op_packet_add_wot((OpChain10 *)start, (end - start) >> 4, 1, 0);
}

#ifndef FFX_TARGET_JP
void abmap_draw_mes_font_wot(u8 *text, int x, int y)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAddPktBaseMesFontRGBA(start + 0x10, text, x, y, 0, 0x80, 0x80, 0x80, lpamng->textAlpha);

    g_pppPacketPtr = end;
    op_packet_add_wot((OpChain10 *)start, (end - start) >> 4, 1, 0);
}
#endif

void abmap_draw_item_icon_name(int itemId, int x, int y, int clut)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAdpMenuIconItemAbmap(start + 0x10, itemId, x, y, clut);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_command_icon_name(int commandId, int x, int y, int clut)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAddPktCommandIconName(start + 0x10, commandId, x, y, clut);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_mes_value(int value, int x, int y, int clut)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAddPktMesValueRGBA(start + 0x10, value, x, y, clut, 0x80, 0x80, 0x80, lpamng->textAlpha);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

void abmap_draw_value_right(int value, int x, int y, int clut)
{
    u8 *start = g_pppPacketPtr;
    u8 *end = TOAdpValueFontLClutRightRGBA(start + 0x10, value, x, y, clut, 0x80, 0x80, 0x80, lpamng->textAlpha);

    g_pppPacketPtr = end;
    op_packet_add_ot_after_ppp(start, (end - start) >> 4, 1, 0);
}

int abmap_check_getpanel(int ch, int i)
{
    return lpamng->nodes[i].activatedBy & (1 << ch);
}

int abmap_check_getpanel_other(int skip, int i)
{
    int bits = lpamng->nodes[i].activatedBy;
    int j;

    for (j = 0; j < BTL_MAIN_PARTY; j++) {
        if (j == skip) {
            continue;
        }
        if (MsGetSavePlyJoined(j) != 1) {
            continue;
        }
        if ((bits >> j) & 1) {
            return 1;
        }
    }
    return 0;
}

void abmap_cheng_panel_thunk(int parameterId, int nodeIndex)
{
    abmap_cheng_panel(parameterId, nodeIndex);
}

void abmap_get_panel(int player, int nodeIndex)
{
    SndSepPlaySimple(MENU_SE_GRID_ACTIVATE);
    AbmapGetNodePanel(player, nodeIndex);
}

void abmap_lost_panel(int ch, int i)
{
    lpamng->nodes[i].activatedBy &= ~(1 << ch);
}

void abmap_set_chr_pos(int player, int nodeIndex)
{
    AbmapStartWarp(player, nodeIndex);
    lpamng->labelLayoutDirty = 1;
}

int abmap_chr_node(int ch)
{
    if (MsGetSavePlyJoined(ch) == 0) {
        return -1;
    }
    return lpamng->points[ch].nodeIndex;
}

void abmap_snd_chg_panel0(void) {
    SndSepPlaySimple(MENU_SE_GRID_CREATE);
}

void abmap_snd_chg_panel1(void) {
    SndSepPlaySimple(MENU_SE_GRID_CLEAR);
}

u16 TOMenuGetControlPad2(void);

void AbmapReadPad(int mode, AbmPad *p)
{
    int i;
    u16 bit;
    u8 *heldFrames;
    u8 *phase;

    p->held = TOMenuGetControlPad2();
    if (mode == 0) {
        int raw = TOMenuGetControlPadAnalogHist(0, 0, OP_PAD_LEFT_Y, -1) + 0x80;
        s8 v = raw;
        if (v < -0x40) {
            p->held |= OP_PAD_UP;
        } else if (v > 0x40) {
            p->held |= OP_PAD_DOWN;
        }
    }
    p->pressed = p->held & ~p->previous;
    p->previous = p->held;
    p->slowRepeat = 0;
    p->repeat = 0;
    for (bit = 1, heldFrames = p->heldFrames, phase = p->repeatPhase, i = 16;
         i != 0; bit <<= 1, heldFrames++, i--, phase++) {
        if (p->pressed & bit) {
            p->repeat |= bit;
            p->slowRepeat |= bit;
        } else if (p->held & bit) {
            if (++(*heldFrames) >= ABM_REPEAT_DELAY) {
                *heldFrames = ABM_REPEAT_DELAY;
                p->repeat |= bit;
                if (*phase == 0) {
                    p->slowRepeat |= bit;
                }
                if (++(*phase) >= ABM_SLOW_REPEAT_PERIOD) {
                    *phase = 0;
                }
            }
        } else {
            *heldFrames = 0;
            *phase = 0;
        }
    }
}

AbmLink *abmap_find_linked_node(AbmLink *p, int id, u16 *out)
{
    AbmWork *g = lpamng;
    AbmLink *end = g->links + g->linkCount;

    p = p != 0 ? p + 1 : g->links;
    for (; p < end; p++) {
        if (p->nodeA == (u16)id) {
            *out = p->nodeB;
            return p;
        }
        if (p->nodeB == (u16)id) {
            *out = p->nodeA;
            return p;
        }
    }
    return 0;
}

void AbmapForEachNode(AbmSphereVisitor fn, AbmSphereRequest *req)
{
    AbmNode *e;
    int n;

    for (e = lpamng->nodes, n = lpamng->nodeCount; --n != -1; e++) {
        if (e->parameterId == ABM_NO_PARAM) {
            continue;
        }
        if (fn(e, req) != 0) {
            break;
        }
    }
}

void AbmapForNodeAndLinked(u16 id, AbmSphereVisitor fn, AbmSphereRequest *req)
{
    u16 e;
    AbmLink *h;

    if (fn(&lpamng->nodes[id], req) != 0) {
        return;
    }
    h = 0;
    while ((h = abmap_find_linked_node(h, id, &e)) != 0) {
        if (fn(&lpamng->nodes[e], req) != 0) {
            break;
        }
    }
}

void abmap_read_current_node_param(void)
{
    u8 *out;
    abmap_get_node_param(lpamng->nodes[lpamng->points[lpamng->currentPlayer].nodeIndex].parameterId, &out);
}

AbmSphereParam *abmap_get_item_sphere_param(int itemId, u8 **out)
{
    BattleItemData *p = MsGetRomItem(itemId, out);
    AbmSphereParam *r;

    if (p->sphereIndex == SLOT_EMPTY) {
        r = 0;
    } else {
        r = abmap_get_sphere_param(p->sphereIndex, out);
    }
    return r;
}


/* A nonzero result stops the search. Ordinary spheres return the
 * matching stat bits, special spheres return a yes/no answer. */
int AbmapItemAddNodeEffect(AbmNode *e, AbmSphereRequest *req)
{
    u8 *out;
    AbmNodeParam *p = abmap_get_node_param(e->parameterId, &out);

    if (req->sphere->special != ABM_SPHERE_ACTIVATE) {
        req->result |= abmap_special_sphere_select_check(req->sphere->special, e - lpamng->nodes, p, req->player);
    } else if ((e->activatedBy & req->playerBit) == 0) {
        u16 flags = p->flags;
        u16 nodeMask = req->sphere->nodeMask;
        if ((flags & ABM_NODE_LOCKED) == 0) {
            req->result |= flags & nodeMask;
        }
    }
    return req->result;
}

int AbmapItemEffectAtNode(int player, int nodeIndex, int itemId)
{
    AbmSphereRequest req;
    u8 *out;

    if (MsGetSaveItemNum(itemId) == 0) {
        return 0;
    }
    req.player = player;
    req.playerBit = 1 << player;
    req.result = 0;
    req.sphere = abmap_get_item_sphere_param(itemId, &out);
    return AbmapItemAddNodeEffect(&lpamng->nodes[nodeIndex], &req);
}

int AbmapItemUsableAt(int player, int nodeIndex, int itemId)
{
    AbmSphereRequest req;
    u8 *out;

    if (MsGetSaveItemNum(itemId) == 0) {
        return 0;
    }
    req.player = player;
    req.playerBit = 1 << player;
    req.result = 0;
    req.sphere = abmap_get_item_sphere_param(itemId, &out);
    if (req.sphere != 0) {
        if (req.sphere->range == ABM_RANGE_GRID) {
            AbmapForEachNode(AbmapItemAddNodeEffect, &req);
        } else {
            AbmapForNodeAndLinked(nodeIndex, AbmapItemAddNodeEffect, &req);
        }
    }
    return req.result;
}

/* Mark every eligible target for display, without consuming the item. */
int AbmapItemApplyNode(AbmNode *e, AbmSphereRequest *req)
{
    if (AbmapItemAddNodeEffect(e, req) != 0) {
        e->selectionFlags |= req->selectionMask;
        req->result = 0;
    }
    return 0;
}

int AbmapItemApplyAt(int player, int nodeIndex, int itemId, u8 mask)
{
    AbmSphereRequest req;
    u8 *out;

    req.player = player;
    req.playerBit = 1 << player;
    req.selectionMask = mask;
    req.result = 0;
    req.sphere = abmap_get_item_sphere_param(itemId, &out);
    if (req.sphere != 0) {
        if (req.sphere->range == ABM_RANGE_GRID) {
            AbmapForEachNode(AbmapItemApplyNode, &req);
        } else {
            AbmapForNodeAndLinked(nodeIndex, AbmapItemApplyNode, &req);
        }
    }
    return req.result;
}
