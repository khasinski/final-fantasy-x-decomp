#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/short_visit.h"
#include "shared/particle/particle_tracker.h"

/* Arguments of KeThCp_Update. */
typedef struct {
    void *paths;
    EgoFloat4 *target;
    ParticlePathTiming *timing;
    void *pool;
    EgoFloat4 *position;
    EgoFloat4 *direction;
} ThCpUpdate;

extern s32 g_update_paused;                  /* pause */
extern u8 *g_ego_packet_ptr;                  /* next packet */
extern u8 g_ego_world_screen_mtx[];

extern void EgoThCst_add_bp(void *);
extern void KeThCp_Update(ThCpUpdate *);
extern void KeThCp_Draw(void *paths, void *matrix, void *scale, void *timing, u8 **packet, unsigned long alpha,
                        unsigned long test, void *color);

/* Vector helpers; each returns the vector that was written. */
static __inline__ EgoFloat4 *vec_scale(EgoFloat4 *out, EgoFloat4 *in, float factor)
{
    sceVu0ScaleVector(out, in, factor);
    return out;
}

static __inline__ EgoFloat4 *vec_normalize(EgoFloat4 *out, EgoFloat4 *in)
{
    sceVu0Normalize(out, in);
    return out;
}

/* Starts a path at `position`. */
static __inline__ void ego_th_cst_add_bp(ParticleNode *particle, EgoFloat4 *position, EgoFloat4 *direction)
{
    struct { ParticleNode *particle; EgoFloat4 *position, *direction; } m;
    m.particle = particle;
    m.position = position;
    m.direction = direction;
    EgoThCst_add_bp(&m);
}

void EgoThCst_visit(EgoShortVisit *visit)
{
    EgoFloat4 rotation[4]; /* DEBT(PADDING): never used here; the older class (shared/ego/particle/homing_path_update.inc.c) turns the direction with it */
    EgoFloat4 direction = { 0.0f, 0.0f, -1.0f, 1.0f };
    ThCpUpdate step;
    float scale[2] = { 1.0f, 13.0f / 12.0f };

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        ParticleNode *particle = (ParticleNode *)visit->cur;
        EgoFloat4 *target, *position;
        ParticlePathTiming *timing;
        void *pool;

        vec_scale(&direction, &((EgoBoneMat *)particle->transform)->base.worldMatrix[2], -1.0f);
        vec_normalize(&direction, &direction);
        direction.w = 1.0f;
        if (particle->flags & EGO_TH_START_PATH) {
            ego_th_cst_add_bp(particle, &((EgoVec *)particle->origin)->v, &direction);
            particle->flags &= ~EGO_TH_START_PATH;
        }
        target = &((LinkedEffectNode *)particle->target)->node.v;
        position = &((EgoVec *)particle->origin)->v;
        pool = particle->pool;
        timing = particle->timing;
        step.paths = &particle->pathState;
        step.target = target;
        step.pool = pool;
        step.timing = timing;
        step.position = position;
        step.direction = &direction;

        if (g_update_paused == 0) {
            KeThCp_Update(&step);
        }
        KeThCp_Draw(&particle->pathState, g_ego_world_screen_mtx, scale, particle->timing, &g_ego_packet_ptr, 0x48, 0x51801, &particle->tintR);
    }
}
