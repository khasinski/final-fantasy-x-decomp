/* tu_323 0x2ae5f0-0x2af1d0: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/op_sif_ext.h"

#include "opp_anim.h"

typedef struct {
    u16 op;
    u16 rg;
    u16 ba;
} OppCmdRgba;

typedef struct {
    u8 value;
    u8 pad;
} OppChannelOperand;

/* Bits 12..15 select operands in RGBA order. Unselected channels take no space. */
typedef struct {
    u16 op;
    OppChannelOperand channels[0];
} OppCmdMaskedColor;

typedef struct {
    u16 op;
    u8 dst;
    u8 src;
} OppCmdCopy;

typedef struct {
    u16 op;
    s16 threshold;
    u16 jump;
} OppCmdRandomJump;

typedef struct {
    u16 op;
    s16 channel;
    u8 target;
    s8 step;
} OppCmdColorStep;

typedef struct {
    u16 op;
    s16 first;
    s16 count;
} OppCmdFrameRange;

u8 *opp_anmm_scale(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    u16 v = p->arg;

    *(u16 *)((u8 *)w + g_OppAnimChannelOffsetTable[(o->flags & 0x7000) >> 12]) = v;
    return pc + sizeof(*p);
}

/* INLINE_ASM: Scale VU0 RNG into signed integer in $vf30.x and reseed R from $vf25.w.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions (vrnext/vitof0/qmtc2/vmul/vsub/vftoi0/qmfc2/vrinit).
 * Consumes: scale (int); produces: out (s64); clobbers: $3, $4, $5 (explicitly written by lui/ori). */
#define OPP_RANDOM_SCALED(out, scale) \
    __asm__ volatile( \
        "qmtc2.ni %1, $vf30\n\t" \
        "lui      $3, 0x4000\n\t" \
        "lui      $4, 0x4040\n\t" \
        "lui      $5, 0x3ff1\n\t" \
        "ori      $5, $5, 0x9120\n\t" \
        "vrnext.xyzw $vf31, R\n\t" \
        "vitof0.xyzw $vf30, $vf30\n\t" \
        "qmtc2.ni $3, $vf29\n\t" \
        "qmtc2.ni $4, $vf28\n\t" \
        "qmtc2.ni $5, $vf27\n\t" \
        "vmul.x   $vf31, $vf31, $vf29\n\t" \
        "vsubx.w  $vf25, $vf31, $vf27x\n\t" \
        "vsub.x   $vf31, $vf31, $vf28\n\t" \
        "vmul.x   $vf30, $vf31, $vf30\n\t" \
        "vftoi0.x $vf30, $vf30\n\t" \
        "qmfc2.ni %0, $vf30\n\t" \
        "vrinit   R, $vf25w" \
        : "=r"(out) \
        : "r"(scale) \
        : "$3", "$4", "$5")

static inline OppCmd16 *oppAddRandomScale(ScriptThread *o, OppCmd16 *p, AnimWork *w)
{
    register uptr idx __asm__("$9") = o->flags & 0x7000; /* DEBT(REG): idx in $9 holds the animation channel selector used to index the destination offsets. */
    register s16 *tbl __asm__("$10") = g_OppAnimChannelOffsetTable; /* DEBT(REG): tbl in $10 holds the animation channel-to-offset table base. */
    register s32 arg __asm__("$11") = p->arg; /* DEBT(REG): arg in $11 holds the animation command scalar passed to the random vector calculation. */
    s64 r;
    register s32 rv __asm__("$8"); /* DEBT(REG): rv in $8 holds the random vector result transferred into the integer assignment. */
    u16 *dst;

    __asm__("" : "+r"(arg)); /* DEBT(ORDER): Keep idx, tbl, arg live here before VU0_QMTC2_NI. */
    OPP_RANDOM_SCALED(r, arg);
    rv = r;
    __asm__(""); /* DEBT(ORDER): Keep idx, rv live here before the update of idx. */
    idx >>= 11;
    rv = (s16)rv;
    {
        s32 off;
        OppCmd16 *p6 = p;
        OppCmd16 *ret;
        idx += (uptr)tbl;
        off = *(s16 *)idx;
        ret = p6 + 1;
        dst = (u16 *)((u8 *)w + off);
        rv += *dst;
        *dst = rv;
        return ret;
    }
}

u8 *opp_anmm_scale_random(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    return (u8 *)oppAddRandomScale(o, p, w);
}

