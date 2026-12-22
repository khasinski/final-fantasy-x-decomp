/* tu_310 0x28b480-0x28d740: low; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

void pppKeLnsLpDraw(ScriptWork *base, ParticleLensMessage *msg, T6_PrEnt *ctx)
{
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);
    Qword v;
    ParticleLensUpdate req;

    if (msg->id == base->frameTime) {
        w->range += msg->rangeDelta;
        w->rangeBias = msg->rangeBias;
        w->direction.angularLimit += msg->angularDelta;
        w->directional = msg->directional;
    }
    if (w->directional != 0) {
        v.ul128 = 0;
        v.f32[2] = 1.0f;
        v.f32[3] = 1.0f;
        sceVu0ApplyMatrix(v.f32, base->m10, v.f32);
        KeVu0CopyVecXYZ(&w->direction, v.f32);
    }
    w->position[0] = base->position.vector.x;
    w->position[1] = base->position.vector.y;
    w->position[2] = base->position.vector.z;
    req.position = &base->position.vector;
    req.view = g_pppWorldViewMatrix;
    req.projection = g_pppScreenMatrix;
    req.work = w;
    KeLnsLp_Update(&req);
}

void pppKeLnsLpCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);

    KeLnsLens_InitBasis(w);
    w->direction.angularLimit = 0.0f;
    w->range = 0.0f;
}

void pppKeLnsLpCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);

    w->direction.angularLimit = 0.0f;
    w->range = 0.0f;
}

void KeLnsAttach_Msg(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    DISC_WORD(ShapeAnimation) *p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = g_PppCurrentHeapMgr->tbl + msg->idx;
            if (p != w->anim) {
                w->anim = p;
                w->cursor.elapsed = DISC_PTR(ShapeAnimation, *p)->frames[0].duration;
                w->cursor.frame.index = 0;
            }
        }
    }
}

void KeLnsAttach_Step(ScriptWork *base, ParticleAttachMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAttachDraw req;

    KeLnsAttach_Msg(base, &msg->animation, ctx);
    req.color.channel[0] = (msg->color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->color[3] * ppvMng->scale[3]) >> 12;
    req.matrix = g_pppScreenMatrix;
    req.scale = msg->scale;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    KeLnsAttach_Draw(&req, 0);
}

void KeLnsAttach_Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeLnsAttach_Init(SLOT_WORK(AttachWork, base, ctx, 0));
}

void KeLnsLine_Msg(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx) {
    KeLnsSlot *w = SLOT_WORK(KeLnsSlot, base, ctx, 0);
    DISC_WORD(ShapeAnimation) *p;

    if (msg->draw.animation.id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->draw.animation.idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = g_PppCurrentHeapMgr->tbl + msg->draw.animation.idx;
            if (p != w->anim) {
                KeLnsLine_SetShp(w, p, msg->seed);
            }
        }
        w->spacing = msg->spacing;
        w->start = msg->start;
        w->invertAlpha = msg->invertAlpha;
    }
}

void KeLnsLine_Step(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleLineDraw req;

    KeLnsLine_Msg(base, msg, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.scale = msg->draw.scale;
    req.length = msg->length;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = mgr->pose.scale;
    req.slot = SLOT_WORK(void, base, ctx, 0);
    KeLnsLine_Draw(&req, 0);
}

void KeLnsLine_Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeLnsSlot *w = SLOT_WORK(KeLnsSlot, base, ctx, 0);

    KeLnsLine_Init(w);
    w->count = 4;
}

void KeLnsStretch_Msg(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    DISC_WORD(ShapeAnimation) *p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = g_PppCurrentHeapMgr->tbl + msg->idx;
            if (p != w->anim) {
                KeLnsAttach_SetShp(w, p);
            }
        }
    }
}

void KeLnsStretch_Step(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedDraw req;

    KeLnsStretch_Msg(base, &msg->draw.animation, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.duration = msg->duration;
    req.mode = msg->mode;
    req.scale = msg->draw.scale;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    KeLnsStretch_Draw(&req, 0);
}

void KeLnsStretch_Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeLnsStretch_Init(SLOT_WORK(AttachWork, base, ctx, 0));
}

void KeLnsScale_Msg(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    DISC_WORD(ShapeAnimation) *p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = g_PppCurrentHeapMgr->tbl + msg->idx;
            if (p != w->anim) {
                w->anim = p;
                w->cursor.elapsed = DISC_PTR(ShapeAnimation, *p)->frames[0].duration;
                w->cursor.frame.index = 0;
            }
        }
    }
}

void KeLnsScale_Step(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedDraw req;

    KeLnsScale_Msg(base, &msg->draw.animation, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.scale = msg->draw.scale;
    req.matrix = g_pppScreenMatrix;
    req.duration = msg->duration;
    req.mode = msg->mode;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    KeLnsScale_Draw(&req, 0);
}

void KeLnsScale_Con(ScriptWork *base, T6_PrEnt *ctx) {
    KeLnsScale_Init(SLOT_WORK(AttachWork, base, ctx, 0));
}

void pppKeLnsLpTDraw(ScriptWork *base, ParticleLensSampleMessage *msg, T6_PrEnt *ctx)
{
    ParticleLensEmitter *w;
    float v[4];

    pppKeLnsLpDraw(base, &msg->lens, ctx);
    w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);
    if (msg->sample.id == base->frameTime) {
        w->sampleWidth = msg->sample.width << 3;
        w->sampleHeight = msg->sample.height << 2;
        w->work.intervalMinusOne = msg->sample.intervalMinusOne;
    }
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(v, base->m50, v);
    sceVu0ScaleVector(w->projected.vector, v, 1.0f / v[3]);
    w->projected.stamped.frame = g_pppOtList.u.head.frame;
}


void sceVu0FTOI4Vector(void *out, void *in);
void op_spr_free(int size);

void pppKeLnsLpTOtDraw(void *context, int index, int frame)
{
    ParticleLensEmitter *w = context;
    int v0[4];
    int v10[4];
    int rect1[4];
    int rect2[4];
    GsStoreImage store_img __attribute__((aligned(16)));
    int i;
    int d0;
    int d1;
    SgDBuffDc *db;
    SgDrawBits *s1;
    int s6;
    int s7;
    int s2;
    int s5;
    int s4;
    int s0_h;
    float f20;
    u8 *p;
    int z;
    int j;
    int b8c;
    int div;

    /* DEBT(ORDER): separate the slot base from the incoming pointer for rectangle load scheduling. */
    __asm__("" : "+r"(w));
    if (w->projected.stamped.frame != g_pppOtList.u.head.frame) {
        w->work.basis.offset.intensity = 0.0f;
        return;
    }
    if (w->work.basis.offset.intensity == 0.0f) {
        return;
    }
    div = w->work.intervalMinusOne + 1;
    b8c = w->work.phase;
    i = div;
    if ((b8c % div) != (frame % div)) {
        w->work.basis.offset.intensity *= w->work.attenuation;
        return;
    }
    db = Sg_GetDBuffDC(&i);
    s1 = (i & 1) ? &db->page[1].draw[0].bits : &db->page[0].draw[0].bits;
    s6 = s1->xyoffset.OFY;
    s7 = s1->xyoffset.OFX;
    rect2[0] = s1->scissor.SCAX0;
    rect2[1] = s1->scissor.SCAY0;
    rect2[2] = s1->scissor.SCAX1;
    rect2[3] = s1->scissor.SCAY1;
    rect2[0] = s7 + (rect2[0] << 4);
    rect2[1] = s6 + (rect2[1] << 4);
    rect2[2] = s7 + ((rect2[2] + 1) << 4);
    rect2[3] = s6 + ((rect2[3] + 1) << 4);
    sceVu0FTOI4Vector(v10, w->projected.vector);
    d0 = w->sampleWidth;
    d1 = w->sampleHeight;
    rect1[0] = v10[0] - (d0 << 3);
    rect1[2] = v10[0] + (d0 << 3);
    rect1[1] = v10[1] - (d1 << 3);
    rect1[3] = v10[1] + (d1 << 3);
    if (rect1[0] < rect2[0]) {
        rect1[0] = rect2[0];
    } else if (rect1[0] > rect2[2]) {
        rect1[0] = rect2[2];
    }
    if (rect1[1] < rect2[1]) {
        rect1[1] = rect2[1];
    } else if (rect1[1] > rect2[3]) {
        rect1[1] = rect2[3];
    }
    if (rect1[2] < rect2[0]) {
        rect1[2] = rect2[0];
    } else if (rect1[2] > rect2[2]) {
        rect1[2] = rect2[2];
    }
    if (rect1[3] < rect2[1]) {
        rect1[3] = rect2[1];
    } else if (rect1[3] > rect2[3]) {
        rect1[3] = rect2[3];
    }
    s2 = (rect1[2] - rect1[0] + 0xF) >> 4;
    s5 = (rect1[3] - rect1[1] + 0xF) >> 4;
    if (s2 <= 0 || s5 <= 0) {
        w->work.basis.offset.intensity = 0.0f;
        w->work.attenuation = 0.0f;
        return;
    }
    s4 = (s2 + 7) & ~7;
    s7 = (rect1[0] - s7) >> 4;
    s0_h = (s5 + 3) & ~3;
    s6 = (rect1[1] - s6) >> 4;
    f20 = 0.0f;
    p = (u8 *)op_spr_alloc(0x3060);
    sceGsSetDefStoreImage(&store_img, s1->zbuf.ZBP << 5, s1->frame.FBW, 0x31, s7, s6, s4, s0_h);
    p += 0x60;
    FlushCache(0);
    sceGsExecStoreImage(&store_img, p);
    func_002DA610(0, 0);
    z = v10[2] >> 4;
    for (i = 0; i < s5; i++) {
        for (j = 0; j < s2; j++) {
            u32 px = p[0] | (p[1] << 8) | (p[2] << 16);
            if (px < (u32)z) {
                f20 += 1.0f;
            }
            p += 3;
        }
        p += (s4 - s2) * 3;
    }
    op_spr_free(0x3060);
    f20 /= (float)(d0 * d1);
    w->work.attenuation = f20;
    w->work.basis.offset.intensity *= f20;
}

void pppKeLnsLpTCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLensEmitter *w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);

    KeLnsLens_InitBasis(&w->work);
    w->work.direction.angularLimit = 0.0f;
    w->work.range = 0.0f;
    w->work.phase = g_KeLnsLpTPhaseCounter;
    w->sampleWidth = 0;
    w->sampleHeight = 0;
    w->work.intervalMinusOne = 2;
    pppCallbackListAdd(&g_pppOtList, &w->node, pppKeLnsLpTOtDraw, w);
    w->projected.stamped.frame = ~g_pppOtList.u.head.frame;
    g_KeLnsLpTPhaseCounter++;
}

void pppKeLnsLpTCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLensEmitter *w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);

    w->work.direction.angularLimit = 0.0f;
    w->work.range = 0.0f;
}

void pppKeLnsLpTDes(ScriptWork *base, T6_PrEnt *ctx) {
    pppCallbackListRemove(&g_pppOtList, &SLOT_WORK(ParticleLensEmitter, base, ctx, 0)->node);
}

void KeLnsAttachOt_Update(ScriptWork *base, ParticleAttachMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAttachEmitter *w = SLOT_WORK(ParticleAttachEmitter, base, ctx, 0);

    KeLnsAttach_Msg(base, &msg->animation, ctx);
    if (msg->animation.id == base->frameTime) {
        w->scale = msg->scale;
    }
    w->color.channel[0] = (msg->color[0] * ppvMng->scale[0]) >> 12;
    w->color.channel[1] = (msg->color[1] * ppvMng->scale[1]) >> 12;
    w->color.channel[2] = (msg->color[2] * ppvMng->scale[2]) >> 12;
    w->color.channel[3] = (msg->color[3] * ppvMng->scale[3]) >> 12;
    sceVu0CopyVector(w->axisScale, mgr->pose.scale);
}

