/* tu_309 0x289808-0x28b480: low; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/w9.h"
#include "ffx/u4.h"
#include "ffx/r6.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "ffx/q6.h"

extern s32 D_006A3BC4;
void func_002DD0B0(void *, void *);
void func_00282798(void *, void *);

typedef struct {
    u16 v0[4];
    u16 v1[4];
    u16 dv0[4];
    u16 ddv0[4];
    u16 dv1[4];
    u16 ddv1[4];
    float pos[28][4];
    s32 w1F0;
    s16 h1F4;
    s16 h1F6;
    u8 idx;
} PppTailWork28;

typedef struct {
    s32 frame;
    u8 pad04[0x1C];
    u16 d0[4];
    u16 d1[4];
    u16 d2[4];
    u16 d3[4];
    u16 d4[4];
    u16 d5[4];
} PppTailArg28;

void func_00289808(u8 *base, PppTailArg28 *arg, ScriptCtx *ctx)
{
    PppTailWork28 *w;
    float tmp[4];
    s32 i;
    u8 idx;

    if (D_006A3BC4 != 0) {
        return;
    }
    w = SLOT_WORK(PppTailWork28, base, ctx, 0);
    if (*(s32 *)(base + 0x0C) == 0) {
        float (*p)[4] = w->pos;
        func_002DD0B0(tmp, base + 0x40);
        tmp[3] = 1.0f;
        for (i = 28; i > 0; i--, p++) {
            func_002DD0B0(p, tmp);
        }
    }
    if (w->idx == 0) {
        w->idx = 28;
    }
    w->idx--;
    func_00282798(w->pos[w->idx], base + 0x40);

    w->v0[0] += w->dv0[0];
    w->dv0[0] += w->ddv0[0];
    w->v0[1] += w->dv0[1];
    w->dv0[1] += w->ddv0[1];
    w->v0[2] += w->dv0[2];
    w->dv0[2] += w->ddv0[2];
    w->v0[3] += w->dv0[3];
    w->dv0[3] += w->ddv0[3];

    w->v1[0] += w->dv1[0];
    w->dv1[0] += w->ddv1[0];
    w->v1[1] += w->dv1[1];
    w->dv1[1] += w->ddv1[1];
    w->v1[2] += w->dv1[2];
    w->dv1[2] += w->ddv1[2];
    w->v1[3] += w->dv1[3];
    w->dv1[3] += w->ddv1[3];

    if (*(s32 *)(base + 0x0C) == arg->frame) {
        w->v0[0] += arg->d0[0];
        w->v0[1] += arg->d0[1];
        w->v0[2] += arg->d0[2];
        w->v0[3] += arg->d0[3];
        w->dv0[0] += arg->d2[0];
        w->dv0[1] += arg->d2[1];
        w->dv0[2] += arg->d2[2];
        w->dv0[3] += arg->d2[3];
        w->ddv0[0] += arg->d3[0];
        w->ddv0[1] += arg->d3[1];
        w->ddv0[2] += arg->d3[2];
        w->ddv0[3] += arg->d3[3];
        w->v1[0] += arg->d1[0];
        w->v1[1] += arg->d1[1];
        w->v1[2] += arg->d1[2];
        w->v1[3] += arg->d1[3];
        w->dv1[0] += arg->d4[0];
        w->dv1[1] += arg->d4[1];
        w->dv1[2] += arg->d4[2];
        w->dv1[3] += arg->d4[3];
        w->ddv1[0] += arg->d5[0];
        w->ddv1[1] += arg->d5[1];
        w->ddv1[2] += arg->d5[2];
        w->ddv1[3] += arg->d5[3];
    }
}

/* Event record of func_00289B68. DEBT(NAME): field names are guesses. */
typedef struct Ev289B68 {
    u8 pad0[4];
    u32 id;         /* 0x04 */
    s32 rate;       /* 0x08 */
    float fC;       /* scale of the first copy */
    float f10;      /* scale of the last copy */
    float f14;      /* random scale variation */
    float f18;      /* distance between copies */
    u8 n;           /* 0x1C */
    u8 b1D;         /* draw the first copy */
    u16 h1E;        /* random roll */
} Ev289B68;