u8 *opp_anmm_rgba(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmdRgba *p = (OppCmdRgba *)pc;
    if (o->flags & 0x1000) {
        w->velocity.parts.colorStep.half[0] = p->rg;
        w->velocity.parts.colorStep.half[1] = p->ba;
    } else {
        w->position.parts.color.half[0] = p->rg;
        w->position.parts.color.half[1] = p->ba;
    }
    return pc + sizeof(*p);
}

u8 *opp_anmm_fin(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    w->finishMode = (s16)o->flags >> 12;
    if (w->finishMode == 2) {
        w->finishArgs[0] = w->position.parts.xyz[0];
        w->finishArgs[1] = w->position.parts.xyz[1];
        w->finishArgs[2] = w->position.parts.xyz[2];
    }
    return pc + sizeof(u16);
}

u8 *opp_anmm_rgba2(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmdMaskedColor *cmd = (OppCmdMaskedColor *)pc;
    OppChannelOperand *p;
    u8 *q = w->position.parts.color.channel;
    u16 mask = 0x1000;
    int i;

    p = cmd->channels;
    for (i = 0; i < 4; i++) {
        if ((s16)o->flags & mask) {
            q[i] = p->value;
            p++;
        }
        mask <<= 1;
    }
    return (u8 *)p;
}

u8 *opp_anmm_sloop(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd8 *p = (OppCmd8 *)pc;
    w->loopCount = p->arg;
    return pc + sizeof(*p);
}

u8 *opp_anmm_jloop(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    if (--w->loopCount != 0) {
        return pc + p->arg;
    }
    return pc + sizeof(*p);
}

OppCmd16 *opp_anmm_scale_random_unused(ScriptThread *o, OpusPool *b, OppCmd16 *p, AnimWork *w)
{
    return oppAddRandomScale(o, p, w);
}

u8 *opp_anmm_branch_random(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmdRandomJump *p = (OppCmdRandomJump *)pc;
    register s32 n256 __asm__("$7") = 0x100; /* DEBT(REG): n256 in $7 holds the 256-valued bound for the randomized command. */
    register s64 r __asm__("$6"); /* DEBT(REG): r in $6 holds the random vector result transferred into the integer assignment. */
    register s32 lim __asm__("$8"); /* DEBT(REG): lim in $8 holds the animation command scalar passed to the random vector calculation. */
    s32 rv;
    register int off __asm__("$2"); /* DEBT(REG): off in $2 holds the animation channel selector used to index the destination offsets. */

    OPP_RANDOM_SCALED(r, n256);
    rv = r;
    lim = p->threshold;
    off = sizeof(*p);
    if ((s16)rv < lim) {
        off = p->jump;
    }
    return pc + off;
}

u8 *opp_anmm_rgba3(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmdColorStep *p = (OppCmdColorStep *)pc;
    s16 off = p->channel;
    u8 target = p->target;
    s8 step = p->step;
    u8 *curp;
    int diff;

    *(off + w->velocity.parts.colorStep.delta) = step;
    if (step == 0) {
        step = 1;
    }
    curp = &w->position.parts.color.channel[off];
    if (step < 0) {
        step = -step;
    }
    diff = target - *curp;
    if (diff < 0) {
        diff = -diff;
    }
    o->yieldTicks = diff / (u8)step;
    return pc + sizeof(*p);
}

u8 *opp_anmm_gw_lf(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmdCopy *p = (OppCmdCopy *)pc;
    *(float *)((u8 *)w + p->dst) = *(float *)((u8 *)opusSlotAt(r, w->subIndex) + p->src);
    return pc + sizeof(*p);
}

u8 *opp_anmm_gw_bscale(ScriptThread *o, OpusPool *arg1, u8 *pc, AnimWork *w)
{
    OppCmdCopy *p = (OppCmdCopy *)pc;
    float *dst;
    float scale;
    u8 off = p->dst;

    MsGetChrScale(o->sub->characterId, o->mC0[0]);
    scale = o->mC0[0][1];
    if (scale < 0.0f) {
        scale = -scale;
    }
    dst = (float *)((u8 *)w + off);
    *dst *= scale;
    return pc + sizeof(*p);
}

