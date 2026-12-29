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
    float f20[4];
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
    u8 flag54;
} EgoThCst;

#ifdef __R5900__
typedef char EgoThCstLayout[
    sizeof(EgoThCst) == sizeof(ParticleNode) &&
    offsetof(EgoThCst, pathState) == offsetof(ParticleNode, pathState) &&
    offsetof(EgoThCst, timing) == offsetof(ParticleNode, p40) &&
    offsetof(EgoThCst, origin) == offsetof(ParticleNode, p44) &&
    offsetof(EgoThCst, basis) == offsetof(ParticleNode, p48) &&
    offsetof(EgoThCst, target) == offsetof(ParticleNode, p4C) &&
    offsetof(EgoThCst, pool) == offsetof(ParticleNode, pool) &&
    offsetof(EgoThCst, flag54) == offsetof(ParticleNode, flag54) ? 1 : -1];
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
    EgoFloat4 vec = g_arc_start_dir;
    ThCpUpdate arg;
    ArcDrawScale scale = g_arc_draw_scale;
    (void)unused;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        void *object = visit->cur;
        EgoThCst *s0 = object;
        if (s0->flag54 & 1) {
            ego_th_cst_add_bp(s0, &s0->origin->node.v, &vec);
            s0->flag54 &= 0xFE;
        }
        normalize_vec(&vec, &s0->basis->base.mA0[1]);
        vec.w = 1.0f;
        arg.target = &s0->target->node.v;
        arg.pool = s0->pool;
        arg.timing = s0->timing;
        arg.position = &s0->origin->node.v;
        arg.direction = &vec;
        arg.paths = &s0->pathState;
        if (g_update_paused == 0) {
            KeThCp_Update(&arg);
        }
        KeThCp_Draw(&s0->pathState, g_ego_world_screen_mtx, scale.v, s0->timing, g_ego_packet_ptr, 0x48, 0x51801UL, s0->f20);
    }
}