/* Shape set header as read here: per frame the offset of the shape. */
typedef struct TailAnm {
    u8 pad0[6];
    s16 frames;
    u8 pad8[8];
    struct {
        s16 ofs;
        s16 div;    /* frames per shape; only entry 0's is read */
        u8 pad4[4];
    } ent[1];
} TailAnm;

/* draw parameter block of func_002CD590 (see Draw25CD18 in abm_25AEB0.c) */
typedef struct TailDraw {
    u16 x00;
    u16 x02;
    u8 col[4];
    u16 x08;
    u16 x0A;
    u16 x0C;
    u16 x0E;
    void *x10;
    u8 *x14;
    u8 x18;
    u8 pad19[3];
    void *x1C;
    u8 pad20[0x10];
} TailDraw;

/* Scratch block of the tail drawers (0x180 bytes from func_002B3888): the two matrices, the scaled axes, the
 * matrix handed to func_002CD590 and the VU0 registers saved around that call. */
typedef struct TailBuf {
    Vec4 view[4]  ;     /* 0x00 */
    Vec4 proj[4]  ;     /* 0x40 */
    Vec4 ax[2]  ;       /* 0x80 */
    u8 padA0[0x20];
    Vec4 out[4]  ;      /* 0xC0 */
    Vec4 save[3]  ;     /* 0x100 */
} TailBuf;

void func_002DCFB8(void *dst, void *a, float s);
extern float eff_sin_t[];

