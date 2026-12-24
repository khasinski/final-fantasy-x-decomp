/* tu_324 0x2af1d0-0x2b0fc0: low; ~opp (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: animation data readers (see w10.h). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_vector.h"
#include "ffx/opus_operand.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "opp_vu0.h"

void opp_dbg(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    s16 k = *t->a8.drawArgs;

    switch (k) {
    case 1:
        opp_dbg_draw_spl(o, b);
        break;
    case 2:
        opp_dbg_draw_texture(o, b);
        break;
    case 3:
        opp_dbg_line_en_bone3(o, b);
        break;
    case 4:
        opp_dbg_draw_line(o, b);
        break;
    case 5:
        opp_dbg_draw_line_circle(o, (sptr)b);
        break;
    }
}

extern char g_OppDbgDrawSplErrStr[];
void op_num(const char *fmt, ...);
struct ScriptSub;
void opp_dbg_draw_spl(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    s16 idx = t->a8.drawArgs[1];
    ScriptSub *tgt;
    OpuSplBuf *spl;
    void *loc;

    if (idx == 0) {
        tgt = t;
    } else {
        tgt = opus_no_get(b, t, idx);
    }
    spl = tgt->work.spline;
    if (spl == 0) {
        if (g_OpDebugControls.b2 != 0) {
            op_num(g_OppDbgDrawSplErrStr);
        }
        return;
    }
    loc = opus_local_get(o, t);
    if (spl->local != 0) {
        op_unit_m_scale(o, 0.0625f);
        sceVu0MulMatrix(o, loc, o);
        sceVu0MulMatrix(o, o->m2C0, o);
    } else {
        sceVu0MulMatrix(o, o->m2C0, loc);
    }
    op_spline_draw_path3(spl->path.values, spl->table, spl->count, o, b->slots.workBuffer);
}


typedef struct OppTextureHeader {
    OpChain10 dma;
    u64 tag, regs;
    u16 tex0[4];
    u64 tex0Reg, tex1, tex1Reg;
} OppTextureHeader;

typedef struct OppSprite {
    u_long128 st0, rgba, xyz0, st1, xyz1, restore;
} OppSprite;

typedef struct OppTexturePacket {
    OppTextureHeader header;
    OppSprite sprite;
} OppTexturePacket;

typedef struct OppBlendPacket {
    OppTextureHeader header;
    u32 alphaLow, alphaHigh;
    u64 alphaReg;
    OppSprite sprite;
    u_long128 reserved[5];
} OppBlendPacket;

void opp_dbg_draw_texture(ScriptThread *o, OpusPool *b)
{
    OppTexturePacket *pkt = (OppTexturePacket *)b->packetCursor;
    s16 *args = o->sub->a8.drawArgs;
    u16 *src = (u16 *)((u8 *)args + args[1]);

    pkt->header.tag = 0x800B400000008001ULL;
    pkt->header.regs = 0x00000000E42412EEULL;
    pkt->header.tex0[0] = src[0];
    pkt->header.tex0[1] = src[1];
    pkt->header.tex0[2] = src[2];
    pkt->header.tex0[3] = src[3];
    pkt->header.tex0Reg = 6ULL;
    pkt->header.tex1 = 1ULL;
    pkt->header.tex1Reg = 0x14ULL;
    pkt->sprite.st0 = U128(000000003F800000, 0000000000000000);
    pkt->sprite.rgba = U128(0000008000000080, 0000008000000080);
    pkt->sprite.xyz0 = U128(00000000FFFFFFFE, 0000780000007200);
    pkt->sprite.st1 = U128(000000003F800000, 3F8000003F800000);
    pkt->sprite.xyz1 = U128(00000000FFFFFFFE, 0000880000008000);
    {
        GsEnvPacket *gs = &g_GsEnvInitPacket;
        pkt->sprite.restore = gsEnvQuad(&gs->tex1);
    }
    op_packet_add_ot_after_ppp(&pkt->header.dma, sizeof(*pkt) / sizeof(Qword), 0, 0);
    b->packetCursor = (u8 *)(pkt + 1);
}



void opp_dbg_draw_texture_direct(u16 *src)
{
    OppBlendPacket buffer;
    OppBlendPacket *pkt = &buffer;

    pkt->header.tag = 0x900B400000008001ULL;
    pkt->header.regs = 0x0000000E42412EEEULL;
    pkt->header.tex0[0] = src[0];
    pkt->header.tex0[1] = src[1];
    pkt->header.tex0[2] = src[2];
    pkt->header.tex0[3] = src[3];
    pkt->header.tex0Reg = 6ULL;
    pkt->header.tex1 = 1ULL;
    pkt->header.tex1Reg = 0x14ULL;
    pkt->alphaLow = 0xC8;
    pkt->alphaHigh = 0x80;
    pkt->alphaReg = 0x42ULL;
    pkt->sprite.st0 = U128(000000003F800000, 0000000000000000);
    pkt->sprite.rgba = U128(0000008000000080, 0000008000000080);
    pkt->sprite.xyz0 = U128(00000000FFFFFFFE, 0000780000007200);
    pkt->sprite.st1 = U128(000000003F800000, 3F8000003F800000);
    pkt->sprite.xyz1 = U128(00000000FFFFFFFE, 0000880000008000);
    pkt->sprite.restore = g_GsEnvInitPacket.tex1.quad;
    MMI_SQ_ZERO(0x0, pkt);
    pkt->header.dma.tag = 0x7000000A;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, pkt);
    sceGsSyncPath(0, 0);
}


typedef union OppPacketWord {
    u64 q;
    u8 b[8];
    s8 signedByte[8];
} OppPacketWord;

typedef union OppLineVector {
    u_long128 packed;
    s32 lane[4];
    u8 bytes[16];
    s8 signedByte[16];
} OppLineVector;

typedef struct OppLinePacket {
    u_long128 dma;
    u64 tag, regs;
    OppPacketWord alpha, alphaReg;
    OppLineVector color0, position0, color1, position1;
} OppLinePacket;

/* Each marker uses one ALPHA write, a packed colour and two corners. */
typedef struct OppMarker {
    OppPacketWord alpha, alphaReg;
    OppLineVector color, low, high;
} OppMarker;

