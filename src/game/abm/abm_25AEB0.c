/* tu_283 0x25aeb0-0x260a70: low; unk_25AEB0 (config/tu_map.tsv) */
#define func_0025B558 _hdr_func_0025B558
#include "common.h"
#include "vu0.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/s6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"
#include "ffx/g4.h"
#undef func_0025B558

void func_0025AEB0(ChrWork *chr)
{
    D_006A391C = chr;
    func_00256408(chr, 0, 0x9C2);
    D_006A391C[12].a.req.id = -1;
}

/* DEBT(NAME): sets up list window slot: cols in 16-pixel units, rows of 20 pixels */
void func_0025AEF0(int slot, int x, int y, int cols, int rows, int b, int wide, int c,
                   void (*fn)(ChrWork *w, ChrSub *sub, int idx, int x, int y), int arg)
{
    ChrWork *w = &D_006A391C[slot];

    w->rect1[1] = y;
    w->rect1[0] = x;
    w->rect1[2] = cols << 4;
    if (wide) {
        w->rect1[0] = x + 0x20;
        w->rect1[2] = (cols << 4) + 0x20;
    }
    /* DEBT(ORDER): store order chosen to reproduce the schedule */
    w->a.rect[0] = w->rect1[0];
    w->rect1[3] = rows * 20;
    w->a.rect[1] = w->rect1[1];
    w->f16 = rows;
    w->a.rect[2] = w->rect1[2];
    w->f14 = cols;
    w->f1E = 0;
    w->a.rect[3] = rows * 20;
    w->f18 = 0;
    w->f1A = 0;
    w->f12 = rows;
    w->f23 = 0;
    w->f10 = cols;
    w->f25 = 0;
    w->f26 = 0;
    w->f20 = c;
    w->f22 = b;
    w->f38 = fn;
    w->f24 = 0;
    w->f28 = 0;
    w->f3C = arg;
    w->f34 = 0;
}

void func_0025AFA0(int i) {
    ChrWork *w = D_006A391C + i;

    w->f23 = 1;
}

void func_0025AFC0(int slot)
{
    ChrWork *chr = &D_006A391C[slot];

    chr->f23 = 0;
}

ChrSub *func_0025AFE0(int slot)
{
    ChrWork *chr = &D_006A391C[slot];

    return &chr->sub[chr->f18];
}

ChrWork *func_0025B010(int slot, void (*fn)(void))
{
    ChrWork *chr = &D_006A391C[slot];

    chr->f23 = 1;
    chr->f25 = 1;
    chr->f24 = 3;
    D_006A391C[12].a.req.id = slot;
    D_006A391C[12].a.req.fn = fn;
    return chr;
}

T6_MenuEnt *func_0025B050(int slot, int id, int arg)
{
    ChrWork *w = &D_006A391C[slot];
    T6_MenuEnt *e;

    if (w->f1E >= 64) {
        func_002EF240(D_005739D0, 64);
        func_002EA328(0);
    } else {
        e = &w->sub[w->f1E++];
        if ((s16)w->f16 * w->f22 < w->f1E) {
            w->f28 = 1;
        } else {
            w->f28 = 0;
        }
        e->id = id;
        e->arg = arg;
        e->off = 0;
        return e;
    }
}

void func_0025B108(void)
{
    ChrWork *chr = D_006A391C;
    int n = 12;

    do {
        if (chr->f34 != 0) {
            chr->f34(chr);
        }
        chr++;
    } while (--n != 0);
}

#define PLAY_SE(h) ((int (*)(int))SndSepPlaySimple)(h)
typedef void (*AbmMenuReqFn)(ChrWork *w, ChrSub *sub, int idx, int ok);

void func_0025B160(void)
{
    s16 slot = D_006A391C[12].a.req.id;
    ChrWork *w;
    u16 pad;

    if (slot < 0) {
        return;
    }
    w = &D_006A391C[slot];
    if (w->f26 != 0) {
        return;
    }
    {
        s16 count = w->f1E;
        s16 rows = w->f16;
        pad = *(u16 *)((u8 *)lpamng + 0x11628);
        if (count > rows) {
            if (pad & 1) {
                if (w->f1A > 0) {
                    PLAY_SE(0x80000001);
                    w->f1C = w->f1A;
                    w->f1A -= w->f16;
                    if (w->f1A < 0) {
                        w->f1A = 0;
                    }
                    w->f26 = 3;
                    w->f27 = 0;
                    w->f18 += w->f1A - w->f1C;
                    return;
                }
            } else if (pad & 2) {
                if (w->f1A < count - rows) {
                    PLAY_SE(0x80000001);
                    w->f1C = w->f1A;
                    w->f1A += w->f16;
                    if (w->f1A >= w->f1E - (s16)w->f16) {
                        w->f1A = w->f1E - w->f16;
                    }
                    w->f26 = 4;
                    w->f27 = 0;
                    w->f18 += w->f1A - w->f1C;
                    return;
                }
            }
        }
    }
    if (pad & 0x1000) {
        if (w->f18 > 0) {
            PLAY_SE(0x80000001);
        }
        w->f18--;
        if (w->f18 <= 0) {
            w->f18 = 0;
        }
        if (w->f1A > w->f18) {
            w->f1A = w->f18;
            w->f26 = 1;
            w->f27 = 0;
        }
    } else if (pad & 0x4000) {
        if (w->f18 < w->f1E - 1) {
            PLAY_SE(0x80000001);
        }
        w->f18++;
        if (w->f18 >= w->f1E) {
            w->f18 = w->f1E - 1;
        }
        if (w->f18 >= w->f1A + (s16)w->f16) {
            w->f27 = 0;
            w->f26 = 2;
            w->f1A = w->f18 - w->f16 + 1;
        }
    }
    if (lpamng->f11622 & 0x20) {
        ChrSub *sub = &w->sub[w->f18];
        if (sub->off == 0) {
            if (!(w->f24 & 8)) {
                PLAY_SE(0x80000001);
            }
            w->f23 = 0;
            D_006A391C[12].a.req.id = -1;
            ((AbmMenuReqFn)D_006A391C[12].a.req.fn)(w, sub, w->f18, 1);
        } else {
            PLAY_SE(0x80000003);
        }
    } else if (lpamng->f11622 & 0x40) {
        if (w->f24 & 6) {
            if (w->f24 & 4) {
                PLAY_SE(0x80000001);
                w->f18 = 1;
            } else {
                PLAY_SE(0x80000004);
                w->f23 = 0;
                D_006A391C[12].a.req.id = -1;
                ((AbmMenuReqFn)D_006A391C[12].a.req.fn)(w, &w->sub[w->f18], w->f18, 0);
            }
        } else {
            PLAY_SE(0x80000003);
        }
    }
}

void func_0025B4E0(ChrWork *w, int top, int ofs)
{
    u8 *start = D_006A3BCC;
    u8 *end;

    ofs += 12;
    end = func_001FE2F8(start + 0x10, 0, (s16)w->rect1[0] + ofs, (s16)w->rect1[1] + (w->f18 - top) * 20 + 8); /* DEBT(CAST): rect1 is u16 in types.h */
    D_006A3BCC = end;
    func_002B2A80(start, (end - start) >> 4, 1, 0);
}

void func_002567F0(int x0, int y0, int x1, int y1, s64 color);
void func_002568C8(int x0, int y0, int x1, int y1, s64 color);

void func_0025B558(s16 x, s16 y, s16 h, int pos, int count, int view)
{
    int y0 = y;
    int y1 = y0 + h;
    int x1 = x + 7;
    s16 y_start;
    s16 y_end;

    func_002567F0(x, y0, x1, y1 - 1, 0x3F80000080FFFFFFL);
    y0++;
    func_002568C8(x + 1, y0, x + 6, y1 - 2, 0x3F80000060100000L);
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
    func_002568C8(x + 1, y_start, x1, y_end, 0x3F80000080FFFFFFL);
}

extern s32 D_006A3600;
int FFXGetLang(void);
int func_001BD360(void);
void func_00256B78(int x0, int y0, int x1, int y1);

void func_0025B6E8(ChrWork *w, int ofs)
{
    int x = (s16)w->rect1[0] + ofs;
    int top;
    int total;
    int colW;
    int col;
    int baseX;
    int curX;
    int curY;
    int i;

    func_00256B78(x, (s16)w->rect1[1], x + (s16)w->rect1[2], (s16)w->rect1[1] + (s16)w->rect1[3]);
    {
        int rows = (s16)w->f16;
        top = w->f1A;
        if (w->f18 - top >= rows) {
            int lim = rows - 1;
            top += (w->f18 - top) - lim;
        }
        if (w->f28 != 0) {
            func_0025B558((s16)w->rect1[2] + x - 10, (s16)w->rect1[1] - 2, (s16)w->rect1[3] + 4, w->f1A, w->f1E, rows);
        }
    }
    baseX = x + (s16)w->f20;
    curY = (s16)w->rect1[1];
    curX = baseX;
    col = 0;
    colW = (s16)w->rect1[2] / w->f22;
    total = (s16)w->f16 * w->f22;
    switch (w->f26) {
    case 0: {
        int idx = top;
        ChrSub *sub = &w->sub[idx];

        for (i = 0; i < total && idx < w->f1E; i++, idx++, sub++) {
            w->f38(w, sub, idx, curX, curY);
            curX += colW;
            if (++col >= w->f22) {
                col = 0;
                curX = baseX;
                curY += 20;
            }
        }
        break;
    }
    case 1: {
        int idx = top;
        ChrSub *sub = &w->sub[idx];
        u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
               | ((u64)(s16)w->rect1[1] << 32) | ((u64)((s16)w->rect1[1] + (s16)w->rect1[3] - 1) << 48);

        func_00257048(sc, 0x40);
        curY += (w->f27 >> 3) - 20;
        for (i = 0; i < (s16)w->f16 + 1; i++, curY += 20, idx++, sub++) {
            w->f38(w, sub, idx, baseX, curY);
        }
        w->f27 += 0x35;
        if (w->f27 >= 0x8C) {
            w->f26 = 0;
        }
        func_00257048(D_006F2CE0.scissor, GS_REG_SCISSOR_1);
        break;
    }
    case 2: {
        int idx = top - 1;
        ChrSub *sub = &w->sub[idx];
        u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
               | ((u64)(s16)w->rect1[1] << 32) | ((u64)((s16)w->rect1[1] + (s16)w->rect1[3] - 1) << 48);

        func_00257048(sc, 0x40);
        curY -= (w->f27 >> 3);
        for (i = 0; i < (s16)w->f16 + 1; i++, curY += 20, idx++, sub++) {
            w->f38(w, sub, idx, baseX, curY);
        }
        w->f27 += 0x35;
        if (w->f27 >= 0x8C) {
            w->f26 = 0;
        }
        func_00257048(D_006F2CE0.scissor, GS_REG_SCISSOR_1);
        break;
    }
    case 3: {
        int idx = w->f1C;
        ChrSub *sub = &w->sub[idx];
        int dy;

        if (++w->f27 >= 8) {
            w->f26 = 0;
        }
        dy = (w->f27 * (s16)w->rect1[3]) / 8;
        if (w->f26 != 0) {
            u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
                   | ((u64)((s16)w->rect1[1] + dy) << 32) | ((u64)((s16)w->rect1[1] + (s16)w->rect1[3] - 1) << 48);

            func_00257048(sc, 0x40);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->f38(w, sub, idx, baseX, curY);
                curY += 20;
            }
        }
        {
            u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
                   | ((u64)(s16)w->rect1[1] << 32) | ((u64)((s16)w->rect1[1] + (s16)w->rect1[3] - 1) << 48);

            func_00257048(sc, 0x40);
        }
        idx = top;
        sub = &w->sub[idx];
        curY = (s16)w->rect1[1] + dy - (s16)w->rect1[3];
        for (i = 0; i < total; i++, idx++, sub++) {
            w->f38(w, sub, idx, baseX, curY);
            curY += 20;
        }
        func_00257048(D_006F2CE0.scissor, GS_REG_SCISSOR_1);
        break;
    }
    case 4: {
        int idx = w->f1C;
        ChrSub *sub = &w->sub[idx];
        int dy;

        if (++w->f27 >= 8) {
            w->f26 = 0;
        }
        dy = (s16)w->rect1[3] - (w->f27 * (s16)w->rect1[3]) / 8;
        if (w->f26 != 0) {
            u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
                   | ((u64)(s16)w->rect1[1] << 32) | ((u64)((s16)w->rect1[1] + dy - 1) << 48);

            func_00257048(sc, 0x40);
            for (i = 0; i < total; i++, idx++, sub++) {
                w->f38(w, sub, idx, baseX, curY);
                curY += 20;
            }
        }
        {
            u64 sc = (u64)x | ((u64)(x + (s16)w->rect1[2] - 1) << 16)
                   | ((u64)(s16)w->rect1[1] << 32) | ((u64)((s16)w->rect1[1] + (s16)w->rect1[3] - 1) << 48);

            func_00257048(sc, 0x40);
        }
        idx = top;
        sub = &w->sub[idx];
        curY = (s16)w->rect1[1] + dy;
        for (i = 0; i < total; i++, idx++, sub++) {
            w->f38(w, sub, idx, baseX, curY);
            curY += 20;
        }
        func_00257048(D_006F2CE0.scissor, GS_REG_SCISSOR_1);
        break;
    }
    }
    if (w->f25 != 0) {
        func_0025B4E0(w, top, ofs);
    }
}

