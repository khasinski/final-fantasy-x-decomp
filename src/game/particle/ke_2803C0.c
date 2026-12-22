/* tu_306 0x2803c0-0x2856f0: low; ~KeThBP_Update (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/haze.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_key.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "ke_vu0.h"

void KeThVtx_DetachChildren(KeThVtx *vertex, int flags) {
    KeThBP *n;

    flags |= 8;
    for (n = vertex->chain; n != 0; n = n->link.next) {
        n->link.pprev = 0;
        n->flags |= flags;
    }
}

typedef struct KeThBPInitArg {
    KeThBP *bp;
    u8 maxSegs;
} KeThBPInitArg;

typedef struct KeThCp {
    KeThBP *head;
    u8 flags;
} KeThCp;

typedef struct KeThCpUpdateArg {
    KeThCp *cp;
    KeThPath *paths;
    KeThCfg *cfg;
    Pool *pool;
    Vec4 *pos;
    Vec4 *dir;
} KeThCpUpdateArg;

typedef struct KeThBPUpdateArg {
    u8 mat[0x40];
    KeThBP *bp;
    KeThPath *paths;
    Pool *pool;
    KeThCfg *cfg;
} KeThBPUpdateArg;

typedef struct KeDmaFields {
    u16 qwc;
    u8 reserved;
    u8 id;
    u32 address;
    u64 data;
} KeDmaFields;

typedef union KeStripDmaTag {
    u_long128 quad;
    KeDmaFields fields;
} KeStripDmaTag;

typedef struct KeStripEnd {
    u_long128 gifTag;
    u_long128 test;
} KeStripEnd;

typedef struct KeThDrawArg {
    void *camMtx;
    KeThBP *bp;
    u8 *pktPtr;
    void *color;
    void *scale;
    u64 *gifTag;
    u64 alpha1;     /* 0x18: goes out with GS register 0x42 (ALPHA_1) */
    u64 test1;      /* 0x20: goes out with GS register 0x47 (TEST_1) */
    void *texData;
} KeThDrawArg;

extern KeQw g_KeThGifTagTable[3];      /* GIF tags: [0] setup, [1] strip body, [2] strip start / end */
extern u_long128 g_KeThGifEndTag;

extern union {
    KeTestPacket test;
    u_long128 quad;
} g_GsEnvTestEntry;

/* Scratch memory of a KeStrip, in quadwords: 0x40 bytes on the EE */
#define KE_STRIP_SIZE ((sizeof(KeStrip) + 15) & ~15)

/* Offset of the vertex before v[0] in KeThBP: 0x10 on the EE */
#define KE_BP_BEFORE_V (offsetof(KeThBP, v) - sizeof(KeThVtx))

/*
 * Draws one trail as a triangle strip.  The five stages below are GNU C nested functions: each is entered with the
 * static chain in $v0 (`daddu $v0, $sp, $zero` in front of every call) and reaches the strip state `st`, which lives
 * in the frame of KeThBP_MkGifPk, through it.  They also share the VU0 registers set up here ($vf1-$vf4 camera matrix,
 * $vf5/$vf6 colours and $vf8/$vf9 their steps, $vf7/$vf10 scale and clip constants, $vf11-$vf13 the last three points).
 */
