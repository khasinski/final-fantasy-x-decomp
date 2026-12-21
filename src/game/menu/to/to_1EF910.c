/* tu_217 0x1ef910-0x1f1eb8: low; ~TODrawKick (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/menu_queue.h"
#include "ffx/battle_ui_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void func_001EF910(void)
{
    func_001EFAD0(0x200, 0x1A0);
    D_006632B0 = func_002DB6D8(1);
}

extern u32 *_to_pkt_buf __asm__("D_006632B4");
extern Quad32 *_to_func_001FBB30(void *, int, int, int, int) __asm__("func_001FBB30");

/* DEBT(TYPE): declared int without a return value; a void callee would be tail-called by func_001EFA30 */
int func_001EF940(void)
{
    InvokedFromSelectCursor = _to_pkt_buf;
    GIF_CUR()->ul128 = 0;
    GIF_CUR()->ui32[0] = 0x70000000;
    GIF_NEXT();
    GIF_CUR()->ul128 = 0;
    GIF_NEXT();
}

void func_001EF978(void)
{
    u32 *buf = _to_pkt_buf;
    int n = ((char *)InvokedFromSelectCursor - (char *)buf) >> 4;

    buf[0] |= n - 1;
    buf[7] = (n - 2) | 0x50000000;
}

void TODrawKick(void)
{
    if ((((char *)InvokedFromSelectCursor - (char *)_to_pkt_buf) >> 4) >= 3) {
        FlushCache(0);
        func_002DA610_int(0, 0);
        sceDmaSend(D_006632B0, _to_pkt_buf);
        func_002DA610(0, 0);
    }
}

/* DEBT(TYPE): int return, no value on the early exits (func_001EF940 is the tail call and is not sibcalled) */
int func_001EFA30(void)
{
    if (D_0032363C != 0) {
        if (!(InvokedFromSelectCursor < (void *)D_006632BC)) {
            func_001EF978();
            TODrawKick();
            return func_001EF940();
        }
    }
}

void *func_001EFA88(void)
{
    return InvokedFromSelectCursor;
}

void *func_001EFA98(void)
{
    return &D_006632D0;
}

void TOSetPktBuffAdrs(s32 base, s32 off1, s32 off2)
{
    D_006632B4 = base;
    D_006632B8 = base + off1;
    D_006632BC = base + off2;
}

void func_001EFAD0(s16 a, s16 b)
{
    D_00323638 = a;
    D_0032363A = b;
}

void func_001EFAE8(u16 *a, u16 *b)
{
    *a = D_00323638;
    *b = D_0032363A;
}

void func_001EFB08(void)
{
    GIF_AD_TAG(6);
    func_001FB290();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    func_001FB3C0(0x3C00, 4, 0x13, 8, 9, 1, 0, 0x2EB8, 0, 0, 0, 1);
    func_001FB468(0, 0, 1, 1, 0, 0, 0);
    func_001FB4C8(1, 1, 0, 0, 0, 0);
    func_001EFA30();
}

void TOMakePktSampleBlueWindowXY2(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x70A6400000008001UL;
    GIF_CUR()->ul64[1] = 0x441441E;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    locNameTmpSetLanguage(0x10, 0x10, 0x70, 0x58);
    func_001FB678(x0, y0);
    func_001FB678(x1, y0);
    locNameTmpSetLanguage(0x50, 0x50, 0x50, 0x60);
    func_001FB678(x0, y1);
    func_001FB678(x1, y1);
    func_001EFA30();
}

Quad32 *func_001EFCE0(GsAdPacket *p, int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    Quad32 *q;

    p->data = 0x50A3400000008001UL;
    p->reg = 0x441EE;
    p = func_001FB918(p + 1, 0, 1, 0, 1, 0x80);
    p = func_001FB980(p, 1, 7, 0, 0, 0, 0, 0, 0);
    q = _to_func_001FBB30(p, r, g, b, a);
    q = func_001FBBB0(q, x0, y0);
    return func_001FBBB0(q, x1, y1);
}

void func_001EFDF8(int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(r, g, b, a);
    func_001FB678(x0, y0);
    func_001FB678(x1, y1);
    func_001EFA30();
}

void TOMakePktBoxXYWHRGBA(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(r, g, b, a);
    func_001FB678(x, y);
    func_001FB678(x + w, y + h);
    func_001EFA30();
}