typedef void (*AbmChrCbFn)(ChrWork *w, ChrSub *sub, int idx);

/* DEBT(CAST): lpamng bytes 0x11570-0x11572 (fade state) are not modeled in GlobalWork */
#define LPAM_U8(ofs) (((u8 *)lpamng)[ofs])

void func_0025BE90(void)
{
    int z; /* slide distance of window 8, used like x/y: set before the loop so 0x8F / 5 is not folded */
    ChrWork *w = D_006A391C;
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

    if (D_006A3600 != 0) {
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
    for (i = 0; i < 12; i++, w++) {
        if (w->f23 == 0) {
            continue;
        }
        if (i == 7) {
            if (LPAM_U8(0x11572) != 0) {
                if (LPAM_U8(0x11570) == 0) {
                    v = (LPAM_U8(0x11571) * x) / 4 + x / 5;
                } else {
                    v = ((3 - LPAM_U8(0x11571)) * x) / 4 + x / 5;
                }
            } else {
                v = t0;
                if (LPAM_U8(0x11570) != 0) v = 0;
            }
            if (v > 0) {
                func_0025B6E8(w, v - t0);
            }
            if (v < t0) {
                func_0025B6E8(w, wrap0 + v);
            }
        } else if (i == 8) {
            if (LPAM_U8(0x11572) != 0) {
                if (LPAM_U8(0x11570) == 0) {
                    v = (LPAM_U8(0x11571) * z) / 4 + z / 5;
                } else {
                    v = ((3 - LPAM_U8(0x11571)) * z) / 4 + z / 5;
                }
            } else {
                v = (LPAM_U8(0x11570) != 0) ? 0 : 0x8F;
            }
            if (v > 0) {
                func_0025B6E8(w, v - 0x8F);
            }
            if (v < 0x8F) {
                func_0025B6E8(w, v + 0xE2);
            }
        } else if (i == 6) {
            if (LPAM_U8(0x11572) != 0) {
                if (LPAM_U8(0x11570) == 0) {
                    v = (LPAM_U8(0x11571) * y) / 4 + y / 5;
                } else {
                    v = ((3 - LPAM_U8(0x11571)) * y) / 4 + y / 5;
                }
            } else {
                v = t1;
                if (LPAM_U8(0x11570) != 0) v = 0;
            }
            if (v > 0) {
                func_0025B6E8(w, v - t1);
            }
            if (v < t1) {
                func_0025B6E8(w, wrap1 + v);
            }
        } else if (i == 9) {
            func_0025B6E8(w, (LPAM_U8(0x11570) != 0) ? t2 : 0);
        } else if (i == 10) {
            v = 0;
            if (LPAM_U8(0x11570) != 0) {
                if (FFXGetLang() == 0 && func_001BD360() == 0) {
                    v = 0x129;
                } else {
                    v = t3;
                }
            }
            func_0025B6E8(w, v);
        } else if (i == 11) {
            v = 0x177;
            func_0025B6E8(w, (LPAM_U8(0x11570) != 0) ? v : 0);
        } else {
            func_0025B6E8(w, 0);
        }
    }

    {
        ChrWork *base = D_006A391C;
        int id = base[12].a.req.id;

        if (id >= 0) {
            ChrWork *c = &base[id];
            ChrSub *sub = &c->sub[c->f18];

            if (c->f3C != 0) {
                ((AbmChrCbFn)c->f3C)(c, sub, c->f18);
            }
        }
    }
}


void func_0025C2B0(void) {
    int out;
    Pt16 *t = func_00256F08(lpamng->ents[lpamng->ents3[7].h0].f06, &out);

    func_00257288(func_00256F58(out, t + 2));
}

void func_0025C308(void)
{
    func_0025C2B0();
}

void func_0025C310(void)
{
    func_0025C2B0();
}

void func_0025C318(void)
{
    if (lpamng->cb_b != 0) {
        lpamng->cb_b();
    }
}

extern u8 *D_003276C0[];
void func_00256650(s64 a, s64 b);
typedef union { struct { int r, g, b, a; } c; u_long128 q; } Col25C350;
typedef struct { s64 tag[2]; s64 tex0; s64 reg; struct { float st[4]; u_long128 rgba; int x, y, z, f; } v[4]; } Pkt25C350;



#define XF_25C350(src, dstp) VU0_ABM_XFORM_XY4(dstp, src)

#define DIV_25C350(w, p, q) \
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
    c2 = 0x4510000045140000ULL; \
    VU0_LQC2(7, 0x0, p); \
    VU0_QMTC2_NI(5, c2); \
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
void func_0025C350(void)
{
    float model[16] __attribute__((aligned(16)));
    float pad40[16] __attribute__((aligned(16))); /* DEBT(PADDING): unused 0x40 bytes of the original frame */
    float v[4][4] __attribute__((aligned(16)));
    float uv[4][4] __attribute__((aligned(16)));
    float lo[4] __attribute__((aligned(16)));
    float hi[4] __attribute__((aligned(16)));
    Col25C350 col;
    u8 *ent;
    int n;
    float z;
    s64 tag;

    z = 0.0f;
    tag = 0xD00A400000008001LL;
    ent = (u8 *)lpamng + 8;
    n = *(s16 *)lpamng;
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    lo[0] = 1728.0f; lo[1] = 1792.0f; lo[2] = lo[3] = z;
    hi[0] = 2368.0f; hi[1] = 2304.0f; hi[2] = hi[3] = z;
    func_002565C8();
    func_00256650(0x31000108, 0x4E);
    func_00256650(0x3000D, 0x47);
    func_00256650(0x8000000044, 0x42);
    while (n-- != 0) {
        u8 *tex;
        u8 *hd;
        u8 *vt;
        float *p1, *p2, *p3;
        float *q1, *q2, *q3;
        u32 bits;
        /* DEBT(REG): 1/w of the four vertices, in the registers of the original */
        register u32 qa __asm__("$24");
        register u32 qb __asm__("$25");
        register u32 qc __asm__("$18");
        register u32 qd __asm__("$19");
        u32 cflag;
        u8 *mat;
        int *d1, *d2, *d3;
        float *d4;
        float *uv0, *uv3;
        Pkt25C350 *pkt;
        u_long128 c;
        int qwc;

        tex = D_003276C0[*(u16 *)(ent + 6)];
        hd = tex + *(s16 *)(tex + 0x10);
        vt = hd + 0x20;
        /* DEBT(REG): empty asm (no instruction): extra references that restore the allocation priority of hd and n.
         * The one-instruction macros count a reference per instruction where the original asm block counted one
         * per operand, which otherwise ranks the vertex pointers above hd (t4) and ent above n (s0). */
        __asm__("" : : "r"(hd));
        __asm__("" : : "r"(hd));
        __asm__("" : : "r"(n));
        __asm__("" : : "r"(n));
        MMI_SQ_ZERO(0x0, model);
        MMI_SQ_ZERO(0x10, model);
        MMI_SQ_ZERO(0x20, model);
        MMI_SQ_ZERO(0x30, model);
        model[0] = model[5] = model[10] = 1.0f;
        VU0_ABM_PACK_XYZ1(&model[12], ent);
        mat = (u8 *)lpamng + 0x113D0;
        VU0_LQC2(24, 0, mat);
        VU0_LQC2(25, 0x10, mat);
        VU0_LQC2(26, 0x20, mat);
        VU0_LQC2(27, 0x30, mat);
        VU0_LQC2(28, 0, model);
        VU0_LQC2(29, 0x10, model);
        VU0_LQC2(30, 0x20, model);
        VU0_LQC2(31, 0x30, model);
        VU0_OP("vmulax.xyzw ACC, $vf24, $vf28x");
        VU0_OP("vmadday.xyzw ACC, $vf25, $vf28y");
        VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf28z");
        VU0_OP("vmaddw.xyzw $vf28, $vf27, $vf28w");
        VU0_OP("vmulax.xyzw ACC, $vf24, $vf29x");
        VU0_OP("vmadday.xyzw ACC, $vf25, $vf29y");
        VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf29z");
        VU0_OP("vmaddw.xyzw $vf29, $vf27, $vf29w");
        VU0_OP("vmulax.xyzw ACC, $vf24, $vf30x");
        VU0_OP("vmadday.xyzw ACC, $vf25, $vf30y");
        VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf30z");
        VU0_OP("vmaddw.xyzw $vf30, $vf27, $vf30w");
        VU0_OP("vmulax.xyzw ACC, $vf24, $vf31x");
        VU0_OP("vmadday.xyzw ACC, $vf25, $vf31y");
        VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf31z");
        VU0_OP("vmaddw.xyzw $vf31, $vf27, $vf31w");
        {
            u8 *s;

            XF_25C350(vt, v[0]);
            if (v[0][3] <= 0.0f) goto next;
            q1 = v[1];
            s = hd + 0x24;
            p1 = q1;
            XF_25C350(s, p1);
            if (v[1][3] <= 0.0f) goto next;
            q2 = v[2];
            s = hd + 0x28;
            p2 = q2;
            XF_25C350(s, p2);
            if (v[2][3] <= 0.0f) goto next;
            q3 = v[3];
            s = hd + 0x2C;
            p3 = q3;
            XF_25C350(s, p3);
            if (v[3][3] <= 0.0f) goto next;
        }
        DIV_25C350(v[0][3], v[0], qa);
        {
            register float w __asm__("$f1") = v[1][3]; /* DEBT(REG) */
            DIV_25C350(w, q1, qb);
        }
        DIV_25C350(v[2][3], q2, qc);
        {
            register float w __asm__("$f1") = v[3][3]; /* DEBT(REG) */
            DIV_25C350(w, q3, qd);
        }
        {
            register u64 c1 __asm__("$2");
            register u64 c2 __asm__("$2");

            {
                register float *plo __asm__("$3") = lo; /* DEBT(REG) */
                register float *phi __asm__("$2") = hi; /* DEBT(REG) */
                VU0_LQC2(4, 0x0, plo);
                VU0_LQC2(5, 0x0, phi);
            }
            CLIP_25C350(v[0]);
            if (cflag & 0xC0) {
                CLIP_25C350(q1);
                if (cflag & 0xC0) {
                    CLIP_25C350(q2);
                    if (cflag & 0xC0) {
                        CLIP_25C350(q3);
                        if (cflag & 0xC0) goto next;
                    }
                }
            }
            VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
            c1 = 0x4580000045800000ULL;
            VU0_LQC2(7, 0x0, v[0]);
            VU0_LQC2(8, 0x0, p1);
            VU0_LQC2(9, 0x0, p2);
            VU0_LQC2(10, 0x0, p3);
            VU0_QMTC2_NI(5, c1);
            VU0_CTC2_NI_ZERO(16);
            VU0_OP("vsub.xy $vf6, $vf7, $vf4");
            VU0_OP("vsub.xy $vf6, $vf5, $vf7");
            VU0_OP("vsub.xy $vf6, $vf8, $vf4");
            VU0_OP("vsub.xy $vf6, $vf5, $vf8");
            VU0_OP("vsub.xy $vf6, $vf9, $vf4");
            VU0_OP("vsub.xy $vf6, $vf5, $vf9");
            VU0_OP("vsub.xy $vf6, $vf10, $vf4");
            VU0_OP("vsub.xy $vf6, $vf5, $vf10");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_OP("vnop");
            VU0_CFC2_NI(cflag, 16);
            if (cflag & 0xC0) goto next;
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
        D_00327914 ^= 1;
        pkt = D_006A3900[D_00327914];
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
            VU0_LQC2(8, 0x0, v[0]);
            VU0_OP("vftoi4.xy $vf7, $vf8");
            VU0_SQC2(7, 0x0, d);
        }
        pkt->v[0].z = 0x3000;
        d1 = &pkt->v[1].x;
        pkt->v[0].f = 0x8000;
        {
            VU0_LQC2_INPUTS(8, q1, d1, d1);
            VU0_OP("vftoi4.xy $vf7, $vf8");
            VU0_SQC2(7, 0x0, d1);
        }
        pkt->v[1].z = 0x3000;
        d2 = &pkt->v[2].x;
        pkt->v[1].f = 0;
        {
            VU0_LQC2_INPUTS(8, q2, d2, d2);
            VU0_OP("vftoi4.xy $vf7, $vf8");
            VU0_SQC2(7, 0x0, d2);
        }
        pkt->v[2].z = 0x3000;
        d3 = &pkt->v[3].x;
        pkt->v[2].f = 0;
        {
            VU0_LQC2_INPUTS(8, q3, d3, d3);
            VU0_OP("vftoi4.xy $vf7, $vf8");
            VU0_SQC2(7, 0x0, d3);
        }
        pkt->v[3].z = 0x3000;
        d4 = pkt->v[0].st;
        pkt->v[3].f = 0;
        {
            VU0_LQC2_INPUTS(4, uv0, d4, d4);
            VU0_QMTC2_NI(5, qa);
            VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
            VU0_SQC2(4, 0x0, d4);
        }
        {
            float *d = pkt->v[1].st;
            float *u = uv[1];
            VU0_LQC2(4, 0x0, u);
            VU0_QMTC2_NI(5, qb);
            VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
            VU0_SQC2(4, 0x0, d);
        }
        {
            float *d = pkt->v[2].st;
            float *u = uv[2];
            VU0_LQC2(4, 0x0, u);
            VU0_QMTC2_NI(5, qc);
            VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
            VU0_SQC2(4, 0x0, d);
        }
        {
            register float *d __asm__("$3") = pkt->v[3].st; /* DEBT(REG) */
            VU0_LQC2(4, 0x0, uv3);
            VU0_QMTC2_NI(5, qd);
            VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
            VU0_SQC2(4, 0x0, d);
        }
        c = col.q;
        pkt->v[3].rgba = c;
        pkt->v[2].rgba = c;
        pkt->v[1].rgba = c;
        pkt->v[0].rgba = c;
        qwc = 14;
        while (GIF_CHCR & 0x100) {
        }
        *(volatile u32 *)0x1000E010 = 4;
        *(volatile u32 *)0x1000A010 = (u32)pkt | 0x80000000;
        *(volatile u32 *)0x1000A020 = qwc;
        GIF_CHCR = 0x100;
    next:
        ent += 0x10;
    }
    func_00256608();
}
#undef XF_25C350
#undef DIV_25C350
#undef CLIP_25C350

extern u32 D_00327800[];
extern u8 D_00338260[];
extern u8 D_0033CA20[];
extern u8 D_00355630[];
void func_002DD128(void *);
void func_002DCE38(void *, void *, void *);
void op1_md_draw(void *, void *);

typedef struct {
    u32 f00;
    u32 f04;
    s16 f08;
    u8 f0A;
    u8 pad0B;
    u32 f0C;
    u64 f10;
    u32 f18;
    u32 f1C;
    void *f20;
    u32 f24;
    u32 f28;
    void *f2C;
    u32 pad30;
    u32 pad34;
    u32 f38;
    u32 f3C;
    u32 f40;
    void *f44;
    u32 pad48[10];
} Op1MdDrawParam;

void func_0025CB68(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    Op1MdDrawParam param;
    u8 *base = (u8 *)lpamng;
    register u8 *mdl __asm__("$4") = D_00338260;
    register float *view __asm__("$11");
    register float *placement __asm__("$9");
    register u8 *mat __asm__("$3");
    float s;

    param.f00 = 4;
    param.f18 = D_00327800[*(u8 *)(base + 0x1156C)];
    ((u8 *)&param.f18)[3] = *(u8 *)(base + 0x11575) >> 1;
    param.f08 = 0x48;
    param.f04 = 0x01F00000;
    view = viewMatrix;
    placement = placementMatrix;
    param.f1C = 0;
    param.f0A = 0;
    param.f3C = 0;
    param.f38 = 0;
    param.f0C = 0;
    param.f10 = 0;
    param.f40 = 0;
    param.f20 = view;
    param.f44 = placement;
    param.f2C = 0;
    param.f28 = 0;
    param.f24 = 0;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    placementMatrix[14] = 12800.0f;
    placementMatrix[15] = 1.0f;
    MMI_SQ_ZERO(0x0, modelMatrix);
    MMI_SQ_ZERO(0x10, modelMatrix);
    MMI_SQ_ZERO(0x20, modelMatrix);
    MMI_SQ_ZERO(0x30, modelMatrix);
    {
        u8 *b2 = (u8 *)lpamng;
        register u32 off __asm__("$2") = 0x113D0;
        s = (*(float *)(b2 + 0x11554) * 3.0f + 125.0f) * 0.00078125f;
        *(u64 *)&modelMatrix[12] = *(u64 *)(b2 + 0x114D0);
        mat = b2 + off;
    }
    modelMatrix[14] = 0.0f;
    modelMatrix[15] = 1.0f;
    modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
    VU0_LQC2(28, 0, mat);
    VU0_LQC2(29, 0x10, mat);
    VU0_LQC2(30, 0x20, mat);
    VU0_LQC2(31, 0x30, mat);
    VU0_LQC2(24, 0, modelMatrix);
    VU0_LQC2(25, 0x10, modelMatrix);
    VU0_LQC2(26, 0x20, modelMatrix);
    VU0_LQC2(27, 0x30, modelMatrix);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0, view);
    VU0_SQC2(25, 0x10, view);
    VU0_SQC2(26, 0x20, view);
    VU0_SQC2(27, 0x30, view);
    op1_md_draw(mdl, &param);
}