int KeThBP_MkGifPk(KeThDrawArg *a)
{
    KeStrip *st;
    KeStrip *s;
    KeThBP *bp;
    u8 *start;
    KeStripEnd *end;

    /* first triangle of the strip: projects the points in $vf11/$vf12, loads the third */
    void KeThBP_MkGifPkStripStart(void)
    {
        KeQw *tags = g_KeThGifTagTable;
        register KeStrip *s __asm__("$11") = st; /* DEBT(REG): hold strip state in t3 matching original strip asm */

        KE_STRIP_START(s, tags);
        {
            register s32 n __asm__("$10") = s->left; /* DEBT(REG): decrement strip count in t2 */
            n--;
            s->left = n;
        }
    }
    /* strip body: one segment (two vertices) per pass */
    void KeThBP_MkGifPkStripBody(void)
    {
        KeQw *tags = g_KeThGifTagTable;
        KeStrip *s = st;

        KE_STRIP_BODY(s, tags);
    }
    /* strip end */
    void KeThBP_MkGifPkStripEnd(void)
    {
        register KeQw *tags __asm__("$11") = g_KeThGifTagTable; /* DEBT(REG): hold tag table in t3 matching original strip asm */
        register KeStrip *s __asm__("$10"); /* DEBT(REG): hold strip state in t2 matching original strip asm */

        st->tagAt = st->pkt;
        s = st;
        KE_STRIP_END(s, tags);
        s->pkt = (KeQw *)((u8 *)s->pkt + 0xD0);
    }
    /* next segment position into $vf11 */
    void func_00280F90(void)
    {
        KeStrip *s = st;
        u8 *cur = s->cur;

        KE_STRIP_LOAD_FIRST(cur);
        s->cur = cur + s->stride;
        st->left--;
    }
    /* next segment position into $vf12 */
    void func_00280FD0(void)
    {
        KeStrip *s = st;
        u8 *cur = s->cur;

        KE_STRIP_LOAD_SECOND(cur);
        s->cur = cur + s->stride;
        st->left--;
    }

    if (a->bp->activeTail + a->bp->activeHead < 3) {
        return 0;
    }
    st = op_spr_alloc(KE_STRIP_SIZE);
    s = st;
    start = a->pktPtr;
    s->start = start;
    s->pkt = (KeQw *)start;
    s->stride = sizeof(KeThVtx);
    {
        void *cam = a->camMtx;
        u32 *col = a->color;
        u32 *scl = a->scale;
        void *tex = a->texData;
        /* DEBT(FAKE): the tag table is an operand of the original block that the block does not use */
        void *tags = g_KeThGifTagTable;

        KE_STRIP_SETUP(cam, col, scl, tex, tags);
    }
    bp = a->bp;
    if (!(bp->flags & 0x1000)) {
        KE_STRIP_AGE_COLORS(bp);
        s->src1 = (u8 *)bp->v;
        s->count0 = bp->activeTail;
        s->count1 = bp->activeHead;
        s->src0 = (u8 *)&bp->v[bp->headIdx];
    } else {
        s->stride = -(int)sizeof(KeThVtx);
        s->count1 = bp->activeTail;
        s->src0 = (u8 *)bp + bp->activeHead * sizeof(KeThVtx) + KE_BP_BEFORE_V;
        /* DEBT(CAST): index product first, then the base (operand order of the original sum) */
        s->src1 = (u8 *)(bp->headIdx * sizeof(KeThVtx) + (uptr)((u8 *)bp + bp->activeTail * sizeof(KeThVtx))) + KE_BP_BEFORE_V;
        s->count0 = bp->activeHead;
    }
    st->tagAt = st->pkt;
    *st->pkt = g_KeThGifTagTable[0];
    st->pkt++;
    st->pkt->d[0] = a->test1;
    st->pkt->d[1] = 0x47;
    st->pkt++;
    st->pkt->d[0] = a->alpha1;
    st->pkt->d[1] = 0x42;
    st->pkt++;
    if (st->count0 != 0) {
        st->left = st->count0;
        st->cur = st->src0;
        func_00280F90();
        if (st->left == 0) {
            st->cur = st->src1;
            st->left = st->count1;
            goto second; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        func_00280FD0();
        if (st->left == 0) {
            st->cur = st->src1;
            st->left = st->count1;
            goto third; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        KeThBP_MkGifPkStripStart();
        st->count0--;
        KeThBP_MkGifPkStripBody();
        if (st->count1 == 0) {
            KeThBP_MkGifPkStripEnd();
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        st->left = st->count1;
        st->cur = st->src1;
        goto rest; /* DEBT(GOTO): preserve ee-gcc CFG */
    } else {
        st->cur = st->src1;
        st->left = st->count1;
        func_00280F90();
    second:
        func_00280FD0();
    third:
        KeThBP_MkGifPkStripStart();
    rest:
        KeThBP_MkGifPkStripBody();
        KeThBP_MkGifPkStripEnd();
    }
done:
    end = (KeStripEnd *)st->pkt;
    end->gifTag = g_KeThGifEndTag;
    a->pktPtr = (u8 *)(end + 1);
    a->gifTag = (u64 *)&end->gifTag;
    end->test = g_GsEnvTestEntry.quad;
    op_spr_free(KE_STRIP_SIZE);
    return 1;
}

/*
 * Adapted from the kh1 decompilation (third-party code; notice below).
 *
 * KeThBP_Update is adapted from the kh1 decompilation's src/ppp/keth.nostrict.c
 * (func_001a7c50): renamed to this project's names and written with this unit's
 * declarations, with FFX's own flag 0x2000 and jitter scale.
 * The notice applies to these parts only; it does not relicense the rest of
 * this file or the repository.
 *
 * Source: https://github.com/ShayVD/kh1-decomp.git, commit 0f7498619c3832aced0e7526da4934f95fa99658,
 * LICENSE sha256 35c985989e3712042671e4a12e0070e83100e7f076527329b3fa749afbbfa0ad
 *
 * MIT License
 *
 * Copyright (c) 2026 kh1-decomp contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
void KeThBP_Init(KeThBPInitArg *a);
void sceVu0InterVector(Vec4 *dst, Vec4 *a, Vec4 *b, float t); /* DEBT(NAME): sceVu0InterVector in kh1 */
/* DEBT(NAME): {sceVu0RotMatrixX, sceVu0RotMatrixY, sceVu0RotMatrixZ, 0} in kh1; the layout fits, the identities
 * are not confirmed here */
extern void (*g_KeThBPWobbleFuncs[])(Vec4 *dst, void *src, float angle);

typedef struct KeThQ {
    float scl;
    float dist;
    float w;
    float w0;
    float r1;
    float r0;
    float dw;
    float k;
} KeThQ;

void KeThBP_Update(KeThBPUpdateArg *a)
{
    Vec4 m[4];
    Vec4 d;
    Vec4 dir;
    Vec4 cur;
    Vec4 tgt;
    KeThQ q;
    Vec4 sA0;
    Vec4 sB0;
    Vec4 sC0;
    KeThBPInitArg msg;
    KeThBP *o;
    int fl;
    KeThVtx *base;
    int pos;
    int ti;
    int extra; /* DEBT(ORDER): declared after ti: stack slots follow declaration order */
    int rem;
    int lim2;
    int size;
    int lim;
    int ok;
    int nrm;
    float t;
    float nt;
    KeThCfg *cfg;
    int ni;
    int k;
    int adv;
    int s0;
    KeThPath *p;
    int head;
    KeThVtx *v;
    KeThVtx *prev;
    int i;
    int r;
    float f;
    KeThBP *no;
    KeThBP *ch;
    KeThVtx *cv;

    o = a->bp;
    fl = o->flags;
    if (fl & 0x800) {
        fl |= 0x40;
        fl &= 0xF7FF;
    }
    if (fl & 8) {
        if (!(fl & 0x20)) {
            fl |= 0x10;
            o->flags = fl;
            return;
        }
        fl &= ~8;
        fl |= 0x100;
    }
    base = o->v;
    t = o->t;
    cfg = a->cfg;
    ti = t;
    ok = 0;
    lim = cfg->mask;
    pos = o->pos;
    size = o->maxSegs;
    if (lim != 255) {
        ok = o->depth < cfg->depthMax;
    }
    nt = t + cfg->speed;
    nrm = (u16)(o->flags & 0x400);
    ni = nt;
    i = ni - ti;
    adv = i;
    if (!(fl & 2)) {
        t = nt;
        if (!(fl & 4)) {
            k = cfg->limit;
            if (ni >= k) {
                if (fl & 0x80) {
                    fl |= 0x20;
                }
                if (!(fl & 0x20)) {
                    adv = ni - k;
                    t = k;
                    i -= adv;
                } else {
                    adv = ni - k;
                    fl |= 4;
                    fl &= ~0x200;
                }
            }
        }
        extra = i;
    } else {
        extra = 0;
    }
    s0 = fl & 0x20;
    if (!s0) {
        adv = 0;
        if (fl & 0x100) {
            p = a->paths;
            o->path = p;
        } else {
            p = o->path;
        }
    } else {
        p = o->path;
        pos += adv;
        if (!p) {
            o->flags |= 0x10;
            return;
        }
        if (pos >= ti) {
            o->flags |= 0x10;
            return;
        }
    }
    head = o->headIdx;
    v = base + head;
    for (i = adv; i > 0; i--) {
        KeThVtx_DetachChildren(v, s0);
        if (++head == size) {
            head = 0;
            v = base;
        } else {
            v++;
        }
    }
    o->headIdx = head;
    o->f30 += (float)adv;
    i = 0;
    q.scl = a->cfg->scl;
    q.w0 = a->cfg->w0;
    q.r1 = p->r1;
    q.r0 = p->r0;
    q.dw = p->dw;
    q.k = p->k;
    sceVu0CopyVector(&tgt, p->pos);
    KeVu0CopyVecXYZ(&dir, &v->dir);
    dir.w = 0.0f;
    sceVu0CopyVector(&cur, v->pos);
    /* DEBT(ORDER): after the three vector copies; this order fixes reload's round-robin choice of spill regs */
    rem = ti - pos;
    lim2 = rem + extra;
    if ((fl & 0x120) == 0x100) {
        sceVu0SubVector(&d, &tgt, &cur);
        q.dist = KeVu0VecLen(&d);
        q.w = q.w0;
        if (q.dist < q.r1) {
            q.w = q.w0 + (q.dw - q.dw * (q.dist - q.r0) / (q.r1 - q.r0));
        }
        sceVu0Normalize(&d, &d);
        sceVu0InterVector(&dir, &d, &dir, q.w);
        if (nrm) {
            sceVu0Normalize(&dir, &dir);
        }
        r = KeVu0RndI();
        g_KeThBPWobbleFuncs[r % 3](m, a->mat, a->cfg->angle * (float)(r % 1001 - 500) / 500.0f);
        sceVu0ApplyMatrix(&dir, m, &dir);
        sceVu0InterVector(&dir, &dir, &v->dir, a->cfg->lerp);
        if (nrm) {
            sceVu0Normalize(&dir, &dir);
        }
    }
    for (;;) {
        sceVu0SubVector(&d, &tgt, &cur);
        q.dist = KeVu0VecLen(&d);
        if ((q.k != 0.0f && p->r0 < q.dist) || (q.k == 0.0f && q.dist < p->r0)) {
            if (!p->next) {
                t = pos + i;
                i++;
                fl |= 0x800;
                o->tailIdx = head; /* DEBT(ORDER): after the flag update, for the schedule */
                for (; i <= rem; i++) {
                    if (++head == size) {
                        head = 0;
                        v = base;
                    } else {
                        v++;
                    }
                    KeThVtx_DetachChildren(v, fl & 0x20);
                }
                if (fl & 0x80) {
                    fl |= 0x20;
                }
                /* DEBT(GOTO): a break here makes ee-gcc rotate the loop (stmt.c expand_end_loop) */
                goto done;
            }
            p = p->next;
            sceVu0CopyVector(&tgt, p->pos);
            if (i == 0) {
                o->path = p;
            }
            q.r1 = p->r1;
            q.r0 = p->r0;
            q.dw = p->dw;
            q.k = p->k;
        }
        i++;
        if (lim2 < i) {
            o->tailIdx = head;
            /* DEBT(GOTO): as above */
            goto done;
        }
        prev = v;
        if (++head == size) {
            head = 0;
            v = base;
        } else {
            v++;
        }
        sceVu0CopyVector(&sB0, &cur);
        KeVu0CopyVecXYZ(&sA0, &dir);
        sceVu0ScaleVector(&sC0, &dir, q.scl);
        sceVu0AddVector(&cur, &cur, &sC0);
        KeVu0CopyVecXYZ(v->pos, &cur);
        q.w = q.w0;
        if (q.dist < q.r1) {
            q.w = q.w0 + (q.dw - q.dw * (q.dist - q.r0) / (q.r1 - q.r0));
            fl |= 0x2000;
        } else {
            fl &= ~0x2000;
        }
        sceVu0Normalize(&d, &d);
        sceVu0InterVector(&dir, &d, &dir, q.w);
        if (nrm) {
            sceVu0Normalize(&dir, &dir);
        }
        r = KeVu0RndI();
        g_KeThBPWobbleFuncs[r % 3](m, a->mat, a->cfg->angle * (float)(r % 1001 - 500) / 500.0f);
        sceVu0ApplyMatrix(&dir, m, &dir);
        if (i <= rem) {
            sceVu0InterVector(&dir, &dir, &v->dir, a->cfg->lerp);
            if (nrm) {
                sceVu0Normalize(&dir, &dir);
            }
            f = (2.0f * ((float)r * (1.0f / 32768.0f)) + -1.0f) * a->cfg->jitter;
            f += prev->f1c;
            if (f > 1.0f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            v->f1c += (f - v->f1c) * a->cfg->lerp;
            for (ch = v->chain; ch; ch = ch->link.next) {
                cv = &ch->v[ch->headIdx];
                KeVu0CopyVecXYZ(cv->pos, &sB0);
                KeVu0CopyVecXYZ(&cv->dir, &sA0);
                cv->f1c = v->f1c;
                ch->path = p;
            }
        } else {
            v->chain = 0;
            v->w = 1.0f;
            f = (2.0f * ((float)r * (1.0f / 32768.0f)) + -1.0f) * a->cfg->jitter;
            f += prev->f1c;
            if (f > 1.0f) {
                f = 1.0f;
            } else if (f < 0.0f) {
                f = 0.0f;
            }
            v->f1c = f;
            if (ok && !(r & lim)) {
                no = KeThResHd_BPAlloc(a->pool);
                if (no) {
                    o->depth++;
                    msg.bp = no;
                    msg.maxSegs = a->pool->size;
                    KeThBP_Init(&msg);
                    no->flags |= o->flags & 0x1400;
                    no->path = p;
                    no->depth = o->depth;
                    no->f30 = o->f30 + (float)ti + (float)i - (float)rem;
                    KeVu0CopyVecXYZ(no->v[0].pos, &sB0);
                    KeVu0CopyVecXYZ(&no->v[0].dir, &sA0);
                    no->v[0].f1c = prev->f1c;
                    if (o->next) {
                        o->next->pprev = &no->next;
                    }
                    no->next = o->next;
                    no->pprev = &o->next;
                    o->next = no;
                    {
                        KeThLink *ln = &no->link;
                        if (v->chain) {
                            v->chain->link.pprev = &ln->next;
                        }
                        ln->next = v->chain;
                        ln->pprev = &v->chain;
                    }
                    v->chain = no;
                } else {
                    ok = 0;
                }
                if (o->depth >= a->cfg->depthMax) {
                    ok = 0;
                }
            }
        }
        KeVu0CopyVecXYZ(&v->dir, &dir);
    }
done:
    i = o->headIdx;
    head = o->tailIdx;
    if (i < head) {
        o->activeHead = 0;
        o->activeTail = head - i + 1;
    } else if (head < i) {
        o->activeHead = head + 1;
        o->activeTail = o->maxSegs - i;
    } else {
        o->activeTail = 0;
        o->activeHead = 0;
    }
    o->t = t;
    o->pos = pos;
    o->flags = fl;
}

typedef struct KeTh4138Ev {
    int frameId;
    ScriptWorkRef tailPosition;
    u8 enable;
} KeTh4138Ev;

int KeThBP_MkGifPk(KeThDrawArg *a);

typedef union {
    u32 w[4];
    u8 b[16];
} KeThTailTag;

void KeThBP_Init(KeThBPInitArg *a)
{
    KeThBP *o = a->bp;
    KeThTailTag *tail;

    o->flags = 0;
    o->self = o;
    o->maxSegs = a->maxSegs;
    o->v[0].w = 1.0f;
    o->qwc = ((u32)o->maxSegs * sizeof(KeThVtx) >> 4) + 2;
    o->dmaTagId = 0x70;
    o->vifCmd = 0x040000B0;
    o->pos = 0;
    o->t = 0.0f;
    o->headIdx = 0;
    o->tailIdx = 0;
    o->activeHead = 0;
    o->activeTail = 0;
    o->depth = 0;
    o->path = 0;
    o->pprev = 0;
    o->next = 0;
    o->link.pprev = 0;
    o->link.next = 0;
    o->v[0].chain = 0;
    tail = (KeThTailTag *)&o->v[o->maxSegs];
    tail->w[0] = 0;
    tail->w[1] = 0x11000000;
    tail->w[2] = 0x14000000;
    tail->w[3] = 0x11000000;
}

void KeThBP_Quit(KeThBP *o)
{
    KeThVtx *p = o->v;
    int f = o->flags & 0x20;
    int i;

    for (i = o->activeHead; i > 0; i--, p++) {
        KeThVtx_DetachChildren(p, f);
    }
    p = &o->v[o->headIdx];
    for (i = o->activeTail; i > 0; i--, p++) {
        KeThVtx_DetachChildren(p, f);
    }
    if (o->link.pprev != 0) {
        if (o->link.next != 0) {
            o->link.next->link.pprev = o->link.pprev;
        }
        *o->link.pprev = o->link.next;
    }
}

KeThBP *KeThResHd_BPAlloc(Pool *pool) {
    KeThBP *node = pool->free;

    if (node == 0) {
        return 0;
    }
    pool->free = node->next;
    return node;
}

void KeThResHd_Init(Pool *pool, u8 count, u8 size) {
    KeThBP *node;
    int stride;
    int i;

    pool->count = count;
    pool->size = size;
    node = (KeThBP *)(pool + 1);
    pool->free = node;
    stride = (u8)(size - 1) * sizeof(KeThVtx) + sizeof(KeThBP) + sizeof(KeThTailTag);
    pool->stride = stride;
    for (i = count - 1; i > 0; i--) {
        KeThBP *cur = node;
        node = (KeThBP *)((char *)node + stride);
        cur->next = node;
    }
    node->next = 0;
}

void KeThCp_Reset(KeThBP **list, Pool *pool)
{
    KeThBP *n = *list;
    KeThBP *cur;

    while (n != 0) {
        cur = n;
        n = n->next;
        KeThBP_Quit(cur);
        cur->next = pool->free;
        pool->free = cur;
    }
    *list = 0;
}

void KeThCp_AddBp(KeThCp *cp, Pool *pool, void *a2, void *a3)
{
    KeThBPInitArg init;
    KeThBP *o = KeThResHd_BPAlloc(pool);
    int flg;

    if (o == 0) {
        return;
    }
    init.bp = o;
    init.maxSegs = pool->size;
    flg = 0x100;
    KeThBP_Init(&init);
    o->v[0].f1c = 0.0f;
    o->f30 = 0.0f;
    if (cp->flags & 4) {
        flg = 0x180;
    }
    if (cp->flags & 0x10) {
        flg |= 0x200;
    }
    if (cp->flags & 8) {
        flg |= 0x400;
    }
    if (cp->flags & 0x20) {
        flg |= 0x1000;
    }
    o->flags |= flg;
    KeVu0CopyVecXYZ(o->v[0].pos, a2);
    KeVu0CopyVecXYZ(&o->v[0].dir, a3);
    if (cp->head != 0) {
        cp->head->pprev = &o->next;
    }
    o->next = cp->head;
    o->pprev = &cp->head;
    cp->head = o;
}

void KeThCp_Update(KeThCpUpdateArg *a)
{
    KeThCp *cp = a->cp;
    KeThBPUpdateArg u;
    KeThBP *o;
    int f = 0;

    if (cp->flags & 2) {
        cp->flags &= ~2;
        f = 0x20;
    }
    sceVu0UnitMatrix(&u);
    u.paths = a->paths;
    u.pool = a->pool;
    u.cfg = a->cfg;
    o = cp->head;
    while (o != 0) {
        if (o->flags & 0x200) {
            KeVu0CopyVecXYZ(o->v[o->headIdx].pos, a->pos);
            KeVu0CopyVecXYZ(&o->v[o->headIdx].dir, a->dir);
        }
        if (o->flags & 0x100) {
            o->flags |= f;
        }
        u.bp = o;
        KeThBP_Update(&u);
        if (o->flags & 0x10) {
            KeThBP *cur = o;
            o = o->next;
            if (cur->next != 0) {
                cur->next->pprev = cur->pprev;
            }
            *cur->pprev = cur->next;
            KeThBP_Quit(cur);
            cur->next = a->pool->free;
            a->pool->free = cur;
        } else {
            o = o->next;
        }
    }
}

void KeThCp_Draw(KeThCp *cp, void *a1, void *a2, void *a3, u8 **pbuf, u64 a5, u64 a6, void *a7)
{
    KeThDrawArg d;
    u8 *cur = *pbuf;
    KeDmaFields *prev = (KeDmaFields *)cur;
    KeThBP *o = cp->head;

    d.color = a3;
    d.camMtx = a1;
    d.scale = a2;
    d.alpha1 = a5;
    d.test1 = a6;
    d.texData = a7;
    d.pktPtr = cur + sizeof(KeStripDmaTag);
    while (o != 0) {
        d.bp = o;
        if (KeThBP_MkGifPk(&d) != 0) {
            prev = (KeDmaFields *)cur;
            cur = d.pktPtr;
            ((KeStripDmaTag *)prev)->quad = 0;
            prev->id = 0x10;
            prev->qwc = ((u32)(cur - (u8 *)prev) >> 4) - 1;
            d.pktPtr += sizeof(KeStripDmaTag);
        }
        o = o->next;
    }
    if (cur != *pbuf) {
        DmaChannel *ch = sceDmaGetChan(2);
        *d.gifTag |= 0x8000;
        prev->id = 0x70;
        func_002DA610(0, 0);
        FlushCache(0);
        sceDmaSend(ch, *pbuf);
        *pbuf = cur;
    }
}

void KeThCp_Init(Pair *p) {
    p->ptr = 0;
    p->flag = 0;
}

int KeAngleXY(float *v, float *out)
{
    float x = v[0];
    float y = v[1];
    float a;
    double t;

    a = x * y; /* DEBT(FAKE): the product shares the result variable (register steering) */
    if (a > 0.0f) {
        a = -3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
        t = func_002E76D0(func_002ED038(y / x));
        a = func_002EC440(func_002EBBB0(func_002ED038(a), t));
    } else if (a < 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
        t = func_002E76D0(func_002ED038(x / y));
        a = func_002EC440(func_002EBC08(func_002ED038(a), t));
    } else if (x != 0.0f) {
        a = 3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
    } else if (y != 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
    } else {
        return 0;
    }
    *out = a;
    return 1;
}

/* NAME guess: LCG random step */
void KeRandSeedStep(void) {
    g_KeRandSeed = (g_KeRandSeed * 0x80D + 7) & 0xFFFF;
}

int KeVu0RndI(void) {
    return (int)(particleKeyRandom() * 32768.0f);
}

float KeVu0Sqrt(float x);

int KeVu0ItrsBallLine(BallLine *bl) {
    float a;
    float b;
    float c;
    float d;

    a = bl->displacement.x * bl->displacement.x;
    a += bl->displacement.y * bl->displacement.y;
    a += bl->displacement.z * bl->displacement.z;
    b = bl->displacement.x * bl->origin.x;
    b += bl->displacement.y * bl->origin.y;
    b += bl->displacement.z * bl->origin.z;
    b *= 2.0f;
    c = bl->origin.x * bl->origin.x;
    c += bl->origin.y * bl->origin.y;
    c += bl->origin.z * bl->origin.z;
    c -= bl->radius * bl->radius;
    d = b * b - 4.0f * a * c;
    c = -b;
    b = 2.0f * a;
    if (d < 0.0f) {
        return 0;
    }
    bl->t = (c - KeVu0Sqrt(d)) / b;
    return 1;
}

float KeVu0LowClamp(float x, float y) {
    union {
        u_long128 q;
        float f[4];
    } v;

    v.f[0] = x;
    v.f[1] = y;
    KE_MAX_XY(&v);
    return v.f[0];
}

void KeVu0CopyVecXY(Vec4 *dst, const Vec4 *src)
{
    KE_COPY_XY(dst, src);
}

void KeVu0CopyVecXYZ(void *dst, void *src)
{
    KE_COPY_XYZ(dst, src);
}

void KeVu0ScaleVecXYZ(Vec4 *dst, const Vec4 *src, float scale)
{
    KE_SCALE_XYZ(dst, src, scale);
}

void KeVu0ScaleVecXY(Vec4 *dst, const Vec4 *src, float scale)
{
    KE_SCALE_XY(dst, src, scale);
}

void KeVu0AddVecXY(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_ADD_XY(dst, lhs, rhs);
}

void KeVu0SubVecXYZ(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_SUB_XYZ(dst, lhs, rhs);
}

void KeVu0AddVecXYZ(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_ADD_XYZ(dst, lhs, rhs);
}

void KeVu0SubVecXY(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    KE_SUB_XY(dst, lhs, rhs);
}

void KeVu0PacAddVecXY(void *dst, const void *pos, const void *offset)
{
    u64 flag;

    KE_PACK_LOAD_SUM(pos, offset);
    KE_CLIP_XY(1, 31, flag);
    if (flag != 0) {
        KE_PACK_SET_ADC(31, flag);
    }
    KE_PACK_STORE(31, dst);
}

void KeVu0PacVec(void *dst, const void *pos)
{
    u64 flag;

    KE_PACK_LOAD(pos);
    KE_CLIP_XY(1, 2, flag);
    if (flag != 0) {
        KE_PACK_SET_ADC(2, flag);
    }
    KE_PACK_STORE(2, dst);
}

void KeVu0NormXY(Vec4 *dst, const Vec4 *src)
{
    KE_NORMALIZE_XY(dst, src);
}

int KeVu0RTPersF(Vec4 *dst, const Vec4 *matrix, const Vec4 *src)
{
    int flag;

    KE_PERSPECTIVE(flag, dst, matrix, src);
    return flag;
}

void KeVu0PacPers(Vec4 *dst, const Vec4 *src)
{
    KE_PACK_PERSPECTIVE(dst, src);
}

float KePowInt(int n, float x)
{
    float r = 1.0f;
    int i;

    for (i = 0; i < n; i++) {
        r *= x;
    }
    return r;
}

float KeVu0Sqrt(float x) {
    union {
        u_long128 q;
        float f[4];
    } v;
    float r;

    v.f[1] = x;
    KE_SQRT_Y(r, &v);
    return r;
}

float KeVu0VecLen(Vec4 *v) {
    union {
        u_long128 q;
        float f[4];
    } o;

    KE_LENGTH_XYZ_TO(&o, v);
    return o.f[0];
}

float KeVu0VecLenXY(Vec4 *v) {
    float r;

    KE_LENGTH_XY(r, v);
    return r;
}

/* NAME guess: length of difference vector (result discarded by this wrapper) */
void KeVu0GetDist(Vec4 *a, Vec4 *b) {
    Vec4 d;

    sceVu0SubVector(&d, a, b);
    KeVu0VecLen(&d);
}

u16 KeIdPoolAlloc(IdPool *pool) {
    u16 head;

    if (pool->head == 0xFFFF) {
        return 0xFFFF;
    }
    head = pool->head;
    pool->head = pool->next[head];
    return head;
}

void KeIdPoolInit(IdPool *pool, u16 *next, u16 count) {
    u16 i;

    pool->next = next;
    pool->head = 0;
    pool->count = count;
    for (i = 1; i < count; i++) {
        *next++ = i;
    }
    *next = 0xFFFF;
}


void KeMdl_MkTkClut(u32 c0, u32 c1, u32 *dst, float f)
{
    Vec4 step_col;
    Vec4 cur_col;
    ParticleDrawColor endColor;
    ParticleDrawColor startColor;
    ParticleClutSteps *steps;
    s32 n;
    s32 i;
    u32 *p;
    float cnt;
    u8 *p1;
    u8 *p0;

    endColor.word = c1;
    startColor.word = c0;
    n = (s32)f;
    {
        register ParticleClutSteps *s __asm__("$4"); /* DEBT(REG): load the palette step table in a0 before saving the scratch address. */
        steps = op_spr_alloc(sizeof(*steps));
        s = &g_KeMdlClutSteps;
        steps->quad[0] = s->quad[0];
        steps->quad[1] = s->quad[1];
    }
    if (n < 0) {
        if (n < -PARTICLE_CLUT_COUNT) {
            n = -PARTICLE_CLUT_COUNT;
        }
        n += PARTICLE_CLUT_COUNT;
        p = dst + (n & (PARTICLE_CLUT_COUNT - PARTICLE_CLUT_BLOCK)) + g_KeMdlClutBlockOfs[n & (PARTICLE_CLUT_BLOCK - 1)];
        for (i = n; i < PARTICLE_CLUT_COUNT; i++) {
            *p = startColor.word;
            p += steps->step[i & (PARTICLE_CLUT_BLOCK - 1)];
        }
        cnt = (float)n;
        p = dst;
        i = 0;
    } else {
        if (n >= PARTICLE_CLUT_COUNT) {
            n = PARTICLE_CLUT_COUNT - 1;
        }
        p = dst;
        for (i = 0; i < n; i++) {
            *p = endColor.word;
            p += steps->step[i & (PARTICLE_CLUT_BLOCK - 1)];
        }
        cnt = (float)PARTICLE_CLUT_COUNT - (float)n;
        n = PARTICLE_CLUT_COUNT;
    }
    p1 = endColor.channel;
    p0 = startColor.channel;
    cur_col.x = p1[0];
    cur_col.y = p1[1];
    cur_col.z = p1[2];
    cur_col.w = p1[3];
    step_col.x = p0[0];
    step_col.y = p0[1];
    step_col.z = p0[2];
    step_col.w = p0[3];
    sceVu0SubVector(&step_col, &step_col, &cur_col);
    sceVu0DivVector(&step_col, &step_col, cnt);
    for (; i < n; i++) {
        u32 c = ((u32)cur_col.w << 24) | (u32)cur_col.x;
        c |= ((u32)cur_col.y << 8) | ((u32)cur_col.z << 16);
        *p = c;
        sceVu0AddVector(&cur_col, &cur_col, &step_col);
        p += steps->step[i & (PARTICLE_CLUT_BLOCK - 1)];
    }
    op_spr_free(sizeof(*steps));
}



void KeMdl_Draw(ScriptWork *base, s32 mdl_idx, ParticleColor16 *col_src, s32 paletteOffset, s32 u_off, s32 v_off, u8 flags_in, ParticleModelMatrix *secondMatrix, u16 *colorScale, u32 specular)
{
    float mat[4][4];
    OpMdDrawReq draw;
    OmdH *mdl;

    (void)colorScale; /* The draw uses the active manager scale. */
    {
        MMI_MUL_COLOR(draw.color.channel, col_src, ppvMng->scale);
    }
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 0;
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(mdl_idx)->shape);
    if (flags_in & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (flags_in & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (flags_in & 4) {
        draw.flags |= 0x200;
    }
    if (flags_in & 8) {
        draw.flags |= 0x100;
    }
    if (flags_in & 0x10) {
        draw.flags |= 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    }
    if (flags_in & 0x20) {
        draw.secondMatrix = secondMatrix;
    } else {
        draw.secondMatrix = 0;
    }
    draw.drawId = omdDrawId(mdl);
    draw.specular = specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.base.palette = paletteOffset;
    draw.uv.offset.u = u_off << 16;
    draw.uv.offset.v = v_off << 16;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.base.texture = 0;
    draw.x40 = 0;
    draw.x0A = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

/* Builds the GS setup packet of the haze sprite in scratch memory and loads it, with the constants of
 * KeHaze_MkGifPk, into VU0 registers. */
void KeHaze_InitDrawRegs(KeHazeArg *a)
{
    HazeSetup *buf = op_spr_alloc(sizeof(*buf));
    u64 sc;
    u64 ofs;
    s32 x, y;

    buf->setupTag[0] = 0x4000000000000001;
    buf->setupTag[1] = 0xEEEE;
    buf->tex0.data = (a->tex0 & ~(0xFFULL << 26)) | (0xAAULL << 26);
    buf->tex0.reg = 6;
    if (*(s32 *)&a->offset[3] & 4) { /* DEBT(CAST): read packed flags directly from the fourth VU lane before the TEX0 store. */
        buf->test.data = 0x31001;
    } else {
        buf->test.data = 0x71001;
    }
    buf->test.reg = 0x47;
    buf->alpha.data = 0x44;
    buf->alpha.reg = 0x42;
    sc = a->scissor;
    buf->clamp.data = 0xA | ((sc & 0x7FF) << 4) | ((((sc >> 16) & 0x7FF) - 1) << 14) | (((sc >> 32) & 0x7FF) << 24)
             | ((((sc >> 48) & 0x7FF) - 1) << 34);
    buf->clamp.reg = 8;
    buf->spriteTag[0] = 0x302EC0000000000A;
    buf->spriteTag[1] = 0x412;
    buf->restoreTag[0] = 0x1000000000008001;
    buf->restoreTag[1] = 0xE;
    buf->restoreTest.reg = 0x47;
    ofs = a->xyoffset;
    {
        KeTestPacket *test = &g_GsEnvTestEntry.test;
        buf->restoreTest.data[0] = test->data[0];
        buf->restoreTest.data[1] = test->data[1];
    }
    y = ((ofs >> 32) & 0xFFFF) - 8;
    x = (ofs & 0xFFFF) - 8;
    buf->origin[0] = x;
    buf->origin[1] = y;
    {
        void *mtx = a->mtx;
        void *tbl = a->tbl;

        KE_HAZE_SETUP(buf, tbl, mtx, a);
    }
    op_spr_free(sizeof(*buf));
}



int KeHaze_MkGifPk(KeHazeArg *arg)
{
    s32 pos[4];
    u8 *out = arg->out;
    register s32 clip __asm__("$5"); /* DEBT(REG): return VU0 clip status in a1 */
    register s32 rejected __asm__("$4"); /* DEBT(REG): compare clipped flag against 0x80 in a0 */

    KE_HAZE_DRAW(clip, arg, out, pos);
    MIPS_ADDIU0(rejected, 0x80);
    if (clip != rejected) {
        arg->out = out + 0x260;
        arg->depth = pos[2];
        return 1;
    }
    return 0;
}


typedef struct KeThEv {
    s32 w00;
    ScriptWorkRef source;
    s32 pad0C;
    u16 h10[16];
    float f30;
    float f34;
    float f38;
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    u16 h54;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5A;
    u8 b5B;
    u8 b5C;
} KeThEv;

typedef struct KeThWork {
    KeThCp cp;
    u8 pad08[8];
    KeThCfg sub;
    u8 pad54[0xC];
    Pool *p60;
    KeThPath *paths;
    float f68;
    float f6C;
    u16 h70[16];
} KeThWork;

extern double D_005743E8;
extern double D_005743F0;

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void pppKeTh(u8 *base, KeThEv *ev, T6_PrEnt *ctx)
{
    u8 mat[0x40];
    Vec4 dir;
    Vec4 pos;
    KeThCpUpdateArg upd;
    KeThWork *w = SLOT_WORK(KeThWork, base, ctx, 0);
    KeThCfg *sub = &w->sub;
    Vec4 *v_in = SLOT_WORK(Vec4, base, ctx, 2);

    if (g_pppUpdatePaused != 0) {
        return;
    }
    sceVu0CopyMatrix(mat, base + 0x10);
    *(u_long128 *)(mat + 0x30) = 0;
    *(float *)(mat + 0x3C) = 1.0f;
    sceVu0ApplyMatrix(&dir, mat, v_in);
    sceVu0Normalize(&dir, &dir);
    sceVu0CopyVector(&pos, (Vec4 *)(base + 0x40));
    if (*(s32 *)(base + 0xC) == ev->w00) {
        if (*(s32 *)(base + 0xC) == 0) {
            Pool *pool = SLOT_WORK(Pool, base, ctx, 1);
            void *src = (ev->source.classIndex != SCRIPT_CLASS_NONE) ? scriptWorkRef(&ev->source) : (void *)&g_KeLensDummy;
            if (w->paths == (void *)&g_KeLensDummy) {
                return;
            }
            w->paths = src;
            w->p60 = pool;
            if (ev->b5A == 0) {
                w->cp.flags |= 8;
            }
            if (ev->b59 != 0) {
                w->cp.flags |= 4;
            }
            if (ev->b5C != 0) {
                w->cp.flags |= 0x10;
            }
            if (ev->b5B != 0) {
                w->cp.flags |= 0x20;
            }
            KeThCp_AddBp(&w->cp, w->p60, &pos, &dir);
        }
        w->h70[0] += ev->h10[0];
        w->h70[1] += ev->h10[1];
        w->h70[2] += ev->h10[2];
        w->h70[3] += ev->h10[3];
        w->h70[4] += ev->h10[4];
        w->h70[5] += ev->h10[5];
        w->h70[6] += ev->h10[6];
        w->h70[7] += ev->h10[7];
        w->h70[8] += ev->h10[8];
        w->h70[9] += ev->h10[9];
        w->h70[10] += ev->h10[10];
        w->h70[11] += ev->h10[11];
        w->h70[12] += ev->h10[12];
        w->h70[13] += ev->h10[13];
        w->h70[14] += ev->h10[14];
        w->h70[15] += ev->h10[15];
        w->f68 = ev->f30;
        w->f6C += ev->f4C;
        sub->limit = w->p60->size - 1;
        sub->f0C += ev->f34;
        sub->f30 = ev->f3C;
        sub->f38 = ev->f40;
        sub->jitter = ev->f44;
        sub->lerp += ev->f48;
        sub->w0 += ev->f50;
        {
            double x = (double)(s32)ev->h54;
            double d;
            MIPS_LD_CONST_SPLIT(d, D_005743E8);
            x = func_002EBC70(x, d);
            MIPS_LD_CONST_SPLIT(d, D_005743F0);
            sub->angle = func_002EC440(func_002EBC70(x, d));
        }
        sub->depthMax = ev->b56;
        sub->mask = ev->b57;
        sub->f1C = -(sub->f0C - sub->f0C * ev->f38) / (float)sub->limit;
    }
    sub->scl = w->f68 / (float)sub->limit;
    sub->speed = w->f6C / sub->scl;
    sub->b00[0] = w->h70[0] >> 7;
    sub->b00[1] = w->h70[1] >> 7;
    sub->b00[2] = w->h70[2] >> 7;
    sub->b00[3] = w->h70[3] >> 7;
    sub->b00[4] = w->h70[4] >> 7;
    sub->b00[5] = w->h70[5] >> 7;
    sub->b00[6] = w->h70[6] >> 7;
    sub->b00[7] = w->h70[7] >> 7;
    sub->b10[0] = w->h70[8] >> 7;
    sub->b10[1] = w->h70[9] >> 7;
    sub->b10[2] = w->h70[10] >> 7;
    sub->b10[3] = w->h70[11] >> 7;
    sub->b10[4] = w->h70[12] >> 7;
    sub->b10[5] = w->h70[13] >> 7;
    sub->b10[6] = w->h70[14] >> 7;
    sub->b10[7] = w->h70[15] >> 7;
    upd.cfg = sub;
    upd.pos = &pos;
    upd.dir = &dir;
    upd.pool = w->p60;
    upd.paths = w->paths;
    upd.cp = &w->cp;
    KeThCp_Update(&upd);
}


void pppKeThDraw(char *base, u8 *ev, T6_PrEnt *ctx)
{
    KeThCp *cp = SLOT_WORK(KeThCp, base, ctx, 0);
    float col[4];
    float sc[4];
    u64 a5;
    u64 a6;
    float inv = 1.0f / 4096.0f;

    sc[0] = ppvMng->pose.scale[0];
    sc[1] = ppvMng->pose.scale[1] * (13.0f / 12.0f);
    switch (ev[0x58]) {
    case 0:
        a5 = 0x48;
        a6 = 0x51801;
        break;
    case 1:
        a5 = 0x42;
        a6 = 0x51801;
        break;
    default:
        a5 = (0x80ULL << 32) | 0xA8;
        a6 = 0x70000;
        break;
    }
    col[0] = ppvMng->scale[0] * inv;
    col[1] = ppvMng->scale[1] * inv;
    col[2] = ppvMng->scale[2] * inv;
    col[3] = ppvMng->scale[3] * inv;
    KeThCp_Draw(cp, g_pppWorldScreenMatrix, sc, (u8 *)cp + 0x10, &g_pppPacketPtr, a5, a6, col);
}

void pppKeThCon(ScriptWork *base, T6_PrEnt *ctx)
{
    V6Wk *w = SLOT_WORK(V6Wk, base, ctx, 0);
    V6Sub *s = &w->s;

    KeThCp_Init(&w->p);
    w->d70 = 0;
    w->d78 = 0;
    w->d80 = 0;
    w->d88 = 0;
    w->w6C = 0;
    s->wC = 0;
    s->w24 = 0;
    s->w2C = 0;
}

void pppKeThCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    V6Wk *w = SLOT_WORK(V6Wk, base, ctx, 0);
    V6Sub *s = &w->s;

    w->d70 = 0;
    w->d78 = 0;
    w->d80 = 0;
    w->d88 = 0;
    w->w6C = 0;
    s->wC = 0;
    s->w24 = 0;
    s->w2C = 0;
}

void pppKeThDes(void) {
}

typedef struct Ke3BA0Key {
    int owner;
    float f4;
    float f8;
    float fC;
    ScriptWorkRef source;
} Ke3BA0Key;

typedef struct Ke3BA0Work {
    u8 pad0[0x10];
    float f10;
    float f14;
    float f18;
    void *src;
} Ke3BA0Work;

void pppKeThPath(ScriptWork *base, Ke3BA0Key *k, T6_PrEnt *ctx)
{
    Ke3BA0Work *w = SLOT_WORK(Ke3BA0Work, base, ctx, 0);

    if (base->frameTime == k->owner) {
        w->f10 = k->f8;
        w->f18 = k->f4;
        w->f14 = k->fC;
        w->src = (k->source.classIndex != SCRIPT_CLASS_NONE) ? scriptWorkRef(&k->source) : (void *)&g_KeLensDummy;
        if (w->src == &g_KeLensDummy) {
            w->src = 0;
        }
    }
    if (g_pppUpdatePaused == 0) {
        KeVu0CopyVecXYZ(w, &base->position.vector);
    }
}

void pppKeThPathCon(ScriptWork *base, T6_PrEnt *ctx) {
    WkwCw1C *w = SLOT_WORK(WkwCw1C, base, ctx, 0);

    w->w1C = 0;
    w->wC = 0;
}

void pppKeThPathLeaveRadiusCon(ScriptWork *base, T6_PrEnt *ctx)
{
    WkfCw1C *w = SLOT_WORK(WkfCw1C, base, ctx, 0);

    w->fC = 1.0f;
    w->w1C = 0;
}

void pppKeThResCon(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 3);
}

void pppKeThRes8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 8);
}

void pppKeThRes8x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 8);
}

