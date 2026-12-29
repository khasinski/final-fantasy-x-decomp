#include "shared/ego/objects.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoThCst_init, see ego_th_cst_init. */
typedef struct {
    ParticleNode *particle;
    EgoNode *parent;
    LinkedEffectNode *target;
    EgoVec *origin;
    struct Pool *pool;
    ParticlePathTiming *timing;
    EgoBoneMat *transform;
} ParticlePathInit;

extern EgoClass g_ego_th_cst_class; /* EgoThCst */
extern void KeThCp_Init(void *);

static __inline__ void particle_set_sources(ParticleNode *particle, LinkedEffectNode *target, EgoVec *origin,
                                            EgoBoneMat *transform, struct Pool *pool, ParticlePathTiming *timing)
{
    particle->target = target;
    particle->origin = origin;
    particle->transform = transform;
    particle->pool = pool;
    particle->timing = timing;
}

static __inline__ ParticleNode *particle_clear_path(ParticleNode *particle)
{
    KeThCp_Init(&particle->pathState);
    return particle;
}

void EgoThCst_init(void *message)
{
    ParticlePathInit *args = message;
    ParticleNode *particle = args->particle;

    EgoAttachNode((EgoNode *)particle, args->parent, &g_ego_th_cst_class);
    particle_set_sources(particle, args->target, args->origin, args->transform, args->pool, args->timing);
    particle->flags = 0;
    particle->tintR = particle->tintG = particle->tintB = particle->tintA = 1.0f;
    particle_clear_path(particle);
}