typedef struct OppMarkerPacket {
    u_long128 dma;
    u64 tag, regs;
    OppMarker markers[1]; /* as many as the tag counts */
} OppMarkerPacket;

void op_xyz_scale(void *, void *, float);
void opus_chara_root_m_get(void *, void *);
void opus_get_bone_matrix(void *, void *, int);
void op_apply_m_w1(void *, void *, void *);
void op_rtp_w1(void *, void *, void *);
void op_packet_add_ot_model(void *, s32, s32, s32);
void op_mul_m(void *a, void *b, void *c);

/* dst and src: quadword-aligned vectors, copied in one piece */
#define OP_COPY_QUAD(dst, src) do { *(u_long128 *)(dst) = *(const u_long128 *)(src); } while (0)

static inline u_long128 oppLineColor(u32 rgba)
{
    u_long128 color;
    MMI_EXPAND_U8X4(color, rgba);
    return color;
}

static inline void oppInitDebugLine(OppLinePacket *line)
{
    line->tag = 0x5024C00000008001ULL;
    line->regs = 0x4141EULL;
    line->alpha.signedByte[0] = -0x78;
    line->alphaReg.q = 0x42ULL;
    line->color0.bytes[4] = 0;
}

void opp_dbg_line_en_bone3(ScriptThread *o, OpusPool *b)
{
    ScriptSub *sub = o->sub;
    void *offset = o->mC0;
    void *boneMatrix = o->m40;
    void *start = o->m80;
    void *tip = o->m80[1];
    OppLinePacket *line;
    Chr *chr;
    int bone;
    float scale;
    void *local;
    u8 *end;

    line = (OppLinePacket *)b->packetCursor;
    chr = owu_chr_hd[sub->characterId];
    bone = (int)sub->params[1].xyz[0];
    scale = 10.0f / Ch_GetDataScale(chr);
    op_xyz_scale(offset, sub->params[0].xyz, scale);
    opus_chara_root_m_get(o, chr);
    opus_get_bone_matrix(boneMatrix, chr, bone);
    op_mul_m(o, o, boneMatrix);
    MMI_COPY_VEC_V0(start, o->translation);
    op_apply_m_w1(tip, o, offset);
    local = opus_local_get(o, sub);
    op_mul_m(o, o->m2C0, local);
    oppInitDebugLine(line);
    {
        u32 color = 0xF0F0F0F0;

        MMI_EXPAND_U8X4_SQ(line, 0x30, color);
    }
    op_rtp_w1(&line->position0, o, start);
    {
        u32 color = 0xF00000F0;

        MMI_EXPAND_U8X4_SQ(line, 0x50, color);
    }
    op_rtp_w1(&line->position1, o, tip);
    end = (u8 *)(line + 1);
    op_packet_add_ot_model(b->packetCursor, (s32)(end - b->packetCursor) / 16, 0, 0);
    b->packetCursor = end;
}