void pppKeThRes8x128Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 128, 8);
}

void pppKeThRes16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 16);
}

void pppKeThRes16x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 16);
}

void pppKeThRes16x64Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 64, 16);
}

void pppKeThRes24Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 24);
}

void pppKeThRes24x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 24);
}

void pppKeThRes32Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 32);
}

void pppKeThRes32x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 32);
}

void pppKeThRes32x32Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 32, 32);
}

void pppKeThRes40Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 40);
}

void pppKeThRes40x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 40);
}

void pppKeThRes48Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 48);
}

void pppKeThRes48x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 48);
}

void pppKeThRes64Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 64);
}

void pppKeThRes64x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 64);
}

void pppKeThRes64x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 64);
}

void pppKeThRes128Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 128);
}

void pppKeThRes128x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 128);
}

void pppKeThRes128x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 128);
}

void pppKeThRes255Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 1, 255);
}

void pppKeThRes255x4Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 4, 255);
}

void pppKeThRes16x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 16);
}

void pppKeThRes16x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 16);
}

void pppKeThRes16x24Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 24, 16);
}

void pppKeThRes24x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 24);
}

void pppKeThRes24x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 24);
}

void pppKeThRes32x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 32);
}

void pppKeThRes32x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 32);
}

void pppKeThRes32x24Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 24, 32);
}