void KeLnsAttachOt_Draw(void *context, int index, int frame) {
    ParticleAttachEmitter *o = context;
    ParticleAttachDraw req;

    req.work = &o->work;
    req.color.word = o->color.word;
    req.scale = o->scale;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = o->axisScale;
    KeLnsAttach_Draw(&req, 4);
}

void KeLnsAttachOt_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleAttachEmitter *w = SLOT_WORK(ParticleAttachEmitter, base, ctx, 0);

    KeLnsAttach_Init(&w->work);
    pppCallbackListAdd(&g_pppOtList, &w->node, KeLnsAttachOt_Draw, w);
}

void KeLnsAttachOt_Des(ScriptWork *base, T6_PrEnt *ctx) {
    pppCallbackListRemove(&g_pppOtList, &SLOT_WORK(ParticleAttachEmitter, base, ctx, 0)->node);
}

void KeLnsLineOt_Update(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleLineEmitter *w = SLOT_WORK(ParticleLineEmitter, base, ctx, 0);

    KeLnsLine_Msg(base, msg, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->scale = msg->draw.scale;
        w->length = msg->length;
    }
    w->color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    sceVu0CopyVector(w->axisScale, mgr->pose.scale);
}

void KeLnsLineOt_Draw(void *context, int index, int frame) {
    ParticleLineEmitter *o = context;
    ParticleLineDraw req;

    req.slot = &o->slot;
    req.length = o->length;
    req.color.word = o->color.word;
    req.scale = o->scale;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = o->axisScale;
    KeLnsLine_Draw(&req, 4);
}

