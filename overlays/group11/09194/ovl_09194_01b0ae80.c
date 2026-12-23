#include "p6_visit.h"
#include "../../trail_effect.h"

#include "ovl_resident.h"
/* The stack slot is reused for transform visits, matrix lookup and ring queries. */
typedef union {
    EgoIter visit;
    struct {
        TrailCharacter *character;
        float *matrix;
    } lookup;
    TrailQuery query;
} TrailMessage;

extern s32 D_01B00040;
extern float D_01B00688;

extern float Ch_GetScaleX(void *);
extern float Ch_GetDataScale(void *);
extern TrailModelTrace trail_trace_model_triangles;
extern void EgoRing_reserve_full_wrap(TrailReservation *);
extern void EgoRing_get_spans(TrailQuery *);
extern void func_01B0C730(void *);
extern void func_01B127C8(EgoIter *);

typedef struct {
    u8 pad00[0x40];
    float inverse[16];
    float transform[16];
    float point[4];
    TrailVector endpoint;
    TrailVector origin;
    TrailVector direction;
    float delta[4];
    u8 pad110[0x10];
    TrailMessage message;
    TrailReservation reservation;
    u8 pad144[0xC];
} TrailUpdateFrame;

static inline TrailUpdateFrame *trail_frame(TrailUpdateFrame *frame)
{
    /* DEBT(REG): Use sp as the base for the fixed stack slots passed to the helpers. */
    register TrailUpdateFrame *ptr __asm__("$29") = frame;
    /* DEBT(FAKE): Use the current stack pointer for this fixed layout at each call site. */
    __asm__("" : "+r"(ptr));
    return ptr;
}

/* A value of 1 keeps a live sample opaque. Values at or below 0.98 fade. */
static inline void fadeTrail(TrailQuery *query)
{
    s32 span, j;
    for (span = 0; span < 2; span++) {
        for (j = 0; j < query->count[span]; j++) {
            EgoFloat4 *point = (EgoFloat4 *)((uptr)j * sizeof(EgoFloat4) + (uptr)query->points[span]);
            if (point->w <= 0.98f) {
                float opacity = point->w - 0.03f;
                point->w = opacity;
                if (opacity < 0.0f) {
                    point->w = 0.0f;
                }
            }
        }
    }
}

