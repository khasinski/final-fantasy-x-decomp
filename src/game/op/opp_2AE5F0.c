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

/* The 16-bit field that the channel in bits 12 to 14 of the flags selects */
static inline s16 *oppAnimField(const ScriptThread *th, AnimWork *work)
{
    return (s16 *)((u8 *)work + g_OppAnimChannelOffsetTable[(th->flags & 0x7000) >> 12]);
}

u8 *opp_anmm_scale(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *scale = (OppCmd16 *)command;
    u16 value = scale->arg;

    *oppAnimField(th, work) = value;
    return command + sizeof(*scale);
}

static inline s32 oppRandomScaled(s32 scale)
{
    s32 random;

    OPP_RANDOM_SCALED(random, scale);
    return random;
}

/* Adds a random number between -arg and arg to the 16-bit field that the channel in the flags selects. */
static inline OppCmd16 *oppAddRandomScale(ScriptThread *th, OppCmd16 *command, AnimWork *work)
{
    s16 *dst = oppAnimField(th, work);
    s16 value = oppRandomScaled(command->arg);

    value += *dst;
    *dst = value;
    return command + 1;
}

u8 *opp_anmm_scale_random(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *p = (OppCmd16 *)command;
    return (u8 *)oppAddRandomScale(th, p, work);
}

u8 *opp_anmm_rgba(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdRgba *color = (OppCmdRgba *)command;
    if (th->flags & 0x1000) {
        work->velocity.parts.colorStep.half[0] = color->rg;
        work->velocity.parts.colorStep.half[1] = color->ba;
    } else {
        work->position.parts.color.half[0] = color->rg;
        work->position.parts.color.half[1] = color->ba;
    }
    return command + sizeof(*color);
}

u8 *opp_anmm_fin(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    work->finishMode = (s16)th->flags >> 12;
    if (work->finishMode == 2) {
        work->finishArgs[0] = work->position.parts.xyz[0];
        work->finishArgs[1] = work->position.parts.xyz[1];
        work->finishArgs[2] = work->position.parts.xyz[2];
    }
    return command + sizeof(u16);
}

u8 *opp_anmm_rgba2(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdMaskedColor *masked = (OppCmdMaskedColor *)command;
    OppChannelOperand *operand;
    u8 *channels = work->position.parts.color.channel;
    u16 mask = 0x1000;
    int i;

    operand = masked->channels;
    for (i = 0; i < 4; i++) {
        if ((s16)th->flags & mask) {
            channels[i] = operand->value;
            operand++;
        }
        mask <<= 1;
    }
    return (u8 *)operand;
}

u8 *opp_anmm_sloop(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd8 *loop = (OppCmd8 *)command;
    work->loopCount = loop->arg;
    return command + sizeof(*loop);
}

u8 *opp_anmm_jloop(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *jump = (OppCmd16 *)command;
    if (--work->loopCount != 0) {
        return command + jump->arg;
    }
    return command + sizeof(*jump);
}

OppCmd16 *opp_anmm_scale_random_unused(ScriptThread *th, OpusPool *pool, OppCmd16 *command, AnimWork *work)
{
    return oppAddRandomScale(th, command, work);
}

u8 *opp_anmm_branch_random(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdRandomJump *branch = (OppCmdRandomJump *)command;
    int offset = sizeof(*branch);

    if ((s16)oppRandomScaled(0x100) < branch->threshold) {
        offset = branch->jump;
    }
    return command + offset;
}

u8 *opp_anmm_rgba3(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdColorStep *fade = (OppCmdColorStep *)command;
    s16 index = fade->channel;
    u8 target = fade->target;
    s8 step = fade->step;
    u8 *channel;
    int distance;

    *(index + work->velocity.parts.colorStep.delta) = step;
    if (step == 0) {
        step = 1;
    }
    channel = &work->position.parts.color.channel[index];
    if (step < 0) {
        step = -step;
    }
    distance = target - *channel;
    if (distance < 0) {
        distance = -distance;
    }
    th->yieldTicks = distance / (u8)step;
    return command + sizeof(*fade);
}

u8 *opp_anmm_gw_lf(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdCopy *copy = (OppCmdCopy *)command;
    *(float *)((u8 *)work + copy->dst) = *(float *)((u8 *)opusSlotAt(pool, work->subIndex) + copy->src);
    return command + sizeof(*copy);
}

u8 *opp_anmm_gw_bscale(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdCopy *copy = (OppCmdCopy *)command;
    float *dst;
    float scale;
    u8 offset = copy->dst;

    MsGetChrScale(th->sub->characterId, th->drawMatrix[0]);
    scale = th->drawMatrix[0][1];
    if (scale < 0.0f) {
        scale = -scale;
    }
    dst = (float *)((u8 *)work + offset);
    *dst *= scale;
    return command + sizeof(*copy);
}