void pppKeThRes40x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 40);
}

void pppKeThRes40x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 40);
}

void pppKeThRes48x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 48);
}

void pppKeThRes48x16Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 16, 48);
}

void pppKeThRes64x8Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeThResHd_Init(SLOT_WORK(Pool, base, ctx, 0), 8, 64);
}

void KeThBPTail_Step(ScriptWork *frame, KeTh4138Ev *ev, T6_PrEnt *ctx)
{
    u8 *flag = SLOT_WORK(u8, frame, ctx, 1);
    KeThBP *o;

    if (frame->frameTime == ev->frameId) {
        if (ev->enable != 0) {
            *flag |= 2;
        } else {
            *flag &= ~2;
        }
    }
    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->tailPosition.classIndex == SCRIPT_CLASS_NONE) {
        return;
    }
    o = *SLOT_WORK(KeThBP *, frame, ctx, 0);
    if (*flag & 2) {
        while (o != 0) {
            if (o->flags & 0x800) {
                T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->tailPosition);
                ScriptWork *m;
                if (e != 0) {
                    m = pppCreatePObject(ppvMng, e);
                    if (m == 0) {
                        return;
                    }
                    m->user = frame;
                } else {
                    m = 0;
                }
                KeVu0CopyVecXYZ(SCRIPT_WORK_FIELD(m, &ev->tailPosition), o->v[o->tailIdx].pos);
            }
            o = o->next;
        }
    } else {
        while (o != 0) {
            if ((*(u64 *)&o->activeTail & 0x0840000000000000ULL) == 0x0800000000000000ULL) { /* DEBT(TYPE): 64-bit mask on activeTail..flags (bits 0x0840 of flags) */
                T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->tailPosition);
                ScriptWork *m;
                if (e != 0) {
                    m = pppCreatePObject(ppvMng, e);
                    if (m == 0) {
                        return;
                    }
                    m->user = frame;
                } else {
                    m = 0;
                }
                KeVu0CopyVecXYZ(SCRIPT_WORK_FIELD(m, &ev->tailPosition), o->v[o->tailIdx].pos);
            }
            o = o->next;
        }
    }
}

