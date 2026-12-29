#include "shared/battle/effect_resource_nodes.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/particle/th_cst.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/short_visit.h"

extern const EgoFloat4 g_arc_start_dir;
extern const ArcDrawScale g_arc_draw_scale;
extern u8 g_ego_world_screen_mtx[];
extern u8 g_ego_packet_ptr[];

extern void KeThCp_Update(ThCpUpdate *);
extern void KeThCp_Draw(void *, void *, float *, void *, void *, unsigned long, unsigned long, float *);

static __inline__ EgoFloat4 *normalize_vec(EgoFloat4 *dst, EgoFloat4 *src)
{
    sceVu0Normalize(dst, src);
    return dst;
}

static __inline__ void call_add_bp(ParticleNode *node, EgoFloat4 *position, EgoFloat4 *direction)
{
    EgoThCstAddBp m;
    m.node = node;
    m.position = position;
    m.direction = direction;
    EgoThCst_add_bp(&m);
}

void EgoThCst_visit(EgoShortVisit *visit)
{
    u8 unused[0x40];
    EgoFloat4 direction = g_arc_start_dir;
    ThCpUpdate step;
    ArcDrawScale scale = g_arc_draw_scale;
    (void)unused;

    EgoVisitShortChildren(visit);
    if (visit->done & 1) {
        void *obj = visit->cur;
        ParticleNode *particle = obj;
        EgoBoneMat *transform;

        if (particle->flag54 & 1) {
            EgoVec *origin = particle->p44;
            call_add_bp(particle, &origin->v, &direction);
            particle->flag54 &= 0xFE;
        }
        transform = particle->p48;
        normalize_vec(&direction, &transform->base.mA0[0]);
        {
            LinkedEffectNode *target = particle->p4C;
            void *pool = particle->pool;
            struct ParticlePathTiming *timing = particle->p40;
            EgoVec *origin = particle->p44;
            direction.w = 1.0f;
            step.target = &target->node.v;
            step.pool = pool;
            step.timing = timing;
            step.position = &origin->v;
            step.direction = &direction;
            step.paths = &particle->pathState;
        }
        KeThCp_Update(&step);
        KeThCp_Draw(&particle->pathState, g_ego_world_screen_mtx, scale.v, particle->p40,
                    g_ego_packet_ptr, 0x48, 0x51801UL, &particle->f20);
    }
}