void KeLnsLineOt_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLineEmitter *w = SLOT_WORK(ParticleLineEmitter, base, ctx, 0);

    KeLnsLine_Init(&w->slot);
    w->slot.count = 4;
    pppCallbackListAdd(&g_pppOtList, &w->node, KeLnsLineOt_Draw, w);
}

void KeLnsLineOt_Des(ScriptWork *base, T6_PrEnt *ctx) {
    pppCallbackListRemove(&g_pppOtList, &SLOT_WORK(ParticleLineEmitter, base, ctx, 0)->node);
}

void KeLnsStretchOt_Update(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedEmitter *w = SLOT_WORK(ParticleTimedEmitter, base, ctx, 0);

    KeLnsStretch_Msg(base, &msg->draw.animation, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->draw.scale = msg->draw.scale;
        w->duration = msg->duration;
        w->fade = msg->mode;
    }
    w->draw.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->draw.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->draw.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->draw.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    sceVu0CopyVector(w->draw.axisScale, mgr->pose.scale);
}

void KeLnsStretchOt_Draw(void *context, int index, int frame)
{
    ParticleTimedEmitter *o = context;
    ParticleTimedDraw req;

    req.work = &o->draw.work;
    req.color.word = o->draw.color.word;
    req.duration = o->duration;
    req.mode = o->fade;
    req.scale = o->draw.scale;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = o->draw.axisScale;
    KeLnsStretch_Draw(&req, 4);
}

void KeLnsStretchOt_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleTimedEmitter *w = SLOT_WORK(ParticleTimedEmitter, base, ctx, 0);

    KeLnsStretch_Init(&w->draw.work);
    pppCallbackListAdd(&g_pppOtList, &w->draw.node, KeLnsStretchOt_Draw, w);
}

void KeLnsStretchOt_Des(ScriptWork *base, T6_PrEnt *ctx) {
    pppCallbackListRemove(&g_pppOtList, &SLOT_WORK(ParticleTimedEmitter, base, ctx, 0)->draw.node);
}

void KeLnsScaleOt_Update(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAxisEmitter *w = SLOT_WORK(ParticleAxisEmitter, base, ctx, 0);

    KeLnsScale_Msg(base, &msg->draw.animation, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->draw.scale = msg->draw.scale;
        w->duration = msg->duration;
        w->mode = msg->mode;
    }
    w->draw.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->draw.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->draw.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->draw.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    sceVu0CopyVector(w->draw.axisScale, mgr->pose.scale);
}

void KeLnsScaleOt_Draw(void *context, int index, int frame)
{
    ParticleAxisEmitter *o = context;
    ParticleTimedDraw req;

    req.work = &o->draw.work;
    req.color.word = o->draw.color.word;
    req.scale = o->draw.scale;
    req.duration = o->duration;
    req.mode = o->mode;
    req.matrix = g_pppScreenMatrix;
    req.axisScale = o->draw.axisScale;
    KeLnsScale_Draw(&req, 4);
}

void KeLnsScaleOt_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleAxisEmitter *w = SLOT_WORK(ParticleAxisEmitter, base, ctx, 0);

    KeLnsScale_Init(&w->draw.work);
    pppCallbackListAdd(&g_pppOtList, &w->draw.node, KeLnsScaleOt_Draw, w);
}

void KeLnsScaleOt_Des(ScriptWork *base, T6_PrEnt *ctx) {
    pppCallbackListRemove(&g_pppOtList, &SLOT_WORK(ParticleAxisEmitter, base, ctx, 0)->draw.node);
}

