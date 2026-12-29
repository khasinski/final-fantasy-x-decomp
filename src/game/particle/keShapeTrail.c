/* tu_308 0x288570-0x289808: low; unk_288570 (config/tu_map.tsv) */
/* Two parts of the particle programs. The first copies the current picture to a second buffer in GS memory, by direct
 * DMA at once or as a packet in the effect draw chain. The second is a shape trail: it records the path of an object
 * in a ring of points and draws copies of an animated 2D shape along that path, with color and size changing from the
 * first copy to the last. The second trail kind takes both colors and an alpha fade. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "particle_trail.h"

typedef u32 u128 __attribute__((mode(TI)));
extern u128 g_GsEnvFrameEntry[];


void pppFrameSpriteSend(void *unused, u8 *param)
{
    s32 idx;
    void *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    SgDrawEnv *env;
    u64 f;
    u64 tex0;
    SgXyoffsetBits *xy;
    u32 x;
    s32 y;

    if (param[4] == 2) {
        return;
    }

    pkt = op_spr_alloc(0xB0);
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        SgDBuffDc *db = Sg_GetDBuffDC(&idx);
        s32 off = SG_DRAW_OFFSET(idx & 1);
        env = (SgDrawEnv *)((u8 *)db + off);
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = GS_REG_FRAME_1;

    f = env->ad.frame.data;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = GS_REG_TEX0_1;
    p64[6] = 0;
    p64[7] = GS_REG_TEX1_1;

    xy = &env->bits.xyoffset;
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    p128[9] = g_GsEnvFrameEntry[0];
    p32[28] = 0x2000;
    p32[32] = x + 0x2000;
    p32[29] = 0x1A00;
    p32[33] = y + 0x1A00;
    p32[21] = 0;
    p32[20] = 0;
    p32[34] = 0xFFFFFFFFU;
    p32[35] = 0;
    p32[26] = 0xFFFFFFFFU;
    p128[10] = g_GsEnvFrameEntry[5];
    p32[27] = 0;
    p32[25] = y;

    while (DMA_GIF_CHANNEL->chcr.word & 0x100) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(pkt);
    DMA_GIF_QWC = 0xB;
    DMA_GIF_CHANNEL->chcr.word = 0x100;
    while (DMA_GIF_CHANNEL->chcr.word & 0x100) {
    }

    op_spr_free(0xB0);
}


void pppFrameSpriteQueue(void)
{
    s32 idx;
    u8 *base = g_pppPacketPtr;
    u8 *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    SgDrawEnv *env;
    u64 f;
    u64 tex0;
    SgXyoffsetBits *xy;
    u32 x;
    s32 y;

    pkt = base + 0x10;
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        SgDBuffDc *db = Sg_GetDBuffDC(&idx);
        s32 off = SG_DRAW_OFFSET(idx & 1);
        env = (SgDrawEnv *)((u8 *)db + off);
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = GS_REG_FRAME_1;

    f = env->ad.frame.data;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = GS_REG_TEX0_1;
    p64[6] = 0;
    p64[7] = GS_REG_TEX1_1;

    xy = &env->bits.xyoffset;
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    *(u128 *)(pkt + 0x90) = g_GsEnvFrameEntry[0];
    p32[20] = 0;
    *(u128 *)(pkt + 0xA0) = g_GsEnvFrameEntry[5];
    p32[35] = 0;
    p32[27] = 0;
    p32[34] = 0xFFFFFFFF;
    p32[28] = 0x2000;
    p32[32] = x + 0x2000;
    p32[29] = 0x1A00;
    p32[33] = y + 0x1A00;
    p32[26] = 0xFFFFFFFF;
    p32[25] = y;
    p32[21] = 0;
    op_packet_add_wot((OpChain10 *)g_pppPacketPtr, 0xC, 0xF, 0);
    g_pppPacketPtr = base + 0xD0;
}


void KeShpTrail_Record(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}


/* Draws the shape n times along the ring of recorded positions, stepping a fixed distance back along the path for
 * each copy while the colour and the scale fade linearly, then advances the shape animation. */
