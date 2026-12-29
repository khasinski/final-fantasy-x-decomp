/* Effect 09218 (Breath, Nothing): the whole scene of a breath that sweeps over the targets. One particle effect
 * follows bone 21 of the caster, a second one lies on the ground below it. When the direction of that bone passes
 * over a target, the target gets hit particles and damage and is darkened for 40 frames. The effect ends when the
 * caster's motion and the particles are finished. */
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
    s32 shadeTimer;             /* 0x154 */
    s32 hit;                    /* 0x158 */
    u8 pad15C[0x04];
} ShadeBreathHit;

#if defined(__R5900__)
typedef char ShadeBreathHitLayout[
    offsetof(ShadeBreathHit, targetPos) == 0x130 &&
    offsetof(ShadeBreathHit, distance) == 0x150 &&
    offsetof(ShadeBreathHit, shadeTimer) == 0x154 &&
    offsetof(ShadeBreathHit, hit) == 0x158 &&
    sizeof(ShadeBreathHit) == 0x160 ? 1 : -1];
#endif

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern P8Motion g_caster_motion_seq;
extern ShadeBreathHit g_target_hits[];
extern P8PppMgr g_particle_mgr;
extern P8PObj g_breath_particles[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern float atan2f(float, float);


void shade_breath_main_task(P8Task *task);
int shade_breath_update_targets(void);
void shade_breath_attach_mouth_cb(P8PObj *particle);
void shade_breath_attach_ground_cb(P8PObj *particle);

static inline void copy_vec(Vec4 *dst, Vec4 *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int shade_breath_scene_init(void)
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

    ctx = &g_breath_particles[0];
    obj = particle_mgr_start(mgr, ctx, 0, 0.04f, 16, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v, 1);
    {
        float *scaleZ = &obj->scale.v.z;
        *scaleZ *= 1.9f;
    }
    ctx->on_tick = shade_breath_attach_mouth_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->attachment = p;

    ctx += 2;
    obj = particle_mgr_start(mgr, ctx, 2, 0.09f, 16, 0, 0);
    effect_target_get_pos(-1, &ctx->trans.v, 3);
    {
        float *scaleZ = &obj->scale.v.z;
        *scaleZ *= 1.2f;
    }
    ctx->on_tick = shade_breath_attach_ground_cb;

    effect_target_get_pos(-1, &vec10, 3);
    {
        ShadeBreathHit *e = g_target_hits;
        for (i = 0; i < g_targets.count; i++, e++) {
            effect_target_get_pos(i, &e->targetPos, 3);
            copy_vec(&e->originPos, &vec10);
            sceVu0SubVector(&tmp, &vec10, &e->targetPos);
            e->distance = (float)sqrt((double)(tmp.x * tmp.x + tmp.z * tmp.z));
            e->hit = 0;
        }
    }

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(shade_breath_main_task));
    return 0;
}

void shade_breath_main_task(P8Task *task)
{
    int r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    int i;

    shade_breath_update_targets();
    if (effect_motion_seq_update(&g_caster_motion_seq) == 1 && r == 1) {
        for (i = 0; i < g_targets.count; i++) {
            effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 1);
        }
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

int shade_breath_update_targets(void)
{
    Vec4 tmp;
    Vec4 diff;
    P8PObj *ctx = &g_breath_particles[0];
    int ret;
    int i;

    if (ctx->frame <= 0) {
        return 0;
    }
    ret = 1;
    {
        ShadeBreathHit *e = g_target_hits;
        for (i = 0; i < g_targets.count; i++, e++) {
            if (e->hit == 1) {
                if (e->shadeTimer > 0) {
                    if (--e->shadeTimer == 0) {
                        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 8);
                    }
                    ret = 0;
                } else if (e->shadeTimer >= -7) {
                    e->shadeTimer--;
                    ret = 0;
                }
            } else {
                ret = 0;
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
                    particle_mgr_start(&g_particle_mgr, e, 1, 0.1f, 0, 0, particle_apply_damage);
                    effect_target_get_pos(i, &e->obj.trans.v, 1);
                    e->obj.param.chr = effect_target_get_chr_id(i);
                    e->shadeTimer = 40;
                    e->hit = 1;
                    effect_target_set_shade_color(i, 0.5f, 0.5f, 0.5f, 8);
                }
            }
        }
    }
    return ret;
}

void shade_breath_attach_mouth_cb(P8PObj *particle)
{
    float mat[4][4];

    if (particle->frame >= 81) {
        particle->on_tick = 0;
        return;
    }
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, 0.095993116f);
    mat[3][2] = 3.0f;
    effect_target_get_bone_mtx_unscaled(-1, 21, particle->basis.matrix);
    sceVu0MulMatrix(particle->basis.matrix, particle->basis.matrix, mat);
    MMI_COPY_VEC_A3(&particle->trans.v, particle->basis.matrix[3]);
    particle->mode = 2;
}

void shade_breath_attach_ground_cb(P8PObj *particle)
{
    float mat[4][4];
    Vec4 in;
    Vec4 out;
    float ang;

    if (particle->frame >= 81) {
        particle->on_tick = 0;
        return;
    }
    effect_target_get_bone_mtx_unscaled(-1, 21, mat);
    in.x = -1000.0f;
    in.z = in.y = mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
    in.w = 1.0f;
    sceVu0ApplyMatrix(&out, mat, &in);
    ang = 3.1415927f - atan2f(out.z, out.x);
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    sceVu0UnitMatrix(particle->basis.matrix);
    sceVu0RotMatrixY(particle->basis.matrix, particle->basis.matrix, ang);
    effect_target_get_bone_pos(-1, 21, 0, &particle->trans.v);
    particle->trans.v.y = effect_target_get_ground_y(-1) - 0.1f;
    particle->mode = 2;
}