void func_00289B68(ScriptWork *base, Ev289B68 *ev, ScriptCtx *ctx)
{
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 tmp;
        Vec4 col;
        Vec4 dcol;
        TailDraw draw;
    } wk;
    T6_ColMgr *mng = ppvMng;
    PppTailWork28 *w;
    TailBuf *buf;
    Vec4 *pts;
    TailAnm *anm;
    TailAnm **ref;
    u8 *shape;
    int n;
    int idx0;
    int idx;
    int old;
    int div;
    int frames;
    u32 time;
    u32 seed;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg;
    float rest;
    float r;
    /* A GNU C nested function: buf, base and mng live in the frame (0x120, 0x124, 0x128) because it reads them, and
     * buf is read again for every row.  DEBT(CAST): the rows are stored through an integer address, which is what
     * makes the compiler reload buf after each store.  The first load of the saved ring state (buf->save) in
     * VU0_TAIL_SETUP reads the fresh, unwritten scratch block, as the original does; VU0_TAIL_LOAD_RING replaces
     * those registers before they are used. */
    inline void setup(void)
    {
        *(u_long128 *)(u32)&buf->view[0] = ((u_long128 *)D_006A39B0)[0];
        *(u_long128 *)(u32)&buf->view[1] = ((u_long128 *)D_006A39B0)[1];
        *(u_long128 *)(u32)&buf->view[2] = ((u_long128 *)D_006A39B0)[2];
        *(u_long128 *)(u32)&buf->view[3] = ((u_long128 *)D_006A39B0)[3];
        *(u_long128 *)(u32)&buf->proj[0] = ((u_long128 *)D_006A3A70)[0];
        *(u_long128 *)(u32)&buf->proj[1] = ((u_long128 *)D_006A3A70)[1];
        *(u_long128 *)(u32)&buf->proj[2] = ((u_long128 *)D_006A3A70)[2];
        *(u_long128 *)(u32)&buf->proj[3] = ((u_long128 *)D_006A3A70)[3];
        buf->out[0].w = 0.0f;
        buf->out[1].w = 0.0f;
        VU0_TAIL_SETUP(buf, base->m10, mng->m60);
    }

    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->id == 0xFFFF) {
        return;
    }
    /* DEBT(REG): acc doubles as the colour scale here so that the constant lands in $f23 */
    acc = 1.0f / 524288.0f;
    w = SLOT_WORK(PppTailWork28, base, ctx, 0);
    buf = func_002B3888(0x180);
    step = SLOT_WORK(s16, base, ctx, 1)[3] * (1.0f / 16384.0f);
    wk.col.x = ((s16)w->v0[0] * ppvMng->scale[0]) * acc;
    wk.col.y = ((s16)w->v0[1] * ppvMng->scale[1]) * acc;
    wk.col.z = ((s16)w->v0[2] * ppvMng->scale[2]) * acc;
    wk.col.w = ((s16)w->v0[3] * ppvMng->scale[3]) * acc * step;
    wk.cur.x = ((s16)w->v1[0] * ppvMng->scale[0]) * acc;
    wk.cur.y = ((s16)w->v1[1] * ppvMng->scale[1]) * acc;
    wk.cur.z = ((s16)w->v1[2] * ppvMng->scale[2]) * acc;
    wk.cur.w = ((s16)w->v1[3] * ppvMng->scale[3]) * acc * step;
    n = ev->n - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    /* DEBT(ORDER): the table slot's address in a variable puts the x18 store before the load */
    ref = (TailAnm **)&D_006A3924->tbl[ev->id];
    wk.draw.x18 = 0;
    anm = *ref;
    wk.draw.x10 = buf->out;
    wk.draw.x02 = 0x80;
    wk.draw.x0E = 0;
    wk.draw.x0C = 0;
    wk.draw.x0A = 0;
    wk.draw.x08 = 0;
    wk.draw.x1C = 0;
    func_002DD0C0(wk.m0, base->m10);
    func_002DD128(wk.m1);
    t = ev->fC;
    step = ev->f18;
    dt = (t - ev->f10) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->idx;
    idx0 = idx;
    pts = (Vec4 *)w->pos;
    func_002DD0B0(&wk.cur, &pts[idx]);
    idx++;
    func_002DD0B0(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == 27) {
        idx = 0;
    }
    func_002DD0B0(&wk.next, &pts[idx]);
    func_002DD038(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    time = w->w1F0;
    div = anm->ent[0].div;
    frames = anm->frames;
    seed = (u16)w->h1F6;
    setup();
    VU0_TAIL_LOAD_RING(&wk.cur, &wk.prev, &wk.diff, &wk.next);
    if (ev->b1D == 0) {
        goto skip;
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = (u8 *)anm + anm->ent[((time + seed) / div) % frames].ofs;
        VU0_KE_FTOI0_SB4(&wk.draw.col[0], &wk.col);
        /* DEBT(REG): r reused for the factor keeps the original's $f0/$f1/$f2 assignment */
        r = 1.0f - r * ev->f14;
        wk.tmp.x = t * r;
        VU0_TAIL_AXES_POS(&wk.tmp);
        if (ev->h1E != 0) {
            wk.tmp.x = eff_sin_t[seed >> 4];
            wk.tmp.y = eff_sin_t[((seed + 0x4000) >> 4) & 0xFFF];
            VU0_TAIL_ROLL_AXES(&wk.tmp);
        }
        /* the original never builds the third column (vf4) but still projects and stores it: see VU0_TAIL_PROJECT */
        VU0_TAIL_PROJECT();
        wk.draw.x14 = D_006A3BCC;
        VU0_TAIL_STORE(buf);
        D_006A3BCC = (u8 *)func_002CD590(shape, &wk.draw);
        VU0_TAIL_LOAD_STATE(buf);
    skip:
        if (n == 0) {
            goto done;
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                wk.tmp.x = rest / seg;
                VU0_TAIL_LERP(&wk.tmp);
                rest += step;
                acc -= step;
                break;
            }
            /* DEBT(ORDER): the old index in a variable of its own gives the original's move/xori/addiu order */
            old = idx;
            idx++;
            if (old == 27) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_TAIL_NEXT(&pts[idx]);
            rest -= seg;
            VU0_TAIL_SEG_LENGTH(&wk.tmp);
            seg = wk.tmp.x;
            acc += seg;
        }
        n--;
    }