void KeShpTrail_Draw(ScriptWork *base, ParticleTrailKey *ev, T6_PrEnt *ctx)
{
    Vec4 basis[4];
    Vec4 projected[4];
    Vec4 current;
    Vec4 previous;
    Vec4 delta;
    Vec4 next;
    Vec4 color;
    Vec4 colorStep;
    ShapeDrawWork shapeWork;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    ParticleTrail *w;
    OpShapePacket *shape;
    ShapeAnimation *anm;
    ShapeFrame *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    DISC_WORD(ShapeAnimation) *ref;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg; /* the number of copies for the fades, then the length of the current segment */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
    color.x = (c[0] * mng->scale[0]) >> 19;
    color.y = (c[1] * mng->scale[1]) >> 19;
    color.z = (c[2] * mng->scale[2]) >> 19;
    color.w = (c[3] * mng->scale[3]) >> 19;
    current.x = (ev->color[0] * mng->scale[0]) >> 19;
    current.y = (ev->color[1] * mng->scale[1]) >> 19;
    current.z = (ev->color[2] * mng->scale[2]) >> 19;
    current.w = (ev->color[3] * mng->scale[3]) >> 19;
    n = ev->copies - 1;
    seg = n;
    sceVu0SubVector(&previous, &color, &current);
    sceVu0DivVector(&colorStep, &previous, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    shapeWork.draw.flags = 0x80;
    ref = &g_PppCurrentHeapMgr->tbl[ev->id];
    shapeWork.draw.field18 = 0;
    anm = DISC_PTR(ShapeAnimation, *ref);
    ent = &anm->frames[w->frame];
    shapeWork.draw.matrix = projected;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(u32));
    shapeWork.draw.secondMatrix = 0;
    shapeWork.draw.params.otIndex = 0;
    shapeWork.draw.params.depthBias = 0;
    shape = shapePacketAt(anm, ent->offset);
    sceVu0CopyMatrix(basis, base->matrix);
    VU0_KE_SCALE_XYZ(&basis[0], &basis[0], mng->pose.scale[0]);
    VU0_KE_SCALE_XYZ(&basis[1], &basis[1], mng->pose.scale[1]);
    t = 1.0f;
    sceVu0UnitMatrix(projected);
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * dt;
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->points;
    last = w->count - 1;
    sceVu0CopyVector(&current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&previous, &current);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    sceVu0CopyVector(&next, &pts[idx]);
    sceVu0SubVector(&delta, &next, &previous);
    acc = KeVu0VecLen(&delta);
    seg = acc;
    while (1) {
        keVecToBytes(SHAPE_RGBA(shapeWork.draw), &color);
        VU0_KE_SCALE_XYZ(&projected[0], &basis[0], t);
        VU0_KE_SCALE_XYZ(&projected[1], &basis[1], t);
        keVecApplyMatrix(&projected[3], g_pppWorldViewMatrix, &current);
        VU0_MUL_MATRIX(projected, g_pppScreenMatrix, projected);
        shapeWork.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(shape, &shapeWork.draw);
        if (n == 0) {
            break;
        }
        keVecSub(&color, &color, &colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            break;
        }
        for (;;) {
            if (step <= acc) {
                keVecScale(&current, &delta, rest / seg);
                keVecAdd(&current, &previous, &current);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): leaves both loops when the ring wraps (without it 157 off) */
            }
            keVecCopy(&previous, &next);
            keVecCopy(&next, &pts[idx]);
            keVecSub(&delta, &next, &previous);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&delta);
            acc += seg;
        }
        n--;
    }
done:
    particleTrailAdvanceFrame(w, &ev->rate, ent, anm);
}


void KeShpTrail_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}

void KeShpTrailGrad_Record(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}


