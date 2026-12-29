#include "shared/ego/objects.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoThCst_init, see ego_th_cst_init. */
typedef struct {
    EgoThCst *particle;
    EgoNode *parent;
    EgoThTgt *target;
    EgoVec *origin;
    struct Pool *pool;
    ParticlePathTiming *timing;
    EgoBoneMat *transform;
} ParticlePathInit;

extern EgoClass g_ego_th_cst_class; /* EgoThCst */
extern void KeThCp_Init(void *);

static __inline__ void particle_set_sources(EgoThCst *particle, EgoThTgt *target, EgoVec *origin,
                                            EgoBoneMat *transform, struct Pool *pool, ParticlePathTiming *timing)
{
    particle->target = target;
    particle->origin = origin;
    particle->transform = transform;
    particle->pool = pool;
    particle->timing = timing;
}

static __inline__ EgoThCst *particle_clear_path(EgoThCst *particle)
{
    KeThCp_Init(&particle->paths);
    return particle;
}

void EgoThCst_init(void *message)
{
    ParticlePathInit *args = message;
    EgoThCst *particle = args->particle;

    EgoAttachNode(&particle->node, args->parent, &g_ego_th_cst_class);
    particle_set_sources(particle, args->target, args->origin, args->transform, args->pool, args->timing);
    particle->flags = 0;
    particle->tintR = particle->tintG = particle->tintB = particle->tintA = 1.0f;
    particle_clear_path(particle);
}