/* draw parameter block of func_002CD590 (same layout as Draw256A90 in abmap_256098.c) */
typedef struct {
    u16 x00;
    u16 x02;
    u32 col;
    u64 x08;
    void *x10;
    void *x14;
    u8 x18;
    u8 pad19[3];
    void *x1C;
    u8 pad20[0x10];
} Draw25CD18;

typedef struct { u32 w0; u32 w4; u32 w8; u8 padC[0x24]; } Ent25CD18; /* DEBT(NAME): 0x30-byte records at lpamng+0xF828 */
typedef struct { u32 w0; u32 w4; u8 pad8[0xC]; } Tbl327820;
extern Tbl327820 D_00327820[];
extern float eff_sin_t[];

void func_0025CD18(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    Draw25CD18 draw;
    u8 *base = (u8 *)lpamng;
    int mask;
    int flag;
    u8 *vis;
    Ent25CD18 *tbl;
    Ent25CD18 *e;
    float *view;
    float *placement;
    float *trans;
    int col;
    /* DEBT(REG): the loop constants and the counter are pinned to the saved registers of the original */
    register u32 off __asm__("$22");
    register u32 c1 __asm__("$21");
    register u32 c2 __asm__("$20");
    register int n __asm__("$19");
    int cnt;
    int sel;
    u32 c;
    u8 *ent;
    int ang;

    ang = *(s32 *)(base + 0x11650) << 11;
    sel = *(u8 *)(base + 0x1156C);
    flag = *(u8 *)(base + 0x11573) == 1;
    cnt = *(s32 *)(base + 0x11654);
    mask = (1 << sel) & 0xFF;
    vis = base + 0x12E00;
    ent = base + 0x808;
    tbl = (Ent25CD18 *)(base + 0xF828);
    col = (eff_sin_t[((ang - 0x4000) & 0xFFFF) >> 4] + 1.0f) * 24.0f + 128.0f;
    n = *(s16 *)(base + 2);
    if (cnt < 16) {
        col = col * cnt / 16;
    }
    c = D_00327820[sel].w4;
    __asm__ volatile(""); /* DEBT(ORDER): keep the table load ahead of the MMI colour scaling */
    /* col = (rgba of c) * col >> 7, per byte */
    MMI_OP3("pextlw", col, col, col);
    MMI_OP3("pextlw", col, col, col);
    MMI_OP2Z("pextlb", c, c);
    MMI_OP2Z("pextlb", c, c);
    MMI_OP3("pmulth", col, c, col);
    MMI_OPI("psrlw", col, col, 7);
    MMI_OP2Z("ppacb", col, col);
    MMI_OP2Z("ppacb", col, col);
    view = viewMatrix;
    placement = placementMatrix;
    draw.x08 = 0;
    draw.x18 = 0;
    draw.x10 = view;
    draw.x1C = placement;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    draw.x02 = 0x14;
    placementMatrix[14] = 16384.0f;
    placementMatrix[15] = 1.0f;
    if (n-- != 0) {
        trans = &modelMatrix[12];
        off = 0x113D0;
        c1 = 0x80606060;
        c2 = 0x80252424;
        do {
            u32 none = 0xFFFF;

            if (*(u16 *)(ent + 6) != none && vis[*(u16 *)(ent + 0xA)] != 0) {
                u8 *mat;
                u32 a0;

                MMI_SQ_ZERO(0x0, modelMatrix);
                MMI_SQ_ZERO(0x10, modelMatrix);
                MMI_SQ_ZERO(0x20, modelMatrix);
                MMI_SQ_ZERO(0x30, modelMatrix);
                modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = 1.0f;
                {
                    /* DEBT(REG): temporaries of the original (x, y, z, 1) packing sequence */
                    register float *tr __asm__("$2");
                    register int t3 __asm__("$11");
                    register int t0 __asm__("$8");
                    register int t1 __asm__("$9");
                    register int t2 __asm__("$10");

                    __asm__ volatile(""); /* DEBT(ORDER) */
                    tr = trans;
                    t3 = 1;
                    t0 = *(s16 *)(ent + 0);
                    t1 = *(s16 *)(ent + 2);
                    __asm__ volatile(""); /* DEBT(ORDER) */
                    t2 = *(s16 *)(ent + 4);
                    MMI_OP3("pextlw", t0, t2, t0);
                    MMI_OP3("pextlw", t2, t3, t1);
                    MMI_OP3("pextlw", t0, t2, t0);
                    VU0_QMTC2_NI(4, t0);
                    VU0_OP("vitof0.xyzw $vf4, $vf4");
                    VU0_SQC2(4, 0, tr);
                }
                mat = (u8 *)lpamng + off;
                /* view = lpamng matrix (0x113D0) * model */
                VU0_LQC2(28, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_LQC2(30, 0x20, mat);
                VU0_LQC2(31, 0x30, mat);
                VU0_LQC2(24, 0, modelMatrix);
                VU0_LQC2(25, 0x10, modelMatrix);
                VU0_LQC2(26, 0x20, modelMatrix);
                VU0_LQC2(27, 0x30, modelMatrix);
                VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
                VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
                VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
                VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
                VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
                VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
                VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
                VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
                VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
                VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
                VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
                VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
                VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
                VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
                VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
                VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
                VU0_SQC2(24, 0, view);
                VU0_SQC2(25, 0x10, view);
                VU0_SQC2(26, 0x20, view);
                VU0_SQC2(27, 0x30, view);
                {
                    int k = sizeof(Ent25CD18); /* DEBT(FAKE): size loaded before the index (register order) */

                    e = (Ent25CD18 *)((u8 *)tbl + *(u16 *)(ent + 6) * k);
                }
                if (ent[0x21] & mask) {
                    draw.col = c1;
                    a0 = e->w0;
                } else {
                    draw.col = c2;
                    a0 = e->w4;
                }
                func_002CD590(a0, &draw);
                if (flag && (ent[0x22] & 2)) {
                    a0 = e->w8;
                    draw.col = col;
                    func_002CD590(a0, &draw);
                }
            }
            ent += 0x28;
        } while (n-- != 0);
    }
}


extern u8 D_003395E0[];
extern u8 D_0033A3F0[];
extern u32 D_003278B0[];
extern u32 D_003278D0[];
extern s32 D_00573A24;
extern float eff_sin_t[];
s32 _d050_cmpdf2(s64, s64) __asm__("func_002EC198");
s64 _d050_extendsfdf2(float) __asm__("func_002ED038");
void func_0025D050(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    Op1MdDrawParam param;
    int alpha;
    int ang;
    u8 *tbl;
    int alpha8;
    float *view;
    int matoff;
    Op1MdDrawParam *pp;
    u_long128 bright;
    u8 *base = (u8 *)lpamng;
    u8 *hi = base + 0x10000;
    u8 *rec;
    register int n __asm__("$16"); /* DEBT(REG) */
    float r2, rinv;
    float *placement;
    int k60 = 0x60;
    int k10000 = 0x10000;
    s32 *dp = &D_00573A24;
    tbl = base + 0x12E00;
    rec = base + 0x808;
    n = *(s16 *)(base + 2);
    if (_d050_cmpdf2(_d050_extendsfdf2(*(float *)(hi + 0x1340)), 0x3FE0000000000000) >= 0) {
        alpha = 0x80;
    } else if (*(float *)(hi + 0x1340) <= 0.375f) {
        alpha = 0;
    } else {
        alpha = (*(float *)(hi + 0x1340) - 0.375f) * 8.0f * 128.0f;
    }
    alpha8 = (alpha << 8) & 0xFFFF;
    ang = *(s32 *)((u8 *)lpamng + 0x1164C) << 11;
    param.f04 = 0x01F00000;
    view = viewMatrix;
    placement = placementMatrix;
    param.f1C = 0;
    param.f0A = 0;
    param.f3C = 0;
    param.f38 = 0;
    param.f0C = 0;
    param.f10 = 0;
    param.f40 = 0;
    param.f20 = view;
    param.f44 = placement;
    param.f28 = 0;
    param.f24 = 0;
    param.f2C = modelMatrix;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    placementMatrix[15] = 1.0f;
    {
        u8 *b = (u8 *)lpamng;
        float f = *(float *)(b + 0x11550);
        param.f28 = (u32)(b + 0x114D0);
        r2 = f * f;
        rinv = 65536.0f / f;
        param.f24 = (u32)(b + 0x11510);
    }
    n--;
    if (n != -1) {
        matoff = 0x113D0;
        do {
            register int n1 __asm__("$17"); /* DEBT(REG) */
            u8 *next; /* shares $16 with n (n is dead once n1 is computed) */
            if (*(u16 *)(rec + 6) != 0xFFFF && tbl[*(u16 *)(rec + 0xA)] != 0) {
                u8 *obj = (u8 *)lpamng + (*(u16 *)(rec + 6) * 0x30 + 0xF828);
                register float *pos __asm__("$20"); /* DEBT(REG) */
                float s;
                int bits;
                int d;
                u32 mask;
                register s16 *offs __asm__("$22"); /* DEBT(REG) */
                s = *(float *)(obj + 0x10);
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
                    u8 *c = (u8 *)lpamng + 0x114D0;
                    VU0_ABM_DIST2(bits, pos, c);
                }
                if (*(float *)&bits < r2) {
                    int q;
                    float l;

                    param.f00 = 0x44;
                    VU0_ABM_SQRT(q, bits);
                    l = *(float *)&q;
                    l *= rinv;
                    VU0_ABM_FTOI0(d, l);
                    if (d < 0x4000) {
                        register int k14 __asm__("$2") = 0x14000; /* DEBT(REG) */
                        d = k14 - (d << 2);
                        if (d > 0xFFFF) {
                            goto skip;
                        }
                        __asm__("" : : "r"(k14)); /* DEBT(REG): no instruction; keeps $2 occupied across the compare */
                    }
                    {
                        int e;

                        d = k10000 - d;
                        e = (k60 * d) >> 16;
                        param.f08 = 0x48;
                        param.f18 = 0x80808080;
                        d = e & 0xFF;
                        placementMatrix[14] = 16896.0f;
                        ((u8 *)&param)[0x4D] = d;
                        ((u8 *)&param.f18)[3] = (u32)d >> 1;
                    }
                    ((u8 *)&param)[0x4C] = 0;
                    {
                        u8 *mat = (u8 *)lpamng + matoff;
                        VU0_ABM_MUL_MATRIX(view, mat, modelMatrix);
                    }
                    pp = &param;
                    {
                        register Op1MdDrawParam *arg __asm__("$5") = pp; /* DEBT(REG) */

                        /* DEBT(ORDER): no instruction (arg = arg); makes the scheduler load the argument before
                         * the model address, as in the original */
                        __asm__("" : "=r"(arg) : "0"(arg));
                        op1_md_draw(D_003395E0, arg);
                    }
                } else {
                    ((u8 *)&param)[0x4D] = 0;
                }
            skip:
                if (alpha != 0 && *(s16 *)(obj + 0x14) != 0x1000) {
                    int j;
                    int k80, k2c, k24;
                    float fa, fb, fc;
                    u32 *pd;
                    u32 *pb;

                    {
                        u32 ma = rec[0x21];
                        u32 mb = ((u8 *)lpamng + k10000)[0x1579];

                        mask = ma & mb;
                    }
                    offs = (s16 *)(obj + 0x14);
                    if (mask != 0) {
                        int k = k60;
                        int v;

                        v = (int)((float)*dp * (eff_sin_t[((u32)(ang + *(u16 *)(rec + 0x26)) >> 4) & 0xFFF] * 0.15f));
                        v += 0x60;
                        v += k >> 3;
                        MMI_OP3("pextlw", v, v, v);
                        MMI_OP3("pextlw", bright, v, v);
                    }
                    n1 = n - 1;
                    param.f08 = alpha8 | 0x64;
                    fc = 0.0008f;
                    fa = 28928.0f;
                    fb = 12544.0f;
                    pd = D_003278D0;
                    pb = D_003278B0;
                    for (j = 0; j < 7; pd++, pb++, j++, offs += 2, mask >>= 1) {
                        next = rec + 0x28;
                        k80 = 0x80;
                        k2c = 0x2C;
                        k24 = 0x24;
                        if (mask & 1) {
                            u32 c;
                            MMI_ABM_COLOR_SCALE(c, pb, bright);
                            param.f18 = c;
                            ((u8 *)&param.f18)[3] = k80;
                            param.f00 = k2c;
                            placementMatrix[14] = fa;
                        } else {
                            param.f00 = k24;
                            param.f18 = *pd;
                            placementMatrix[14] = fb;
                        }
                        s = *(float *)(obj + 0x10);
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
                        op1_md_draw(D_0033A3F0, &param);
                    }
                    goto adv;
                }
            }
            n1 = n - 1;
            next = rec + 0x28;
            __asm__("" : : "r"(next)); /* DEBT(REG): no instruction; extra reference */
        adv:
            rec = next;
            n = n1;
        } while (n != -1);
    }
}