void TOMakePktDirectBoxXYWH(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x4003400000008001UL;
    GIF_CUR()->ul64[1] = 0x441E;
    GIF_NEXT();
    func_001FB358(1, 1, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(r, g, b, a);
    func_001FB678(x, y);
    func_001FB678(x + w, y + h);
    func_001EFA30();
}

void func_001F0108(int x0, int y0, int x1, int y1, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(r, g, b, a);
    func_001FB678(x0, y0);
    func_001FB678(x1, y1);
    func_001EFA30();
}

void func_001F0218(int x, int y, int w, int h, int r, int g, int b, int a)
{
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(r, g, b, a);
    func_001FB678(x, y);
    func_001FB678(x + w, y + h);
    func_001EFA30();
}

void func_001F0328(int x, int y, int w, int h, u32 c0, u32 c1)
{
    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    func_001FB648(c0);
    func_001FB678(x, y);
    func_001FB648(c1);
    func_001FB678(x + w, y);
    func_001FB648(c0);
    func_001FB678(x, y + h);
    func_001FB648(c1);
    func_001FB678(x + w, y + h);
    func_001EFA30();
}

void func_001F0458(int x0, int y0, int x1, int y1, u32 c0, u32 c1)
{
    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    func_001FB648(c0);
    func_001FB678(x0, y0);
    func_001FB648(c1);
    func_001FB678(x1, y0);
    func_001FB648(c0);
    func_001FB678(x0, y1);
    func_001FB648(c1);
    func_001FB678(x1, y1);
    func_001EFA30();
}

void func_001F0580(int x, int y, int w, int h, u32 c0, u32 c1, int maxw)
{
    int r0 = c0 & 0xFF;
    int g0 = (c0 >> 8) & 0xFF;
    int b0 = (c0 >> 16) & 0xFF;
    int r1 = (int)(c1 & 0xFF) - r0;
    int g1 = (int)((c1 >> 8) & 0xFF) - g0;
    int b1 = (int)((c1 >> 16) & 0xFF) - b0;
    int r = r1 * w / maxw + r0;
    int g = g1 * w / maxw + g0;
    int b = b1 * w / maxw + b0;
    u32 cm;

    GIF_CUR()->ul64[0] = 0xA026400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    func_001FB648(c0);
    func_001FB678(x, y);
    cm = (r | 0x80000000U);
    cm |= (b << 16) | (g << 8);
    func_001FB648(cm);
    func_001FB678(x + w, y);
    func_001FB648(c0);
    func_001FB678(x, y + h);
    func_001FB648(cm);
    func_001FB678(x + w, y + h);
    func_001EFA30();
}

void func_001F0870(TextItem *, R4CharInfo *);
void func_001F0A20(TextItem *, R4CharInfo *);

void TOMakePktMovieFont1612(TextItem *it, R4CharInfo *ci)
{
    TextItem tmp = *it;

    tmp.box.y0++;
    switch (it->f12) {
    case 1:
        func_001F0A20(it, ci);
        func_001F0A20(&tmp, ci);
        func_001F0870(it, ci);
        func_001F0870(&tmp, ci);
        it->box.x0 += ci->h10 + 4;
        break;
    case 3:
        func_001F1A48(it, ci);
        func_001F1A48(&tmp, ci);
        func_001F1850(it, ci);
        func_001F1850(&tmp, ci);
        it->box.x0 += ci->h10 + 4;
        break;
    default:
        func_001F0A20(it, ci);
        func_001F0A20(&tmp, ci);
        func_001F0870(it, ci);
        func_001F0870(&tmp, ci);
        it->box.x0 += ci->h10 + 4;
        break;
    }
}

void func_001F0870(TextItem *it, R4CharInfo *ci)
{
    int col = 0x2EB8;
    int row;

    GIF_AD(0x90AB400000008001UL, 0x00043431EEEEUL);
    row = it->f13 & 0xF;
    if (row >= 8) {
        col = 0x2EBC;
        row -= 8;
    }
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB3C0(ci->h0, 2, 0x13, 7, 0xA, 1, 0, col, 0, 0, 0, 1);
    func_001FB3C0(ci->h0, 2, ci->h2, 7, 0xA, 1, 0, col, 0, 0, row * 2 + ci->h4, 0);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], 0x60);
    func_001FB550(ci->h6, ci->h8);
    func_001FB6B0(it->box.x0, it->box.y0 + ci->hE, 1);
    func_001FB550(ci->hA, ci->hC);
    func_001FB678(it->box.x0 + ci->h10, it->box.y0 + ci->hE + ci->h12);
    func_001EFA30();
}

typedef struct {
    s8 xy[10][2];
} To56FE90;
extern To56FE90 D_0056FE78;
extern To56FE90 D_0056FE90;
void func_001FB550(int a, int b);
void func_001FB588(int a, int b, int c, int d);
void func_001FB678(int a, int b);