void opp_dbg_draw_line(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    u8 *s0 = b->packetCursor;
    OppLinePacket *line;
    s16 *pA8 = t->a8.drawArgs;
    s16 idx1 = pA8[1];
    s16 idx2 = pA8[2];
    ScriptSub *t1 = opus_no_get(b, t, idx1);
    ScriptSub *t2 = opus_no_get(b, t, idx2);
    void *loc = opus_local_get(o, t);

    op_mul_m(o, o->m2C0, loc);
    line = (OppLinePacket *)s0;
    oppInitDebugLine(line);
    line->color0.packed = oppLineColor(0xF0F0F0F0);
    op_rtp_w1(&line->position0, o, t1->pos);
    line->color1.packed = oppLineColor(0xF00000F0);
    op_rtp_w1(&line->position1, o, t2->pos);
    s0 = (u8 *)(line + 1);
    op_packet_add_ot_model(b->packetCursor, (s32)(s0 - b->packetCursor) / 16, 0, 0);
    b->packetCursor = s0;
}

extern u32 g_OpFrameCounter;
void op_point_mirror_rot_y(void *, void *, void *, float);
s32 op_point_get_line_circle(void *, void *, float, float, float, float, float, float, float);

void opp_dbg_draw_line_circle(ScriptThread *o, sptr poolAddress)
{
    OpusPool *pool = (OpusPool *)poolAddress;
    ScriptSub *sub = o->sub;
    s16 *args = sub->a8.drawArgs;
    s16 secondId = args[2];
    s16 circleId = args[3];
    ScriptSub *first;
    ScriptSub *second;
    ScriptSub *circle;
    void *local;
    u8 *packet;
    OppLinePacket *line;
    float angle;
    u8 *point;
    int color;
    int phase;
    int i;
    int n;

    first = opus_no_get(pool, sub, args[1]);
    second = opus_no_get(pool, sub, secondId);
    circle = opus_no_get(pool, sub, circleId);
    local = opus_local_get(o, sub);
    op_mul_m(o, o->m2C0, local);
    packet = pool->packetCursor;
    line = (OppLinePacket *)packet;
    oppInitDebugLine(line);
    {
        u32 rgba = 0xF0F0F0F0;

        MMI_EXPAND_U8X4_SQ(line, 0x30, rgba);
    }
    op_rtp_w1(&line->position0, o, first->pos);
    {
        u32 rgba = 0xF00000F0;

        MMI_EXPAND_U8X4_SQ(line, 0x50, rgba);
    }
    op_rtp_w1(&line->position1, o, second->pos);
    packet = (u8 *)(line + 1);
    op_packet_add_ot_model(pool->packetCursor, (s32)(packet - pool->packetCursor) / 16, 0, 0);
    pool->packetCursor = packet;
    angle = (float)g_OpFrameCounter * 4.0f;
    /* a pulsing colour that the loop below replaces by a fixed one */
    phase = g_OpFrameCounter & 0x1F;
    if (phase >= 0x10) {
        color = (0x1F - phase) << 3;
    } else {
        color = phase << 3;
    }
    packet = pool->packetCursor;
    ((OppMarkerPacket *)packet)->tag = 0x4003400000008040ULL;
    ((OppMarkerPacket *)packet)->regs = 0x441EULL;
    packet = (u8 *)((OppMarkerPacket *)packet)->markers;
    for (i = 0; i < 64; i++) {
        OppMarker *marker = (OppMarker *)packet;

        MMI_SQ_ZERO(0x100, o);
        o->scratch.matrix[0][0] = circle->pos[0];
        o->scratch.matrix[0][1] = 0.0f;
        o->scratch.matrix[0][2] = circle->pos[2] + circle->params[0].w * 0.0625f;
        func_002B37A0();
        op_point_mirror_rot_y(o->scratch.matrix[1], circle->pos, o->scratch.matrix[0], angle);
        func_002B37A8();
        marker->high.bytes[4] = 0;
        marker->alpha.signedByte[0] = -0x78;
        marker->alphaReg.q = 0x42;
        marker->color.signedByte[0] = -0x80;
        color = 0x40;
        marker->color.bytes[4] = color;
        marker->color.bytes[8] = color;
        marker->color.bytes[12] = color;
        op_rtp_w1(marker->low.bytes, o, o->scratch.matrix[1]);
        MMI_COPY_VEC_V0_MEM(&marker->high, &marker->low);
        marker->high.lane[0] = marker->low.lane[0] + 0x10;
        marker->low.lane[0] -= 0x10;
        marker->high.lane[1] = marker->low.lane[1] + 0x10;
        marker->low.lane[1] -= 0x10;
        angle += 64.0f;
        packet = (u8 *)(marker + 1);
    }
    op_packet_add_ot_model(pool->packetCursor, (s32)(packet - pool->packetCursor) / 16, 0, 0);
    pool->packetCursor = packet;
    n = op_point_get_line_circle(o->scratch.matrix[0], o->scratch.matrix[1], circle->pos[0], circle->pos[2], circle->params[0].w * 0.0625f, first->pos[0], first->pos[2], second->pos[0], second->pos[2]);
    packet = pool->packetCursor;
    point = (u8 *)o->scratch.matrix[0];
    ((OppMarkerPacket *)packet)->tag = (u64)(n | 0x8000) | 0x4003400000000000ULL;
    ((OppMarkerPacket *)packet)->regs = 0x441EULL;
    packet = (u8 *)((OppMarkerPacket *)packet)->markers;
    for (i = 0; i < n; i++) {
        OppMarker *marker = (OppMarker *)packet;

        marker->alpha.signedByte[0] = -0x78;
        marker->high.bytes[4] = 0;
        marker->alphaReg.q = 0x42;
        marker->color.signedByte[0] = -0x80;
        marker->color.signedByte[4] = -0x80;
        marker->color.signedByte[8] = -0x10;
        marker->color.signedByte[12] = -0x10;
        op_rtp_w1(marker->low.bytes, o, point);
        MMI_COPY_VEC_V0_MEM(&marker->high, &marker->low);
        marker->high.lane[0] = marker->low.lane[0] + 0x40;
        marker->low.lane[0] -= 0x40;
        marker->high.lane[1] = marker->low.lane[1] + 0x40;
        marker->low.lane[1] -= 0x40;
        point += 0x10;
        packet = (u8 *)(marker + 1);
    }
    if (n != 0) {
        op_packet_add_ot_model(pool->packetCursor, (s32)(packet - pool->packetCursor) / 16, 0, 0);
        pool->packetCursor = packet;
    }
}