typedef struct ParticleLensDeltaKey {
    s32 frameTime;
    float angularDelta;
    float rangeDelta;
} ParticleLensDeltaKey;

void KeLnsLens_DeltaStep(ScriptWork *base, ParticleLensDeltaKey *msg, T6_PrEnt *ctx)
{
    ParticleLensWork *w;
    ParticleLensDelta *d;

    if (g_pppUpdatePaused == 0) {
        d = SLOT_WORK(ParticleLensDelta, base, ctx, 0);
        w = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (base->frameTime == msg->frameTime) {
            d->angularDelta += msg->angularDelta;
            d->rangeDelta += msg->rangeDelta;
            if (base->frameTime == 0) {
                return;
            }
        }
        w->direction.angularLimit += d->angularDelta;
        w->range += d->rangeDelta;
    }
}

void KeLnsLens_DeltaCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleLensDelta *w = SLOT_WORK(ParticleLensDelta, base, ctx, 0);

    w->angularDelta = 0.0f;
    w->rangeDelta = 0.0f;
}

/* A missing target uses the shared scratch address as a sentinel. */
#define PARTICLE_NO_TARGET ((void *)&g_KeLensDummy)

#define PARTICLE_BIND_TARGET(dst, ref) \
    { \
        if ((ref)->classIndex != SCRIPT_CLASS_NONE) { \
            (dst) = scriptWorkRef(ref); \
        } else { \
            (dst) = PARTICLE_NO_TARGET; \
        } \
    }

typedef struct {
    float blend;
    Vec4 *target;
} ParticleHomingWork;

typedef union {
    Vec4 vector;
    float f[4];
    u64 d[2];
} Vec4U;

void sceVu0Normalize(void *dst, void *src);
void sceVu0InterVector(void *dst, void *a, void *b, float t);
int KeVu0RndI(void);

void pppKeHmgEff(ScriptWork *base, const ParticleHomingKey *msg, T6_PrEnt *ctx)
{
    Vec4U toward;
    Vec4U sum;
    Vec4U direction;
    ParticleHomingWork *w = SLOT_WORK(ParticleHomingWork, base, ctx, 2);

    if (base->frameTime == msg->frameTime) {
        w->blend = msg->blend;
        PARTICLE_BIND_TARGET(w->target, &msg->target);
        if (base->frameTime == 0) {
            return;
        }
    }
    if (g_pppUpdatePaused == 0 && w->target != PARTICLE_NO_TARGET) {
        Vec4 *position = SLOT_WORK(Vec4, base, ctx, 0);
        Vec4 *velocity = SLOT_WORK(Vec4, base, ctx, 1);
        float speed;

        sceVu0SubVector(&toward.vector, w->target, position);
        sceVu0Normalize(&toward.vector, &toward.vector);
        sceVu0CopyVector(&direction.vector, velocity);
        speed = KeVu0VecLen(&direction.vector);
        sceVu0Normalize(&direction.vector, &direction.vector);
        sceVu0AddVector(&sum.vector, &direction.vector, &toward.vector);
        if (sum.d[0] == 0 && sum.d[1] == 0) {
            toward.f[KeVu0RndI() % 3] += 0.05f;
        }
        sceVu0InterVector(&toward.vector, &toward.vector, &direction.vector, w->blend);
        sceVu0Normalize(&toward.vector, &toward.vector);
        sceVu0ScaleVector(&toward.vector, &toward.vector, speed);
        KeVu0CopyVecXYZ(velocity, &toward.vector);
    }
}

void pppKeHmgEffCon(void) {
}

void pppKeGrvTgt(ScriptWork *base, const ParticlePullFieldKey *msg, T6_PrEnt *ctx) {
    ParticlePullField *w;

    if (base->frameTime == msg->frameTime) {
        w = SLOT_WORK(ParticlePullField, base, ctx, 1);
        w->radius = msg->radius;
        w->center = SLOT_WORK(Vec4, base, ctx, 0);
        w->strength = msg->strength;
    }
}

void pppKeGrvTgtCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticlePullField *w = SLOT_WORK(ParticlePullField, base, ctx, 1);

    w->center = 0;
}