T6_AbmDrawWork *func_0025D750(int abe, int z)
{
    T6_AbmDrawWork *w = (T6_AbmDrawWork *)func_002B3888(sizeof(T6_AbmDrawWork));

    func_002565C8();
    w->abe = abe;
    w->z = z;
    w->v[0].z = w->v[1].z = w->v[2].z = 0.0f;
    w->v[0].w = w->v[1].w = w->v[2].w = 1.0f;
    return w;
}

void func_0025D7C8(void) {
    func_00256608();
    func_002B39C0(0x1F0);
}

/* Same as func_0025DFD0 with five points per segment and vertex colours instead of texture coordinates.
 * DEBT(NAME): work-area member names are guesses. */
typedef struct { int x, y, z, w; } IVec25D7E8;
typedef struct {
    float v[3][4];
    float o[3][4];
    IVec25D7E8 a[5]; /* previous cross-section, 28.4 screen xy */
    u8 padB0[0x20];
    IVec25D7E8 b[5]; /* current cross-section */
    u8 pad120[0x20];
    int col[5];
    u8 pad154[0x1E0 - 0x154];
    int w1E0;
    int w1E4;
    int w1E8;
} Work25D7E8;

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

void func_0025D7E8(Work25D7E8 *w, u64 *src, int n)
{
    float *o0 = w->o[0];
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
    u64 *s;

    *(u64 *)w->v[0] = src[0];
    w->v[0][2] = 0.0f;
    w->v[0][3] = one;
    {
        u8 *mat = (u8 *)lpamng + 0x113D0;
        VU0_ABM_APPLY_POINT(o0b, mat, w);
    }
    qa = w->o[0][3];
    z = 0.0f;
    if (qa <= z) {
        return;
    }
    VU0_ABM_PERSP_DIV_TO(o0, o0, qa);
    VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
    c = 0x4580000045800000ULL;
    VU0_ABM_CLIP_XY(flag, o0, c);
    if (flag & 0xC0) {
        return;
    }
    *(u64 *)w->v[1] = src[1];
    w->v[1][2] = z;
    w->v[1][3] = one;
    o1 = w->o[1];
    v1 = w->v[1];
    {
        u8 *mat = (u8 *)lpamng + 0x11490;
        VU0_ABM_APPLY_POINT(o1, mat, v1);
    }
    VU0_ABM_PERSP_DIV_TO(o1, o1, w->o[0][3]);
    *(u64 *)w->v[2] = src[2];
    o2 = w->o[2];
    v2 = w->v[2];
    w->v[2][2] = z;
    w->v[2][3] = one;
    {
        u8 *mat = (u8 *)lpamng + 0x11490;
        VU0_ABM_APPLY_POINT(o2, mat, v2);
    }
    VU0_ABM_PERSP_DIV_TO(o2, o2, w->o[0][3]);
    VU0_ABM_FTOI4_XY(&w->a[0], o0);
    VU0_ABM_FTOI4_XY(&w->a[1], o1);
    STEP_25D7E8(w->o[1], w->a[1], w->a[0]);
    VU0_ABM_FTOI4_XY(&w->a[3], o1);
    w->a[3].x += w->a[0].x;
    w->a[3].y += w->a[0].y;
    VU0_ABM_FTOI4_XY(&w->a[2], o2);
    STEP_25D7E8(w->o[2], w->a[2], w->a[0]);
    VU0_ABM_FTOI4_XY(&w->a[4], o2);
    w->a[4].x += w->a[0].x;
    w->a[4].y += w->a[0].y;
    cnt = n - 1;
    s = src + 3;
    while (GIF_CHCR & 0x100) {
    }
    for (k = 2; k != 0; ) {
        D_00327914 ^= 1;
        p = (AbmStrip5Pkt *)D_006A3900[D_00327914];
        k--;
        p->tag[0] = ((s64)w->w1E0 << 47) | 0x3000400000008005;
        p->tag[1] = 0x55E;
        p->v[0].col = w->col[0];
        p->v[1].col = w->col[1];
        p->v[2].col = w->col[2];
        p->v[3].col = w->col[3];
        p->v[4].col = w->col[4];
        p->v[0].one = 1;
        p->v[1].one = 1;
        p->v[2].one = 1;
        p->v[3].one = 1;
        p->v[4].one = 1;
        p->v[0].z = w->w1E4;
        p->v[0].f = 0x8000;
        p->v[0].z2 = w->w1E4;
        p->v[0].f2 = 0;
        p->v[1].z = w->w1E4;
        p->v[1].f = 0;
        p->v[1].z2 = w->w1E4;
        p->v[1].f2 = 0;
        p->v[2].z = w->w1E8;
        p->v[2].f = 0;
        p->v[2].z2 = w->w1E8;
        p->v[2].f2 = 0;
        p->v[3].z = w->w1E8;
        p->v[3].f = 0;
        p->v[3].z2 = w->w1E8;
        p->v[3].f2 = 0;
        p->v[4].z = w->w1E4;
        p->v[4].f = 0;
        p->v[4].z2 = w->w1E4;
        p->v[4].f2 = 0;
    }
    goto enter; /* DEBT(FAKE): loop entered past its increment, as in the original (the loop is not loop-optimised) */
    do {
        s += 3;
    enter:
        *(u64 *)w->v[0] = s[0];
        {
            u8 *mat = (u8 *)lpamng + 0x113D0;
            VU0_ABM_APPLY_POINT(o0b, mat, w);
        }
        qb = w->o[0][3];
        if (qb <= 0.0f) {
            return;
        }
        VU0_ABM_PERSP_DIV_TO(o0, o0, qb);
        VU0_OP("vsub.xyzw $vf4, $vf0, $vf0");
    c = 0x4580000045800000ULL;
    VU0_ABM_CLIP_XY(flag, o0b, c);
        if (flag & 0xC0) {
            return;
        }
        *(u64 *)w->v[1] = s[1];
        {
            u8 *mat = (u8 *)lpamng + 0x11490;
            VU0_ABM_APPLY_POINT(o1, mat, v1);
        }
        VU0_ABM_PERSP_DIV_TO(o1, o1, w->o[0][3]);
        *(u64 *)w->v[2] = s[2];
        {
            u8 *mat = (u8 *)lpamng + 0x11490;
            VU0_ABM_APPLY_POINT(o2, mat, v2);
        }
        VU0_ABM_PERSP_DIV_TO(o2, o2, w->o[0][3]);
        VU0_ABM_FTOI4_XY(&w->b[0], o0);
        VU0_ABM_FTOI4_XY(&w->b[1], o1);
        STEP_25D7E8(w->o[1], w->b[1], w->b[0]);
        VU0_ABM_FTOI4_XY(&w->b[3], o1);
        w->b[3].x += w->b[0].x;
        w->b[3].y += w->b[0].y;
        VU0_ABM_FTOI4_XY(&w->b[2], o2);
        STEP_25D7E8(w->o[2], w->b[2], w->b[0]);
        VU0_ABM_FTOI4_XY(&w->b[4], o2);
        x = D_00327914 ^ 1;
        p = (AbmStrip5Pkt *)D_006A3900[x];
        i = 0x10;
        w->b[4].x += w->b[0].x;
        w->b[4].y += w->b[0].y;
        p->v[0].xy = *(s64 *)&w->a[1];
        p->v[0].xy2 = *(s64 *)&w->b[1];
        p->v[1].xy = *(s64 *)&w->a[2];
        p->v[1].xy2 = *(s64 *)&w->b[2];
        p->v[2].xy = *(s64 *)&w->a[3];
        p->v[2].xy2 = *(s64 *)&w->b[3];
        p->v[3].xy = *(s64 *)&w->a[4];
        p->v[3].xy2 = *(s64 *)&w->b[4];
        p->v[4].xy = *(s64 *)&w->a[0];
        p->v[4].xy2 = *(s64 *)&w->b[0];
        D_00327914 = x;
        cnt--;
        t0 = *(u_long128 *)&w->b[0];
        t1 = *(u_long128 *)&w->b[1];
        t2 = *(u_long128 *)&w->b[2];
        t3 = *(u_long128 *)&w->b[3];
        t4 = *(u_long128 *)&w->b[4];
        while (GIF_CHCR & 0x100) {
        }
        *(volatile u32 *)0x1000E010 = 4;
        *(volatile u32 *)0x1000A010 = (u32)p | 0x80000000;
        *(volatile u32 *)0x1000A020 = i;
        GIF_CHCR = 0x100;
        *(u_long128 *)&w->a[0] = t0;
        *(u_long128 *)&w->a[1] = t1;
        *(u_long128 *)&w->a[2] = t2;
        *(u_long128 *)&w->a[3] = t3;
        *(u_long128 *)&w->a[4] = t4;
    } while (cnt != 0);
}
#undef STEP_25D7E8