u8 *opp_anmm_seq(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdFrameRange *range = (OppCmdFrameRange *)command;
    int count = range->count;
    int first = range->first;
    ShapeAnimation *animation = work->animation;

    if (count == -1) {
        count = (s16)(animation->frameCount - first);
    }
    if (count != 0) {
        s32 random;

        OP_RAND_INT_POSITIVE(random, count);
        count = (s16)random;
    }
    work->control.state.frame = first + count;
    work->control.state.frameDelay = 1;
    return (u8 *)(range + 1);
}

u8 *opp_anmm_fin_en_bone5(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *table = (OppCmd16 *)command;
    float parentBone;
    s16 *bones;
    s16 bone;
    s32 parent;
    s16 choice;
    ScriptSub *sub;

    bones = (s16 *)(command + table->arg);
    bone = *bones;
    sub = &pool->slots.subs[work->subIndex];
    choice = op_irandom_p(bone);
    if (choice >= bone) {
        choice = bone - 1;
    }
    bone = bones[choice + 1];
    parent = (s16)Ch_ElemGetParent(owu_chr_hd[sub->characterId], bone);
    parentBone = (float)((parent <= -1) ? 0 : parent);
    work->finishArgs[0] = (float)bone;
    work->finishArgs[1] = parentBone;
    op_random_seed();
    work->finishArgs[2] = op_random_p(1.0f);
    work->finishMode = 4;
    return command + sizeof(*table);
}

u8 *opp_anmm_fin_en_bone3x(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd16 *bone = (OppCmd16 *)command;
    work->finishArgs[0] = bone->arg;
    work->finishMode = 5;
    return command + sizeof(*bone);
}

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

u8 *opp_anmm_scale_cscale(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmdScaleRange *range = (OppCmdScaleRange *)command;
    ScriptSub *sub = &pool->slots.subs[work->subIndex];
    int mode = th->flags & 0xE00;
    s16 *dst = oppAnimField(th, work);
    s16 value = *dst;
    float scaled = value;

    switch (mode) {
    case 0:
        scaled *= opus_cscale_get(sub->characterId, th->inBattle);
        break;
    case 0x400:
        scaled *= opus_cwidth_scale_get(sub->characterId, th->inBattle);
        break;
    case 0x800:
        MsGetChrScale(sub->characterId, th->drawMatrix[0]);
        scaled *= th->drawMatrix[0][1];
        if (scaled < 0.0f) {
            scaled = -scaled;
        }
        break;
    }
    value = scaled;
    if (value < range->minimum) {
        value = range->minimum;
    }
    if (range->maximum < value) {
        value = range->maximum;
    }
    *dst = value;
    return command + sizeof(*range);
}

u8 *opp_anmm_sword_attribute(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    int weapon = opus_get_weapon_index_by_chrid(opusSlotAt(pool, work->subIndex)->characterId);
    int level;

    if (!(th->flags & 0x1000)) {
        level = g_OpusHandlePool.weaponLevel[weapon] + 1;
        if (level >= 0x7F) {
            level = 0x7F;
        }
    } else {
        level = g_OpusHandlePool.weaponLevel[weapon] - 1;
        if (level <= 0) {
            level = 0;
        }
    }
    g_OpusHandlePool.weaponLevel[weapon] = level;
    return command + sizeof(u16);
}