void KeThBPTail_Con(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u8, base, ctx, 1) = 0;
}

void KeThAttr_Step(ScriptWork *frame, T6AttributeDelta *delta, T6_PrEnt *ctx)
{
    T6AttributeValues *values;
    T6AttributeOutput *output;
    T6AttributeVectors *vectors;

    if (g_pppUpdatePaused != 0)
        return;
    output = SLOT_WORK(T6AttributeOutput, frame, ctx, 1);
    vectors = &output->vectors;
    values = &SLOT_WORK(T6AttributeWork, frame, ctx, 0)->delta;
    if (frame->frameTime == delta->id)
    {
        output->enabled = (u8) delta->enabled;
        values->channels[0] = (u16) (values->channels[0] + delta->channels[0]);
        values->channels[1] = (u16) (values->channels[1] + delta->channels[1]);
        values->values[2] = (float) (values->values[2] + delta->values[2]);
        values->channels[2] = (u16) (values->channels[2] + delta->channels[2]);
        values->values[0] = (float) (values->values[0] + delta->values[0]);
        /* DEBT(ORDER): this independent float update precedes channel 3. */
        values->values[1] = (float) (values->values[1] + delta->values[1]);
        values->channels[3] = (u16) (values->channels[3] + delta->channels[3]);
        values->channels[4] = (u16) (values->channels[4] + delta->channels[4]);
        values->channels[5] = (u16) (values->channels[5] + delta->channels[5]);
        values->values[3] = (float) (values->values[3] + delta->values[3]);
        values->channels[6] = (u16) (values->channels[6] + delta->channels[6]);
        values->channels[7] = (u16) (values->channels[7] + delta->channels[7]);
        values->channels[8] = (u16) (values->channels[8] + delta->channels[8]);
        values->channels[9] = (u16) (values->channels[9] + delta->channels[9]);
        values->channels[10] = (u16) (values->channels[10] + delta->channels[10]);
        values->channels[11] = (u16) (values->channels[11] + delta->channels[11]);
        values->channels[12] = (u16) (values->channels[12] + delta->channels[12]);
        values->channels[13] = (u16) (values->channels[13] + delta->channels[13]);
        values->channels[14] = (u16) (values->channels[14] + delta->channels[14]);
        values->channels[15] = (u16) (values->channels[15] + delta->channels[15]);
        if (frame->frameTime == 0)
            return;
    }

    output->channels[0] = (u16) (output->channels[0] + values->channels[0]);
    output->channels[1] = (u16) (output->channels[1] + values->channels[1]);
    output->value6C = (float) (output->value6C + values->values[2]);
    output->channels[2] = (u16) (output->channels[2] + values->channels[2]);
    output->channels[3] = (u16) (output->channels[3] + values->channels[3]);
    vectors->value0C = (float) (vectors->value0C + values->values[0]);
    output->channels[4] = (u16) (output->channels[4] + values->channels[4]);
    output->channels[5] = (u16) (output->channels[5] + values->channels[5]);
    vectors->value24 = (float) (vectors->value24 + values->values[1]);
    output->channels[6] = (u16) (output->channels[6] + values->channels[6]);
    vectors->value2C = (float) (vectors->value2C + values->values[3]);
    output->channels[7] = (u16) (output->channels[7] + values->channels[7]);
    output->channels[8] = (u16) (output->channels[8] + values->channels[8]);
    output->channels[9] = (u16) (output->channels[9] + values->channels[9]);
    output->channels[10] = (u16) (output->channels[10] + values->channels[10]);
    output->channels[11] = (u16) (output->channels[11] + values->channels[11]);
    output->channels[12] = (u16) (output->channels[12] + values->channels[12]);
    output->channels[13] = (u16) (output->channels[13] + values->channels[13]);
    output->channels[14] = (u16) (output->channels[14] + values->channels[14]);
    output->channels[15] = (u16) (output->channels[15] + values->channels[15]);
}