/* Draws a strip of textured quads between consecutive point triples (3 x u64 xy pairs each), one GIF packet per segment.
 * DEBT(NAME): work-area member names are guesses. */
typedef union { struct { int r, g, b, a; } c; u_long128 q; } IVec25DFD0;
typedef struct {
    float v[3][4];
    float o[3][4];
    IVec25DFD0 a[7];
    IVec25DFD0 b[7];
    int tex[7];
    u8 pad15C[0x1E0 - 0x15C];
    int w1E0;
    int w1E4;
    int w1E8;
} Work25DFD0;

typedef struct { s64 tex; s64 one; s64 xy; int z; int f; s64 xy2; int z2; int f2; } AbmStripVtx;
typedef struct { s64 tag[2]; AbmStripVtx v[7]; } AbmStripPkt;

/* out = matrix * (x, y, z, 1); the multi-input lqc2/sqc2 forms (DEBT(ORDER)/DEBT(REG)) stand in for the original single inline-asm
 * statements: they keep all operands of one VU operation live together, which sets register priorities as in the original */
#define XFORM1_25DFD0(src, mat, dst) \
    VU0_LQC2_IN1(27, src, mat); \
    VU0_LQC2(28, 0x0, mat); \
    VU0_LQC2(29, 0x10, mat); \
    VU0_LQC2(30, 0x20, mat); \
    VU0_LQC2(31, 0x30, mat); \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w"); \
    VU0_SQC2(26, 0x0, dst)
#define XFORM3_25DFD0(src, mat, dst) \
    VU0_LQC2_INPUTS(27, src, mat, dst); \
    VU0_LQC2(28, 0x0, mat); \
    VU0_LQC2(29, 0x10, mat); \
    VU0_LQC2(30, 0x20, mat); \
    VU0_LQC2(31, 0x30, mat); \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w"); \
    VU0_SQC2(26, 0x0, dst)
#define XFORM2_25DFD0(src, mat, dst) \
    VU0_LQC2_INPUTS(27, src, mat, dst); \
    VU0_LQC2(28, 0x0, mat); \
    VU0_LQC2(29, 0x10, mat); \
    VU0_LQC2(30, 0x20, mat); \
    VU0_LQC2(31, 0x30, mat); \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w"); \
    VU0_SQC2_IN1(26, dst, src)
#define PDIV_25DFD0(qv, p, R) { \
    register float q_ __asm__(R) = (qv); /* DEBT(REG): w kept in an FPU register, moved to a GPR for qmtc2 as in the original */ \
    VU0_LQC2_IN1(4, p, q_); \
    VU0_QMTC2_NI(5, q_); \
    VU0_OP("vdiv Q, $vf0w, $vf5x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf4, $vf4, Q"); \
    VU0_SQC2(4, 0x0, p); }