void op_rt_m(void *, void *, void *, void *);

void opp_md(ScriptThread *o, OpusPool *b)
{
    OpMdDrawReq *req = (OpMdDrawReq *)o;
    ScriptSub *sub = o->sub;
    void *p80;
    void *pC0;
    float sc;
    s8 *mode;
    OpMdDrawReq *d;

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    d = req;
    req->color.packed = sub->data.draw.color.word;
    req->uv.packed = 0;
    sc = 256.0f;
    mode = sub->a8.drawModes;
    switch (mode[0]) {
    case 1:
        sc = sub->params[0].w;
        break;
    case 2:
        VU0_FTOI0_CLAMP255_SB(d, offsetof(OpMdDrawReq, color.channel[3]), sub, offsetof(ScriptSub, params[0].w));
        break;
    case 3:
        VU0_FTOI0_SHL16_SW(d, offsetof(OpMdDrawReq, uv.offset.u), sub, offsetof(ScriptSub, params[0].w));
        break;
    case 4:
        VU0_FTOI0_SHL16_SW(d, offsetof(OpMdDrawReq, uv.offset.v), sub, offsetof(ScriptSub, params[0].w));
        break;
    }
    switch (mode[1]) {
    case 1:
        sc = sub->params[1].w;
        break;
    case 2:
        VU0_FTOI0_CLAMP255_SB(d, offsetof(OpMdDrawReq, color.channel[3]), sub, offsetof(ScriptSub, params[1].w));
        break;
    case 3:
        VU0_FTOI0_SHL16_SW(d, offsetof(OpMdDrawReq, uv.offset.u), sub, offsetof(ScriptSub, params[1].w));
        break;
    case 4:
        VU0_FTOI0_SHL16_SW(d, offsetof(OpMdDrawReq, uv.offset.v), sub, offsetof(ScriptSub, params[1].w));
        break;
    }
    p80 = o->m80;
    req->drawId = sub->data.draw.mode.drawId;
    pC0 = o->mC0;
    req->flags = sub->data.draw.flags;
    req->textureOffsets.packed = sub->data.draw.textureOffsets.packed;
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    op_rt_m(p80, p80, sub->params[0].xyz, sub->pos);
    op_mul_m(p80, opus_local_get(o, sub), p80);
    op_mul_m(pC0, o->m2C0, p80);
    req->workBuffer = b->slots.workBuffer;
    req->specular = 0;
    req->x40 = sub->data.draw.params.word;
    req->matrix = pC0;
    req->viewMatrix = p80;
    req->packet = b->packetCursor;
    req->geometry.packed = 0;
    req->secondMatrix = 0;
    b->packetCursor = op1_md_draw((OmdH *)sub->data.draw.playback.resource, req);
}