void KeThAttr_Con(ScriptWork *base, T6_PrEnt *ctx) {
    T6AttributeWork *w = SLOT_WORK(T6AttributeWork, base, ctx, 0);

    w->reset.valueBits[2] = 0;
    w->reset.valueBits[0] = 0;
    w->reset.valueBits[1] = 0;
    w->reset.valueBits[3] = 0;
    w->reset.channelGroups[0] = 0;
    w->reset.channelGroups[1] = 0;
    w->reset.channelGroups[2] = 0;
    w->reset.channelGroups[3] = 0;
}

void KeBornPtPaired_Step(ScriptWork *base, const ParticlePairedPointKey *ev, T6_PrEnt *ctx)
{
    u8 mat[0x40];
    Vec4 v;
    u16 *nextPoint;
    T6_LtPt *directionPoints;
    u32 randomOrder;
    void *transform;
    HeapMgr *res;
    T6_LtGrp *directionGroup;
    T6_LtGrp *positionGroup;
    T6_LtPt *positionPoints;
    s32 r;
    s32 idx;
    s32 count;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    r = KeVu0RndI();
    if (ev->burst.gate.randomMask == 0xFF) {
        return;
    }
    if ((r >> 8) & ev->burst.gate.randomMask) {
        return;
    }
    if (ev->position.classIndex == SCRIPT_CLASS_NONE || ev->direction.classIndex == SCRIPT_CLASS_NONE) {
        return;
    }
    res = g_PppCurrentHeapMgr;
    directionGroup = (T6_LtGrp *)(ev->directionGroup * sizeof(T6_LtGrp) + (uptr)res->grp); /* DEBT(CAST): preserve the EE add operand order for the direction group */
    nextPoint = SLOT_WORK(u16, base, ctx, 0);
    directionPoints = DISC_PTR(T6_LtPt, res->res[directionGroup->res].pts);
    positionGroup = &res->grp[ev->positionGroup];
    positionPoints = base->pts;
    if (positionGroup->n != directionGroup->n) {
        return;
    }
    if (positionPoints == 0) {
        positionPoints = DISC_PTR(T6_LtPt, res->res[positionGroup->res].pts);
    }
    transform = base->m10;
    randomOrder = ev->burst.randomOrder;
    v.w = 1.0f;
    sceVu0CopyMatrix(mat, transform);
    if (randomOrder != 0) {
        idx = r % positionGroup->n;
    } else {
        idx = *nextPoint;
    }
    count = ev->burst.count;
    for (; count > 0; count--) {
        T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
        u16 vertex = DISC_PTR(u16, positionGroup->idx)[idx];
        ScriptWork *m;
        Vec4 *direction;

        if (e == 0) {
            m = 0;
        } else {
            m = pppCreatePObject(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        {
            Vec4 *position = SCRIPT_WORK_FIELD(m, &ev->position);
            T6_LtPt *vp = &positionPoints[vertex];
            direction = SCRIPT_WORK_FIELD(m, &ev->direction);
            v.x = vp->x;
            v.y = vp->y;
            v.z = vp->z;
            sceVu0ApplyMatrix(position, transform, &v);
            vp = &directionPoints[vertex];
            v.x = vp->x;
            v.y = vp->y;
            v.z = vp->z;
        }
        sceVu0ApplyMatrix(&v, mat, &v);
        KeVu0SubVecXYZ(direction, &v, &base->position.vector);
        if (randomOrder != 0) {
            idx = KeVu0RndI() % positionGroup->n;
        } else {
            idx++;
            if (idx >= positionGroup->n) {
                idx = 0;
            }
        }
    }
    *nextPoint = idx;
}

void KeBornPtPaired_Con(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u16, base, ctx, 0) = 0;
}

static inline void spawnPointDirection(ScriptWork *base, const ParticleDirectionKey *ev, const T6_LtPt *point, ScriptWork **out)
{
    T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
    ScriptWork *m;
    char *dir;
    char *at;
    Vec4 v;

    if (e == 0) {
        *out = 0;
    } else {
        m = pppCreatePObject(ppvMng, e);
        *out = m;
        if (m == 0) {
            return;
        }
        m->user = base;
    }
    v.x = point->x;
    v.y = point->y;
    v.z = point->z;
    v.w = 1.0f;
    at = SCRIPT_WORK_FIELD(*out, &ev->position);
    dir = SCRIPT_WORK_FIELD(*out, &ev->direction);
    sceVu0ApplyMatrix(&v, base->m10, &v);
    KeVu0CopyVecXYZ(at, &v);
    sceVu0SubVector(&v, &v, &base->position.vector);
    sceVu0Normalize(&v, &v);
    sceVu0ScaleVector(&v, &v, ev->scale);
    KeVu0CopyVecXYZ(dir, &v);
}

void KeBornPtDir_Spawn(ScriptWork *base, const ParticlePointEvent *event, const T6_LtPt *point, ScriptWork **out)
{
    spawnPointDirection(base, &event->direction, point, out);
}

int KeBornPtDir_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx) {
    const ParticleDirectionKey *ev = &event->direction;
    if (g_pppUpdatePaused == 0) {
        if (ev->burst.gate.randomMask != 0xFF) {
            if (!((KeVu0RndI() >> 8) & ev->burst.gate.randomMask)) {
                if (ev->position.classIndex != SCRIPT_CLASS_NONE && ev->direction.classIndex != SCRIPT_CLASS_NONE) {
                    return KeBornPtBurst(base, event, KeBornPtDir_Spawn, SLOT_WORK(u16, base, ctx, 0),
                                    ev->groupIndex, ev->burst.randomOrder, ev->burst.count);
                }
            }
        }
    }
}

