#include "shared/ego/node/node_visit.h"
#include "shared/particle/trail/trail_effect.h"

#include "shared/battle/resident_api.h"
/* The stack slot is reused for transform visits, matrix lookup and ring queries. */
typedef union {
    EgoIter visit;
    struct {
        TrailCharacter *character;
        float *matrix;
    } lookup;
    TrailQuery query;
} TrailMessage;

extern s32 g_update_paused;
extern float g_caster_ground_y;

extern float Ch_GetScaleX(void *);
extern float Ch_GetDataScale(void *);
extern TrailModelTrace trail_trace_model_triangles;
extern void EgoRing_reserve_full_wrap(TrailReservation *);
extern void EgoRing_get_spans(TrailQuery *);
extern void EgoChr_get_root_mtx_thunk(void *);
extern void EgoStdMat_visit_thunk(EgoIter *);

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

static __inline__ float *vu0_invers(float *dst, float *src)
{
    sceVu0InversMatrix(dst, src);
    return dst;
}

static __inline__ float *vu0_apply(float *dst, float *mtx, float *src)
{
    sceVu0ApplyMatrix(dst, mtx, src);
    return dst;
}

static __inline__ float *vu0_scale(float *dst, float *src, float s)
{
    sceVu0ScaleVector(dst, src, s);
    return dst;
}

static __inline__ float *vu0_sub(float *dst, float *a, float *b)
{
    sceVu0SubVector(dst, a, b);
    return dst;
}

static __inline__ float *vu0_add(float *dst, float *a, float *b)
{
    sceVu0AddVector(dst, a, b);
    return dst;
}

static __inline__ void *vu0_copy(void *dst, float *src)
{
    sceVu0CopyVector(dst, src);
    return dst;
}

static __inline__ float *vu0_norm(float *dst, float *src)
{
    sceVu0Normalize(dst, src);
    return dst;
}

static __inline__ EgoIter *call_visit(EgoIter *msg, EgoNode *cur, u8 mark)
{
    msg->cur = cur;
    msg->mark = mark;
    EgoStdMat_visit_thunk(msg);
    return msg;
}

static __inline__ TrailReservation *call_reserve(TrailReservation *res)
{
    EgoRing_reserve_full_wrap(res);
    return res;
}

static __inline__ s32 call_trace_model(MdcHdr *model, float *dir, float *origin, float *endpoint, s32 sel)
{
    return trail_trace_model_triangles(model, dir, origin, endpoint, sel);
}

static __inline__ TrailQuery *call_get_spans(TrailQuery *q, TrailRing *ring)
{
    q->ring = ring;
    EgoRing_get_spans(q);
    return q;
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

    if (visit->done & 1) {
        TrailAttachment *trail = (TrailAttachment *)visit->cur;
        s32 selectMinimum;

        call_visit(&frame.message.visit, &trail->root->node, visit->mark);
        call_visit(&frame.message.visit, &trail->tip->node, visit->mark);

        if (g_update_paused == 0) {
            if (trail->recording != 0) {
                frame.reservation.ring = &trail->ring;
                frame.reservation.requested = 1;
                selectMinimum = 0;
                trail->hit = 0;

                switch (trail->mode) {
                case 0x1089:
                    selectMinimum = 1;
                case 0x1071:
                case 0x1088:
                case 0x108C: {
                    float f;
                    float *mat;
                    float y = trail->elapsedSquared * 30.0f;
                    frame.delta[2] = 0.0f;
                    frame.delta[1] = y;
                    frame.delta[0] = 10.0f;
                    frame.delta[3] = 1.0f;
                    vu0_apply(frame.point, (float *)trail->root->world, frame.delta);

                    {
                        TrailMessage *msg = &frame.message;
                        mat = frame.transform;
                        frame.message.lookup.character = trail->character;
                        msg->lookup.matrix = mat;
                        EgoChr_get_root_mtx_thunk(msg);
                    }

                    frame.delta[0] = 1.0f / Ch_GetDataScale(trail->character->chr);
                    f = Ch_GetScaleX(trail->character->chr);
                    frame.delta[0] = frame.delta[0] * (f * 100.0f);
                    vu0_invers(frame.inverse, mat);

                    vu0_apply(frame.endpoint, frame.inverse, frame.point);
                    vu0_scale(frame.endpoint, frame.endpoint, frame.delta[0]);
                    frame.endpoint[3] = 1.0f;

                    vu0_apply(frame.origin, frame.inverse, trail->tip->world[3]);
                    vu0_scale(frame.origin, frame.origin, frame.delta[0]);
                    frame.endpoint[3] = 1.0f;

                    vu0_sub(frame.direction, frame.endpoint, frame.origin);
                    vu0_scale(frame.direction, frame.direction, 2.0f);
                    vu0_add(frame.endpoint, frame.origin, frame.direction);

                    trail->hit = call_trace_model(
                        trail->collision, frame.direction, frame.origin, frame.endpoint, selectMinimum);
                    if (trail->hit != 0) {
                        frame.endpoint[3] = 1.0f;
                        vu0_apply(frame.point, mat, frame.endpoint);
                        frame.point[3] = 0.98f;
                    } else {
                        frame.endpoint[3] = 1.0f;
                        vu0_apply(frame.point, mat, frame.endpoint);
                        vu0_sub(frame.delta, frame.point, trail->tip->world[3]);
                        vu0_add(frame.point, trail->tip->world[3], frame.delta);
                        frame.point[3] = 1.0f;
                    }
                    break;
                }
                default: {
                    float y = trail->elapsedSquared * 30.0f;
                    frame.point[0] = 10.0f;
                    frame.point[1] = y;
                    frame.point[3] = 1.0f;
                    frame.point[2] = 0.0f;
                    vu0_apply(frame.point, (float *)trail->root->world, frame.point);
                    frame.point[1] = g_caster_ground_y;
                    frame.point[3] = 0.98f;
                    trail->hit = 1;
                    break;
                }
                }

                call_reserve(&frame.reservation);
                vu0_copy(frame.reservation.points[0], frame.point);
                vu0_sub(frame.delta, frame.point, trail->tip->world[3]);
                vu0_norm(trail->direction, frame.delta);
                trail->direction[3] = 1.0f;

                if (trail->sampleCount < 10) {
                    if ((float)trail->sampleCount * 0.1f <= trail->elapsedSquared) {
                        if (trail->hit != 0) {
                            frame.point[3] = 1.0f;
                        } else {
                            frame.point[3] = 0.0f;
                        }
                        sceVu0CopyVector(trail->samples[trail->sampleCount], frame.point);
                        trail->sampleCount++;
                    }
                }
            }

            if (g_update_paused == 0) {
                call_get_spans(&frame.message.query, &trail->ring);
                fadeTrail(&frame.message.query);

                if (g_update_paused == 0) {
                    trail->elapsed += 1.0f / 30.0f;
                    trail->elapsedSquared = trail->elapsed * trail->elapsed;
                }
            }
        }
    }
}
