/* tu_323 0x2ae5f0-0x2af1d0: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "op_vu0.h"
#include "opp_vu0.h"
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

/* Adds a random number between -arg and arg to the 16-bit field that the channel in the flags selects. */
static inline OppCmd16 *oppAddRandomScale(ScriptThread *o, OppCmd16 *p, AnimWork *w)
{
    register u32 channel __asm__("$9") = o->flags & 0x7000; /* DEBT(REG): the original leaves $2 free around the random block. */
    register s16 *table __asm__("$10") = g_OppAnimChannelOffsetTable; /* DEBT(REG): as channel */
    register s32 range __asm__("$11") = p->arg; /* DEBT(REG): as channel, and not in the register of the result */
    register s32 value __asm__("$8"); /* DEBT(REG): as channel */
    s64 random;
    u16 *dst;

    __asm__("" : "+r"(range)); /* DEBT(ORDER): Load the range before the low half of the table address. */
    OPP_RANDOM_SCALED(random, range);
    value = random;
    __asm__(""); /* DEBT(ORDER): Narrow the random number before the table lookup. */
    value = (s16)value;
    dst = (u16 *)((u8 *)w + table[channel >> 12]);
    value += *dst;
    *dst = value;
    return p + 1;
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
    int count = p->count;
    int first = p->first;
    ShapeAnimation *animation = w->animation;

    if (count == -1) {
        count = (s16)(animation->frameCount - first);
    }
    if (count != 0) {
        s32 random;

        OP_RAND_INT_POSITIVE(random, count);
        count = (s16)random;
    }
    w->control.state.frame = first + count;
    w->control.state.frameDelay = 1;
    return (u8 *)(p + 1);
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
typedef struct {
    s32 x, y;
    u32 z, f;
} OppXyzf;

typedef struct {
    /* 0x00 */ union { u64 tag; OpChain10 chain; } dma;
    /* 0x10 */ struct { u64 ul64[2]; } setupTag;
    /* 0x20 */ GsAdPacket test;
    /* 0x30 */ GsAdPacket texa;
    /* 0x40 */ GsAdPacket clamp;
    /* 0x50 */ GsAdPacket tex0;
    /* 0x60 */ struct { u32 abcd, fix, reg, pad; } alpha;
    /* 0x70 */ struct { u64 ul64[2]; } spriteTag;
    /* 0x80 */ struct { float s, t, q, pad; } st0;
    /* 0x90 */ struct { u_long128 ul128; } rgbaq;
    /* 0xA0 */ OppXyzf xyz0;
    /* 0xB0 */ struct { float s, t, q, pad; } st1;
    /* 0xC0 */ OppXyzf xyz1;
    /* 0xD0 */ struct { u_long128 ul128; } restore;
} OppSpritePacket;

void op_packet_add_ot_after_ppp(OpChain10 *, int, int, int);

void opp_blur(ScriptThread *o, OpusPool *b)
{
    OppSpritePacket *p = (OppSpritePacket *)b->packetCursor;
    GsEnvPacket *g = &g_GsEnvInitPacket;
    u16 fba = g->frame.ad.data & 0x1FF;
    int x, y, w, h;
    int xr, yb;
    u32 rgba;
    ScriptSub *t;

    t = o->sub;
    if (fba == 0) {
        fba = 0xD00;
    } else {
        fba = 0;
    }
    p->setupTag.ul64[0] = 0x5000000000000001ULL;
    p->setupTag.ul64[1] = 0xEEEEEEEEEEULL;
    p->clamp.data = 5;
    p->clamp.reg = 8;
    p->test.data = 0x3000D;
    p->test.reg = 0x47;
    p->texa.data = t->data.draw.color.channel[3];
    p->texa.reg = 0x3B;
    p->alpha.abcd = t->data.draw.mode.alpha.low;
    p->alpha.fix = t->data.draw.mode.alpha.high;
    p->alpha.reg = 0x42;
    p->st0.s = 0.0f;
    p->st0.t = 0.0f;
    p->st0.q = 1.0f;
    p->st1.s = 1.0f;
    p->st1.t = 0.8125f;
    p->st1.q = 1.0f;
    p->tex0.data = 0x264120000ULL | fba;
    p->tex0.reg = 6;
    p->spriteTag.ul64[0] = 0x602B400000008001ULL;
    p->spriteTag.ul64[1] = 0xE42412;
    x = (int)(t->pos[0] * 16.0f) + 0x8000;
    y = (int)(t->pos[1] * 16.0f) + 0x8000;
    OPP_LOAD_FTOI0(w, t, params[0].xyz[0]);
    w <<= 4;
    OPP_LOAD_FTOI0(h, t, params[0].xyz[1]);
    h *= 13;
    p->xyz0.z = 0xF;
    p->xyz1.z = 0xF;
    xr = x + w;
    yb = y + h;
    x -= w;
    y -= h;
    p->xyz0.x = x;
    p->xyz0.y = y;
    p->xyz1.x = xr;
    p->xyz1.y = yb;
    p->xyz0.f = 0;
    p->xyz1.f = 0;
    rgba = t->data.draw.color.word;
    /* the base is derived from the field, so that the offset is also right with 64-bit pointers */
    MMI_EXPAND_U8X4_SQ((u8 *)&p->rgbaq - 0x90, 0x90, rgba);
    p->restore.ul128 = g->test.quad;
    op_packet_add_ot_after_ppp(&p->dma.chain, sizeof(*p) / sizeof(Qword), 0, 0);
    p++;
    b->packetCursor = (u8 *)p;
}

void *op_spr_alloc(int n);
int sceGsSyncPath(int a, int b);
void op_spr_free(int n);

void opus_blur_path3(ScriptSub *t)
{
    OppSpritePacket *p = (OppSpritePacket *)op_spr_alloc(sizeof(OppSpritePacket));
    GsEnvPacket *g = &g_GsEnvInitPacket;
    u16 fba = g->frame.ad.data & 0x1FF;
    int x, y, w, h;
    int xr, yb;
    u32 rgba;

    if (fba != 0) {
        fba = 0;
    } else {
        fba = 0xD00;
    }
    p->setupTag.ul64[0] = 0x5000000000000001ULL;
    p->setupTag.ul64[1] = 0xEEEEEEEEEEULL;
    p->clamp.data = 5;
    p->clamp.reg = 8;
    p->test.data = 0x3000D;
    p->test.reg = 0x47;
    p->texa.data = t->data.draw.color.channel[3];
    p->texa.reg = 0x3B;
    p->alpha.abcd = t->data.draw.mode.alpha.low;
    p->alpha.fix = t->data.draw.mode.alpha.high;
    p->alpha.reg = 0x42;
    p->st0.s = 0.0f;
    p->st0.t = 0.0f;
    p->st0.q = 1.0f;
    p->st1.s = 1.0f;
    p->st1.t = 0.8125f;
    p->st1.q = 1.0f;
    p->tex0.data = 0x264120000ULL | fba;
    p->tex0.reg = 6;
    p->spriteTag.ul64[0] = 0x602B400000008001ULL;
    p->spriteTag.ul64[1] = 0xE42412;
    x = (int)(t->pos[0] * 16.0f) + 0x8000;
    y = (int)(t->pos[1] * 16.0f) + 0x8000;
    OPP_LOAD_FTOI0(w, t, params[0].xyz[0]);
    w <<= 4;
    OPP_LOAD_FTOI0(h, t, params[0].xyz[1]);
    h *= 13;
    p->xyz0.z = 0xF;
    p->xyz1.z = 0xF;
    xr = x + w;
    yb = y + h;
    x -= w;
    y -= h;
    p->xyz0.x = x;
    p->xyz0.y = y;
    p->xyz1.x = xr;
    p->xyz1.y = yb;
    p->xyz0.f = 0;
    p->xyz1.f = 0;
    rgba = t->data.draw.color.word;
    /* the base is derived from the field, so that the offset is also right with 64-bit pointers */
    MMI_EXPAND_U8X4_SQ((u8 *)&p->rgbaq - 0x90, 0x90, rgba);
    p->restore.ul128 = g->test.quad;
    p->dma.tag = 0x7000000D;
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(p));
    sceGsSyncPath(0, 0);
    op_spr_free(sizeof(*p));
}