typedef struct {
    ParticlePullField *field;
} ParticlePullWork;

void pppKeGrvEff(ScriptWork *object, const ParticlePullKey *msg, T6_PrEnt *ctx)
{
    Vec4 delta;
    register ScriptWork *base __asm__("$7") = object; /* DEBT(REG): keep the script base in a3 across the frame check. */
    register s32 *slots __asm__("$8") = PROPERTY_SLOTS(ctx); /* DEBT(REG): retain slot offsets in t0 across target lookup. */
    ParticlePullWork *wk = (ParticlePullWork *)(base->data + slots[2]);
    s32 frame = base->frameTime;

    if (frame == msg->frameTime) {
        PARTICLE_BIND_TARGET(wk->field, &msg->target);
        if (frame == 0) {
            return;
        }
    }
    if (g_pppUpdatePaused == 0) {
        ParticlePullField *tgt = wk->field;
        if (tgt != PARTICLE_NO_TARGET) {
            Vec4 *position = (Vec4 *)(base->data + slots[0]);
            Vec4 *velocity = (Vec4 *)(base->data + slots[1]);
            float len;

            sceVu0SubVector(&delta, tgt->center, position);
            len = KeVu0VecLen(&delta);
            sceVu0Normalize(&delta, &delta);
            if (len < tgt->radius) {
                sceVu0ScaleVector(&delta, &delta, (1.0f - len / tgt->radius) * tgt->strength);
                KeVu0AddVecXYZ(velocity, velocity, &delta);
            }
        }
    }
}

void pppKeGrvEffCon(void) {
}

void pppKeHitBall(ScriptWork *base, const ParticleSphereKey *msg, T6_PrEnt *ctx) {
    ParticleSphere *w;

    if (base->frameTime == msg->frameTime) {
        w = SLOT_WORK(ParticleSphere, base, ctx, 1);
        w->center = SLOT_WORK(Vec4, base, ctx, 0);
        w->radius = msg->radius;
    }
}

void pppKeHitBallCon(void) {
}

void pppKeHitBornStep(ScriptWork *base, ParticleHitMessage *msg, T6_PrEnt *ctx)
{
    u8 *flags = SLOT_WORK(u8, base, ctx, 2);
    ParticleHit *w;
    T6_PrCls *e;
    ScriptWork *m;
    char *dst;
    Vec4 *src;

    if (*flags & PARTICLE_SPAWN_DONE) {
        return;
    }
    if (base->frameTime == msg->frameTime) {
        if (msg->option != 0) {
            *flags |= PARTICLE_SPAWN_AT_SOURCE;
        } else {
            *flags &= ~PARTICLE_SPAWN_AT_SOURCE;
        }
    }
    if (g_pppUpdatePaused == 0) {
        w = SLOT_WORK(ParticleHit, base, ctx, 1);
        if ((w->flags & PARTICLE_HIT_FOUND) && msg->target.classIndex != SCRIPT_CLASS_NONE) {
            e = SCRIPT_WORK_CLASS(&msg->target);
            if (e == 0) {
                m = 0;
            } else {
                m = pppCreatePObject(ppvMng, e);
                if (m == 0) {
                    return;
                }
                m->user = base;
            }
            src = SLOT_WORK(Vec4, base, ctx, 0);
            dst = SCRIPT_WORK_FIELD(m, &msg->target);
            if (!(*flags & PARTICLE_SPAWN_AT_SOURCE)) {
                *flags |= PARTICLE_SPAWN_DONE;
                KeVu0CopyVecXYZ(dst, &w->position);
            } else {
                KeVu0CopyVecXYZ(dst, src);
            }
        }
    }
}

void pppKeHitBornCon(ScriptWork *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u8, base, ctx, 2) = 0;
}

extern float D_005744A8;

