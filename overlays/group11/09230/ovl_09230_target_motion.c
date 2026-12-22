#include "p6_node.h"
#include "vu0.h"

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

extern void func_01B06030(Query_09230_target_motion *);
extern void func_01B06068(Query_09230_target_motion *);
extern void func_01B060A0(IndexedQuery *);
extern void func_01B060D8(Query_09230_target_motion *);
extern void func_01B06180(Query_09230_target_motion *);

/* Project the target direction to the current travel distance. Return its original length in target.x. */
#define PROJECT_TO_DISTANCE(result, target, origin, distance) \
    __asm__ volatile ("lqc2 $vf31, 0(%0)\n\t" \
        "lqc2 $vf30, 0(%1)\n\t" \
        "vsub.xyz $vf27, $vf31, $vf30\n\t" \
        "vmul.xyz $vf28, $vf27, $vf27\n\t" \
        "vaddy.x $vf28, $vf28, $vf28y\n\t" \
        "vaddz.x $vf28, $vf28, $vf28z\n\t" \
        "vsqrt Q, $vf28x\n\tvwaitq\n\t" \
        "vaddq.x $vf28, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf28x\n\t" \
        "lqc2 $vf29, 0(%2)\n\t" \
        "vmove.w $vf27, $vf0\n\t" \
        "sqc2 $vf28, 0(%0)\n\tvwaitq\n\t" \
        "vmulq.xyz $vf27, $vf27, Q\n\t" \
        "vmulw.xyz $vf27, $vf27, $vf29w\n\t" \
        "vadd.xyz $vf27, $vf30, $vf27\n\t" \
        "sqc2 $vf27, 0(%3)" : : "r"(target), "r"(origin), "r"(distance), "r"(result) : "memory")

void func_01B04B98(Update_09230_target_motion *ctx)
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
            func_01B06030(&args.basic);
            break;
        case 1:
            args.basic.source = m->source;
            args.basic.result = target;
            func_01B06068(&args.basic);
            break;
        case 2: {
            Node_09230_target_motion *source = m->source;
            int index = m->index;
            args.indexed.source = source;
            args.indexed.index = index;
            args.indexed.result = target;
            func_01B060A0(&args.indexed);
            break;
        }
        case 3:
            args.basic.source = m->source;
            args.basic.result = target;
            func_01B060D8(&args.basic);
            break;
        case 4:
            args.basic.source = m->source;
            args.basic.result = target;
            func_01B06180(&args.basic);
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