done:
    func_002B39C0(0x180);
    if (D_006A3BC4 == 0) {
        w->w1F0 += ev->rate;
    }
}


void func_0028A2F8(char *base, ScriptCtx *ctx)
{
    Wkq0q8q10q18q20q28w1F0h1F4b1F8 *w = SLOT_WORK(Wkq0q8q10q18q20q28w1F0h1F4b1F8, base, ctx, 0);

    w->b1F8 = 0;
    w->h1F4 = 0;
    w->w1F0 = 0;
    w->h1F6 = func_002EFD78();
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
}

void func_0028A350(char *base, ScriptCtx *ctx) {
    Wkq0q8q10q18q20q28w1F0h1F4b1F8 *w = SLOT_WORK(Wkq0q8q10q18q20q28w1F0h1F4b1F8, base, ctx, 0);

    w->b1F8 = 0;
    w->h1F4 = 0;
    w->w1F0 = 0;
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
}

typedef struct {
    u16 v0[4];
    u16 v1[4];
    u16 dv0[4];
    u16 ddv0[4];
    u16 dv1[4];
    u16 ddv1[4];
    float pos[27][4];
    float f1E0;
    float f1E4;
    float f1E8;
    s32 w1EC;
    s16 h1F0;
    s16 h1F2;
    u8 idx;
} PppTailWork27;

typedef struct {
    s32 frame;
    u8 pad04[0x18];
    float df0;
    float df1;
    float df2;
    u8 pad28[0x08];
    u16 d0[4];
    u16 d1[4];
    u16 d2[4];
    u16 d3[4];
    u16 d4[4];
    u16 d5[4];
} PppTailArg27;

void func_0028A388(u8 *base, PppTailArg27 *arg, ScriptCtx *ctx)
{
    PppTailWork27 *w;
    float tmp[4];
    s32 i;
    u8 idx;

    if (D_006A3BC4 != 0) {
        return;
    }
    w = SLOT_WORK(PppTailWork27, base, ctx, 0);
    if (*(s32 *)(base + 0x0C) == 0) {
        float (*p)[4] = w->pos;
        func_002DD0B0(tmp, base + 0x40);
        tmp[3] = 1.0f;
        for (i = 27; i > 0; i--, p++) {
            func_002DD0B0(p, tmp);
        }
    }
    if (w->idx == 0) {
        w->idx = 27;
    }
    w->idx--;
    func_00282798(w->pos[w->idx], base + 0x40);

    w->dv0[0] += w->ddv0[0];
    w->v0[0] += w->dv0[0];
    w->dv0[1] += w->ddv0[1];
    w->v0[1] += w->dv0[1];
    w->dv0[2] += w->ddv0[2];
    w->v0[2] += w->dv0[2];
    w->dv0[3] += w->ddv0[3];
    w->v0[3] += w->dv0[3];

    w->dv1[0] += w->ddv1[0];
    w->v1[0] += w->dv1[0];
    w->dv1[1] += w->ddv1[1];
    w->v1[1] += w->dv1[1];
    w->dv1[2] += w->ddv1[2];
    w->v1[2] += w->dv1[2];
    w->dv1[3] += w->ddv1[3];
    w->v1[3] += w->dv1[3];

    w->f1E4 += w->f1E8;
    w->f1E0 += w->f1E4;

    if (*(s32 *)(base + 0x0C) == arg->frame) {
        w->v0[0] += arg->d0[0];
        w->v0[1] += arg->d0[1];
        w->v0[2] += arg->d0[2];
        w->v0[3] += arg->d0[3];
        w->dv0[0] += arg->d2[0];
        w->dv0[1] += arg->d2[1];
        w->dv0[2] += arg->d2[2];
        w->dv0[3] += arg->d2[3];
        w->ddv0[0] += arg->d3[0];
        w->ddv0[1] += arg->d3[1];
        w->ddv0[2] += arg->d3[2];
        w->ddv0[3] += arg->d3[3];
        w->v1[0] += arg->d1[0];
        w->v1[1] += arg->d1[1];
        w->v1[2] += arg->d1[2];
        w->v1[3] += arg->d1[3];
        w->dv1[0] += arg->d4[0];
        w->f1E0 += arg->df0;
        w->dv1[1] += arg->d4[1];
        w->f1E4 += arg->df1;
        w->dv1[2] += arg->d4[2];
        w->dv1[3] += arg->d4[3];
        w->f1E8 += arg->df2;
        w->ddv1[0] += arg->d5[0];
        w->ddv1[1] += arg->d5[1];
        w->ddv1[2] += arg->d5[2];
        w->ddv1[3] += arg->d5[3];
    }
}