void pppKeHitChkPxB(ScriptWork *base, ParticleHitMessage *msg, T6_PrEnt *ctx)
{
    BallLine ball;
    Vec4 offset;
    ParticleHit *hit = SLOT_WORK(ParticleHit, base, ctx, 2);
    ParticleSphere *sphere;
    Vec4 *velocity;
    Vec4 *position;

    if (hit->flags & PARTICLE_HIT_FOUND) {
        return;
    }
    if (base->frameTime == msg->frameTime) {
        PARTICLE_BIND_TARGET(hit->sphere, &msg->target);
        if (msg->option != 0) {
            hit->flags |= PARTICLE_HIT_STOP;
        }
        if (base->frameTime == 0) {
            return;
        }
    }
    if (g_pppUpdatePaused == 0) {
        sphere = hit->sphere;
        if (sphere != PARTICLE_NO_TARGET) {
            position = SLOT_WORK(Vec4, base, ctx, 0);
            velocity = SLOT_WORK(Vec4, base, ctx, 1);
            if (sphere->radius != 0.0f) {
                ball.radius = sphere->radius;
                sceVu0SubVector(&ball.origin, position, sphere->center);
                sceVu0CopyVector(&ball.displacement, velocity);
                if (KeVu0ItrsBallLine(&ball) != 0) {
                    if (!(ball.t < D_005744A8) && !(ball.t > 1.0f)) {
                        hit->flags |= PARTICLE_HIT_FOUND;
                        sceVu0ScaleVector(&offset, &ball.displacement, ball.t);
                        sceVu0AddVector(&offset, &offset, &ball.origin);
                        sceVu0AddVector(&hit->position, hit->sphere->center, &offset);
                        if (hit->flags & PARTICLE_HIT_STOP) {
                            KeVu0SubVecXYZ(velocity, &hit->position, position);
                            base->frameTime = 0xFFFF0000;
                        }
                    }
                }
            }
        }
    }
}

void pppKeHitChkPxBCon(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleHit *w = SLOT_WORK(ParticleHit, base, ctx, 2);

    w->position.w = 1.0f;
    w->flags = 0;
}

void pppKeDrct(ScriptWork *base, const ParticlePositionMessage *msg, T6_PrEnt *ctx) {
    Vec4 *position;

    if (base->frameTime == msg->frameTime) {
        position = SLOT_WORK(Vec4, base, ctx, 0);
        position->x = msg->x;
        position->y = msg->y;
        position->z = msg->z;
    }
}

void pppKeDrctCon(ScriptWork *base, T6_PrEnt *ctx)
{
    SLOT_WORK(Vec4, base, ctx, 0)->w = 1.0f;
}

typedef struct IVec4 {
    int x, y, z, w;
} __attribute__((aligned(8))) IVec4;

typedef struct ParticleRotationWork {
    u8 pad0[0x40];
    Qword rotation[4];
    IVec4 previous;
} ParticleRotationWork;

extern u_long128 g_KeMatTranslateRowIdentity;

void pppKeMatSN(ScriptWork *base, const void *unused, T6_PrEnt *ctx) {
    IVec4 t;
    IVec4 *s = SLOT_WORK(IVec4, base, ctx, 1);
    ParticleRotationWork *d = SLOT_WORK(ParticleRotationWork, base, ctx, 0);
    int x, y, z;

    x = s->x;
    t = d->previous;
    d->previous.x = x;
    y = s->y;
    d->previous.y = y;
    z = s->z;
    t.x -= x;
    t.y -= y;
    t.z -= z;
    d->previous.z = z;
    pppGetRotMatrixXYZ(d->rotation, &t.x);
    d->rotation[3].ul128 = g_KeMatTranslateRowIdentity;
}

void pppKeMatSNCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleRotationWork *w = SLOT_WORK(ParticleRotationWork, base, ctx, 0);

    w->previous.x = 0;
    w->previous.y = 0;
    w->previous.z = 0;
}

void pppKeParMatR(ScriptWork *o)
{
    ScriptWork *p = o->user;
    float rot[4][4];
    Vec4 pos;

    sceVu0Normalize(rot[0], &p->m10[0]);
    sceVu0Normalize(rot[1], &p->m10[1]);
    sceVu0Normalize(rot[2], &p->m10[2]);
    sceVu0ApplyMatrix(&pos, p->m10, &o->position.vector);
    sceVu0MulMatrix(o->m10, rot, o->m10);
    sceVu0CopyVector(&o->position.vector, &pos);
}

u32 func_002ECF38(float v);
void FlushCache(s32 mode);