void EgoLzrMv_visit(EgoIter *visit)
{
    TrailUpdateFrame frame;

    EgoVisitChildren(visit);

    {
        TrailUpdateFrame *tf = trail_frame(&frame);
        if (visit->done & 1) {
            TrailAttachment *trail = (TrailAttachment *)visit->cur;
            s32 selectMinimum;
            {
                TrailMessage *msg = &tf->message;
                frame.message.visit.cur = &trail->root->node;
                frame.message.visit.mark = visit->mark;
                func_01B127C8(&msg->visit);
            }

            {
                u8 stamp = visit->mark;
                TrailMessage *msg = &trail_frame(&frame)->message;
                EgoNode *node;
                /* DEBT(ORDER): Prepare the visit message before reloading the tip. */
                __asm__("" : "+r"(trail) : "r"(msg));
                node = &trail->tip->node;
                frame.message.visit.mark = stamp;
                frame.message.visit.cur = node;
                func_01B127C8(&msg->visit);
            }

            if (D_01B00040 == 0) {
                if (trail->recording != 0) {
                    frame.reservation.ring = &trail->ring;
                    frame.reservation.requested = 1;
                    selectMinimum = 0;
                    trail->hit = 0;

                    {
                        /* DEBT(REG): Keep the height calculation in f0 through the mode switch. */
                        register float height __asm__("$f0");
                        switch (trail->mode) {
                        case 0x1089:
                            selectMinimum = 1;
                        case 0x1071:
                        case 0x1088:
                        case 0x108C: {
                            float f;
                            float *mat;
                            float *dst;
                            height = trail->elapsedSquared;
                            dst = frame.point;
                            {
                                float c30 = 30.0f;
                                float *a2p;
                                void *a1p;
                                float f20;
                                a2p = frame.delta;
                                a1p = trail->root;
                                height = height * c30;
                                f20 = 1.0f;
                                {
                                    /* DEBT(REG): Hold the local X offset in f1 while multiplying the height. */
                                    register float c10 __asm__("$f1") = 10.0f;
                                    a1p = ((TrailTransform *)a1p)->world;
                                    frame.delta[2] = 0.0f;
                                    frame.delta[1] = height;
                                    frame.delta[0] = c10;
                                    /* DEBT(ORDER): Finish the XYZ stores before writing the homogeneous coordinate. */
                                    __asm__("" :  : "f"(c10));
                                }
                                frame.delta[3] = f20;
                                sceVu0ApplyMatrix(dst, a1p, a2p);
                            }

                            {
                                TrailCharacter *p0 = trail->character;
                                TrailMessage *msg;
                                mat = frame.transform;
                                msg = &frame.message;
                                frame.message.lookup.character = p0;
                                msg->lookup.matrix = mat;
                                func_01B0C730(msg);
                            }
                            frame.delta[0] = 1.0f / Ch_GetDataScale(trail->character->p58);
                            {
                                float *dest;
                                float v100_0;
                                f = Ch_GetScaleX(trail->character->p58);
                                dest = frame.inverse;
                                v100_0 = frame.delta[0];
                                /* DEBT(ORDER): Load the original X value before scaling the character extent. */
                                __asm__("" : "+r"(dest) : "f"(v100_0));
                                frame.delta[0] = v100_0 * (f * 100.0f);
                                sceVu0InversMatrix(dest, mat);
                            }
                            sceVu0ApplyMatrix(trail_frame(&frame)->endpoint, trail_frame(&frame)->inverse,
                                          trail_frame(&frame)->point);
                            {
                                float *dst = frame.endpoint;
                                float scale = frame.delta[0];
                                sceVu0ScaleVector(dst, dst, scale);
                            }
                            {
                                TrailTransform *pos = trail->tip;
                                u8 *dest = (u8 *)(trail_frame(&frame)->origin);
                                u8 *matr;
                                trail_frame(&frame)->endpoint[3] = 1.0f;
                                matr = (u8 *)(trail_frame(&frame)->inverse);
                                /* DEBT(ORDER): Prepare the matrix before taking the translation row. */
                                __asm__("" :  : "m"(frame.endpoint[3]));
                                sceVu0ApplyMatrix(dest, matr, pos->world[3]);
                            }
                            {
                                float *dst = frame.origin;
                                float scale = frame.delta[0];
                                sceVu0ScaleVector(dst, dst, scale);
                            }
                            frame.endpoint[3] = 1.0f;

                            sceVu0SubVector(trail_frame(&frame)->direction, trail_frame(&frame)->endpoint,
                                          trail_frame(&frame)->origin);
                            {
                                float *dst = frame.direction;
                                float scale = 2.0f;
                                sceVu0ScaleVector(dst, dst, scale);
                            }
                            sceVu0AddVector(trail_frame(&frame)->endpoint, trail_frame(&frame)->origin,
                                          trail_frame(&frame)->direction);

                            {
                                MdcHdr *model = trail->collision;
                                s32 selection = selectMinimum;
                                /* DEBT(ORDER): Preserve the fifth collision argument while addressing the stack vectors. */
                                __asm__("" : : "r"(selection));
                                trail->hit = trail_trace_model_triangles(model, trail_frame(&frame)->direction,
                                                            trail_frame(&frame)->origin,
                                                            trail_frame(&frame)->endpoint, selection);
                            }
                            if (trail->hit != 0) {
                                frame.endpoint[3] = 1.0f;
                                sceVu0ApplyMatrix(trail_frame(&frame)->point, mat, trail_frame(&frame)->endpoint);
                                frame.point[3] = 0.98f;
                            } else {
                                frame.endpoint[3] = 1.0f;
                                sceVu0ApplyMatrix(trail_frame(&frame)->point, mat, trail_frame(&frame)->endpoint);
                                {
                                    u8 *dest = (u8 *)(trail_frame(&frame)->delta);
                                    u8 *matr = (u8 *)(trail_frame(&frame)->point);
                                    TrailTransform *pos = trail->tip;
                                    /* DEBT(ORDER): Set both vector arguments before adding the translation offset. */
                                    __asm__("" :  : "r"(matr));
                                    sceVu0SubVector(dest, matr, pos->world[3]);
                                }
                                {
                                    u8 *dest = (u8 *)(trail_frame(&frame)->point);
                                    TrailTransform *matr = trail->tip;
                                    u8 *pos = (u8 *)(trail_frame(&frame)->delta);
                                    /* DEBT(ORDER): Keep the second vector address live before selecting the tip translation. */
                                    __asm__("" :  : "r"(pos));
                                    sceVu0AddVector(dest, matr->world[3], pos);
                                }
                                frame.point[3] = 1.0f;
                            }
                            break;
                        }
                        default: {
                            float *dst = frame.point;
                            float c30 = 30.0f;
                            /* DEBT(REG): Load the default X coordinate in f2 before scaling the height. */
                            register float c10 __asm__("$f2") = 10.0f;
                            height = trail->elapsedSquared;
                            frame.point[1] = height * c30;
                            frame.point[0] = c10;
                            frame.point[3] = 1.0f;
                            frame.point[2] = 0.0f;
                            sceVu0ApplyMatrix(dst, trail->root->world, dst);
                            frame.point[1] = D_01B00688;
                            frame.point[3] = 0.98f;
                            trail->hit = 1;
                            break;
                        }
                        }
                    }
                    EgoRing_reserve_full_wrap(&trail_frame(&frame)->reservation);
                    sceVu0CopyVector(frame.reservation.points[0], trail_frame(&frame)->point);
                    {
                        u8 *dest = (u8 *)(trail_frame(&frame)->delta);
                        u8 *matr = (u8 *)(trail_frame(&frame)->point);
                        TrailTransform *pos = trail->tip;
                        /* DEBT(ORDER): Set both vector arguments before adding the translation offset. */
                        __asm__("" :  : "r"(matr));
                        sceVu0SubVector(dest, matr, pos->world[3]);
                    }
                    sceVu0Normalize(trail->direction, trail_frame(&frame)->delta);
                    trail->direction[3] = 1.0f;

                    if (trail->sampleCount < 10) {
                        if ((float)trail->sampleCount * 0.1f <= trail->elapsedSquared) {
                            if (trail->hit != 0) {
                                frame.point[3] = 1.0f;
                            } else {
                                frame.point[3] = 0.0f;
                            }
                            {
                                u32 off = (u32)trail->sampleCount * sizeof(trail->samples[0]);
                                float *src = trail_frame(&frame)->point;
                                /* DEBT(ORDER): Scale the sample index before forming the history destination. */
                                __asm__("" :  : "r"(src));
                                sceVu0CopyVector((u8 *)trail->samples + off, src);
                            }
                            trail->sampleCount++;
                        }
                    }
                }

                if (D_01B00040 == 0) {
                    frame.message.query.ring = &trail->ring;
                    EgoRing_get_spans(&trail_frame(&frame)->message.query);
                    fadeTrail(&frame.message.query);

                    if (D_01B00040 == 0) {
                        trail->elapsed += 1.0f / 30.0f;
                        trail->elapsedSquared = trail->elapsed * trail->elapsed;
                    }
                }
            }
        }
    }
}
