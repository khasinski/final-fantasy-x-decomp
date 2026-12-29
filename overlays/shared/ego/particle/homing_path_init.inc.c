#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

struct Pool;
struct ParticlePathTiming;

/* Path of particles from `origin` to `target`. */
typedef struct {
    EgoNode node;
    u32 pad1C;
    float color[4];
    u8 path[0x10];              /* Pair, see KeThCp_Init */
    struct ParticlePathTiming *timing;
    EgoVec *origin;
    EgoStdMat *transform;
    EgoNode *target;
    struct Pool *pool;
    u8 flag54;
} EgoThCst;

typedef struct {
    EgoThCst *object;
    EgoNode *parent;
    EgoNode *target;
    EgoVec *origin;
    struct Pool *pool;
    struct ParticlePathTiming *timing;
    EgoStdMat *transform;
} InitArgsB;

extern EgoClass OVL_NODE_INIT_B_VTABLE; /* EgoThCst */
extern void KeThCp_Init(void *);

static inline EgoThCst *set_path(EgoThCst *object, EgoNode *target, EgoVec *origin, EgoStdMat *transform,
                                 struct Pool *pool, struct ParticlePathTiming *timing)
{
    object->target = target;
    object->origin = origin;
    object->transform = transform;
    object->pool = pool;
    object->timing = timing;
    object->flag54 = 0;
    object->color[0] = object->color[1] = object->color[2] = object->color[3] = 1.0f;
    KeThCp_Init(object->path);
    return object;
}

void OVL_NODE_INIT_B_FUNC(InitArgsB *args)
{
    EgoThCst *object = args->object;

    EgoAttachNode(&object->node, args->parent, &OVL_NODE_INIT_B_VTABLE);
    set_path(object, args->target, args->origin, args->transform, args->pool, args->timing);
}
