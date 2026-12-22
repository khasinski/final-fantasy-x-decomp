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
        opp_dbg_draw_line_circle(o, (int)b);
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
        if (D_2008250.b2 != 0) {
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
    pkt->sprite.st0 = (u_long128)0x000000003F8000000000000000000000;
    pkt->sprite.rgba = (u_long128)0x00000080000000800000008000000080;
    pkt->sprite.xyz0 = (u_long128)0x00000000FFFFFFFE0000780000007200;
    pkt->sprite.st1 = (u_long128)0x000000003F8000003F8000003F800000;
    pkt->sprite.xyz1 = (u_long128)0x00000000FFFFFFFE0000880000008000;
    {
        GsEnvPacket *gs = &g_GsEnvInitPacket;
        pkt->sprite.restore = gsEnvQuad(&gs->tex1);
    }
    op_packet_add_ot_after_ppp(&pkt->header.dma, sizeof(*pkt) / sizeof(Qword), 0, 0);
    b->packetCursor = (u8 *)(pkt + 1);
}

#include "vu0.h"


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
    pkt->sprite.st0 = (u_long128)0x000000003F8000000000000000000000;
    pkt->sprite.rgba = (u_long128)0x00000080000000800000008000000080;
    pkt->sprite.xyz0 = (u_long128)0x00000000FFFFFFFE0000780000007200;
    pkt->sprite.st1 = (u_long128)0x000000003F8000003F8000003F800000;
    pkt->sprite.xyz1 = (u_long128)0x00000000FFFFFFFE0000880000008000;
    pkt->sprite.restore = g_GsEnvInitPacket.tex1.quad;
    MMI_SQ_ZERO(0x0, pkt);
    pkt->header.dma.tag = 0x7000000A;
    FlushCache(0);
    func_002DA610(0, 0);
    sceDmaSend(g_OpDmaGif, pkt);
    func_002DA610(0, 0);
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

void op_xyz_scale(void *, void *, float);
void opus_chara_root_m_get(void *, void *);
void opus_get_bone_matrix(void *, void *, int);
void op_apply_m_w1(void *, void *, void *);
void op_rtp_w1(void *, void *, void *);
void op_packet_add_ot_model(void *, s32, s32, s32);
void op_mul_m(void *a, void *b, void *c);