#define CLIP_25DFD0(c, p, flag) \
    VU0_OP("vsub.xyzw $vf4, $vf0, $vf0"); \
    c = 0x4580000045800000ULL; \
    VU0_LQC2(7, 0x0, p); \
    VU0_QMTC2_NI(6, c); \
    VU0_CTC2_NI_ZERO(16); \
    VU0_OP("vsub.xyw $vf5, $vf7, $vf4"); \
    VU0_OP("vsub.xy $vf5, $vf6, $vf7"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_OP("vnop"); \
    VU0_CFC2_NI(flag, 16)
#define FTOI_25DFD0(src, dst) \
    VU0_LQC2_IN1(8, src, dst); \
    VU0_OP("vftoi4.xy $vf7, $vf8"); \
    VU0_SQC2(7, 0x0, dst)

#define STEP_25DFD0(o, d, base) \
    (o)[0] += (o)[0]; (d).c.r += (base).c.r; (d).c.g += (base).c.g; (o)[1] += (o)[1]

void func_0025DFD0(Work25DFD0 *w, u64 *src, int n)
{
    float *o0 = w->o[0];
    float *o0b = o0;
    float *o1, *o2, *v1, *v2;
    float z;
    float qa, qb;
    float one = 1.0f;
    u32 flag;
    u64 c;
    AbmStripPkt *p;
    register int i __asm__("$18"); /* DEBT(REG): setup pass counter, then the DMA QWC */
    int cnt;
    s64 e;
    int x, r, g, r6, g6, r0, g0;
    u_long128 t0, t5, t6, t1, t2, t3, t4; /* DEBT(REG): declaration order fixes the register order of the quad copies */
    u64 *s;

    *(u64 *)w->v[0] = src[0];
    w->v[0][2] = 0.0f;
    w->v[0][3] = one;
    {
        register u32 off __asm__("$2") = 0x113D0; /* DEBT(REG): as in func_0025CB68 */
        u8 *mat = (u8 *)lpamng + off;
        XFORM1_25DFD0(w, mat, o0b);
    }
    qa = w->o[0][3];
    z = 0.0f;
    if (qa <= z) {
        return;
    }
    PDIV_25DFD0(qa, o0, "$f0")
    CLIP_25DFD0(c, o0, flag);
    if (flag & 0xC0) {
        return;
    }
    *(u64 *)w->v[1] = src[1];
    w->v[1][2] = z;
    w->v[1][3] = one;
    o1 = w->o[1];
    v1 = w->v[1];
    {
        u8 *mat = (u8 *)lpamng + 0x11490;
        XFORM2_25DFD0(v1, mat, o1);
    }
    PDIV_25DFD0(w->o[0][3], o1, "$f0")
    *(u64 *)w->v[2] = src[2];
    o2 = w->o[2];
    v2 = w->v[2];
    w->v[2][2] = z;
    w->v[2][3] = one;
    {
        u8 *mat = (u8 *)lpamng + 0x11490;
        XFORM2_25DFD0(v2, mat, o2);
    }
    PDIV_25DFD0(w->o[0][3], o2, "$f0")
    FTOI_25DFD0(o0, &w->a[0]);
    FTOI_25DFD0(o1, &w->a[1]);
    STEP_25DFD0(w->o[1], w->a[1], w->a[0]);
    FTOI_25DFD0(o1, &w->a[3]);
    STEP_25DFD0(w->o[1], w->a[3], w->a[0]);
    FTOI_25DFD0(o1, &w->a[5]);
    w->a[5].c.r += w->a[0].c.r;
    w->a[5].c.g += w->a[0].c.g;
    FTOI_25DFD0(o2, &w->a[2]);
    STEP_25DFD0(w->o[2], w->a[2], w->a[0]);
    FTOI_25DFD0(o2, &w->a[4]);
    STEP_25DFD0(w->o[2], w->a[4], w->a[0]);
    FTOI_25DFD0(o2, &w->a[6]);
    w->a[6].c.r += w->a[0].c.r;
    w->a[6].c.g += w->a[0].c.g;
    cnt = n - 1;
    s = src + 3;
    while (GIF_CHCR & 0x100) {
    }
    for (i = 2; i != 0; ) {
        D_00327914 ^= 1;
        p = (AbmStripPkt *)D_006A3900[D_00327914];
        i--;
        p->tag[0] = ((s64)w->w1E0 << 47) | 0x3000400000008007;
        p->tag[1] = 0x55E;
        p->v[0].tex = w->tex[0];
        p->v[1].tex = w->tex[1];
        p->v[2].tex = w->tex[2];
        p->v[3].tex = w->tex[3];
        p->v[4].tex = w->tex[4];
        p->v[5].tex = w->tex[5];
        p->v[6].tex = w->tex[6];
        p->v[0].one = 1;
        p->v[1].one = 1;
        p->v[2].one = 1;
        p->v[3].one = 1;
        p->v[4].one = 1;
        p->v[5].one = 1;
        p->v[6].one = 1;
        p->v[0].z = w->w1E4;
        p->v[0].f = 0x8000;
        p->v[0].z2 = w->w1E4;
        p->v[0].f2 = 0;
        p->v[1].z = w->w1E4;
        p->v[1].f = 0;
        p->v[1].z2 = w->w1E4;
        p->v[1].f2 = 0;
        p->v[2].z = w->w1E8;
        p->v[2].f = 0;
        p->v[2].z2 = w->w1E8;
        p->v[2].f2 = 0;
        p->v[3].z = w->w1E8;
        p->v[3].f = 0;
        p->v[3].z2 = w->w1E8;
        p->v[3].f2 = 0;
        p->v[4].z = w->w1E8;
        p->v[4].f = 0;
        p->v[4].z2 = w->w1E8;
        p->v[4].f2 = 0;
        p->v[5].z = w->w1E8;
        p->v[5].f = 0;
        p->v[5].z2 = w->w1E8;
        p->v[5].f2 = 0;
        p->v[6].z = w->w1E4;
        p->v[6].f = 0;
        p->v[6].z2 = w->w1E4;
        p->v[6].f2 = 0;
    }
    goto enter; /* DEBT(FAKE): loop entered past its increment, as in the original (the loop is not loop-optimised) */
    do {
        s += 3;
    enter:
        *(u64 *)w->v[0] = s[0];
        {
            u8 *mat = (u8 *)lpamng + 0x113D0;
            XFORM1_25DFD0(w, mat, o0b);
        }
        qb = w->o[0][3];
        if (qb <= 0.0f) {
            return;
        }
        PDIV_25DFD0(qb, o0, "$f1")
        CLIP_25DFD0(c, o0b, flag);
        if (flag & 0xC0) {
            return;
        }
        *(u64 *)w->v[1] = s[1];
        {
            u8 *mat = (u8 *)lpamng + 0x11490;
            XFORM3_25DFD0(v1, mat, o1);
        }
        PDIV_25DFD0(w->o[0][3], o1, "$f0")
        *(u64 *)w->v[2] = s[2];
        {
            u8 *mat = (u8 *)lpamng + 0x11490;
            XFORM3_25DFD0(v2, mat, o2);
        }
        PDIV_25DFD0(w->o[0][3], o2, "$f0")
        FTOI_25DFD0(o0, &w->b[0]);
        FTOI_25DFD0(o1, &w->b[1]);
        STEP_25DFD0(w->o[1], w->b[1], w->b[0]);
        FTOI_25DFD0(o1, &w->b[3]);
        STEP_25DFD0(w->o[1], w->b[3], w->b[0]);
        FTOI_25DFD0(o1, &w->b[5]);
        w->b[5].c.r += w->b[0].c.r;
        w->b[5].c.g += w->b[0].c.g;
        FTOI_25DFD0(o2, &w->b[2]);
        STEP_25DFD0(w->o[2], w->b[2], w->b[0]);
        FTOI_25DFD0(o2, &w->b[4]);
        STEP_25DFD0(w->o[2], w->b[4], w->b[0]);
        {
            register IVec25DFD0 *d6 __asm__("$6") = &w->b[6]; /* DEBT(REG): local allocation of the last destination pointer */
            FTOI_25DFD0(o2, d6);
        }
        /* DEBT(ORDER): the packet index store and the last vertex add are split around the first packet stores, as scheduled in the original */
        x = D_00327914 ^ 1;
        p = (AbmStripPkt *)D_006A3900[x];
        i = 0x16;
        g6 = w->b[6].c.g;
        r6 = w->b[6].c.r;
        r0 = w->b[0].c.r;
        g0 = w->b[0].c.g;
        r = r6 + r0;
        g = g6 + g0;
        p->v[0].xy = *(s64 *)&w->a[1];
        cnt--;
        w->b[6].c.r = r;
        w->b[6].c.g = g;
        p->v[0].xy2 = *(s64 *)&w->b[1];
        D_00327914 = x;
        p->v[1].xy = *(s64 *)&w->a[2];
        p->v[1].xy2 = *(s64 *)&w->b[2];
        p->v[2].xy = *(s64 *)&w->a[3];
        p->v[2].xy2 = *(s64 *)&w->b[3];
        p->v[3].xy = *(s64 *)&w->a[4];
        p->v[3].xy2 = *(s64 *)&w->b[4];
        p->v[4].xy = *(s64 *)&w->a[5];
        p->v[4].xy2 = *(s64 *)&w->b[5];
        p->v[5].xy = *(s64 *)&w->a[6];
        p->v[5].xy2 = *(s64 *)&w->b[6];
        p->v[6].xy = *(s64 *)&w->a[0];
        t0 = w->b[0].q;
        t1 = w->b[1].q;
        t2 = w->b[2].q;
        t3 = w->b[3].q;
        t4 = w->b[4].q;
        t5 = w->b[5].q;
        t6 = w->b[6].q;
        e = *(s64 *)&w->b[0];
        p->v[6].xy2 = e;
        /* DEBT(FAKE): empty asm (no instruction); gives the QWC constant a dependent so it is scheduled ahead of the hoisted GIF_CHCR address */
        __asm__("" : "+r"(i) : "r"(e));
        {
            while (GIF_CHCR & 0x100) {
            }
            *(volatile u32 *)0x1000E010 = 4;
            *(volatile u32 *)0x1000A010 = (u32)p | 0x80000000;
            *(volatile u32 *)0x1000A020 = i;
            {
                register int k __asm__("$2") = 0x100; /* DEBT(REG): keeps the first quad store behind the constant load */

                w->a[0].q = t0;
                GIF_CHCR = k;
            }
            w->a[1].q = t1;
            w->a[2].q = t2;
            w->a[3].q = t3;
            w->a[4].q = t4;
            w->a[5].q = t5;
            w->a[6].q = t6;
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

typedef union { int w[4]; u_long128 q; } Abm950Q;
typedef struct {
    Vec4 v[3];
    u8 pad30[0x110];
    Abm950Q out[2];  /* 0x140 */
    Abm950Q cA[2];   /* 0x160 */
    Abm950Q cB[2];   /* 0x180 */
    Abm950Q cC;      /* 0x1A0 */
    u8 pad1B0[0x10];
    Abm950Q cD[2];   /* 0x1C0 */
    int abe;
    int z;
    int w1E8;
    int w1EC;
} Abm950Work;
typedef struct { u8 pad0[8]; u16 h8; u16 hA; u8 bC; u8 bD; u8 padE[2]; int w10; } Abm950Ent;
typedef struct { u32 w0; u32 w4; u32 w8; u32 wC; u32 w10; } Abm950Tbl;
extern Abm950Tbl _abm950_tbl[] __asm__("D_00327820");
void func_00256650(s64 a, s64 b);


/* x = x + (((y - x) * fac) >> 7) on each colour byte (fac = four copies of the 0..128 blend weight) */
#define ABM950_LERP(x, y) MMI_ABM_LERP_COLOR(x, y, fac)

void func_0025E950(void) __attribute__((register_precision(s3, 128)));
void func_0025E950(void)
{
    Abm950Work *w = (Abm950Work *)func_0025D750(1, 0x1000);
    u8 *base = (u8 *)lpamng;
    u8 *b2;
    u8 *flag;
    Abm950Ent *ent;
    int mask;
    int n;
    int fac;
    int t;
    u32 v;
    float f;
    long a, b;

    t = *(float *)(base + 0x115D0) * 128.0f;
    flag = base + 0x12E00;
    mask = (1 << *(u8 *)(base + 0x1156C)) & 0xFF;
    n = *(s16 *)(base + 4);
    ent = (Abm950Ent *)(base + 0xA808);
    MMI_OP3V("pextlw", fac, t, t);
    MMI_OP3V("pextlw", fac, fac, fac);
    {
        register int k __asm__("$3") = 0x3000; /* DEBT(REG) */

        w->w1E8 = k;
    }
    func_00256650(0x31000108, 0x4E);
    func_00256650(0x30000, 0x47);
    func_00256650(0x8000000044, 0x42);
    w->cA[0].w[0] = w->cA[0].w[1] = 0x80131313;
    w->cA[0].w[2] = w->cA[0].w[3] = 0x80181818;
    w->cA[1].w[0] = 0x80090909;
    w->cD[0].w[0] = w->cD[0].w[1] = 0x80131313;
    w->cD[0].w[2] = w->cD[0].w[3] = 0x80181818;
    w->cD[1].w[0] = w->cD[1].w[1] = 0x800C0C0C;
    w->cD[1].w[2] = 0x80090909;
    b2 = (u8 *)lpamng;
    w->cB[0].w[0] = w->cB[0].w[1] = _abm950_tbl[*(u8 *)(b2 + 0x1156C)].w0;
    w->cB[0].w[2] = w->cB[0].w[3] = _abm950_tbl[*(u8 *)(b2 + 0x1156C)].w4;
    v = _abm950_tbl[*(u8 *)(b2 + 0x1156C)].w8;
    w->cB[1].w[1] = v;
    w->cB[1].w[0] = v;
    w->cB[1].w[3] = v & 0xFFFFFF;
    w->cB[1].w[2] = _abm950_tbl[*(u8 *)(b2 + 0x1156C)].wC;
    f = (eff_sin_t[((*(s32 *)(b2 + 0x1164C) << 12) & 0xFFFF) >> 4] + 1.0f) * 48.0f + 64.0f;
    a = (int)(f - f * 0.2f);
    b = (int)(f - f * 0.0f);
    w->cC.w[0] = w->cC.w[1] = a | (a << 8) | (a << 16) | 0x80000000;
    w->cC.w[2] = w->cC.w[3] = b | (b << 8) | (b << 16) | 0x80000000;
    for (; n-- != 0; ent++) {
        if (flag[ent->h8] | flag[ent->hA]) {
            if (ent->bC & mask) {
                if (ent == *(Abm950Ent **)((u8 *)lpamng + 0x115A8)) {
                    w->abe = 0x41;
                    {
                        int x = w->cA[0].w[0];
                        int y = w->cB[0].w[0];

                        ABM950_LERP(x, y);
                        w->out[0].w[1] = w->out[0].w[0] = x;
                    }
                    {
                        int x = w->cA[0].w[2];
                        int y = w->cB[0].w[2];

                        ABM950_LERP(x, y);
                        w->out[0].w[3] = w->out[0].w[2] = x;
                    }
                    {
                        int x = w->cB[1].w[3];
                        int y = w->cB[1].w[0];

                        ABM950_LERP(x, y);
                        w->out[1].w[1] = w->out[1].w[0] = x;
                    }
                    {
                        int x = w->cA[1].w[0];
                        int y = w->cB[1].w[2];

                        ABM950_LERP(x, y);
                        w->out[1].w[2] = x;
                    }
                    func_0025DFD0((Work25DFD0 *)w, (u64 *)ent->w10, ent->bD);
                    w->abe = 1;
                } else {
                    w->out[0].q = w->cB[0].q;
                    w->out[1].q = w->cB[1].q;
                    func_0025DFD0((Work25DFD0 *)w, (u64 *)ent->w10, ent->bD);
                }
            } else {
                w->out[0].q = w->cA[0].q;
                w->out[1].q = w->cA[1].q;
                func_0025D7E8((Work25D7E8 *)w, (void *)ent->w10, ent->bD);
            }
        }
    }
    func_0025D7C8();
}
#undef ABM950_LERP

void func_0025EDA0(void)
{
    float v0[4] __attribute__((aligned(16)));
    float v1[4] __attribute__((aligned(16)));
    u8 clip[18 * 21];
    u8 *dst;
    register u8 *cp __asm__("$5");
    u8 *clip0;
    u8 *out;
    register float *v1p __asm__("$4");
    register float z0 __asm__("$f3");
    int y;
    int x;

    v0[2] = 0.0f;
    v0[3] = 1.0f;
    z0 = *(volatile float *)&v0[2];
    dst = (u8 *)lpamng + 0x11660;
    cp = clip;
    clip0 = cp;
    v1p = v1;
    for (v0[1] = -2336.0f; v0[1] <= 2080.0f; v0[1] += 256.0f) {
        for (v0[0] = -2560.0f; v0[0] <= 2560.0f; v0[0] += 256.0f) {
            u8 *mtx = (u8 *)lpamng + 0x113D0;
            VU0_LQC2(27, 0x0, v0);
            VU0_LQC2(28, 0x0, mtx);
            VU0_LQC2(29, 0x10, mtx);
            VU0_LQC2(30, 0x20, mtx);
            VU0_LQC2(31, 0x30, mtx);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0x0, v1p);
            if (v1[3] > z0) {
                u32 bits;
                u32 qbits;
                u32 cflag;
                float qf;
                register u64 c1 __asm__("$2");
                register u64 c2 __asm__("$2");

                MIPS_MFC1(bits, v1[3]);
                VU0_LQC2(4, 0x0, v1p);
                VU0_QMTC2_NI(5, bits);
                VU0_OP("vdiv Q, $vf0w, $vf5x");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyzw $vf4, $vf4, Q");
                VU0_OP("vaddq.x $vf10, $vf0, Q");
                __asm__ volatile("qmfc2.ni %0, $vf10" : "=r"(qbits));
                VU0_SQC2(4, 0x0, v1p);
                __asm__("mtc1 %1, %0" : "=f"(qf) : "r"(qbits));
                c1 = 0x44E0000044D80000ULL;
                VU0_QMTC2_NI(4, c1);
                c2 = 0x4510000045140000ULL;
                VU0_LQC2(7, 0x0, v1p);
                VU0_QMTC2_NI(5, c2);
                VU0_CTC2_NI_ZERO(16);
                VU0_OP("vsub.xy $vf6, $vf7, $vf4");
                VU0_OP("vsub.xy $vf6, $vf5, $vf7");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_OP("vnop");
                VU0_CFC2_NI(cflag, 16);
                *cp++ = cflag & 0xC0;
                VU0_LQC2(8, 0x0, v1p);
                VU0_OP("vftoi4.xy $vf7, $vf8");
                VU0_OP("vftoi0.zw $vf7, $vf8");
                VU0_SQC2(7, 0x0, dst);
                *(float *)(dst + 0xC) = qf;
            } else {
                *cp++ = 0xFF;
            }
            dst += 0x10;
        }
    }
    out = (u8 *)lpamng + 0x12E00;
    cp = clip0;
    for (y = 0; y < 17; y++) {
        u8 *p = cp;
        cp = p + 21;
        __asm__("" : "+r"(p));
        for (x = 0; x < 20; x++, out++, p++) {
            if (p[0] == 0 || p[1] == 0 || p[21] == 0 || p[22] == 0) {
                *out = 1;
            } else {
                *out = 0;
            }
        }
    }
}

/* Draws the 20x17 background grid: one textured GS quad (4 STQ/RGBAQ/XYZF2 vertices) per visible cell, sent over GIF DMA. */
typedef struct { int x, y; int w8; float q; } AbmGridVtx; /* screen-space grid vertex built by func_0025EDA0 */
typedef union { struct { int r, g, b, a; } c; u_long128 q; } AbmIVec;
typedef struct { float s, t, q, w; AbmIVec rgba; int x, y, z, f; } AbmGsVtx;
typedef struct { s64 tag[2]; AbmGsVtx v[4]; } AbmGsQuadPkt;
extern u8 *D_00327780[];
void func_00256650(s64 a, s64 b);

void func_0025EFC0(void) __attribute__((register_precision(s3, 128)));
void func_0025EFC0(void)
{
    AbmIVec col;
    u8 *flag;
    u8 *tex;
    AbmGridVtx *row;
    int i, j;

    flag = (u8 *)lpamng + 0x12E00;
    tex = D_00327780[*(s16 *)((u8 *)lpamng + 6)];
    tex += *(s16 *)(tex + 0x10);
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    func_002565C8();
    func_00256650(0x31000108, 0x4E);
    func_00256650(0x70000, 0x47);
    func_00256650(0x8000000044, 0x42);
    func_00256650(*(s64 *)(tex + 0x10), 6);
    row = (AbmGridVtx *)((u8 *)lpamng + 0x11660);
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
                D_00327914 ^= 1;
                p = D_006A3900[D_00327914];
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
                *(volatile u32 *)0x1000E010 = 4;
                *(volatile u32 *)0x1000A010 = (u32)p | 0x80000000;
                *(volatile u32 *)0x1000A020 = qwc;
                GIF_CHCR = 0x100;
            }
            v++;
        }
        row += 21;
    }
    func_00256608();
}