void KeBornPtDir_Con(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u16, base, ctx, 0) = 0;
}

void KeBornPtOri_Spawn(ScriptWork *base, const ParticlePointEvent *event, const T6_LtPt *point, ScriptWork **out)
{
    const ParticleOrientationKey *ev = &event->orientation;
    T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
    ScriptWork *m;
    char *dir;
    char *at;
    Vec4 v;

    if (e == 0) {
        *out = 0;
    } else {
        m = pppCreatePObject(ppvMng, e);
        *out = m;
        if (m == 0) {
            return;
        }
        m->user = base;
    }
    v.x = point->x;
    v.y = point->y;
    v.z = point->z;
    v.w = 1.0f;
    at = SCRIPT_WORK_FIELD(*out, &ev->position);
    dir = SCRIPT_WORK_FIELD(*out, &ev->orientation);
    sceVu0ApplyMatrix(&v, base->m10, &v);
    KeVu0CopyVecXYZ(at, &v);
    sceVu0SubVector(&v, &v, &base->position.vector);
    sceVu0Normalize(&v, &v);
    KeVu0CopyVecXYZ(dir, &v);
}

int KeBornPtOri_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx) {
    const ParticleOrientationKey *ev = &event->orientation;
    if (g_pppUpdatePaused == 0) {
        if (ev->burst.gate.randomMask != 0xFF) {
            if (!((KeVu0RndI() >> 8) & ev->burst.gate.randomMask)) {
                if (ev->position.classIndex != SCRIPT_CLASS_NONE && ev->orientation.classIndex != SCRIPT_CLASS_NONE) {
                    return KeBornPtBurst(base, event, KeBornPtOri_Spawn, SLOT_WORK(u16, base, ctx, 0),
                                    ev->groupIndex, ev->burst.randomOrder, ev->burst.count);
                }
            }
        }
    }
}