static inline u_long128 oppLineColor(u32 rgba)
{
    u_long128 color;
    __asm__ volatile("pextlb %0, $0, %1\n\t"
                     "pextlh %0, $0, %0"
                     : "=r"(color)
                     : "r"(rgba));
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
    OpusPool *volatile b_slot; /* DEBT(FAKE): stack slot the original keeps */
    ScriptThread *arg0 = o;
    ScriptSub *t = o->sub;
    u8 *s0;
    OppLinePacket *line;
    Chr *chr;
    int bone;
    float sc;
    void *pC0 = arg0->mC0;
    void *p40 = arg0->m40;
    register void *p90 __asm__("$22") = arg0->m80[1]; /* DEBT(REG): keep the endpoint address in s6 across projection calls */
    register u_long128 *p80 __asm__("$30") = (u_long128 *)(arg0->m80); /* DEBT(REG): hold the first endpoint in fp until projection */
    register void *v1p __asm__("$3"); /* DEBT(REG): hold translation and pool pointers in v1 */
    void *loc;

    b_slot = b;
    {
        u32 idx = t->characterId;
        float f40;
        f40 = t->params[1].xyz[0];
        s0 = b->packetCursor;
        chr = owu_chr_hd[idx];
        __asm__("" : "+f"(f40) : "r"(chr)); /* DEBT(ORDER): load the character before converting its bone index */
        bone = (int)f40;
    }
    sc = 10.0f / Ch_GetDataScale(chr);
    op_xyz_scale(pC0, t->params[0].xyz, sc);
    opus_chara_root_m_get(arg0, chr);
    opus_get_bone_matrix(p40, chr, bone);
    op_mul_m(arg0, arg0, p40);
    v1p = arg0->translation;
    __asm__("" : "+r"(p90), "+r"(v1p)); /* DEBT(ORDER): prepare scratch addresses before the character lookup */
    *p80 = *(u_long128 *)v1p;
    __asm__(""); /* DEBT(ORDER): copy translation before computing the second endpoint */
    op_apply_m_w1(p90, arg0, pC0);
    loc = opus_local_get(arg0, t);
    op_mul_m(arg0, arg0->m2C0, loc);
    line = (OppLinePacket *)s0;
    oppInitDebugLine(line);
    line->color0.packed = oppLineColor(0xF0F0F0F0);
    {
        void *a2 = p80;
        void *a0;
        __asm__("" : "+r"(a2) : : "memory"); /* DEBT(ORDER): finish the colour store before projecting the first endpoint */
        a0 = &line->position0;
        op_rtp_w1(a0, arg0, a2);
    }
    line->color1.packed = oppLineColor(0xF00000F0);
    op_rtp_w1(&line->position1, arg0, p90);
    s0 = (u8 *)(line + 1);
    {
        register OpusPool *bp __asm__("$2") = b_slot; /* DEBT(REG): reload the packet source into v0 */
        op_packet_add_ot_model(bp->packetCursor, (s32)(s0 - bp->packetCursor) / 16, 0, 0);
        v1p = b_slot;
        ((OpusPool *)v1p)->packetCursor = s0;
    }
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

void opp_dbg_draw_line_circle(ScriptThread *o, int poolAddress)
{
#define pool ((OpusPool *)poolAddress) /* DEBT(CAST): preserve the cursor store before loading the line endpoints */
    ScriptSub *t = o->sub;
    s16 *pA8 = t->a8.drawArgs;
    s16 idx2 = pA8[2];
    s16 idx3 = pA8[3];
    union { ScriptSub *endpoint; u8 *scratch; } targets[3];
    u8 *t390;
    ScriptSub *t3;
    void *loc;
    u8 *s0;
    OppLinePacket *line;
    float ang;
    u8 *p100;
    u8 *pt;
    register int i __asm__("$17"); /* DEBT(REG): reuse s1 for both marker counters */
    int n;
    register int col __asm__("$23"); /* DEBT(REG): keep the circle colour in s7 across rotation calls */
    register s32 r4 __asm__("$4"); /* DEBT(REG): reuse a0 for rotated point address and blend mode */

    targets[0].endpoint = opus_no_get(pool, t, pA8[1]);
    {
        ScriptSub *a1 = t;
        int a2;
        __asm__ volatile("" : "+r"(a1)); /* DEBT(ORDER): prepare the source slot before the second endpoint index */
        a2 = idx2;
        targets[1].endpoint = opus_no_get(pool, a1, a2);
    }
    {
        ScriptSub *a1 = t;
        int a2;
        ScriptSub *r;
        __asm__(""); /* DEBT(ORDER): prepare the source slot before the circle index */
        a2 = idx3;
        r = opus_no_get(pool, a1, a2);
        a1 = t;
        t3 = r;
        loc = opus_local_get(o, a1);
    }
    op_mul_m(o, o->m2C0, loc);
    s0 = pool->packetCursor;
    line = (OppLinePacket *)s0;
    oppInitDebugLine(line);
    {
        register ScriptSub *g __asm__("$2"); /* DEBT(REG): address the line endpoints through v0 */
        line->color0.packed = oppLineColor(0xF0F0F0F0);
        __asm__(""); /* DEBT(ORDER): finish the colour store before loading the endpoint */
        g = targets[0].endpoint;
        op_rtp_w1(&line->position0, o, g->pos);
        line->color1.packed = oppLineColor(0xF00000F0);
        __asm__(""); /* DEBT(ORDER): finish the colour store before loading the endpoint */
        g = targets[1].endpoint;
        op_rtp_w1(&line->position1, o, g->pos);
    }
    s0 = (u8 *)(line + 1);
    op_packet_add_ot_model(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
    {
        u32 dv;
        float four;
        float tf;
        pool->packetCursor = s0;
        dv = g_OpFrameCounter;
        tf = (float)dv;
        dv = g_OpFrameCounter;
        four = 4.0f;
        dv &= 0x1F;
        ang = tf * four;
        {
            /* DEBT(FAKE): the original computes this blink condition and then uses the same colour either way */
            int blink = (s32)dv < 0x10;
            __asm__("" : : "r"(blink)); /* DEBT(ORDER): retain the unused blink comparison */
        }
    }
    s0 = pool->packetCursor;
    {
        /* DEBT(ORDER): loop set-up in the original's order */
        u64 k;
        u64 k2;
        float sc;
        float step;
        r4 = (s32)o->scratch.matrix[1];
        targets[2].scratch = (u8 *)r4;
        k = 0x4003400000008040ULL;
        *(u64 *)(s0 + 0x10) = k;
        k2 = 0x441EULL;
        sc = 0.0625f;
        t390 = (u8 *)t3->pos;
        pt = *(u8 * *)&targets[2].scratch;
        p100 = (u8 *)o->scratch.matrix[0];
        __asm__ volatile("" : "+r"(p100)); /* DEBT(ORDER): prepare the intersection buffer before the GIF registers */
        *(u64 *)(s0 + 0x18) = k2;
        col = 0x40;
        step = 64.0f;
        s0 += 0x20;
        i = 0x3F;
        do {
            OppMarker *marker = (OppMarker *)s0;
            MMI_SQ_ZERO(0x100, o);
            o->scratch.matrix[0][0] = t3->pos[0];
            o->scratch.matrix[0][1] = 0.0f;
            o->scratch.matrix[0][2] = t3->pos[2] + t3->params[0].w * sc;
            func_002B37A0();
            {
                u8 *x0 = pt;
                u8 *x1 = t390;
                u8 *x2 = p100;
                op_point_mirror_rot_y(x0, x1, x2, ang);
            }
            __asm__(""); /* DEBT(ORDER): finish rotation before decrementing the counter */
            i--;
            func_002B37A8();
            marker->high.bytes[4] = 0;
            marker->alpha.signedByte[0] = -0x78;
            marker->color.bytes[4] = col;
            marker->alphaReg.q = 0x42;
            marker->color.bytes[8] = col;
            marker->color.signedByte[0] = -0x80;
            marker->color.bytes[12] = col;
            op_rtp_w1(marker->low.bytes, o, pt);
            marker->high.packed = marker->low.packed;
            __asm__(""); /* DEBT(ORDER): copy the projected corner before expanding the marker */
            {
                s32 x;
                s32 y;
                s32 xm;
                s32 ym;
                x = marker->low.lane[0];
                ang += step;
                y = marker->low.lane[1];
                __asm__("" :  : "r"(y)); /* DEBT(ORDER): load Y before adjusting the circle corners */
                xm = x - 0x10;
                ym = y - 0x10;
                x += 0x10;
                y += 0x10;
                marker->high.lane[0] = x;
                marker->low.lane[0] = xm;
                marker->high.lane[1] = y;
                marker->low.lane[1] = ym;
            }
            s0 = (u8 *)(marker + 1);
        } while (i >= 0);
    }
    op_packet_add_ot_model(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
    {
        /* DEBT(ORDER): argument preparation order of the original */
        u8 *a1 = targets[2].scratch;
        ScriptSub *g;
        float f0v;
        float f12v;
        float f13v;
        float f14v;
        float f15v;
        float f16v;
        float f17v;
        float f18v;
        pool->packetCursor = s0;
        f0v = t3->params[0].w;
        g = targets[0].endpoint;
        f14v = 0.0625f;
        f16v = g->pos[2];
        g = targets[1].endpoint;
        f14v = f0v * f14v;
        f13v = t3->pos[2];
        f18v = g->pos[2];
        g = targets[0].endpoint;
        f12v = t3->pos[0];
        f15v = g->pos[0];
        g = targets[1].endpoint;
        f17v = g->pos[0];
        n = op_point_get_line_circle(p100, a1, f12v, f13v, f14v, f15v, f16v, f17v, f18v);
    }
    pt = p100;
    s0 = pool->packetCursor;
    *(u64 *)(s0 + 0x10) = (u64)(n | 0x8000) | 0x4003400000000000ULL;
    *(u64 *)(s0 + 0x18) = 0x441EULL;
    s0 += 0x20;
    if (n > 0) {
        /* DEBT(ORDER): second loop in the original's order */
        u64 k42;
        s32 m10;
        k42 = 0x42ULL;
        col = -0x80;
        m10 = -0x10;
        i = n;
        do {
            OppMarker *marker = (OppMarker *)s0;
            {
                r4 = -0x78;
                marker->high.bytes[4] = 0;
                marker->alpha.signedByte[0] = r4;
            }
            {
                void *x1 = o;
                u8 *x0;
                u8 *x2;
                marker->alphaReg.q = k42;
                x0 = marker->low.bytes;
                marker->color.signedByte[0] = col;
                x2 = pt;
                marker->color.signedByte[4] = col;
                marker->color.signedByte[8] = m10;
                marker->color.signedByte[12] = m10;
                op_rtp_w1(x0, x1, x2);
            }
            marker->high.packed = marker->low.packed;
            __asm__(""); /* DEBT(ORDER): copy the projected corner before expanding the intersection */
            {
                s32 x;
                s32 y;
                s32 xm;
                s32 ym;
                x = marker->low.lane[0];
                pt += 0x10;
                y = marker->low.lane[1];
                i--;
                xm = x - 0x40;
                ym = y - 0x40;
                x += 0x40;
                y += 0x40;
                __asm__("" :  : "r"(y)); /* DEBT(ORDER): advance the intersection pointer before adjusting Y */
                marker->high.lane[0] = x;
                marker->low.lane[0] = xm;
                marker->high.lane[1] = y;
                marker->low.lane[1] = ym;
            }
            s0 = (u8 *)(marker + 1);
        } while (i != 0);
    }
    if (n != 0) {
        op_packet_add_ot_model(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
        pool->packetCursor = s0;
    }
#undef pool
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
    u32 params;
    void *work;
    u8 *packet;
    register u8 *a1 __asm__("$5"); /* DEBT(REG): prepare the draw argument in a1 before the request stores. */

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
    a1 = opus_local_get(o, sub);
    op_mul_m(p80, a1, p80);
    op_mul_m(pC0, o->m2C0, p80);
    work = b->slots.workBuffer;
    a1 = (u8 *)req;
    req->specular = 0;
    req->workBuffer = work;
    params = sub->data.draw.params.word;
    __asm__("" : "+r"(a1), "+r"(params) :  : "memory"); /* DEBT(ORDER): Load the work buffer before clearing the specular color. */
    {
        /* DEBT(ORDER): fetch the cursor before publishing the draw parameters. */
        OpusPool *source = b;
        OpMdDrawReq *draw = req;
        packet = source->packetCursor;
        draw->x40 = params;
    }
    req->matrix = pC0;
    req->viewMatrix = p80;
    req->secondMatrix = 0;
    req->packet = packet;
    req->geometry.packed = 0;
    b->packetCursor = op1_md_draw((OmdH *)sub->data.draw.playback.resource, (OpMdDrawReq *)a1);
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

    __asm__(""); /* DEBT(ORDER): load the scale before the vector copy. */
    *(u_long128 *)o->result.values[0] = OPUS_PARAM_QUAD(t->params[0]);
    __asm__(""); /* DEBT(ORDER): finish the quadword copy before zeroing the first component. */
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

void *opps_md_init_notc(OpMdDrawReq *d, ScriptThread *arg1, OpusPool *p2, ScriptSub *p3, s32 arg4)
{
    ScriptThread *p1 = arg1;
    u32 c80 = 0x80;
    void *pC0 = p1->mC0;
    void *p40 = p1->m40;
    void *p80 = p1->m80;
    register u32 v0 __asm__("$2"); /* DEBT(REG): alternate colour and packet loads through v0 */
    register u32 v1 __asm__("$3"); /* DEBT(REG): pair draw flags and ID loads in v1 */

    v0 = p3->data.draw.color.word;
    d->specular = 0;
    d->color.packed = v0;
    *(u64 *)&d->uv.packed = 0;
    v0 = (u32)p2->slots.workBuffer;
    v1 = p3->data.draw.flags;
    *(volatile u8 *)&d->lightLevel = c80;
    *(volatile u8 *)&d->baseLevel = c80;
    *(u32 *)&d->workBuffer = v0;
    *(u32 *)&d->flags = v1;
    v0 = (u32)p2->packetCursor;
    v1 = *(u16 *)&p3->data.draw.mode.drawId;
    *(u32 *)&d->packet = v0;
    d->drawId = v1;
    d->lightPositions = (Vec4 *)p40;
    d->localMatrix = p80;
    d->matrix = pC0;
    d->secondMatrix = 0;
    d->textureOffsets.packed = 0;
    d->x40 = 0;
    d->geometry.packed = 0;
    __asm__(""); /* DEBT(ORDER): write light colours after the point reset */
    d->lightColors = (Vec4 *)p1;
    if (arg4 >= 0) {
        return op_oef2_a_get(p2->resources[p3->resourceIndex].effect, 4, arg4);
    }
    return 0;
}

static inline void opSetLightLevels(OpMdDrawReq *req, ScriptSub *sub)
{
    s32 c80 = 0x80;
    s32 cm1 = -1;
    s32 r;
    register s32 v __asm__("$2"); /* DEBT(REG): hold the rounded half in v0 */

    r = (s32)sub->params[0].xyz[0];
    v = (u32)r >> 31;
    v = (r + v) >> 1;
    if (v >= 0x80) {
        r = c80;
    } else {
        r = v;
    }
    if (r <= cm1) {
        r = 0;
    }
    __asm__("" : "+r"(r) : "r"(v)); /* DEBT(ORDER): finish the base level before converting the light level */
    req->baseLevel = r;

    r = (s32)sub->params[1].w;
    v = (u32)r >> 31;
    v = (r + v) >> 1;
    if (v >= 0x80) {
        r = c80;
    } else {
        r = v;
    }
    if (r <= cm1) {
        r = 0;
    }
    req->lightLevel = r;
}

static inline void opParallelLights(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    ScriptThread *fp = thread;
    OpusPool *lightPool = pool;
    OpMdDrawReq *draw = req;
    register ScriptSub *source __asm__("$21") = sub; /* DEBT(REG): retain the source position across light lookups */
    const s16 *p = args + 1;
    Vec4 *colors = draw->lightColors;
    register Vec4 *positions __asm__("$17") = draw->lightPositions; /* DEBT(REG): advance the position vector in s1 */
    u32 scratchAddr;
    s32 i;

    __asm__ volatile("sq       $0, 0x0(%0)\n"
                     "sq       $0, 0x10(%0)\n"
                     "sq       $0, 0x20(%0)\n"
                     "sq       $0, 0x30(%0)\n"
                     "sq       $0, 0x0(%1)\n"
                     "sq       $0, 0x10(%1)\n"
                     "sq       $0, 0x20(%1)\n"
                     "sq       $0, 0x30(%1)"
                     :
                     : "r"(colors), "r"(positions)
                     : "memory");
    scratchAddr = 0x70003F00;
    i = 3;
    do {
        if (*p != 0) {
            register ScriptSub *t __asm__("$4") = opus_no_get(lightPool, source, *p); /* DEBT(REG): keep the target in a0 for VU loads */

            __asm__ volatile(".set noreorder\n\t"
                             "lqc2     $vf31, 0x90(%0)\n\t"
                             "lqc2     $vf30, 0x90(%1)\n\t"
                             "vsub.xyzw $vf29, $vf30, $vf31\n\t"
                             "sqc2     $vf29, 0x0(%2)\n\t"
                             "lw       $2, 0x4c(%1)\n\t"
                             "bnez     $2, 1f\n\t"
                             "nop\n\t"
                             "nop\n\t"
                             "lui      $2, 0x3f80\n\t"
                             "b        2f\n\t"
                             "qmtc2.ni $2, $vf28\n\t"
                             "nop\n"
                             "1:\n\t"
                             "vmul.xyz $vf28, $vf29, $vf29\n\t"
                             "vaddy.x  $vf28, $vf28, $vf28y\n\t"
                             "vaddz.x  $vf28, $vf28, $vf28z\n\t"
                             "vsqrt    Q, $vf28x\n\t"
                             "qmtc2.ni $2, $vf27\n\t"
                             "vwaitq\n\t"
                             "vaddq.x  $vf28, $vf0, Q\n\t"
                             "vdiv     Q, $vf27x, $vf28x\n\t"
                             "vwaitq\n\t"
                             "vaddq.x  $vf28, $vf0, Q\n"
                             "2:\n\t"
                             "lui      $2, 0x3b80\n\t"
                             "qmtc2.ni $2, $vf26\n\t"
                             "lw       $2, 0x3c(%1)\n\t"
                             "qmtc2.ni $2, $vf25\n\t"
                             "vmulx.x  $vf28, $vf28, $vf26x\n\t"
                             "vmulx.x  $vf28, $vf28, $vf25x\n\t"
                             "qmfc2.ni $2, $vf28\n\t"
                             "sw       $2, 0xc(%2)\n\t"
                             "lw       $2, 0xc8(%1)\n\t"
                             "pextlb   $2, $0, $2\n\t"
                             "pextlh   $2, $0, $2\n\t"
                             "qmtc2.ni $2, $vf31\n\t"
                             "vitof0.xyzw $vf31, $vf31\n\t"
                             "lui      $2, 0x3c80\n\t"
                             "qmtc2.ni $2, $vf30\n\t"
                             "vmulx.xyzw $vf31, $vf31, $vf30x\n\t"
                             "sqc2     $vf31, 0x0(%3)\n\t"
                             ".set reorder"
                             :
                             : "r"(source), "r"(t), "r"(positions), "r"(colors)
                             : "$2", "memory");
            __asm__ volatile("" : "+r"(scratchAddr) : "r"(fp)); /* DEBT(ORDER): keep the scratch address and frame value live through the light loop */
        }
        colors++;
        positions++;
        p++;
    } while (--i >= 0);
    opSetLightLevels(draw, source);
}

void opps_md_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    opParallelLights(req, thread, pool, sub, args);
}


void opps_md_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    register OpusPool *lightPool __asm__("$23") = pool; /* DEBT(REG): retain the pool across light lookups */
    OpMdDrawReq *draw = req;
    ScriptSub *source = sub;
    Vec4 *colors = draw->lightColors;
    register Vec4 *positions __asm__("$17") = draw->lightPositions; /* DEBT(REG): advance the position vector in s1 */
    u32 scratchAddr;
    u32 fp;
    const s16 *p = args + 1;
    register s32 i __asm__("$19"); /* DEBT(REG): count point lights in s3 */

    MMI_SQ_ZERO(0x0, colors);
    MMI_SQ_ZERO(0x10, colors);
    MMI_SQ_ZERO(0x20, colors);
    MMI_SQ_ZERO(0x30, colors);
    MMI_SQ_ZERO(0x0, positions);
    MMI_SQ_ZERO(0x10, positions);
    MMI_SQ_ZERO(0x20, positions);
    MMI_SQ_ZERO(0x30, positions);
    scratchAddr = 0x70003F00;
    fp = 0;
    i = 3;
    do {
        if (*p != 0) {
            register ScriptSub *t __asm__("$4") = opus_no_get(lightPool, source, *p); /* DEBT(REG): keep the target in a0 for VU loads */
            u32 v0;
            u_long128 q;

            __asm__ volatile("lqc2     $vf30, 0x90(%0)\n"
                             "sqc2     $vf30, 0x0(%1)"
                             :
                             : "r"(t), "r"(positions)
                             : "memory");
            v0 = *(u32 *)&t->params[1].w;
            __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(v0));
            v0 = 0x3D800000;
            __asm__ volatile("qmtc2.ni %0, $vf26\n"
                             "vmulx.x  $vf28, $vf28, $vf26x"
                             :
                             : "r"(v0));
            __asm__ volatile("qmfc2.ni %0, $vf28"
                             : "=r"(v0));
            *(u32 *)&positions->w = v0;
            v0 = t->data.draw.color.word;
            __asm__ volatile("pextlb   %0, $0, %1\n"
                             "pextlh   %0, $0, %0\n"
                             "qmtc2.ni %0, $vf31\n"
                             "vitof0.xyzw $vf31, $vf31"
                             : "=r"(q)
                             : "r"(v0));
            v0 = 0x3C800000;
            __asm__ volatile("qmtc2.ni %0, $vf30\n"
                             "vmulx.xyzw $vf31, $vf31, $vf30x\n"
                             "sqc2     $vf31, 0x0(%1)"
                             :
                             : "r"(v0), "r"(colors)
                             : "memory");
        }
        colors++;
        positions++;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : "+r"(scratchAddr), "+r"(fp)); /* DEBT(ORDER): keep the scratch address and frame value live through the light loop */
    opSetLightLevels(draw, source);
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
    register s16 *pA8 __asm__("$22") = t->a8.drawArgs; /* DEBT(REG): retain draw arguments in s6 across matrix calls. */
    MdcHdr *ret;

    __asm__(""); /* DEBT(ORDER): retain command, matrix and request pointers across the vector copy */
    *(u_long128 *)o->result.values[0] = OPUS_PARAM_QUAD(t->params[0]);
    __asm__(""); /* DEBT(ORDER): finish the vector copy before clearing its first word */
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
    register s16 *pA8 __asm__("$22") = t->a8.drawArgs; /* DEBT(REG): retain draw arguments in s6 across matrix calls. */
    MdcHdr *ret;

    __asm__("" :  : "r"(pC0), "r"(p100)); /* DEBT(ORDER): retain command, matrix and request pointers across the vector copy */
    *(u_long128 *)o->result.values[0] = OPUS_PARAM_QUAD(t->params[0]);
    __asm__(""); /* DEBT(ORDER): finish the vector copy before clearing its first word */
    o->result.words[0] = 0;
    opus_rt_m_chara(p80, t->characterId, t->params[0].w, arg0, t->pos, o->inBattle);
    op_mul_m(pC0, opus_local_get(arg0, t), p80);
    op_mul_m(pC0, o->m2C0, pC0);
    ret = opps_mdc_init(p100, o, arg1, t, *pA8);
    o->scratch.draw.flags |= 0x40;
    opps_mdc_point4_init(p100, arg0, arg1, t, pA8);
    arg1->packetCursor = op1_mdc_draw(ret, p100, p80, o->localMatrix, o->m2C0);
}

void *opps_mdc_init(OpMdDrawReq *a0, ScriptThread *a1, OpusPool *a2, ScriptSub *a3, s32 a4)
{
    u32 c808080;
    u32 c80;
    ScriptThread *r_a1;
    void *pC0;
    void *p40;
    register u32 v1 __asm__("$3"); /* DEBT(REG): reuse v1 for colour and draw ID */
    void *p80;
    u32 alpha;
    u32 flg;
    u32 params;
    u32 pkt;
    Chr *hd;

    c808080 = 0x808080;
    c80 = 0x80;
    r_a1 = a1;
    pC0 = r_a1->mC0;
    p40 = r_a1->m40;
    v1 = a3->data.draw.color.word;
    p80 = r_a1->m80;
    a0->color.packed = c808080;
    a0->specular = v1;
    ((u8 *)&a0->specular)[3] = 0;
    alpha = a3->data.draw.color.channel[3];
    a0->uv.packed = 0;
    a0->color.channel[3] = alpha;
    flg = a3->data.draw.flags;
    a0->textureOffsets.packed = 0;
    a0->flags = flg;
    v1 = (u32)a2->slots.workBuffer;
    params = a3->data.draw.params.word;
    *(volatile u8 *)&a0->lightLevel = c80;
    a0->baseLevel = c80;
    a0->workBuffer = (void *)v1;
    v1 = a3->data.draw.mode.drawId;
    pkt = (u32)a2->packetCursor;
    a0->x40 = params;
    *(volatile u32 *)&a0->packet = pkt;
    a0->drawId = v1;
    a0->lightPositions = (Vec4 *)p40;
    a0->localMatrix = p80;
    a0->matrix = pC0;
    a0->secondMatrix = 0;
    {
        unsigned long *pair = &a0->geometry.packed;
        *pair = 0;
    }
    __asm__("" : "+r"(a0)); /* DEBT(ORDER): clear point data before light colours */
    a0->lightColors = (Vec4 *)r_a1;
    hd = owu_chr_hd[a3->characterId];
    Ch_TextureLoadImage(hd, -1);
    Ch_TextureLoadClut(hd, -1);
    if (a4 != -1) {
        return (void *)op_oef2_a_get(a2->resources[a3->resourceIndex].effect, 4, a4);
    }
    return 0;
}

void *opps_mdc_init_notc(OpMdDrawReq *a0, ScriptThread *a1, OpusPool *a2, ScriptSub *a3, int a4)
{
    ScriptSub *r_a3 = a3;
    u32 c808080;
    OpusPool *r_a2;
    u32 spec;
    u32 c80;
    void *pC0;
    void *p40;
    void *p80;
    int r_a4;
    int neg1;
    u32 flg;
    u32 wb;
    u32 params;
    u32 pkt;
    u32 did;

    c808080 = 0x808080;
    r_a2 = a2;
    spec = r_a3->data.draw.color.word;
    c80 = 0x80;
    a0->color.packed = c808080;
    pC0 = a1->mC0;
    a0->specular = spec;
    p40 = a1->m40;
    ((u8 *)&a0->specular)[3] = 0;
    p80 = a1->m80;
    r_a4 = a4;
    spec = r_a3->data.draw.color.channel[3];
    neg1 = -1;
    a0->uv.packed = 0;
    a0->color.channel[3] = spec;
    flg = r_a3->data.draw.flags;
    a0->textureOffsets.packed = 0;
    a0->flags = flg;
    wb = (u32)r_a2->slots.workBuffer;
    params = r_a3->data.draw.params.word;
    {
        volatile OpMdDrawReq *draw = a0; /* DEBT(FAKE): forces reloads of the request */
        draw->lightLevel = c80;
        draw->workBuffer = (void *)wb;
        draw->baseLevel = c80;
    }
    a0->x40 = params;
    pkt = (u32)r_a2->packetCursor;
    did = r_a3->data.draw.mode.drawId;
    a0->packet = (u8 *)pkt;
    a0->drawId = did;
    a0->lightPositions = (Vec4 *)p40;
    a0->localMatrix = p80;
    a0->matrix = pC0;
    a0->secondMatrix = 0;
    a0->geometry.packed = 0;
    __asm__(""); /* DEBT(ORDER): clear point data before light colours */
    a0->lightColors = (Vec4 *)a1;
    if (r_a4 != neg1) {
        return op_oef2_a_get(r_a2->resources[r_a3->resourceIndex].effect, 4, r_a4);
    }
    return 0;
}

void opps_mdc_parallel4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    opParallelLights(req, thread, pool, sub, args);
}


int opps_mdc_point4_init(OpMdDrawReq *req, ScriptThread *thread, OpusPool *pool, ScriptSub *sub, const s16 *args)
{
    register OpusPool *lightPool __asm__("$23") = pool; /* DEBT(REG): retain the pool across light lookups */
    OpMdDrawReq *draw = req;
    ScriptSub *source = sub;
    Vec4 *colors = draw->lightColors;
    register Vec4 *positions __asm__("$17") = draw->lightPositions; /* DEBT(REG): advance the position vector in s1 */
    u32 scratchAddr;
    u32 fp;
    const s16 *p = args + 1;
    register s32 i __asm__("$19"); /* DEBT(REG): count point lights in s3 */

    MMI_SQ_ZERO(0x0, colors);
    MMI_SQ_ZERO(0x10, colors);
    MMI_SQ_ZERO(0x20, colors);
    MMI_SQ_ZERO(0x30, colors);
    MMI_SQ_ZERO(0x0, positions);
    MMI_SQ_ZERO(0x10, positions);
    MMI_SQ_ZERO(0x20, positions);
    MMI_SQ_ZERO(0x30, positions);
    scratchAddr = 0x70003F00;
    fp = 0;
    i = 3;
    do {
        if (*p != 0) {
            ScriptSub *t = opus_no_get(lightPool, source, *p);
            u32 v0;

            __asm__ volatile("lqc2     $vf30, 0x90(%0)\n"
                             "sqc2     $vf30, 0x0(%1)"
                             :
                             : "r"(t), "r"(positions)
                             : "memory");
            v0 = *(u32 *)&t->params[1].w;
            __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(v0));
            v0 = 0x3D800000;
            __asm__ volatile("qmtc2.ni %0, $vf26\n"
                             "vmulx.x  $vf28, $vf28, $vf26x"
                             :
                             : "r"(v0));
            __asm__ volatile("qmfc2.ni %0, $vf28"
                             : "=r"(v0));
            *(u32 *)&positions->w = v0;
            __asm__ volatile("lw       $2, 0xc8(%0)\n"
                             "pextlb   $2, $0, $2\n"
                             "pextlh   $2, $0, $2\n"
                             "qmtc2.ni $2, $vf31"
                             :
                             : "r"(t)
                             : "$2", "memory");
            __asm__ volatile("lw       $3, 0x3c(%0)\n"
                             "qmtc2.ni $3, $vf29\n"
                             "vitof0.xyzw $vf31, $vf31"
                             :
                             : "r"(t)
                             : "$3", "memory");
            v0 = 0x3B800000;
            __asm__ volatile("qmtc2.ni %0, $vf30\n"
                             "lui      $3, 0x3800\n"
                             "qmtc2.ni $3, $vf28\n"
                             "vmulx.w  $vf31, $vf31, $vf30x\n"
                             "vmulx.xyz $vf31, $vf31, $vf29x\n"
                             "vmulx.xyz $vf31, $vf31, $vf28x\n"
                             "sqc2     $vf31, 0x0(%1)"
                             :
                             : "r"(v0), "r"(colors)
                             : "$3", "memory");
        }
        colors++;
        positions++;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : "+r"(scratchAddr), "+r"(fp)); /* DEBT(ORDER): keep the scratch address and frame value live through the light loop */
    opSetLightLevels(draw, source);
}


void opp_weapon_shadow(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    u8 *packet = b->packetCursor;
    union { float f; int bits; } progress;
    int v;

    progress.f = t->params[1].xyz[1];
    v = progress.bits;

    __asm__ volatile("qmtc2.ni %0, $vf31\n"
                     "vftoi0.xyzw $vf31, $vf31"
                     :
                     : "r"(v));
    __asm__ volatile("qmfc2.ni %0, $vf31"
                     : "=r"(v));
    b->packetCursor = weaponShadowDraw(t->work.trail, v, packet, t->data.shadow.color,
                                    t->a8.trailColor, t->data.shadow.alphaMode);
}

void opp_et_ovl(ScriptThread *thread, OpusPool *pool) {
}