/* Scrolling overlay on the 20x17 background grid: two textured GS quads per visible cell (STQ scaled by the vertex q on VU0). */
typedef struct { s64 tag[2]; AbmGsVtx v[4]; } AbmGsQuad;
typedef struct { AbmGsQuad a, b; } AbmGsQuad2Pkt;
extern u8 D_0033A8A0[];

void func_0025F2A0(void) __attribute__((register_precision(s3, 128)));
void func_0025F2A0(void)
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

    flag = (u8 *)lpamng + 0x12E00;
    {
        u8 *base = D_0033A8A0;
        tex = base + *(s16 *)(base + 0x10);
    }
    col.c.r = col.c.g = col.c.b = col.c.a = 0x40;
    a = (float)(*(int *)((u8 *)lpamng + 0x1164C) & 0x1FF) * (1.0f / 256.0f) - 1.0f;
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
    func_002565C8();
    func_00256650(0x131000108, 0x4E);
    func_00256650(0x70000, 0x47);
    func_00256650(0x8000000068, 0x42);
    func_00256650(*(s64 *)(tex + 0x10), 6);
    row = (AbmGridVtx *)((u8 *)lpamng + 0x11660);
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
                /* DEBT(REG): q is loaded into an FPU register and moved to a GPR for qmtc2 (lwc1 + mfc1), $f1 for the
                 * first and third vertex of the second quad */
                register float fa __asm__("$f0");
                register float fb __asm__("$f1");
                AbmGsVtx *d0, *d1, *d2, *d3, *d4, *d5, *d6, *d7;

                D_00327914 ^= 1;
                p = D_006A3900[D_00327914];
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
                VU0_LQC2_WITH(4, s0, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d0);
                fa = v1->q;
                d1 = &p->a.v[1];
                VU0_LQC2_WITH(4, s1, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d1);
                fa = v2->q;
                d2 = &p->a.v[2];
                VU0_LQC2_WITH(4, s2, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d2);
                fa = v3->q;
                d3 = &p->a.v[3];
                VU0_LQC2_WITH(4, s3, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d3);
                fb = v->q;
                d4 = &p->b.v[0];
                VU0_LQC2_WITH(4, s4, fb);
                VU0_QMTC2_NI(5, fb);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d4);
                fa = v1->q;
                d5 = &p->b.v[1];
                VU0_LQC2_WITH(4, s5, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d5);
                fb = v2->q;
                d6 = &p->b.v[2];
                VU0_LQC2_WITH(4, s6, fb);
                VU0_QMTC2_NI(5, fb);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d6);
                fa = v3->q;
                d7 = &p->b.v[3];
                VU0_LQC2_WITH(4, s7, fa);
                VU0_QMTC2_NI(5, fa);
                VU0_OP("vmulx.xyz $vf4, $vf4, $vf5x");
                VU0_SQC2(4, 0, d7);

                p->a.v[0].rgba.q = p->a.v[1].rgba.q = p->a.v[2].rgba.q = p->a.v[3].rgba.q =
                    p->b.v[0].rgba.q = p->b.v[1].rgba.q = p->b.v[2].rgba.q = p->b.v[3].rgba.q = col.q;
                qwc = 26;
                while (GIF_CHCR & 0x100) {
                }
                /* DEBT(ORDER): addresses and constants are named before the stores so that the same ones as in the
                 * original stay in registers across the loops */
                {
                    volatile u32 *stat = (volatile u32 *)0x1000E010;
                    volatile u32 *madr = (volatile u32 *)0x1000A010;
                    volatile u32 *cp = (volatile u32 *)0x1000A000;
                    volatile u32 *qp = (volatile u32 *)0x1000A020;
                    u32 four = 4;
                    u32 hi = 0x80000000;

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
    func_00256608();
}

void func_0025F770(void)
{
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    Op1MdDrawParam param;
    float *view;
    register float *placement __asm__("$6");
    int flags;
    GlobalWork **manager = &lpamng;
    s32 *save = MsGetSaveMenu();

    param.f00 = 0x34;
    flags = 0x01F00000;
    view = viewMatrix;
    placement = placementMatrix;
    param.f18 = 0x40808080;
    param.f04 = flags;
    param.f44 = placement;
    param.f1C = 0;
    param.f0A = 0;
    param.f3C = 0;
    param.f38 = 0;
    param.f0C = 0;
    param.f10 = 0;
    param.f40 = 0;
    param.f20 = view;
    param.f28 = 0;
    param.f24 = 0;
    param.f2C = modelMatrix;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    placementMatrix[14] = 16640.0f;
    placementMatrix[15] = 1.0f;
    func_002DD128(modelMatrix);
    func_002DCE38(view, (u8 *)(*manager) + 0x113D0, modelMatrix);
    if (((*save >> 14) & 3) != 2) {
        param.f08 = 0x44;
        op1_md_draw(D_0033CA20, &param);
    } else {
        param.f08 = 0x48;
        op1_md_draw(D_00355630, &param);
    }
}

typedef struct { /* DEBT(NAME): 0x50-byte records at lpamng+0x11090 */
    u64 pos;
    u8 pad08[8];
    float v10[4];
    u8 pad20[0xC];
    int w2C;
    s16 h30;
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
    s16 h3A;
    float f3C;
    u8 pad40[4];
    u16 h44;
    s16 h46;
    s16 h48;
    s16 h4A;
    s16 h4C;
    u8 b4E;
    u8 b4F;
} Ent25F898;
typedef struct { u8 pad[0x11090]; Ent25F898 ent[8]; } Lp25F898; /* view of lpamng */
typedef struct { int x, y, pad, valid; } Pos25F898;
typedef struct { s64 tag[2]; int v[8][4]; } Pkt25F898;
extern u32 D_003278F0[];
extern u8 D_003389D0[];
int func_001BD360(void);
void func_002575A0(int, int, int);
void func_00257630(int, int, int);

#define QUAD(A0, A1, R0, R1) \
    p->v[3][0] = (A0); \
    p->v[3][1] = y0; \
    p->v[5][0] = (R0); \
    p->v[5][1] = (A1); \
    p->v[7][0] = (R1); \
    p->v[7][1] = (A1); \

