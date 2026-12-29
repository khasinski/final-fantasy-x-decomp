#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/short_visit.h"
#include "shared/battle/resident_api.h"

#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/particle/th_cst.h"

/* The lightning arc stores three typed sources where ParticleNode has
 * generic pointers. Its basis provides the second world matrix vector. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    float tint[4];
    struct {
        ParticlePath *path;
        u8 flag;
        u8 pad05[0x0B];
    } pathState;
    ParticlePathTiming *timing;
    SceneTranslation *origin;
    EgoBoneMat *basis;
    LinkedEffectNode *target;
    struct Pool *pool;
    u8 flags;
} EgoThCst;

#ifdef __R5900__
typedef char EgoThCstLayout[
    sizeof(EgoThCst) == sizeof(ParticleNode) &&
    offsetof(EgoThCst, pathState) == offsetof(ParticleNode, pathState) &&
    offsetof(EgoThCst, timing) == offsetof(ParticleNode, timing) &&
    offsetof(EgoThCst, origin) == offsetof(ParticleNode, origin) &&
    offsetof(EgoThCst, basis) == offsetof(ParticleNode, transform) &&
    offsetof(EgoThCst, target) == offsetof(ParticleNode, target) &&
    offsetof(EgoThCst, pool) == offsetof(ParticleNode, pool) &&
    offsetof(EgoThCst, flags) == offsetof(ParticleNode, flags) ? 1 : -1];
#endif

extern const EgoFloat4 g_arc_start_dir;
extern const ArcDrawScale g_arc_draw_scale;
extern int g_update_paused;
extern u8 g_ego_packet_ptr[];
extern u8 g_ego_world_screen_mtx[];

extern void KeThCp_Update(ThCpUpdate *);
extern void KeThCp_Draw(void *, void *, float *, void *, void *, unsigned long, unsigned long, float *);

static __inline__ EgoFloat4 *normalize_vec(EgoFloat4 *dst, EgoFloat4 *src)
{
    sceVu0Normalize(dst, src);
    return dst;
}

static inline void ego_th_cst_add_bp(void *node, EgoFloat4 *position, EgoFloat4 *direction)
{
    EgoThCstAddBp msg;
    msg.node = node;
    msg.position = position;
    msg.direction = direction;
    EgoThCst_add_bp(&msg);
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
        void *object = visit->cur;
        EgoThCst *emitter = object;
        if (emitter->flags & EGO_TH_START_PATH) {
            ego_th_cst_add_bp(emitter, &emitter->origin->node.v, &direction);
            emitter->flags &= 0xFE;
        }
        normalize_vec(&direction, &emitter->basis->base.worldMatrix[1]);
        direction.w = 1.0f;
        step.target = &emitter->target->node.v;
        step.pool = emitter->pool;
        step.timing = emitter->timing;
        step.position = &emitter->origin->node.v;
        step.direction = &direction;
        step.paths = &emitter->pathState;
        if (g_update_paused == 0) {
            KeThCp_Update(&step);
        }
        KeThCp_Draw(&emitter->pathState, g_ego_world_screen_mtx, scale.v, emitter->timing, g_ego_packet_ptr, 0x48, 0x51801UL, emitter->tint);
    }
}