typedef struct {
    float v00[4];
    float v10[4];
    void *p20;
    u8 *p24;
    void *p28;
    s32 w2C;
    float v30[4];
    u64 q40;
    u64 q48;
    u64 q50;
    float f58;
    float f5C;
} Ppp28B148Ctx;

void func_002DCE08(void *, void *, void *);
void func_002830A0(void *);
int func_002832F0(void *);
void func_002B2A28(void *, u32, int, int);
void func_002B2AD8(void *, u32, int, int);

/* Event record of pppKeShpTailPhtDraw. DEBT(NAME): field names are guesses. */
typedef struct EvTailPht {
    u8 pad0[4];
    u32 id;         /* 0x04 */
    s32 rate;       /* 0x08 */
    float fC;       /* scale of the first copy */
    float f10;      /* scale of the last copy */
    float f14;      /* random scale variation */
    float f18;      /* distance between copies */
    u8 pad1C[0xC];
    float f28;      /* size of the refraction quad */
    float f2C;
    u8 pad30[0x30];
    u8 n;           /* 0x60 */
    u8 b61;         /* draw the first copy */
    u8 b62;         /* random roll */
    u8 b63;
    u8 b64;
} EvTailPht;

/* The trail drawer of func_00289B68 with a refraction ("Pht") quad drawn behind every copy: draws the shape n times
 * along the ring of recorded positions with fading colour and scale, each copy optionally rolled by a random angle. */