/* Like KeShpTrail_Draw, with 8-bit colours faded by the alpha of slot 1 and an optional first copy. */
void KeShpTrailGrad_Draw(ScriptWork *base, ParticleGradientKey *ev, T6_PrEnt *ctx)
{
    Vec4 basis[4];
    Vec4 projected[4];
    Vec4 current;
    Vec4 previous;
    Vec4 delta;
    Vec4 next;
    Vec4 color;
    Vec4 colorStep;
    ShapeDrawWork shapeWork;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    ParticleTrail *w;
    OpShapePacket *shape;
    ShapeAnimation *anm;
    ShapeFrame *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    DISC_WORD(ShapeAnimation) *ref;
    float t;
    float dt;
    float step; /* the alpha of slot 1, then the distance between copies */
    float dstep;
    float acc;
    float seg; /* the number of copies for the fades, then the length of the current segment */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
    step = c[3] * (1.0f / 16384.0f);
    color.x = (ev->startColor[0] * mng->scale[0]) >> 12;
    color.y = (ev->startColor[1] * mng->scale[1]) >> 12;
    color.z = (ev->startColor[2] * mng->scale[2]) >> 12;
    color.w = ((ev->startColor[3] * mng->scale[3]) >> 12) * step;
    current.x = (ev->endColor[0] * mng->scale[0]) >> 12;
    current.y = (ev->endColor[1] * mng->scale[1]) >> 12;
    current.z = (ev->endColor[2] * mng->scale[2]) >> 12;
    current.w = ((ev->endColor[3] * mng->scale[3]) >> 12) * step;
    n = ev->copies - 1;
    seg = n;
    sceVu0SubVector(&previous, &color, &current);
    sceVu0DivVector(&colorStep, &previous, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    shapeWork.draw.flags = 0x80;
    ref = &g_PppCurrentHeapMgr->tbl[ev->id];
    shapeWork.draw.field18 = 0;
    anm = DISC_PTR(ShapeAnimation, *ref);
    ent = &anm->frames[w->frame];
    shapeWork.draw.matrix = projected;
    shapeWork.draw.params.depthBias = 0;
    shapeWork.draw.params.otIndex = 0;
    shapeWork.draw.params.p1 = 0;
    shapeWork.draw.params.p0 = 0;
    shapeWork.draw.secondMatrix = 0;
    shape = shapePacketAt(anm, ent->offset);
    sceVu0CopyMatrix(basis, base->matrix);
    VU0_KE_SCALE_XYZ(&basis[0], &basis[0], mng->pose.scale[0]);
    VU0_KE_SCALE_XYZ(&basis[1], &basis[1], mng->pose.scale[1]);
    sceVu0UnitMatrix(projected);
    t = ev->startScale;
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->points;
    last = w->count - 1;
    sceVu0CopyVector(&current, &pts[idx]);
    idx++;
    sceVu0CopyVector(&previous, &current);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    sceVu0CopyVector(&next, &pts[idx]);
    sceVu0SubVector(&delta, &next, &previous);
    acc = KeVu0VecLen(&delta);
    seg = acc;
    if (ev->drawFirst == 0) {
        goto skip; /* DEBT(GOTO): enters the loop behind the first copy (without it 229 off) */
    }
    while (1) {
        keVecToBytes(SHAPE_RGBA(shapeWork.draw), &color);
        VU0_KE_SCALE_XYZ(&projected[0], &basis[0], t);
        VU0_KE_SCALE_XYZ(&projected[1], &basis[1], t);
        keVecApplyMatrix(&projected[3], g_pppWorldViewMatrix, &current);
        VU0_MUL_MATRIX(projected, g_pppScreenMatrix, projected);
        shapeWork.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(shape, &shapeWork.draw);
    skip:
        if (n == 0) {
            break;
        }
        keVecSub(&color, &color, &colorStep);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            break;
        }
        for (;;) {
            if (step <= acc) {
                keVecScale(&current, &delta, rest / seg);
                keVecAdd(&current, &previous, &current);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done; /* DEBT(GOTO): leaves both loops when the ring wraps (without it 138 off) */
            }
            keVecCopy(&previous, &next);
            keVecCopy(&next, &pts[idx]);
            keVecSub(&delta, &next, &previous);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&delta);
            acc += seg;
        }
        n--;
    }
done:
    particleTrailAdvanceFrame(w, &ev->rate, ent, anm);
}


void KeShpTrailGrad_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}