void op_rt_m(void *, void *, void *, void *);
void op_rtp_w1(void *, void *, void *);
void op_packet_add_ot_model(void *, s32, s32, s32);
void op_mul_m(void *a, void *b, void *c);

void opp_md_point4(ScriptThread *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    ScriptSub *t = o->sub;
    s16 *pA8 = t->a8.drawArgs;
    s16 *pA8_1 = pA8 + 1;
    float sc = t->params[0].w;
    OpMdDrawReq *p100;
    OmdH *ret;

    MMI_COPY_VEC_V0_MEM(o->result.values[0], &t->params[0]);
    o->result.words[0] = 0;
    p100 = &o->scratch.draw;
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    op_rt_m(p80, p80, t->params[0].xyz, t->pos);
    op_mul_m(pC0, opus_local_get(arg0, t), p80);
    op_mul_m(pC0, o->m2C0, pC0);
    ret = opps_md_init_notc(p100, arg0, arg1, t, pA8[1]);
    o->scratch.draw.flags |= 0x40;
    opps_md_point4_init(p100, arg0, arg1, t, pA8_1);
    arg1->packetCursor = op1_md_draw(ret, p100);
}

/* Two neighbouring words of a draw request cleared by one 64-bit store */
static inline void opMdClearPair(unsigned long *pair)
{
    *pair = 0;
}

/* The model draws from its own vertex and normal tables. */
#define OP_MD_OWN_TABLES(req) do { opMdClearPair(&(req)->geometry.packed); } while (0)

void *opps_md_init_notc(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, s32 index)
{
    void *pC0 = thread->mC0;
    void *p40 = thread->m40;
    void *p80 = thread->m80;
    const u16 *drawId = &sub->data.draw.mode.drawId;

    req->color.packed = sub->data.draw.color.word;
    req->specular = 0;
    opMdClearPair(&req->uv.packed);
    req->flags = sub->data.draw.flags;
    req->workBuffer = pool->slots.workBuffer;
    req->baseLevel = 0x80;
    req->lightLevel = 0x80;
    req->packet = pool->packetCursor;
    req->drawId = *drawId;
    req->lightPositions = (Vec4 *)p40;
    req->localMatrix = p80;
    req->matrix = pC0;
    req->secondMatrix = 0;
    req->textureOffsets.packed = 0;
    req->x40 = 0;
    OP_MD_OWN_TABLES(req);
    req->lightColors = thread->result.vectors;
    if (index >= 0) {
        return op_oef2_a_get(pool->resources[sub->resourceIndex].effect, 4, index);
    }
    return 0;
}