void pppKeShpTailPhtDraw(ScriptWork *base, EvTailPht *ev, ScriptCtx *ctx)
{
    /* DEBT(FAKE): the work data is one struct, so that each member address is a single frame-pointer sum (see
     * func_00289160 in particle_288570.c). */
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 rot[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 col;
        Vec4 dcol;
        Ppp28B148Ctx ctx;
        TailDraw draw;
        float sx;
        float sy;
    } wk;
    s32 dbIdx;
    Vec4 *pts;
    TailAnm *anm;
    int idx0;
    u32 time;
    int div;
    T6_ColMgr *mng = ppvMng;
    u8 *w2 = SLOT_WORK(u8, base, ctx, 2);
    u16 *c;
    u16 *q;         /* second colour of the work area (w->v1) */
    float al;
    PppTailWork27 *w;
    TailAnm **ref;
    u8 *shape;
    u8 *dbuf;
    u8 *ent;
    u8 *p;
    u64 fbp;
    int n;
    int idx;
    int old;
    int frames;
    u32 seed;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg;
    float rest;
    float r;
    float sn;
    float cs;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(u16, base, ctx, 1);
    w = SLOT_WORK(PppTailWork27, base, ctx, 0);
    wk.ctx.v10[0] = (s16)c[0] >> 7;
    wk.ctx.v10[1] = (s16)c[1] >> 7;
    wk.ctx.v10[2] = (s16)c[2] >> 7;
    al = (s16)c[3] >> 7;
    step = al * (1.0f / 128.0f);
    wk.col.x = (s16)w->v0[0] >> 7;
    wk.col.y = (s16)w->v0[1] >> 7;
    wk.col.z = (s16)w->v0[2] >> 7;
    wk.col.w = ((s16)w->v0[3] >> 7) * step;
    q = w->v1;
    wk.cur.x = (s16)q[0] >> 7;
    wk.cur.y = (s16)q[1] >> 7;
    wk.cur.z = (s16)q[2] >> 7;
    wk.cur.w = ((s16)q[3] >> 7) * step;
    wk.ctx.v10[3] = al;
    n = ev->n - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    ref = (TailAnm **)&D_006A3924->tbl[ev->id];
    wk.draw.x18 = 0;
    wk.draw.x02 = 0x80;
    anm = *ref;
    wk.draw.x0E = 0;
    wk.draw.x0C = 0;
    wk.draw.x0A = 0;
    wk.draw.x08 = 0;
    wk.draw.x10 = wk.m1;
    wk.draw.x1C = 0;
    func_002DD0C0(wk.m0, base->m10);
    func_002DD128(wk.m1);
    wk.ctx.p28 = D_006A3A70;
    wk.ctx.p20 = D_006A3A70;
    wk.sx = ev->f28 * mng->m60[0];
    wk.sy = ev->f2C * mng->m60[1];
    dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
    wk.ctx.v30[0] = wk.ctx.v30[2] = wk.ctx.v30[3] = 0.0f;
    wk.ctx.v30[1] = -w->f1E0;
    ent = dbuf + (((dbIdx + ev->b63) & 1) * 0x170 + 0x60);
    fbp = *(u64 *)ent;
    {
        u64 t0 = ((fbp & 0xFF) << 5) | (10ULL << 30);
        u64 t1 = (((fbp >> 24) & 0x3F) << 20) | (((fbp >> 16) & 0x3F) << 14);
        wk.ctx.q40 = (t0 | t1) | (10ULL << 26);
    }
    wk.ctx.q48 = *(u64 *)(ent + 0x30);
    wk.ctx.q50 = *(u64 *)(ent + 0x20);
    func_002DCE08(wk.ctx.v30, w2, wk.ctx.v30);
    *(s32 *)&wk.ctx.v30[3] = ev->b64;
    t = ev->fC;
    step = ev->f18;
    dt = (t - ev->f10) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->idx;
    idx0 = idx;
    pts = (Vec4 *)w->pos;
    func_002DD0B0(&wk.cur, &pts[idx]);
    idx++;
    func_002DD0B0(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == 26) {
        idx = 0;
    }
    func_002DD0B0(&wk.next, &pts[idx]);
    func_002DD038(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    div = anm->ent[0].div;
    time = w->w1EC;
    frames = anm->frames;
    /* roll matrix: the z/w part is constant, the 2x2 rotation is filled in per copy.
     * DEBT(FAKE): the two 1.0 stores go through a block-scope pointer, as in the original (register-relative stores,
     * and the address temporary is created here, after those of the vectors above). */
    {
        Vec4 *rot = wk.rot;

        wk.rot[0].z = 0.0f;
        wk.rot[0].w = 0.0f;
        wk.rot[1].z = 0.0f;
        wk.rot[1].w = 0.0f;
        wk.rot[2].x = 0.0f;
        wk.rot[2].y = 0.0f;
        rot[2].z = 1.0f;
        wk.rot[2].w = 0.0f;
        wk.rot[3].x = 0.0f;
        wk.rot[3].y = 0.0f;
        wk.rot[3].z = 0.0f;
        rot[3].w = 1.0f;
    }
    seed = (u16)w->h1F2;
    if (ev->b61 == 0) {
        goto skip;
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = (u8 *)anm + anm->ent[((time + seed) / div) % frames].ofs;
        VU0_KE_FTOI0_SB4(&wk.draw.col[0], &wk.col);
        r = 1.0f - r * ev->f14;
        VU0_KE_SCALE_XYZ(&wk.m1[0], &wk.m0[0], t * mng->m60[0] * r);
        VU0_KE_SCALE_XYZ(&wk.m1[1], &wk.m0[1], t * mng->m60[1] * r);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], D_006A39B0, &wk.cur);
        *(u_long128 *)wk.ctx.v00 = *(u_long128 *)&wk.m1[3];
        if (ev->b62 != 0) {
            sn = eff_sin_t[seed >> 4];
            cs = eff_sin_t[((seed + 0x4000) >> 4) & 0xFFF];
            wk.rot[0].y = sn;
            wk.rot[1].x = -sn;
            wk.rot[0].x = cs;
            wk.rot[1].y = cs;
            VU0_MUL_MATRIX(wk.m1, wk.m1, wk.rot);
        }
        VU0_MUL_MATRIX(wk.m1, D_006A3A70, wk.m1);
        wk.draw.x14 = D_006A3BCC;
        p = (u8 *)func_002CD590(shape, &wk.draw);
        wk.ctx.p24 = p + 0x10;
        wk.ctx.v10[3] = wk.col.w;
        D_006A3BCC = p;
        wk.ctx.f58 = wk.sx * t * r;
        wk.ctx.f5C = wk.sy * t * r;
        func_002830A0(&wk.ctx);
        if (func_002832F0(&wk.ctx) != 0) {
            func_002B2AD8(D_006A3BCC, (u32)(wk.ctx.p24 - (u8 *)D_006A3BCC) >> 4, wk.ctx.w2C / 0x3000, 0);
            D_006A3BCC = wk.ctx.p24;
        }
    skip:
        if (n == 0) {
            goto done; /* DEBT(FAKE): a break here makes the compiler rotate the loop */
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                VU0_KE_SCALE_XYZW(&wk.cur, &wk.diff, rest / seg);
                VU0_KE_ADD_XYZW(&wk.cur, &wk.prev, &wk.cur);
                rest += step;
                acc -= step;
                break;
            }
            /* DEBT(ORDER): the old index in a variable of its own gives the original's move/xori/addiu order */
            old = idx;
            idx++;
            if (old == 26) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_KE_COPY_XYZW(&wk.prev, &wk.next);
            VU0_KE_COPY_XYZW(&wk.next, (Vec4 *)((idx << 4) + (u32)pts)); /* DEBT(CAST): index-first sum */
            VU0_KE_SUB_XYZW(&wk.diff, &wk.next, &wk.prev);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&wk.diff);
            acc += seg;
        }
        n--;
    }