u8 *opp_anmm_gw_wscale(ScriptThread *th, OpusPool *pool, u8 *command, AnimWork *work)
{
    OppCmd8 *scale = (OppCmd8 *)command;
    u8 offset = scale->arg;

    *(float *)((u8 *)work + offset) *= opus_cwidth_scale_get(opusSlotAt(pool, work->subIndex)->characterId, th->inBattle);
    return command + sizeof(*scale);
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

void opp_blur(ScriptThread *th, OpusPool *pool)
{
    OppSpritePacket *packet = (OppSpritePacket *)pool->packetCursor;
    GsEnvPacket *env = &g_GsEnvInitPacket;
    u16 frameBase = env->frame.ad.data & 0x1FF;
    int x, y, w, h;
    int right, bottom;
    u32 rgba;
    ScriptSub *sub;

    sub = th->sub;
    if (frameBase == 0) {
        frameBase = 0xD00;
    } else {
        frameBase = 0;
    }
    packet->setupTag.ul64[0] = 0x5000000000000001ULL;
    packet->setupTag.ul64[1] = 0xEEEEEEEEEEULL;
    packet->clamp.data = 5;
    packet->clamp.reg = 8;
    packet->test.data = 0x3000D;
    packet->test.reg = 0x47;
    packet->texa.data = sub->data.draw.color.channel[3];
    packet->texa.reg = 0x3B;
    packet->alpha.abcd = sub->data.draw.mode.alpha.low;
    packet->alpha.fix = sub->data.draw.mode.alpha.high;
    packet->alpha.reg = 0x42;
    packet->st0.s = 0.0f;
    packet->st0.t = 0.0f;
    packet->st0.q = 1.0f;
    packet->st1.s = 1.0f;
    packet->st1.t = 0.8125f;
    packet->st1.q = 1.0f;
    packet->tex0.data = 0x264120000ULL | frameBase;
    packet->tex0.reg = 6;
    packet->spriteTag.ul64[0] = 0x602B400000008001ULL;
    packet->spriteTag.ul64[1] = 0xE42412;
    x = (int)(sub->pos[0] * 16.0f) + 0x8000;
    y = (int)(sub->pos[1] * 16.0f) + 0x8000;
    OPP_LOAD_FTOI0(w, sub, params[0].xyz[0]);
    w <<= 4;
    OPP_LOAD_FTOI0(h, sub, params[0].xyz[1]);
    h *= 13;
    packet->xyz0.z = 0xF;
    packet->xyz1.z = 0xF;
    right = x + w;
    bottom = y + h;
    x -= w;
    y -= h;
    packet->xyz0.x = x;
    packet->xyz0.y = y;
    packet->xyz1.x = right;
    packet->xyz1.y = bottom;
    packet->xyz0.f = 0;
    packet->xyz1.f = 0;
    rgba = sub->data.draw.color.word;
    /* the base is derived from the field, so that the offset is also right with 64-bit pointers */
    MMI_EXPAND_U8X4_SQ((u8 *)&packet->rgbaq - 0x90, 0x90, rgba);
    packet->restore.ul128 = env->test.quad;
    op_packet_add_ot_after_ppp(&packet->dma.chain, sizeof(*packet) / sizeof(Qword), 0, 0);
    packet++;
    pool->packetCursor = (u8 *)packet;
}

void *op_spr_alloc(int n);
int sceGsSyncPath(int a, int b);
void op_spr_free(int n);

void opus_blur_path3(ScriptSub *sub)
{
    OppSpritePacket *packet = (OppSpritePacket *)op_spr_alloc(sizeof(OppSpritePacket));
    GsEnvPacket *env = &g_GsEnvInitPacket;
    u16 frameBase = env->frame.ad.data & 0x1FF;
    int x, y, w, h;
    int right, bottom;
    u32 rgba;

    if (frameBase != 0) {
        frameBase = 0;
    } else {
        frameBase = 0xD00;
    }
    packet->setupTag.ul64[0] = 0x5000000000000001ULL;
    packet->setupTag.ul64[1] = 0xEEEEEEEEEEULL;
    packet->clamp.data = 5;
    packet->clamp.reg = 8;
    packet->test.data = 0x3000D;
    packet->test.reg = 0x47;
    packet->texa.data = sub->data.draw.color.channel[3];
    packet->texa.reg = 0x3B;
    packet->alpha.abcd = sub->data.draw.mode.alpha.low;
    packet->alpha.fix = sub->data.draw.mode.alpha.high;
    packet->alpha.reg = 0x42;
    packet->st0.s = 0.0f;
    packet->st0.t = 0.0f;
    packet->st0.q = 1.0f;
    packet->st1.s = 1.0f;
    packet->st1.t = 0.8125f;
    packet->st1.q = 1.0f;
    packet->tex0.data = 0x264120000ULL | frameBase;
    packet->tex0.reg = 6;
    packet->spriteTag.ul64[0] = 0x602B400000008001ULL;
    packet->spriteTag.ul64[1] = 0xE42412;
    x = (int)(sub->pos[0] * 16.0f) + 0x8000;
    y = (int)(sub->pos[1] * 16.0f) + 0x8000;
    OPP_LOAD_FTOI0(w, sub, params[0].xyz[0]);
    w <<= 4;
    OPP_LOAD_FTOI0(h, sub, params[0].xyz[1]);
    h *= 13;
    packet->xyz0.z = 0xF;
    packet->xyz1.z = 0xF;
    right = x + w;
    bottom = y + h;
    x -= w;
    y -= h;
    packet->xyz0.x = x;
    packet->xyz0.y = y;
    packet->xyz1.x = right;
    packet->xyz1.y = bottom;
    packet->xyz0.f = 0;
    packet->xyz1.f = 0;
    rgba = sub->data.draw.color.word;
    /* the base is derived from the field, so that the offset is also right with 64-bit pointers */
    MMI_EXPAND_U8X4_SQ((u8 *)&packet->rgbaq - 0x90, 0x90, rgba);
    packet->restore.ul128 = env->test.quad;
    packet->dma.tag = 0x7000000D;
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(packet));
    sceGsSyncPath(0, 0);
    op_spr_free(sizeof(*packet));
}