static inline int opLightLevel(float value)
{
    s32 intensity = (s32)value;
    s32 level = intensity / 2;

    if (level >= 0x80) {
        intensity = 0x80;
    } else {
        intensity = level;
    }
    if (intensity < 0) {
        intensity = 0;
    }
    return intensity;
}

static inline void opSetLightLevels(OpMdDrawReq *req, ScriptSub *sub)
{
    req->baseLevel = opLightLevel(sub->params[0].xyz[0]);
    req->lightLevel = opLightLevel(sub->params[1].w);
}

static inline void opParallelLights(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    Vec4 *positions = req->lightPositions;
    Vec4 *colors = req->lightColors;
    const s16 *ids = args + 1;
    u32 scratch;
    s32 i;

    OPP_ZERO_TWO_MATRICES(colors, positions);
    scratch = 0x70003F00;
    for (i = 3; i >= 0; colors++, positions++, ids++, i--) {
        if (*ids != 0) {
            register ScriptSub *light __asm__("$4") = opus_no_get(pool, sub, *ids); /* DEBT(REG): keep the light in a0 for the VU loads */

            OPP_PARALLEL_LIGHT(sub, light, positions, colors);
            __asm__ volatile("" : "+r"(scratch) : "r"(thread)); /* DEBT(ORDER): the match keeps the scratchpad address and the thread in registers through the loop, no instruction reads them */
        }
    }
    opSetLightLevels(req, sub);
}

void opps_md_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    opParallelLights(req, thread, pool, sub, args);
}


void opps_md_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    Vec4 *colors = req->lightColors;
    register Vec4 *positions __asm__("$17") = req->lightPositions; /* DEBT(REG): advance the position vector in s1 */
    const s16 *ids = args + 1;
    u32 scratch;
    u32 zero;
    register s32 i __asm__("$19"); /* DEBT(REG): count point lights in s3 */

    MMI_SQ_ZERO(0x0, colors);
    MMI_SQ_ZERO(0x10, colors);
    MMI_SQ_ZERO(0x20, colors);
    MMI_SQ_ZERO(0x30, colors);
    MMI_SQ_ZERO(0x0, positions);
    MMI_SQ_ZERO(0x10, positions);
    MMI_SQ_ZERO(0x20, positions);
    MMI_SQ_ZERO(0x30, positions);
    scratch = 0x70003F00;
    zero = 0;
    for (i = 3; i >= 0; colors++, positions++, ids++, i--) {
        if (*ids != 0) {
            register ScriptSub *light __asm__("$4") = opus_no_get(pool, sub, *ids); /* DEBT(REG): keep the light in a0 for the VU loads */
            u32 level;
            u32 rgba;
            u_long128 words;

            OPP_COPY_SUB_POS(positions, light);
            level = *(u32 *)&light->params[1].w;
            OPP_SCALE_BITS(level, 0x3D800000);
            *(u32 *)&positions->w = level;
            rgba = light->data.draw.color.word;
            OPP_COLOR_SCALED(colors, words, rgba, 0x3C800000);
            __asm__ volatile("" : : "r"(scratch), "r"(zero)); /* DEBT(ORDER): the match keeps the scratchpad address and a zero in registers through the loop, no instruction reads them */
        }
    }
    opSetLightLevels(req, sub);
}

void opp_gline(ScriptThread *arg0, OpusPool *arg1)
{
    ScriptSub *s1 = arg0->sub;
    ScriptSub *s4 = opus_no_get(arg1, s1, s1->a8.h);
    u8 *s0 = arg1->packetCursor;
    OppLinePacket *line;
    void *loc = opus_local_get(arg0, s1);

    op_mul_m(arg0, arg0->m2C0, loc);
    line = (OppLinePacket *)s0;
    line->tag = 0x5024C00000008001ULL;
    line->regs = 0x4141EULL;
    line->alpha.b[0] = s1->data.draw.mode.alpha.low;
    {
        u8 c3 = s1->data.draw.mode.alpha.high;
        line->alphaReg.q = 0x42ULL;
        line->color0.bytes[4] = c3;
    }
    line->color0.packed = oppLineColor(s1->data.draw.color.word);
    op_rtp_w1(&line->position0, arg0, s1->pos);
    line->color1.packed = oppLineColor(s4->data.draw.color.word);
    op_rtp_w1(&line->position1, arg0, s4->pos);
    s0 = (u8 *)(line + 1);
    op_packet_add_ot_model(arg1->packetCursor, (s32)(s0 - arg1->packetCursor) / 16, 0, 0);
    arg1->packetCursor = s0;
}