void func_001F0A20(TextItem *it, R4CharInfo *ci)
{
    To56FE90 tbl = D_0056FE78;
    int i;

    GIF_AD(0x5000400000008001UL, 0x1EEEEUL);
    GIF_AD(0x2005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 0);
    locNameTmpSetLanguage(0x80, 0x80, 0x80, 0x28);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        func_001FB550(ci->h6, ci->h8);
        func_001FB678(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->hE + tbl.xy[i][1]);
        func_001FB550(ci->hA, ci->hC);
        func_001FB678(it->box.x0 + ci->h10 + tbl.xy[i][0], it->box.y0 + ci->hE + ci->h12 + tbl.xy[i][1]);
    }
    func_001EFA30();
}

void TOMakePktFont1612(TextItem *it, R4CharInfo *ci)
{
    switch (it->f12) {
    case 1:
        func_001F1408(it, ci);
        func_001F0D58(it, ci);
        it->box.x0 += ci->h10 + 4;
        break;
    case 3:
        func_001F1A48(it, ci);
        func_001F1850(it, ci);
        it->box.x0 += ci->h10 + 4;
        break;
    case 0:
    default:
        func_001F1028(it, ci);
        func_001F0D58(it, ci);
        it->box.x0 += ci->h10 + 2;
        break;
    }
}

void func_001F0D58(TextItem *it, R4CharInfo *ci)
{
    int cbp = 0x2EB8;
    int pal;

    GIF_CUR()->ul64[0] = 0x70AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->f13 & 0xF;
    if (pal >= 8) {
        cbp = 0x2EBC;
        pal -= 8;
    }
    func_001FB3C0(ci->h0, 2, 0x13, 7, 0xA, 1, 0, cbp, 0, 0, 0, 1);
    func_001FB3C0(ci->h0, 2, ci->h2, 7, 0xA, 1, 0, cbp, 0, 0, pal * 2 + ci->h4, 0);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    func_001FB550(ci->h6, ci->h8);
    func_001FB6B0(it->box.x0, it->box.y0 + ci->hE, 1);
    func_001FB550(ci->hA, ci->hC);
    func_001FB678(it->box.x0 + ci->h10, it->box.y0 + ci->hE + ci->h12);
    func_001EFA30();
}

void func_001F0EC0(TextItem *it, R4CharInfo *ci)
{
    int cbp = 0x2EB8;
    int pal;

    GIF_CUR()->ul64[0] = 0x70AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EE;
    GIF_NEXT();
    pal = it->f13 & 0xF;
    if (pal >= 8) {
        cbp = 0x2EBC;
        pal -= 8;
    }
    func_001FB3C0(ci->h0, 2, 0x13, 7, 0xA, 1, 0, cbp, 0, 0, 0, 1);
    func_001FB3C0(ci->h0, 2, ci->h2, 7, 0xA, 1, 0, cbp, 0, 0, pal * 2 + ci->h4, 0);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    func_001FB550(ci->h6, ci->h8);
    func_001FB6B0(it->box.x0, it->box.y0 + ci->hE, 1);
    func_001FB550(ci->hA, ci->hC);
    func_001FB678(it->box.x0 + ci->h10, it->box.y0 + ci->hE + ci->h12);
    func_001EFA30();
}

void func_001F1028(TextItem *it, R4CharInfo *ci)
{
    GIF_AD(0x70AB400000008001UL, 0x043431EEUL);
    GIF_AD(0x4005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EBC, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_CUR()->ui32[0] = (ci->h6 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->h8 << 4) + 8;
    GIF_NEXT();
    func_001FB6B0(it->box.x0 + 2, it->box.y0 + ci->hE + 2, 1);
    GIF_CUR()->ui32[0] = (ci->hA << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->hC << 4) + 8;
    GIF_NEXT();
    func_001FB678(it->box.x0 + ci->h10 + 2, it->box.y0 + ci->hE + ci->h12 + 2);
    func_001EFA30();
}

void func_001F11E0(TextItem *it, R4CharInfo *ci)
{
    GIF_AD(0xA0AF400000008001UL, 0x43431EEEEEUL);
    GIF_AD(0x4005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EBC, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    func_001FB2C0(0, 1, 0, 1, 0x80);
    func_001FB358(1, 7, 0, 0, 0, 0, 0, 1);
    func_001FB468(0, 0, 1, 0, 0, 0, 0);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_CUR()->ui32[0] = (ci->h6 << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->h8 << 4) + 8;
    GIF_NEXT();
    func_001FB6B0(it->box.x0 + 2, it->box.y0 + ci->hE + 2, 1);
    GIF_CUR()->ui32[0] = (ci->hA << 4) + 8;
    GIF_CUR()->ui32[1] = (ci->hC << 4) + 8;
    GIF_NEXT();
    func_001FB678(it->box.x0 + ci->h10 + 2, it->box.y0 + ci->hE + ci->h12 + 2);
}

void func_001F1408(TextItem *it, R4CharInfo *ci)
{
    To56FE90 tbl = D_0056FE90;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        func_001FB550(ci->h6, ci->h8);
        func_001FB678(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->hE + tbl.xy[i][1]);
        func_001FB550(ci->hA, ci->hC);
        func_001FB678(it->box.x0 + ci->h10 + tbl.xy[i][0], it->box.y0 + ci->hE + ci->h12 + tbl.xy[i][1]);
    }
    func_001EFA30();
}

void func_001F1630(TextItem *it, R4CharInfo *ci)
{
    To56FE90 tbl = D_0056FE90;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x40AF40000000800AUL, 0x4343UL);
    for (i = 0; i < 10; i++) {
        func_001FB550(ci->h6, ci->h8);
        func_001FB678(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->hE + tbl.xy[i][1]);
        func_001FB550(ci->hA, ci->hC);
        func_001FB678(it->box.x0 + ci->h10 + tbl.xy[i][0], it->box.y0 + ci->hE + ci->h12 + tbl.xy[i][1]);
    }
}

