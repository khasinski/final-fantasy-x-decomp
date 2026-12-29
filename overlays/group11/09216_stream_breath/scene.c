/* Effect 09216 (Breath): the whole scene of a breath that sweeps over the targets. A particle stream follows bone 21
 * of the caster for 80 frames. A target gets its hit particles and its damage when the direction of that bone passes
 * over it, so the targets are hit one after the other. The effect ends when the caster's motion and the particles are
 * finished. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

typedef struct {
    P8PObj obj;                 /* 0x000 */
    Vec4 targetPos;             /* 0x130 */
    Vec4 originPos;             /* 0x140 */
    float distance;             /* 0x150 */
    s32 hit;                    /* 0x154 */
    u8 pad158[0x08];
} BreathTargetHit;

#if defined(__R5900__)
typedef char BreathTargetHitLayout[
    offsetof(BreathTargetHit, targetPos) == 0x130 &&
    offsetof(BreathTargetHit, distance) == 0x150 &&
    offsetof(BreathTargetHit, hit) == 0x154 &&
    sizeof(BreathTargetHit) == 0x160 ? 1 : -1];
#endif

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern P8Motion g_caster_motion_seq;
extern BreathTargetHit g_target_hits[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_breath_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];



void stream_breath_main_task(P8Task *task);
void stream_breath_update_targets(void);
void stream_breath_attach_mouth_cb(P8PObj *particle);

static inline void copy_vec(Vec4 *dst, Vec4 *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int stream_breath_scene_init(void)
{
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr = &g_particle_mgr;
    P8PObj *ctx;
    P8PObj *obj;
    Vec4 tmp;
    Vec4 vec10;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = &g_breath_particle;
    obj = particle_mgr_start(mgr, ctx, 1, 0.14f, 16, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v, 1);
    {
        float *scaleZ = &obj->scale.v.z;
        *scaleZ *= 1.9f;
    }
    ctx->on_tick = stream_breath_attach_mouth_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;

    effect_target_get_pos(-1, &vec10, 3);
    {
        BreathTargetHit *e = g_target_hits;
        for (i = 0; i < g_targets.count; i++, e++) {
            effect_target_get_pos(i, &e->targetPos, 3);
            copy_vec(&e->originPos, &vec10);
            sceVu0SubVector(&tmp, &vec10, &e->targetPos);
            e->distance = (float)sqrt((double)(tmp.x * tmp.x + tmp.z * tmp.z));
            e->hit = 0;
        }
    }

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(stream_breath_main_task));
    return 0;
}

void stream_breath_main_task(P8Task *task)
{
    int r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    stream_breath_update_targets();
    if (effect_motion_seq_update(&g_caster_motion_seq) == 1 && r == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void stream_breath_update_targets(void)
{
    Vec4 tmp;
    Vec4 diff;
    P8PObj *ctx = &g_breath_particle;
    int i;

    if (ctx->frame <= 0) {
        return;
    }
    {
        BreathTargetHit *e = g_target_hits;
        for (i = 0; i < g_targets.count; i++, e++) {
            if (e->hit != 1) {
                ctx->basis.matrix[3][0] = 0.0f;
                ctx->basis.matrix[3][1] = 0.0f;
                ctx->basis.matrix[3][2] = 0.0f;
                ctx->basis.matrix[3][3] = 1.0f;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = -e->distance;
                tmp.w = 1.0f;
                sceVu0ApplyMatrix(&tmp, ctx->basis.matrix, &tmp);
                sceVu0AddVector(&tmp, &tmp, &e->originPos);
                sceVu0SubVector(&diff, &tmp, &e->targetPos);
                if ((float)sqrt((double)(diff.x * diff.x + diff.z * diff.z)) < e->distance * e->distance * 0.0018f) {
                    particle_mgr_start(&g_particle_mgr, e, 0, 0.1f, 0, 0, particle_apply_damage);
                    effect_target_get_pos(i, &e->obj.trans.v, 1);
                    e->obj.param.chr = effect_target_get_chr_id(i);
                    e->hit = 1;
                }
            }
        }
    }
}

void stream_breath_attach_mouth_cb(P8PObj *particle)
{
    float mat[4][4];

    if (particle->frame >= 81) {
        particle->on_tick = 0;
        return;
    }
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, 0.095993116f);
    mat[3][2] = -3.0f;
    effect_target_get_bone_mtx_unscaled(-1, 21, particle->basis.matrix);
    sceVu0MulMatrix(particle->basis.matrix, particle->basis.matrix, mat);
    MMI_COPY_VEC_A3(&particle->trans.v, particle->basis.matrix[3]);
    particle->mode = 2;
}