void opus_rt_m_chara(void *dst, int id, float scale, void *a2, void *a3, int live);

void opp_mdc(ScriptThread *thread, OpusPool *drawPool) {
    MdcHdr *model;
    ScriptSub *sub;
    OpMdDrawReq *draw;
    OpusPool *pool;
    void *transform;
    void *actorMatrix;
    void *cameraMatrix;

    actorMatrix = thread->m80;
    sub = thread->sub;
    transform = thread->mC0;
    cameraMatrix = thread->m2C0;
    draw = &thread->scratch.draw;
    opus_rt_m_chara(actorMatrix, sub->characterId, sub->params[0].w, sub->params[0].xyz, sub->pos, thread->inBattle);
    pool = &thread->pool;
    op_mul_m(transform, opus_local_get(thread, sub), actorMatrix);
    op_mul_m(transform, cameraMatrix, transform);
    opps_mdc_init(draw, thread, pool, sub, -1);
    model = opps_mdc_init(draw, thread, pool, sub, sub->a8.h);
    draw->baseLevel = 0x80;
    draw->lightLevel = 0;
    pool->packetCursor = op1_mdc_draw(model, draw, actorMatrix, thread->localMatrix, cameraMatrix);
}


void opp_mdc_parallel4(ScriptThread *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    OpMdDrawReq *p100 = &o->scratch.draw;
    ScriptSub *t = o->sub;
    s16 *pA8 = t->a8.drawArgs;
    MdcHdr *ret;

    MMI_COPY_VEC_V0_MEM(o->result.values[0], &t->params[0]);
    o->result.words[0] = 0;
    opus_rt_m_chara(p80, t->characterId, t->params[0].w, arg0, t->pos, o->inBattle);
    op_mul_m(pC0, opus_local_get(arg0, t), p80);
    op_mul_m(pC0, o->m2C0, pC0);
    ret = opps_mdc_init(p100, o, arg1, t, *pA8);
    opps_mdc_parallel4_init(p100, arg0, arg1, t, pA8);
    arg1->packetCursor = op1_mdc_draw(ret, p100, p80, o->localMatrix, o->m2C0);
}

void opp_mdc_point4(ScriptThread *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    OpMdDrawReq *p100 = &o->scratch.draw;
    ScriptSub *t = o->sub;
    s16 *pA8 = t->a8.drawArgs;
    MdcHdr *ret;

    MMI_COPY_VEC_V0_MEM(o->result.values[0], &t->params[0]);
    o->result.words[0] = 0;
    opus_rt_m_chara(p80, t->characterId, t->params[0].w, arg0, t->pos, o->inBattle);
    op_mul_m(pC0, opus_local_get(arg0, t), p80);
    op_mul_m(pC0, o->m2C0, pC0);
    ret = opps_mdc_init(p100, o, arg1, t, *pA8);
    o->scratch.draw.flags |= 0x40;
    opps_mdc_point4_init(p100, arg0, arg1, t, pA8);
    arg1->packetCursor = op1_mdc_draw(ret, p100, p80, o->localMatrix, o->m2C0);
}

void *opps_mdc_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, s32 index)
{
    void *pC0 = thread->mC0;
    void *p40 = thread->m40;
    void *p80 = thread->m80;
    const u16 *drawId = &sub->data.draw.mode.drawId;
    Chr *chr;

    req->specular = sub->data.draw.color.word;
    req->color.packed = 0x808080;
    ((u8 *)&req->specular)[3] = 0;
    req->color.channel[3] = sub->data.draw.color.channel[3];
    opMdClearPair(&req->uv.packed);
    req->flags = sub->data.draw.flags;
    req->textureOffsets.packed = 0;
    req->x40 = sub->data.draw.params.word;
    req->workBuffer = pool->slots.workBuffer;
    req->baseLevel = 0x80;
    req->lightLevel = 0x80;
    req->packet = pool->packetCursor;
    req->drawId = *drawId;
    req->lightPositions = (Vec4 *)p40;
    req->localMatrix = p80;
    req->matrix = pC0;
    req->secondMatrix = 0;
    opMdClearPair(&req->geometry.packed);
    __asm__("" : "+r"(req)); /* DEBT(ORDER): clear point data before light colours */
    req->lightColors = thread->result.vectors;
    chr = owu_chr_hd[sub->characterId];
    Ch_TextureLoadImage(chr, -1);
    EE_PROTO(int (*)(Chr *, int), Ch_TextureLoadClut)(chr, -1);
    if (index != -1) {
        return op_oef2_a_get(pool->resources[sub->resourceIndex].effect, 4, index);
    }
    return 0;
}

