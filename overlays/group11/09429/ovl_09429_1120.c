#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
extern P8Motion g_motion_seq;
extern P8PppMgr g_particle_mgr;
extern u8 *g_ppp_packet_buf;
extern BlurTrack *g_screen_blur;
extern ParticleShake *g_screen_shake;
extern int g_caster_joint_ids[];
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(P8PppMgr *, u8 *);
extern void effect_targets_get_center_pos(void *);
extern float effect_target_get_ground_y(int);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern P8PObj *particle_obj_pool_alloc(void);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_bone_mtx_unscaled(int, int, void *);

void rainbow_main_task(P8Task *task)
{
    int r0;
    int r1;

    r0 = effect_motion_seq_update(&g_motion_seq);
    r1 = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    if (r1 == 1 && r0 == 1 && g_ray_emit_frames_left <= 0 && (g_screen_shake->flags & 0x8000) && (g_screen_blur->flags & 0x8000)) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void rainbow_emit_rays_task(void)
{
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    float vA0[4];
    float vB0[4];
    float vC0[4];
    int i;
    P8PObj *obj;

    if (g_ray_emit_delay_frames > 0) {
        g_ray_emit_delay_frames--;
        return;
    }
    if (g_ray_emit_frames_left <= 0) {
        return;
    }
    g_ray_emit_frames_left--;
    if (++g_ray_emit_interval_timer < 4) {
        return;
    }
    g_ray_emit_interval_timer = 0;

    effect_targets_get_center_pos(vA0);
    vA0[1] = effect_target_get_ground_y(0) - 12.0f;
    vB0[0] = 0.0f;
    vB0[1] = 0.0f;
    vB0[3] = 1.0f;
    effect_target_get_pos(-1, v80, 0);
    v80[1] = vA0[1];
    vec3_dir_to_pitch_yaw(v90, vA0, v80);
    sceVu0UnitMatrix(m1);
    m1[10] = 0.5f;
    sceVu0RotMatrixY(m1, m1, v90[1]);

    for (i = 0; i < 3; i++) {
        obj = particle_obj_pool_alloc();
        if (obj == 0) {
            continue;
        }
        vB0[2] = op_random(58.0f);
        sceVu0UnitMatrix(m0);
        sceVu0RotMatrixY(m0, m0, op_random(3.1415927f));
        sceVu0MulMatrix(m0, m1, m0);
        sceVu0ApplyMatrix(vC0, m0, vB0);
        particle_mgr_start(&g_particle_mgr, obj, 0, 0.2f, 0, 0, 0);
        obj->rot.v.x = op_random(0.17453294f);
        obj->rot.v.y = op_random(6.2831855f);
        obj->rot.v.z = op_random(0.17453294f);
        obj->trans.f[0] = vA0[0] + vC0[0];
        obj->trans.f[1] = vA0[1] + vC0[1];
        obj->trans.f[2] = vA0[2] + vC0[2];
    }
}

void rainbow_attach_bone_cb(P8PObj *obj)
{
    float m0[16];
    float m1[16];

    effect_target_get_bone_mtx_unscaled(-1, g_caster_joint_ids[obj->param.chr], m0);
    sceVu0UnitMatrix(m1);
    sceVu0RotMatrixZ(m1, m1, 1.5707964f);
    sceVu0MulMatrix(obj->basis.matrix[0], m0, m1);
    MMI_COPY_VEC_A3(obj->trans.f, &m0[12]);
}