void func_0025F898(void) __attribute__((register_precision(s3, 128)));
void func_0025F898(void)
{
    Pos25F898 pos[8];
    float modelMatrix[16] __attribute__((aligned(16)));
    float viewMatrix[16] __attribute__((aligned(16)));
    float placementMatrix[16] __attribute__((aligned(16)));
    Op1MdDrawParam param;
    u8 pad[0x80];
    u8 *w;
    u8 *base;
    Ent25F898 *e;
    Pos25F898 *pp;
    register float *view __asm__("$23"); /* DEBT(REG) */
    register float *model __asm__("$21"); /* DEBT(REG) */
    float *placement;
    int key;
    float *vp;
    u32 *tblp;
    u32 ang;
    u32 ang0;
    register int flags __asm__("$6"); /* DEBT(REG) */
    register int k __asm__("$8"); /* DEBT(REG) */
    int i, n;
    float z;
    float z4;
    register u32 hi16 __asm__("$22"); /* DEBT(REG) */
    int alpha;

    w = (u8 *)func_0025D750(0xC1, 0x7000);
    base = (u8 *)lpamng;
    k = sizeof(Ent25F898);
    key = ((Lp25F898 *)(base + base[0x1156C] * k))->ent[0].h44;
    flags = 0x01F00000;
    param.f04 = flags;
    param.f1C = 0;
    ang0 = (*(u16 *)(base + 0x1164C) << 11) & 0xFFFF;
    e = ((Lp25F898 *)base)->ent;
    param.f3C = 0;
    view = viewMatrix;
    param.f08 = 0x48;
    placement = placementMatrix;
    param.f0A = 0;
    param.f38 = 0;
    param.f0C = 0;
    param.f10 = 0;
    param.f40 = 0;
    param.f20 = view;
    param.f44 = placement;
    param.f2C = 0;
    param.f28 = 0;
    param.f24 = 0;
    MMI_SQ_ZERO(0x0, placement);
    MMI_SQ_ZERO(0x10, placement);
    MMI_SQ_ZERO(0x20, placement);
    MMI_SQ_ZERO(0x30, placement);
    placementMatrix[14] = 28672.0f;
    placementMatrix[15] = 1.0f;
    model = modelMatrix;
    MMI_SQ_ZERO(0x0, model);
    MMI_SQ_ZERO(0x10, model);
    MMI_SQ_ZERO(0x20, model);
    MMI_SQ_ZERO(0x30, model);
    modelMatrix[14] = 0.0f;
    {
        register float *x __asm__("$2"); /* DEBT(REG) */
        register int c __asm__("$3"); /* DEBT(REG) */
        u32 thi;

        x = (float *)(w + 0x30);
        c = 0x24;
        __asm__("" : : "r"(x), "r"(c)); /* DEBT(ORDER): no instruction; both temporaries are set up first */
        /* DEBT(FAKE): the original loads the two halves of the table address apart (lui here, addiu before the loop) */
        MIPS_LUI_HI(thi, D_003278F0);
        __asm__("" : : "r"(c)); /* DEBT(ORDER): no instruction */
        vp = x;
        z = *(volatile float *)&modelMatrix[14]; /* DEBT(FAKE): the original reloads the zero it just stored */
        hi16 = 0x10000;
        param.f00 = c;
        ang = ang0;
        modelMatrix[15] = 1.0f;
        MIPS_ADDIU_LO(tblp, thi, D_003278F0);
    }
    for (n = 0; n < 8; n++, e++, ang += 0x2000, tblp++) {
        __asm__("" : : "r"(ang)); /* DEBT(REG): no instruction */
        if (e->f3C > z) {
            u8 *mat;
            float s;
            int a;
            float f;

            if (key == e->h44) {
                register int last __asm__("$4") = 7; /* DEBT(REG) */

                if (n != ((u8 *)lpamng + hi16)[0x156C] && n != last) {
                    continue;
                }
            }
            param.f18 = *tblp;
            a = (int)((eff_sin_t[(ang >> 4) & 0xFFF] + 1.0f) * 16.0f) + 0x60;
            ((u8 *)&param.f18)[3] = a;
            f = *(float *)((u8 *)lpamng + hi16 + 0x15A4);
            if (f < 1.0f) {
                ((u8 *)&param.f18)[3] = (int)((float)(a & 0xFF) * f);
            }
            s = e->f3C * 0.00125f;
            mat = (u8 *)lpamng + 0x113D0;
            *(u64 *)&modelMatrix[12] = e->pos;
            modelMatrix[0] = modelMatrix[5] = modelMatrix[10] = s;
            VU0_LQC2(28, 0, mat);
            VU0_LQC2(29, 0x10, mat);
            VU0_LQC2(30, 0x20, mat);
            VU0_LQC2(31, 0x30, mat);
            VU0_LQC2(24, 0, model);
            VU0_LQC2(25, 0x10, model);
            VU0_LQC2(26, 0x20, model);
            VU0_LQC2(27, 0x30, model);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
            VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
            VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
            VU0_SQC2(24, 0, view);
            VU0_SQC2(25, 0x10, view);
            VU0_SQC2(26, 0x20, view);
            VU0_SQC2(27, 0x30, view);
            op1_md_draw(D_003389D0, &param);
        }
    }
    func_00256650(0x3F80000080FFFFFF, 1);
    {

        float *v2;

        pp = pos;
        v2 = vp;
        e = (Ent25F898 *)((u8 *)lpamng + 0x11090);
        for (n = 7; n != 0; pp++, e++, n--) {
            u8 *mat = (u8 *)lpamng + 0x113D0;
            float *v = e->v10;
            float f;

            __asm__("" : : "r"(view), "r"(model), "r"(hi16), "r"(w), "r"(w)); /* DEBT(REG): no instruction */
            VU0_ABM_APPLY_POINT(v2, mat, v);
            f = e->f3C;
            pp->valid = 0;
            if (f > 0.0f) {
                if (*(float *)(w + 0x3C) > 0.0f) {
                    register u32 bits __asm__("$3");
                    u32 cflag;
                    register u64 c1 __asm__("$2");
                    register u64 c2 __asm__("$2");

                    MIPS_MFC1(bits, *(float *)(w + 0x3C));
                    VU0_ABM_PERSP_DIV(v2, bits);
                    c1 = 0x44E0000044D80000ULL;
                    VU0_QMTC2_NI(4, c1);
                    c2 = 0x4510000045140000ULL;
                    VU0_LQC2(7, 0x0, v2);
                    VU0_QMTC2_NI(5, c2);
                    VU0_CTC2_NI_ZERO(16);
                    VU0_OP("vsub.xy $vf6, $vf7, $vf4");
                    VU0_OP("vsub.xy $vf6, $vf5, $vf7");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_OP("vnop");
                    VU0_CFC2_NI(cflag, 16);
                    if ((cflag & 0xC0) == 0) {
                        VU0_ABM_FTOI4XY(w + 0x60, v2);
                        pp->x = (*(int *)(w + 0x60) + e->h46) >> 4;
                        pp->y = (*(int *)(w + 0x64) + e->h48) >> 4;
                        pp->valid = 1;
                    }
                }
            }
        }
    }
    alpha = (int)(*(float *)((u8 *)lpamng + 0x115A4) * 128.0f) & 0xFF;
    e = (Ent25F898 *)((u8 *)lpamng + 0x11090);
    pp = pos;
    n = 7;
    i = 0;
    func_00256650(0x8000000044, 0x42);
    for (; n != 0; pp++, e++, i++, n--) {
        if (e->f3C > 0.0f && pp->valid != 0) {
            Pkt25F898 *p;
            int x, y, x0, y0, dx, dw, dh;
            u8 *q;
            u8 *b2;
            volatile u32 *madr;
            int qwc;

            p = D_006A3900[D_00327914 ^= 1];
            p->tag[0] = 0x2026400000008004;
            p->tag[1] = 0x51;
            q = (u8 *)p->v[1];
            VU0_ABM_FTOI4XY(q, vp);
            x = p->v[1][0];
            y = p->v[1][1];
            p->v[3][0] = x + e->h46;
            b2 = (u8 *)lpamng;
            p->v[3][1] = y + e->h48;
            p->v[5][0] = x;
            p->v[5][1] = y + 0x10;
            p->v[7][0] = x + e->h46;
            p->v[7][1] = y + e->h48 + 0x10;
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
            dx = (e->h30 + e->h38) << 4;
            dw = e->h34 << 4;
            dh = e->h36 << 4;
            p->v[1][0] = x0;
            y0 = pp->y << 4;
            p->v[1][1] = y0;
            switch (e->b4E & 3) {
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
            madr = (volatile u32 *)0x1000A010;
            *(volatile u32 *)0x1000E010 = 4;
            *madr = (u32)p | 0x80000000;
            *(volatile u32 *)0x1000A020 = qwc;
            GIF_CHCR = 0x100;
        }
    }
    e = (Ent25F898 *)((u8 *)lpamng + 0x11090);
    z4 = 0.0f;
    n = 7;
    pp = pos;
    for (; n != 0; pp++, e++, n--) {
        if (e->f3C > z4 && pp->valid != 0) {
            if (FFXGetLang() == 0 && func_001BD360() == 0) {
                func_002575A0(e->w2C, pp->x + e->h4A - 0x700, pp->y + e->h4C - 0x730);
            } else {
                func_00257630(e->w2C, pp->x + e->h4A - 0x700, pp->y + e->h4C - 0x730);
            }
        }
    }
    func_0025D7C8();
}

#undef QUAD


extern u64 D_006F2D30;
extern u8 D_0033B050[];
extern u8 D_0033B3D0[];
void *func_00200040(void *list, int a, int b, int c, int d, int e, int f, int g);
void func_00257090(int x0, int y0, int x1, int y1);
void func_00256A90(void *p, float x, float y, float z);
void func_00257810(int val, int x, int y, int z);

void func_002600F8(int x, int y) __attribute__((register_precision(s3, 128)));
void func_002600F8(int x, int y)
{
    u8 mode;
    int off;
    u8 *p;

    func_00257048(0x44, 0x42);
    mode = ((u8 *)lpamng)[0x1156E];
    if (mode == 1) {
        off = (((u8 *)lpamng)[0x1156F] * 0x5B) / 4 - 0x50;
    anim:
        if (++((u8 *)lpamng)[0x1156F] >= 5) {
            ((u8 *)lpamng)[0x1156E] = 0;
            goto draw_normal;
        }
        {
            int x0 = (x >= 0) ? x : 0;
            int x1 = (x + 0x5C < 0x200) ? (x + 0x5C) : 0x1FF;
            u64 sc = (u64)x0 | ((u64)x1 << 16) | ((u64)y << 32) | ((u64)(y + 0x61) << 48);

            func_00257048(sc, 0x40);
            p = D_006A3BCC;
            D_006A3BCC = func_00200040(p + 0x10, ((u8 *)lpamng)[0x1156D], x, y, 0x80, 0x80, 0x80, ((u8 *)lpamng)[0x11569]);
            func_002B2A80(p, (D_006A3BCC - p) >> 4, 1, 0);
            p = D_006A3BCC;
            D_006A3BCC = func_00200040(p + 0x10, ((u8 *)lpamng)[0x1156C], x + off, y, 0x80, 0x80, 0x80, ((u8 *)lpamng)[0x11569]);
            func_002B2A80(p, (D_006A3BCC - p) >> 4, 1, 0);
            func_00257048(D_006F2D30, 0x40);
            return;
        }
    } else if (mode == 2) {
        off = -(((u8 *)lpamng)[0x1156F] * 0x5B) / 4 + 0x50;
        goto anim;
    }
draw_normal:
    p = D_006A3BCC;
    D_006A3BCC = func_00200040(p + 0x10, ((u8 *)lpamng)[0x1156C], x, y, 0x80, 0x80, 0x80, ((u8 *)lpamng)[0x11569]);
    func_002B2A80(p, (D_006A3BCC - p) >> 4, 1, 0);
}

void func_00260370(void) __attribute__((register_precision(s3, 128)));
void func_00260370(void)
{
    int w;
    int h;
    int pos;

    if (((u8 *)lpamng)[0x11572] != 0) {
        if (((u8 *)lpamng)[0x11570] == 0) {
            pos = ((u8 *)lpamng)[0x11571] * 0x28 + 0x20;
        } else {
            pos = (3 - ((u8 *)lpamng)[0x11571]) * 0x28 + 0x20;
        }
        if (++((u8 *)lpamng)[0x11571] >= 4) {
            u8 *p = (u8 *)lpamng;
            p[0x11572] = 0;
            p[0x11571] = 0;
        }
    } else {
        pos = (((u8 *)lpamng)[0x11570] != 0) ? 0 : 0xA0;
    }
    if (pos > 0) {
        u8 *name;
        int x = pos - 2;
        int x2 = pos - 0xD;

        func_00257090(0, 0x33, x2, 0x58);
        func_00257090(0, 0xBF, x2, 0xE3);
        func_00256A90(D_0033B050, (float)x, 151.0f, 29440.0f);
        func_002600F8(pos - 0x82, 0x5A);
        name = (u8 *)TOGetSaveChrName(((u8 *)lpamng)[0x1156C]);
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 + 0x50;
            func_00257108(name, x - hw, 0x3B);
        }
        func_00257810(func_001BE7B8(((u8 *)lpamng)[0x1156C]) - *(s32 *)((u8 *)lpamng + 0x115CC), pos - 0x16, 0xC6, 0);
    }
    if (pos < 0xA0) {
        u8 *name;
        int x = pos + 0x169;
        int x2 = pos + 0x174;

        func_00257090(x2, 0x33, 0x200, 0x58);
        func_00257090(x2, 0xBF, 0x200, 0xE3);
        func_00256A90(D_0033B3D0, (float)x, 151.0f, 29440.0f);
        func_002600F8(pos + 0x18E, 0x5A);
        name = (u8 *)TOGetSaveChrName(((u8 *)lpamng)[0x1156C]);
        TOGetEasyMesWHFontL(name, &w, &h);
        {
            int hw = w / 2 - 0x52;
            func_00257108(name, x - hw, 0x3B);
        }
        func_00257810(func_001BE7B8(((u8 *)lpamng)[0x1156C]) - *(s32 *)((u8 *)lpamng + 0x115CC), pos + 0x1E9, 0xC6, 0);
    }
}

void func_00260600(void)
{
    D_006A3510 = *(V6GsPkt *)&D_006F2CE0; /* DEBT(CAST): t6.h only describes the start of the environment */
    func_002B2A28(&D_006A3510, 11, 1, 0);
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

extern AbmGsZbufPkt D_006A35C0;

void func_00260670(void)
{
    AbmGsZbufPkt *p = &D_006A35C0;

    p->dmatag = 0x70000003;
    p->giftag = 0x2000000000008001UL;
    p->regs = 0xEE;
    p->zbuf_data = 0x131000108UL;
    p->zbuf_reg = 0x4E;
    p->test_data = 0;
    p->test_reg = 0x47;
    func_002B2A28(p, 4, 1, 0);
}

void func_002606E0(void)
{
    V6GsPkt *p = (V6GsPkt *)D_006A3BCC;

    D_006A3BCC += sizeof(V6GsPkt);
    *p = *(V6GsPkt *)&D_006F2CE0; /* DEBT(CAST): t6.h only describes the start of the environment */
    func_002B2A80(p, 11, 1, 0);
}

void func_00260758(void)
{
    AbmGsZbufPkt *p = (AbmGsZbufPkt *)D_006A3BCC;

    D_006A3BCC += sizeof(AbmGsZbufPkt);
    p->dmatag = 0x70000003;
    p->giftag = 0x2000000000008001UL;
    p->regs = 0xEE;
    p->zbuf_data = 0x131000108UL;
    p->zbuf_reg = 0x4E;
    p->test_data = 0x30000;
    p->test_reg = 0x47;
    func_002B2A80(p, 4, 1, 0);
}

void func_002607D8(int a, int b)
{
    s64 *p;
    int *w;
    int qwc;

    func_002565C8();
    D_00327914 ^= 1;
    p = D_006A3900[D_00327914];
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
    *(volatile u32 *)0x1000E010 = 4;
    *(volatile u32 *)0x1000A010 = (u32)p | 0x80000000;
    *(volatile u32 *)0x1000A020 = qwc;
    GIF_CHCR = 0x100;
    func_00256608();
}

void func_00260930(void) {
    float f = lpamng->f11598;

    if (f != 1.0f) {
        func_002607D8((int)((1.0f - f) * 128.0f), 0x4300);
    }
}

void func_00260980(void)
{
    D_006A3BCC = (u8 *)0x01F20000;
    func_00260600();
    func_00260670();
    func_0025EDA0();
    func_0025EFC0();
    func_002D02E8(D_006A38F8, 0, 1, 0x100);
    func_002D05F0(0x100);
    func_0025C350();
    func_002D02E8(D_006A38F8, 2, 2, 0x100);
    func_002D05F0(0x100);
    func_0025CD18();
    func_0025F770();
    func_0025E950();
    func_0025F2A0();
    func_0025D050();
    func_0025CB68();
    func_00260930();
    func_00260370();
    func_0025F898();
    if (D_006A391C[12].a.req.id < 0) {
        func_0025C318();
    }
    func_0025BE90();
}