void *opps_mdc_init_notc(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, s32 index)
{
    void *pC0 = thread->mC0;
    void *p40 = thread->m40;
    void *p80 = thread->m80;
    const u16 *drawId = &sub->data.draw.mode.drawId;
    s32 none = -1;

    req->specular = sub->data.draw.color.word;
    req->color.packed = 0x808080;
    ((u8 *)&req->specular)[3] = 0;
    req->color.channel[3] = sub->data.draw.color.channel[3];
    opMdClearPair(&req->uv.packed);
    req->flags = sub->data.draw.flags;
    req->textureOffsets.packed = 0;
    req->x40 = sub->data.draw.params.word;
    req->workBuffer = pool->slots.workBuffer;
    req->baseLevel = 0x80;
    req->lightLevel = 0x80;
    req->packet = pool->packetCursor;
    req->drawId = *drawId;
    req->lightPositions = (Vec4 *)p40;
    req->localMatrix = p80;
    req->matrix = pC0;
    req->secondMatrix = 0;
    OP_MD_OWN_TABLES(req);
    req->lightColors = thread->result.vectors;
    if (index != none) {
        return op_oef2_a_get(pool->resources[sub->resourceIndex].effect, 4, index);
    }
    return 0;
}

void opps_mdc_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    opParallelLights(req, thread, pool, sub, args);
}


int opps_mdc_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    Vec4 *colors = req->lightColors;
    register Vec4 *positions __asm__("$17") = req->lightPositions; /* DEBT(REG): advance the position vector in s1 */
    const s16 *ids = args + 1;
    u32 scratch;
    u32 zero;
    register s32 i __asm__("$19"); /* DEBT(REG): count point lights in s3 */

    MMI_SQ_ZERO(0x0, colors);
    MMI_SQ_ZERO(0x10, colors);
    MMI_SQ_ZERO(0x20, colors);
    MMI_SQ_ZERO(0x30, colors);
    MMI_SQ_ZERO(0x0, positions);
    MMI_SQ_ZERO(0x10, positions);
    MMI_SQ_ZERO(0x20, positions);
    MMI_SQ_ZERO(0x30, positions);
    scratch = 0x70003F00;
    zero = 0;
    for (i = 3; i >= 0; colors++, positions++, ids++, i--) {
        if (*ids != 0) {
            ScriptSub *light = opus_no_get(pool, sub, *ids);
            u32 level;

            OPP_COPY_SUB_POS(positions, light);
            level = *(u32 *)&light->params[1].w;
            OPP_SCALE_BITS(level, 0x3D800000);
            *(u32 *)&positions->w = level;
            OPP_POINT_LIGHT_COLOR(light, level, colors);
            __asm__ volatile("" : : "r"(scratch), "r"(zero)); /* DEBT(ORDER): the match keeps the scratchpad address and a zero in registers through the loop, no instruction reads them */
        }
    }
    opSetLightLevels(req, sub);
    NO_RESULT;
}


void opp_weapon_shadow(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    u8 *packet = b->packetCursor;
    union { float f; int bits; } progress;
    int v;

    progress.f = t->params[1].xyz[1];
    v = progress.bits;

    OPP_FTOI0_INPLACE(v);
    b->packetCursor = weaponShadowDraw(t->work.trail, v, packet, t->data.shadow.color,
                                    t->a8.trailColor, t->data.shadow.alphaMode);
}

void opp_et_ovl(ScriptThread *thread, OpusPool *pool) {
}