u8 *opp_anmm_seq(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmdFrameRange *p = (OppCmdFrameRange *)pc;
    register OppCmdFrameRange *t0 __asm__("$8") = p; /* DEBT(REG): t0 in $8 holds the original command pointer retained for reading operands and returning the next command. */
    register int cnt __asm__("$6"); /* DEBT(REG): cnt in $6 holds the range used to choose the random index offset. */
    register int base __asm__("$9"); /* DEBT(REG): base in $9 holds the first allowed index from the command. */
    sptr r2;
    u32 r3;
    ShapeAnimation *animation;

    cnt = t0->count;
    __asm__("" : "+r"(t0), "+r"(w)); /* DEBT(ORDER): Keep t0, cnt live here before the update of base. */
    base = t0->first;
    animation = w->animation;
    if (cnt == -1) {
        r2 = (u16)animation->frameCount;
        r2 -= base;
        r2 <<= 16;
        cnt = (s32)r2 >> 16;
    }
    if (cnt != 0) {
        register s32 res __asm__("$10"); /* DEBT(REG): res in $10 holds the randomized integer index offset returned by the VU. */
        __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(cnt));
        r3 = 0x3F800000;
        __asm__ volatile(
            "lui      $5, 0x3ff1\n"
            "ori      $5, $5, 0x9120\n"
            "vrnext.xyzw $vf31, R\n"
            "vitof0.x $vf30, $vf30\n"
            "qmtc2.ni %1, $vf29\n"
            "qmtc2.ni $5, $vf27\n"
            "vsub.x   $vf31, $vf31, $vf29\n"
            "vsubx.w  $vf25, $vf31, $vf27x\n"
            "vmul.x   $vf30, $vf31, $vf30\n"
            "vftoi0.x $vf30, $vf30\n"
            "qmfc2.ni %0, $vf30\n"
            "vrinit   R, $vf25w"
            : "=r"(res)
            : "r"(r3)
            : "$5");
        cnt = res;
        __asm__("" :  : "r"(cnt)); /* DEBT(ORDER): Keep cnt live here before the update of cnt. */
        cnt = (s16)cnt;
    }
    r2 = 1;
    r3 = base + cnt;
    w->control.state.frameDelay = r2;
    r2 = (sptr)(t0 + 1);
    __asm__("" :  : "r"(r2)); /* DEBT(ORDER): Keep w, r2 live here before the store to w->control.state.frame. */
    w->control.state.frame = r3;
    return (u8 *)r2;
}

u8 *opp_anmm_fin_en_bone5(ScriptThread *arg0, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    float parent_f;
    s16 *tbl;
    s16 count;
    s32 parent;
    s16 idx;
    ScriptSub *sub;

    tbl = (s16 *)(pc + p->arg);
    count = *tbl;
    sub = &r->slots.subs[w->subIndex];
    idx = op_irandom_p(count);
    if (idx >= count) {
        idx = count - 1;
    }
    count = tbl[idx + 1];
    parent = (s16)Ch_ElemGetParent(owu_chr_hd[sub->characterId], count);
    parent_f = (float)((parent <= -1) ? 0 : parent);
    w->finishArgs[0] = (float)count;
    w->finishArgs[1] = parent_f;
    op_random_seed();
    w->finishArgs[2] = op_random_p(1.0f);
    w->finishMode = 4;
    return pc + sizeof(*p);
}

u8 *opp_anmm_fin_en_bone3x(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    w->finishArgs[0] = p->arg;
    w->finishMode = 5;
    return pc + sizeof(*p);
}

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

u8 *opp_anmm_scale_cscale(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmdScaleRange *p = (OppCmdScaleRange *)pc;
    ScriptSub *sub = &r->slots.subs[w->subIndex];
    int mode = o->flags & 0xE00;
    s16 *dst = (s16 *)((u8 *)w + g_OppAnimChannelOffsetTable[(o->flags & 0x7000) >> 12]);
    s16 v = *dst;
    float f = v;

    switch (mode) {
    case 0:
        f *= opus_cscale_get(sub->characterId, o->inBattle);
        break;
    case 0x400:
        f *= opus_cwidth_scale_get(sub->characterId, o->inBattle);
        break;
    case 0x800:
        MsGetChrScale(sub->characterId, o->mC0[0]);
        f *= o->mC0[0][1];
        if (f < 0.0f) {
            f = -f;
        }
        break;
    }
    v = f;
    if (v < p->minimum) {
        v = p->minimum;
    }
    if (p->maximum < v) {
        v = p->maximum;
    }
    *dst = v;
    return pc + sizeof(*p);
}

