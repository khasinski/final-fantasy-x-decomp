#include "p6_node.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef float Vector[4];
typedef struct Node_09230_target_motion Node_09230_target_motion;
typedef struct Update_09230_target_motion Update_09230_target_motion;
struct Node_09230_target_motion {
    EgoClass *klass;
    Node_09230_target_motion *prev, *next, *tail, *head, *parent;
    u16 count;
    u8 stamp, flags;
    u32 pad1C;
    Vector pos;
};
struct Update_09230_target_motion {
    Node_09230_target_motion *node;
    u8 dirty, stamp;
    u8 pad06[10];
};

typedef struct {
    Node_09230_target_motion base;
    Vector origin;
    Vector direction;
    float speed;
    float acceleration;
    Node_09230_target_motion *source;
    int index;
    u8 mode;
    u8 finished;
} EgoGoTgt;

typedef struct {
    Node_09230_target_motion *source;
    float *result;
} Query_09230_target_motion;

typedef struct {
    Node_09230_target_motion *source;
    int index;
    float *result;
} IndexedQuery;

extern void EgoChr_get_pos_thunk(Query_09230_target_motion *);
extern void EgoChr_get_bottom_pos_thunk(Query_09230_target_motion *);
extern void EgoChr_get_optpos_thunk(IndexedQuery *);
extern void EgoChr_get_center_pos_thunk(Query_09230_target_motion *);
extern void EgoChr_get_top_pos_thunk(Query_09230_target_motion *);

/* Project the target direction to the current travel distance. Return its original length in target.x. */
#define PROJECT_TO_DISTANCE(result, target, origin, distance) \
    OVL_POINT_AT_DISTANCE(result, target, origin, distance)

void EgoGoTgt_visit(Update_09230_target_motion *ctx)
{
    Vector target;
    Update_09230_target_motion sub;
    union {
        Query_09230_target_motion basic;
        IndexedQuery indexed;
    } args;
    float traveled;
    Node_09230_target_motion *self = ctx->node;
    if (self->stamp == ctx->stamp) {
        ctx->dirty = 0;
    } else {
        Node_09230_target_motion *child = self->head;
        while (child != self) {
            ctx->node = child;
            child = child->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = self;
        self->stamp = ctx->stamp;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        EgoGoTgt *m = (EgoGoTgt *)ctx->node;
        sub.node = m->source;
        sub.stamp = ctx->stamp;
        sub.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub);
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
            Node_09230_target_motion *source = m->source;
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
        PROJECT_TO_DISTANCE(m->base.pos, target, m->origin, m->direction);
        if (traveled >= target[0]) {
            m->finished = 1;
        }
    }
}