void KeBornPtOri_Con(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u16, base, ctx, 0) = 0;
}

void KeBornPtNrm_Spawn(ScriptWork *base, const ParticlePointEvent *event, const T6_LtPt *point, ScriptWork **out)
{
    const ParticleNormalKey *ev = &event->normal;
    T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
    ScriptWork *m;
    char *dir;
    char *at;
    char *norm;
    Vec4 v;

    if (e == 0) {
        *out = 0;
    } else {
        m = pppCreatePObject(ppvMng, e);
        *out = m;
        if (m == 0) {
            return;
        }
        m->user = base;
    }
    v.x = point->x;
    v.y = point->y;
    v.z = point->z;
    v.w = 1.0f;
    at = SCRIPT_WORK_FIELD(*out, &ev->position);
    dir = SCRIPT_WORK_FIELD(*out, &ev->direction);
    norm = SCRIPT_WORK_FIELD(*out, &ev->normal);
    sceVu0ApplyMatrix(&v, base->m10, &v);
    KeVu0CopyVecXYZ(at, &v);
    sceVu0SubVector(&v, &v, &base->position.vector);
    sceVu0Normalize(&v, &v);
    KeVu0CopyVecXYZ(norm, &v);
    sceVu0ScaleVector(&v, &v, ev->scale);
    KeVu0CopyVecXYZ(dir, &v);
}

void KeBornPtNrm_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx)
{
    const ParticleNormalKey *ev = &event->normal;
    Vec4 v;
    u16 *wk;
    u32 mode;
    HeapMgr *res;
    T6_LtGrp *ent;
    T6_LtPt *ptr;
    s32 r;
    s32 idx;
    s32 cnt;

    if (g_pppUpdatePaused == 0) {
        if (ev->burst.gate.randomMask != 0xFF) {
            if (!((KeVu0RndI() >> 8) & ev->burst.gate.randomMask)) {
                if (ev->position.classIndex == SCRIPT_CLASS_NONE || ev->direction.classIndex == SCRIPT_CLASS_NONE || ev->normal.classIndex == SCRIPT_CLASS_NONE) {
                    return;
                }
                if (KeBornPtBurst(base, event, KeBornPtNrm_Spawn, SLOT_WORK(u16, base, ctx, 0),
                                    ev->groupIndex, ev->burst.randomOrder, ev->burst.count) == 0) {
                    return;
                }
            }
        }
        if (g_pppUpdatePaused != 0) {
            return;
        }
        r = KeVu0RndI();
        if (ev->burst.gate.randomMask == 0xFF) {
            return;
        }
        if ((r >> 8) & ev->burst.gate.randomMask) {
            return;
        }
        if (ev->position.classIndex == SCRIPT_CLASS_NONE || ev->direction.classIndex == SCRIPT_CLASS_NONE || ev->normal.classIndex == SCRIPT_CLASS_NONE) {
            return;
        }
        res = g_PppCurrentHeapMgr;
        wk = SLOT_WORK(u16, base, ctx, 0);
        ent = &res->grp[ev->groupIndex];
        ptr = base->pts;
        if (ptr == 0) {
            ptr = DISC_PTR(T6_LtPt, res->res[ent->res].pts);
        }
        mode = ev->burst.randomOrder;
        if (mode != 0) {
            idx = r % ent->n;
        } else {
            idx = *wk;
        }
        cnt = ev->burst.count;
        for (; cnt > 0; cnt--) {
            T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
            ScriptWork *m;
            u16 vi;
            T6_LtPt *vp;
            void *at;
            void *dir;
            void *norm;

            if (e == 0) {
                m = 0;
            } else {
                m = pppCreatePObject(ppvMng, e);
                if (m == 0) {
                    return;
                }
                m->user = base;
            }
            vi = DISC_PTR(u16, ent->idx)[idx];
            at = SCRIPT_WORK_FIELD(m, &ev->position);
            dir = SCRIPT_WORK_FIELD(m, &ev->direction);
            norm = SCRIPT_WORK_FIELD(m, &ev->normal);
            vp = &ptr[vi];
            v.x = vp->x;
            v.y = vp->y;
            v.z = vp->z;
            v.w = 1.0f;
            sceVu0ApplyMatrix(&v, base->m10, &v);
            KeVu0CopyVecXYZ(at, &v);
            sceVu0SubVector(&v, &v, &base->position.vector);
            sceVu0Normalize(&v, &v);
            KeVu0CopyVecXYZ(norm, &v);
            sceVu0ScaleVector(&v, &v, ev->scale);
            KeVu0CopyVecXYZ(dir, &v);
            if (mode != 0) {
                idx = KeVu0RndI() % ent->n;
            } else {
                idx++;
                if (idx >= ent->n) {
                    idx = 0;
                }
            }
        }
        *wk = idx;
    }
}

void KeBornPtNrm_Con(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u16, base, ctx, 0) = 0;
}

void KeBornPtDirTimed_Spawn(ScriptWork *base, const ParticlePointEvent *event, const T6_LtPt *point, ScriptWork **out)
{
    spawnPointDirection(base, &event->direction, point, out);
}

void KeBornPtDirTimed_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx) {
    const ParticleDirectionKey *ev = &event->direction;
    ParticleTimedPoints *w;
    int cnt;

    if (g_pppUpdatePaused == 0) {
        cnt = ev->burst.gate.interval;
        if (cnt != 0) {
            w = SLOT_WORK(ParticleTimedPoints, base, ctx, 0);
            if (w->remaining != 0) {
                w->remaining--;
            } else {
                w->remaining = cnt;
                if (ev->position.classIndex != SCRIPT_CLASS_NONE && ev->direction.classIndex != SCRIPT_CLASS_NONE) {
                    if (KeBornPtBurst(base, event, KeBornPtDirTimed_Spawn, &w->nextPoint,
                                    ev->groupIndex, ev->burst.randomOrder, ev->burst.count)) {
                        w->remaining--;
                    }
                }
            }
        }
    }
}

void KeBornPtDirTimed_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleTimedPoints *w = SLOT_WORK(ParticleTimedPoints, base, ctx, 0);

    w->nextPoint = 0;
    w->remaining = 0;
}

#include "particle_angle.h"

int KeBornPtAtan2(const Vec4 *v, float *out)
{
    return particleDirectionAngle(v, out);
}

extern double D_005743F8;
extern double D_00574400;
double func_002EBF18(double a, double b);
int func_002EC2A0(double a);

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void KeBornPtOriTimed_Spawn(ScriptWork *base, const ParticlePointEvent *event, const T6_LtPt *point, ScriptWork **out)
{
    const ParticleOrientationKey *ev = &event->orientation;
    T6_PrCls *e = SCRIPT_WORK_CLASS(&ev->position);
    ScriptWork *m;
    int *rot;
    char *at;
    Vec4 v;
    float ang;
    float vx;
    float vy;

    if (e == 0) {
        *out = 0;
    } else {
        m = pppCreatePObject(ppvMng, e);
        *out = m;
        if (m == 0) {
            return;
        }
        m->user = base;
    }
    v.x = point->x;
    v.y = point->y;
    v.z = point->z;
    v.w = 1.0f;
    at = SCRIPT_WORK_FIELD(*out, &ev->position);
    KeVu0CopyVecXYZ(at, &v);
    vy = v.y;
    rot = SCRIPT_WORK_FIELD(*out, &ev->orientation);
    vx = v.x;
    v.y = vx;
    v.x = -vy;
    if (KeBornPtAtan2(&v, &ang) != 0) {
        double x = func_002ED038(ang * 32768.0f);
        double d;
        MIPS_LD_CONST(d, D_005743F8);
        rot[2] = func_002EC2A0(func_002EBF18(x, d));
    }
    v.x = KeVu0Sqrt(vy * vy + vx * vx);
    v.y = -v.z;
    if (KeBornPtAtan2(&v, &ang) != 0) {
        double x = func_002ED038(ang * 32768.0f);
        double d;
        MIPS_LD_CONST(d, D_00574400);
        rot[0] = func_002EC2A0(func_002EBF18(x, d));
    }
    rot[1] = 0;
}