u8 *opp_anmm_sword_attribute(ScriptThread *o, OpusPool *r, u8 *p, AnimWork *w)
{
    int i = opus_get_weapon_index_by_chrid(opusSlotAt(r, w->subIndex)->characterId);
    int v;

    if (!(o->flags & 0x1000)) {
        v = g_OpusHandlePool.weaponLevel[i] + 1;
        if (v >= 0x7F) {
            v = 0x7F;
        }
    } else {
        v = g_OpusHandlePool.weaponLevel[i] - 1;
        if (v <= 0) {
            v = 0;
        }
    }
    g_OpusHandlePool.weaponLevel[i] = v;
    return p + 2;
}

float opus_cwidth_scale_get(int id, int v);

u8 *opp_anmm_gw_wscale(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmd8 *p = (OppCmd8 *)pc;
    u8 ofs = p->arg;

    *(float *)((u8 *)w + ofs) *= opus_cwidth_scale_get(opusSlotAt(r, w->subIndex)->characterId, o->inBattle);
    return pc + sizeof(*p);
}

/* The sprite writers share the payload. Only the standalone path supplies the DMA tag. */
typedef union {
    u32 bits[4];
    float f[4];
} OppStq;

typedef struct {
    s32 x, y;
    u32 z, f;
} OppXyzf;

typedef struct {
    /* 0x00 */ union { Qword tag; OpChain10 chain; } dma;
    /* 0x10 */ Qword setupTag;
    /* 0x20 */ GsAdPacket test;
    /* 0x30 */ GsAdPacket texa;
    /* 0x40 */ GsAdPacket clamp;
    /* 0x50 */ GsAdPacket tex0;
    /* 0x60 */ Qword alpha;
    /* 0x70 */ Qword spriteTag;
    /* 0x80 */ OppStq st0;
    /* 0x90 */ Qword rgbaq;
    /* 0xA0 */ OppXyzf xyz0;
    /* 0xB0 */ OppStq st1;
    /* 0xC0 */ OppXyzf xyz1;
    /* 0xD0 */ Qword restore;
} OppSpritePacket;

void op_packet_add_ot_after_ppp(OpChain10 *, int, int, int);

#define OPP_SEQ() __asm__("") /* DEBT(ORDER): Separate GS packet stores from adjacent field calculations. */
#define OPP_KEEP(x) __asm__ volatile("" : "+r"(x)) /* DEBT(ORDER): Materialize the operand before subsequent packet fields are computed. */