done:
    w->w1EC += ev->rate;
}

void func_0028B050(char *base, ScriptCtx *ctx)
{
    Wkq0q8q10q18q20q28f1E0f1E4f1E8w1ECh1F0b1F4 *w = SLOT_WORK(Wkq0q8q10q18q20q28f1E0f1E4f1E8w1ECh1F0b1F4, base, ctx, 0);

    w->b1F4 = 0;
    w->h1F0 = 0;
    w->w1EC = 0;
    w->h1F2 = func_002EFD78();
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
    w->f1E0 = w->f1E4 = w->f1E8 = 0.0f;
}

void func_0028B0B8(char *base, ScriptCtx *ctx)
{
    Wkq0q8q10q18q20q28f1E0f1E4f1E8w1ECh1F0b1F4 *w = SLOT_WORK(Wkq0q8q10q18q20q28f1E0f1E4f1E8w1ECh1F0b1F4, base, ctx, 0);

    w->b1F4 = 0;
    w->h1F0 = 0;
    w->w1EC = 0;
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
    w->f1E0 = w->f1E4 = w->f1E8 = 0.0f;
}

void func_0028B100(void) {
}

void func_0028B108(void) {
}

void func_0028B110(char *base, ScriptCtx *ctx) {
    Wkb0b1h2h4b6 *w = SLOT_WORK(Wkb0b1h2h4b6, base, ctx, 0);

    w->h2 = 0;
    w->h4 = 0;
    w->b1 = 0;
    w->b0 = 0x1F;
    w->b6 = 0;
}

void func_0028B140(void) {
}