void func_001F1850(TextItem *it, R4CharInfo *ci)
{
    int col = 0x2EB8;
    int row;

    GIF_AD(0xB0AA400000008001UL, 0x0434343431EEUL);
    row = it->f13 & 0xF;
    if (row >= 8) {
        col = 0x2EBC;
        row -= 8;
    }
    func_001FB3C0(ci->h0, 2, 0x13, 7, 0xA, 1, 0, col, 0, 0, 0, 1);
    func_001FB3C0(ci->h0, 2, ci->h2, 7, 0xA, 1, 0, col, 0, 0, row * 2 + ci->h4, 0);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    func_001FB588(ci->h6, 8, ci->h8, 8);
    func_001FB6B0(it->box.x0 + 5, it->box.y0 + ci->hE, 1);
    func_001FB588(ci->hA, -4, ci->h8, 8);
    func_001FB6B0(it->box.x0 + ci->h10 + 5, it->box.y0 + ci->hE, 1);
    func_001FB588(ci->h6, 8, ci->hC, 8);
    func_001FB6B0(it->box.x0, it->box.y0 + ci->hE + ci->h12, 1);
    func_001FB588(ci->hA, -4, ci->hC, 8);
    func_001FB6B0(it->box.x0 + ci->h10, it->box.y0 + ci->hE + ci->h12, 1);
    func_001EFA30();
}

void func_001F1A48(TextItem *it, R4CharInfo *ci)
{
    To56FE90 tbl = D_0056FE90;
    int i;

    GIF_AD(0x30AF400000008001UL, 0x01EEUL);
    GIF_AD(0x2005D7869D308000UL | ci->h0, 6);
    GIF_AD(SCE_GS_SET_TEX0(ci->h0, 2, ci->h2, 7, 10, 1, 0, 0x2EB8, 0, 0, ((it->f13 >> 4) << 1) + ci->h4, 0), 6);
    locNameTmpSetLanguage(it->col.c[0], it->col.c[1], it->col.c[2], it->col.c[3]);
    GIF_AD(0x80AE40000000800AUL, 0x43434343UL);
    for (i = 0; i < 10; i++) {
        func_001FB588(ci->h6, 8, ci->h8, 8);
        func_001FB678(it->box.x0 + tbl.xy[i][0] + 5, it->box.y0 + ci->hE + tbl.xy[i][1]);
        func_001FB588(ci->hA, -4, ci->h8, 8);
        func_001FB678(it->box.x0 + ci->h10 + tbl.xy[i][0] + 5, it->box.y0 + ci->hE + tbl.xy[i][1]);
        func_001FB588(ci->h6, 8, ci->hC, 8);
        func_001FB678(it->box.x0 + tbl.xy[i][0], it->box.y0 + ci->hE + ci->h12 + tbl.xy[i][1]);
        func_001FB588(ci->hA, -4, ci->hC, 8);
        func_001FB678(it->box.x0 + ci->h10 + tbl.xy[i][0], it->box.y0 + ci->hE + ci->h12 + tbl.xy[i][1]);
    }
    func_001EFA30();
}

void TOMakePktScissor(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void func_001F1D60(int x0, int y0, int x1, int y1)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x0, x1, y0, y1);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void TODrawScissorXYWH(int x, int y, int w, int h)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_SCISSOR(x, x + w, y, y + h);
    GIF_CUR()->ul64[1] = 0x40;
    GIF_NEXT();
}

void func_001F1E18(int fbp, int fbw, int psm, int fbmsk)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = GS_SET_FRAME(fbp, fbw, psm, fbmsk);
    GIF_CUR()->ul64[1] = 0x4C;
    GIF_NEXT();
}

void func_001F1E70(int x, int y)
{
    GIF_CUR()->ul64[0] = 0x1000000000008001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_CUR()->ul64[0] = ((u64)y << 32) | x;
    GIF_CUR()->ul64[1] = 0x18;
    GIF_NEXT();
}