void opp_blur(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t;
    GsEnvPacket *g = &g_GsEnvInitPacket;
    OppSpritePacket *p;
    u64 fl;
    u64 v0;
    register u64 v1 __asm__("$3"); /* DEBT(REG): Keep v1 in $3 for the store to p->setupTag.ul64[1]. */
    register u64 a0 __asm__("$4"); /* DEBT(REG): Keep a0 in $4 for the store to p->clamp.data. */
    register u64 a1 __asm__("$5"); /* DEBT(REG): Keep a1 in $5 for the store to p->clamp.reg. */
    u64 a2;
    s32 a3;
    register u64 t0 __asm__("$8"); /* DEBT(REG): Keep t0 in $8 for the store to p->test.reg. */
    register u64 t1 __asm__("$9"); /* DEBT(REG): Keep t1 in $9 for the store to p->texa.reg. */
    u32 t2;
    s32 k13;
    u32 w0;
    u32 k42;
    u32 t3;
    float f0;
    float f1;
    float f2;

    v0 = g->frame.ad.data & 0x1FF;
    OPP_KEEP(v0); /* DEBT(ORDER): Materialize v0 before computing p. */
    p = (OppSpritePacket *)b->packetCursor;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of extracting the GS mode field. */
    fl = v0 & 0xFFFF;
    t = o->sub;
    if (fl == 0) {
        fl = 0xD00;
    } else {
        fl = 0;
    }
    v0 = 0x5000000000000001ULL;
    v1 = 0xEEEEEEEEEEULL;
    p->setupTag.ul64[0] = v0;
    a0 = 5;
    a1 = 8;
    a2 = 0x3000D;
    t0 = 0x47;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x18. */
    p->setupTag.ul64[1] = v1;
    p->clamp.data = a0;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing k13. */
    k13 = 0xD;
    p->clamp.reg = a1;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing a3. */
    a3 = *(s32 *)&t->params[0].xyz[1];
    VU0_FTOI0_INPLACE(a3);
    p->test.data = a2;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing a3. */
    a3 = a3 * k13;
    p->test.reg = t0;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing t1. */
    t1 = 0x3B;
    f0 = 1.0f;
    v1 = 0x264120000ULL;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing v0. */
    v0 = t->data.draw.color.channel[3];
    v1 = fl | v1;
    p->texa.reg = t1;
    k42 = 0x42;
    OPP_KEEP(k42); /* DEBT(ORDER): Materialize k42 before writing packet offset 0x30. */
    p->texa.data = v0;
    t3 = 0x8000;
    f1 = 0.8125f;
    {
        register s32 w __asm__("$6"); /* DEBT(REG): w in $6 holds the scalar bits transferred into the packet's VU calculation. */
        s32 x;
        s32 y;
        s32 xr;
        s32 yb;
        u32 c;
        u_long128 q;
        u_long128 e;

        w = *(s32 *)&t->params[0].xyz[0];
        VU0_FTOI0_INPLACE(w);
        {
        u8 alphaLow = t->data.draw.mode.alpha.low;
        w0 = alphaLow;
    }
        a1 = 6;
        f2 = 16.0f;
        w <<= 4;
        p->alpha.ui32[0] = w0;
        t2 = 0xF;
        t0 = 0x602B400000008001ULL;
        t1 = 0xE42412;
        w0 = t->data.draw.mode.alpha.high;
        p->st1.f[1] = f1;
        p->st1.f[2] = f0;
        p->st0.f[2] = f0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xB0. */
        p->st1.f[0] = f0;
        p->st0.bits[0] = 0;
        p->st0.bits[1] = 0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x64. */
        p->alpha.ui32[1] = w0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing f0. */
        {
            float px = t->pos[0];
            float py = t->pos[1];
            px = px * f2;
            p->tex0.data = v1;
            py = py * f2;
            p->alpha.ui32[2] = k42;
            p->tex0.reg = a1;
            x = (s32)px;
            p->spriteTag.ul64[0] = t0;
            y = (s32)py;
            p->spriteTag.ul64[1] = t1;
        }
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xC8. */
        p->xyz1.z = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing x. */
        x += t3;
        p->xyz0.z = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
        y += t3;
        xr = x + w;
        yb = y + a3;
        x -= w;
        y -= a3;
        p->xyz0.x = x;
        p->xyz0.y = y;
        p->xyz1.x = xr;
        p->xyz1.y = yb;
        p->xyz0.f = 0;
        p->xyz1.f = 0;
        c = t->data.draw.color.word;
        __asm__ volatile("pextlb   %0, $0, %1\n"
                         "pextlh   %0, $0, %0"
                         : "=r"(q)
                         : "r"(c));
        p->rgbaq.ul128 = q;
        e = g->test.quad;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing pa. */
        {
            OpChain10 *pa = &p->dma.chain;
            int n;
            int z;
            OPP_KEEP(pa); /* DEBT(ORDER): Materialize pa before computing n. */
            n = sizeof(*p) / sizeof(Qword);
            OPP_KEEP(n); /* DEBT(ORDER): Materialize n before computing z. */
            z = 0;
            OPP_KEEP(z); /* DEBT(ORDER): Materialize z before writing packet offset 0xD0. */
            p->restore.ul128 = e;
            op_packet_add_ot_after_ppp(pa, n, z, 0);
        }
    }
    p++;
    b->packetCursor = (u8 *)p;
}


void *op_spr_alloc(int n);
int func_002DA610(int a, int b);
void op_spr_free(int n);