void pppKeTkFadeDraw(ScriptWork *base, ParticleClutKey *key, T6_PrEnt *ctx)
{
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 0);
    ParticleClutBuffer *buf;
    u32 *dst;
    s32 pos;
    s32 i;
    u32 col1;
    u32 col0;
    float span;
    Vec4 delta;
    Vec4 cur;
    GsLoadImage image;
    V2Tex0 tex0;

    if (g_pppUpdatePaused == 0) {
        w->velocity += w->acceleration;
        w->value += w->velocity;
        if (base->frameTime == key->triggerTime) {
            w->value += key->delta.value;
            w->velocity += key->delta.velocity;
            w->acceleration += key->delta.acceleration;
        }
    }
    if (key->resIdx == 0xFFFF) {
        return;
    }
    buf = (ParticleClutBuffer *)op_spr_alloc(sizeof(ParticleClutBuffer));
    {
        ParticleClutSteps *src = &g_KeMdlClutSteps;
        register u_long128 q __asm__("$2"); /* DEBT(REG): load both palette stride quadwords through v0. */
        T6_LtRes *e;
        float f0;
        u32 idx;

        f0 = w->value;
        q = src->quad[0];
        idx = key->resIdx;
        buf->steps.quad[0] = q;
        col1 = key->startColor;
        /* DEBT(ORDER): Load the second stride quadword after the color and texture offset. */
        __asm__("" : "+r"(src), "+f"(f0) : "r"(col1));
        q = src->quad[1];
        pos = (s32)f0;
        /* DEBT(ORDER): Read the first color after converting the position. */
        __asm__("" : "+r"(key) : "r"(pos) : "memory");
        col0 = key->endColor;
        buf->steps.quad[1] = q;
        e = &g_PppCurrentHeapMgr->res[idx];
        {
            u64 packed = ((u64)e->tex0Hi << 32) | (u64)e->tex0Lo;
            __builtin_memcpy(&tex0, &packed, sizeof(tex0));
        }
    }
    if (pos < 0) {
        if (pos < -PARTICLE_CLUT_COUNT) {
            pos = -PARTICLE_CLUT_COUNT;
        }
        pos += PARTICLE_CLUT_COUNT;
        dst = buf->colors + ((pos & (PARTICLE_CLUT_COUNT - PARTICLE_CLUT_BLOCK)) + g_KeMdlClutBlockOfs[pos & (PARTICLE_CLUT_BLOCK - 1)]);
        for (i = pos; i < PARTICLE_CLUT_COUNT; i++) {
            *dst = col1;
            dst += buf->steps.step[i & (PARTICLE_CLUT_BLOCK - 1)];
        }
        span = (float)pos;
        i = 0;
        dst = buf->colors;
    } else {
        if (pos >= PARTICLE_CLUT_COUNT) {
            pos = PARTICLE_CLUT_COUNT - 1;
        }
        dst = buf->colors;
        for (i = 0; i < pos; i++) {
            *dst = col0;
            dst += buf->steps.step[i & (PARTICLE_CLUT_BLOCK - 1)];
        }
        span = (float)PARTICLE_CLUT_COUNT - (float)pos;
        pos = PARTICLE_CLUT_COUNT;
    }
    cur.x = (float)(s32)(col0 & 0xFF);
    cur.y = (float)(s32)((col0 >> 8) & 0xFF);
    cur.z = (float)(s32)((col0 >> 16) & 0xFF);
    cur.w = (float)(s32)(col0 >> 24);
    delta.x = (float)(s32)(col1 & 0xFF);
    delta.y = (float)(s32)((col1 >> 8) & 0xFF);
    delta.z = (float)(s32)((col1 >> 16) & 0xFF);
    delta.w = (float)(s32)(col1 >> 24);
    sceVu0SubVector(&delta, &delta, &cur);
    sceVu0DivVector(&delta, &delta, span);
    for (; i < pos; i++) {
        u32 c = func_002ECF38(cur.w) << 24;
        u32 gb;

        c |= func_002ECF38(cur.x);
        gb = func_002ECF38(cur.y) << 8;
        gb |= func_002ECF38(cur.z) << 16;
        *dst = c | gb;
        sceVu0AddVector(&cur, &cur, &delta);
        dst += buf->steps.step[i & (PARTICLE_CLUT_BLOCK - 1)];
    }
    sceGsSetDefLoadImage(&image, (u16)tex0.cbp, 4, (u16)tex0.cpsm, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&image, buf);
    func_002DA610(0, 0);
    op_spr_free(sizeof(ParticleClutBuffer));
}