typedef struct {
    s32 w0;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    u8 b18;
    u8 b19;
} Ppp28B148Arg;

void func_0028B148(char *base, Ppp28B148Arg *arg, ScriptCtx *ctx)
{
    Ppp28B148Ctx sp;
    s32 dbIdx;
    s32 *slots = ctx->info->slot;
    u8 *mng = (u8 *)ppvMng;
    u8 *w2 = SLOT_WORK(u8, base, ctx, 2);
    float *w0 = SLOT_WORK(float, base, ctx, 0);
    s16 *w1;
    u8 *dbuf;
    u8 *ent;
    u64 fbp;

    if (D_006A3BC4 == 0) {
        w0[1] += w0[2];
        w0[0] += w0[1];
        if (*(s32 *)(base + 0xC) == arg->w0) {
            w0[0] += arg->f4;
            w0[1] += arg->f8;
            w0[2] += arg->fC;
        }
    }
    w1 = SLOT_WORK(s16, base, ctx, 1);
    {
        u8 *m = (u8 *)ppvMng;
        sp.v10[0] = (float)(w1[0] * *(u16 *)(m + 0x70)) * (1.0f / 524288.0f);
        sp.v10[1] = (float)(w1[1] * *(u16 *)(m + 0x72)) * (1.0f / 524288.0f);
        sp.v10[2] = (float)(w1[2] * *(u16 *)(m + 0x74)) * (1.0f / 524288.0f);
        sp.v10[3] = (float)(w1[3] * *(u16 *)(m + 0x76)) * (1.0f / 524288.0f);
    }
    if (arg->b19 & 2) {
        float *w3 = SLOT_WORK(float, base, ctx, 3);
        sp.v00[2] = 512.0f;
        sp.v00[0] = w3[0];
        sp.v00[1] = w3[1];
        sp.v00[3] = 1.0f;
        sp.p28 = D_006A3A70;
    } else {
        *(u_long128 *)sp.v00 = *(u_long128 *)(w2 + 0x30);
        sp.p28 = D_006A3A70;
    }
    sp.p20 = D_006A3A70;
    sp.p24 = (u8 *)D_006A3BCC + 0x10;
    sp.f58 = arg->f10 * *(float *)(mng + 0x60);
    sp.f5C = arg->f14 * *(float *)(mng + 0x64);
    dbuf = (u8 *)Sg_GetDBuffDC(&dbIdx);
    sp.v30[0] = sp.v30[2] = sp.v30[3] = 0.0f;
    sp.v30[1] = -w0[0];
    ent = dbuf + (((dbIdx + arg->b18) & 1) * 0x170 + 0x60);
    fbp = *(u64 *)ent;
    {
        u64 t0 = ((fbp & 0xFF) << 5) | (10ULL << 30);
        u64 t1 = (((fbp >> 24) & 0x3F) << 20) | (((fbp >> 16) & 0x3F) << 14);
        sp.q40 = (t0 | t1) | (10ULL << 26);
    }
    sp.q48 = *(u64 *)(ent + 0x30);
    sp.q50 = *(u64 *)(ent + 0x20);
    func_002DCE08(sp.v30, w2, sp.v30);
    *(s32 *)&sp.v30[3] = arg->b19;
    func_002830A0(&sp);
    if (func_002832F0(&sp) != 0) {
        if (arg->b19 & 2) {
            func_002B2A28(D_006A3BCC, (u32)(sp.p24 - (u8 *)D_006A3BCC) >> 4, 4, 0);
        } else {
            func_002B2AD8(D_006A3BCC, (u32)(sp.p24 - (u8 *)D_006A3BCC) >> 4, sp.w2C / 0x3000, 0);
        }
        D_006A3BCC = sp.p24;
    }
}

void func_0028B460(char *base, ScriptCtx *ctx) {
    Wkq0w8 *w = SLOT_WORK(Wkq0w8, base, ctx, 0);

    w->q0 = 0;
    w->w8 = 0;
}