void opus_blur_path3(ScriptSub *a)
{
    ScriptSub *t = a;
    OppSpritePacket *p = (OppSpritePacket *)op_spr_alloc(sizeof(OppSpritePacket));
    GsEnvPacket *g;
    u64 fl;
    u64 v0;
    register u64 v1 __asm__("$3"); /* DEBT(REG): Keep v1 in $3 for the store to p->setupTag.ul64[1]. */
    register u64 a0 __asm__("$4"); /* DEBT(REG): Keep a0 in $4 for the store to p->clamp.data. */
    register u64 a1 __asm__("$5"); /* DEBT(REG): Keep a1 in $5 for the store to p->clamp.reg. */
    u64 a2;
    s32 a3;
    register u64 t0 __asm__("$8"); /* DEBT(REG): Keep t0 in $8 for the store to p->test.reg. */
    register u64 t1 __asm__("$9"); /* DEBT(REG): Keep t1 in $9 for the store to p->texa.reg. */
    u32 t2;
    s32 k13;
    u32 w0;
    u32 k42;
    u32 t3;
    float f0;
    float f1;
    register float f2 __asm__("$f2"); /* DEBT(REG): f2 in $f2 holds the floating-point intermediate used to derive the packet field. */

    __asm__("lui %0, %%hi(g_GsEnvInitPacket)" : "=r"(v1)); /* DEBT(FAKE) */
    __asm__("addiu %0, %1, %%lo(g_GsEnvInitPacket)" : "=r"(g) : "r"(v1));
    v0 = g->frame.ad.data & 0x1FF;
    OPP_KEEP(v0); /* DEBT(ORDER): Materialize v0 before extracting the GS mode field. */
    fl = v0 & 0xFFFF;
    if (fl != 0) {
        fl = 0;
    } else {
        fl = 0xD00;
    }
    v0 = 0x5000000000000001ULL;
    v1 = 0xEEEEEEEEEEULL;
    p->setupTag.ul64[0] = v0;
    a0 = 5;
    a1 = 8;
    a2 = 0x3000D;
    t0 = 0x47;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x18. */
    p->setupTag.ul64[1] = v1;
    p->clamp.data = a0;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing k13. */
    k13 = 0xD;
    p->clamp.reg = a1;
    a3 = *(s32 *)&t->params[0].xyz[1];
    VU0_FTOI0_INPLACE(a3);
    p->test.data = a2;
    a3 = a3 * k13;
    p->test.reg = t0;
    t1 = 0x3B;
    f0 = 1.0f;
    v1 = 0x264120000ULL;
    v0 = t->data.draw.color.channel[3];
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing v1. */
    v1 = fl | v1;
    p->texa.reg = t1;
    k42 = 0x42;
    OPP_KEEP(k42); /* DEBT(ORDER): Materialize k42 before writing packet offset 0x30. */
    p->texa.data = v0;
    t3 = 0x8000;
    f1 = 0.8125f;
    a1 = 6;
    {
        u8 alphaLow = t->data.draw.mode.alpha.low;
        w0 = alphaLow;
    }
    {
        register s32 w __asm__("$6"); /* DEBT(REG): w in $6 holds the scalar bits transferred into the packet's VU calculation. */
        s32 x;
        s32 y;
        s32 xr;
        s32 yb;
        u32 c;
        u_long128 q;
        u_long128 e;

        w = *(s32 *)&t->params[0].xyz[0];
        VU0_FTOI0_INPLACE(w);
        f2 = 16.0f;
        w <<= 4;
        p->alpha.ui32[0] = w0;
        t2 = 0xF;
        t0 = 0x602B400000008001ULL;
        t1 = 0xE42412;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing w0. */
        w0 = t->data.draw.mode.alpha.high;
        p->st1.f[1] = f1;
        p->st1.f[2] = f0;
        p->st0.f[2] = f0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xB0. */
        p->st1.f[0] = f0;
        p->st0.bits[0] = 0;
        p->st0.bits[1] = 0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x64. */
        p->alpha.ui32[1] = w0;
        {
            float px = t->pos[0];
            float py = t->pos[1];
            OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing px. */
            px = px * f2;
            p->tex0.data = v1;
            py = py * f2;
            p->alpha.ui32[2] = k42;
            p->tex0.reg = a1;
            x = (s32)px;
            p->spriteTag.ul64[0] = t0;
            OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
            y = (s32)py;
            p->spriteTag.ul64[1] = t1;
        }
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xC8. */
        p->xyz1.z = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing x. */
        x += t3;
        p->xyz0.z = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
        y += t3;
        xr = x + w;
        yb = y + a3;
        x -= w;
        y -= a3;
        p->xyz0.x = x;
        p->xyz0.y = y;
        p->xyz1.x = xr;
        p->xyz1.y = yb;
        p->xyz0.f = 0;
        p->xyz1.f = 0;
        c = t->data.draw.color.word;
        __asm__ volatile("pextlb   %0, $0, %1\n"
                         "pextlh   %0, $0, %0"
                         : "=r"(q)
                         : "r"(c));
        p->rgbaq.ul128 = q;
        e = g->test.quad;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing p. */
        p->dma.tag.ul64[0] = 0x7000000D;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing z. */
        {
            int z = 0;
            OPP_KEEP(z); /* DEBT(ORDER): Materialize z before writing packet offset 0xD0. */
            p->restore.ul128 = e;
            func_002DA610(z, 0);
        }
    }
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(p));
    func_002DA610(0, 0);
    op_spr_free(sizeof(*p));
}
