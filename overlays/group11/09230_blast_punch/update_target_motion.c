#include "shared/ego/node/node.h"
#include "shared/ego/node/node_visit.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/ego/api.h"
#include "shared/ego/task_and_control_init.h"

typedef float Vector[4];

typedef struct {
    EgoVec base;
    Vector origin;
    Vector direction;
    float speed;
    float acceleration;
    EgoNode *source;
    int index;
    u8 mode;
    u8 finished;
} EgoGoTgt;

typedef struct {
    EgoNode *source;
    float *result;
} Query_09230_target_motion;

typedef struct {
    EgoNode *source;
    int index;
    float *result;
} IndexedQuery;

extern void EgoChr_get_bottom_pos_thunk(Query_09230_target_motion *);
extern void EgoChr_get_top_pos_thunk(Query_09230_target_motion *);

/* Project the target direction to the current travel distance. Return its original length in target.x. */
#define PROJECT_TO_DISTANCE(result, target, origin, distance) \
    OVL_POINT_AT_DISTANCE(result, target, origin, distance)

void EgoGoTgt_visit(EgoIter *ctx)
{
    Vector target;
    EgoIter sub;
    union {
        Query_09230_target_motion basic;
        IndexedQuery indexed;
    } args;
    float traveled;
    EgoVisitChildren(ctx);

    if (ctx->done & 1) {
        EgoGoTgt *m = (EgoGoTgt *)ctx->cur;
        sub.cur = m->source;
        sub.mark = ctx->mark;
        EgoVisitNode(&sub);
        switch (m->mode) {
        case 0:
            args.basic.source = m->source;
            args.basic.result = target;
            EgoChr_get_pos_thunk(&args.basic);
            break;
        case 1:
            args.basic.source = m->source;
            args.basic.result = target;
            EgoChr_get_bottom_pos_thunk(&args.basic);
            break;
        case 2: {
            EgoNode *source = m->source;
            int index = m->index;
            args.indexed.source = source;
            args.indexed.index = index;
            args.indexed.result = target;
            EgoChr_get_optpos_thunk(&args.indexed);
            break;
        }
        case 3:
            args.basic.source = m->source;
            args.basic.result = target;
            EgoChr_get_center_pos_thunk(&args.basic);
            break;
        case 4:
            args.basic.source = m->source;
            args.basic.result = target;
            EgoChr_get_top_pos_thunk(&args.basic);
            break;
        }
        m->speed += m->acceleration;
        traveled = m->direction[3] + m->speed;
        m->direction[3] = traveled;
        PROJECT_TO_DISTANCE(&m->base.v.x, target, m->origin, m->direction);
        if (traveled >= target[0]) {
            m->finished = 1;
        }
    }
}
