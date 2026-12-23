#include "rotating_beam.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 D_01B00040[];
extern u8 D_01B00540[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void lancet_beam_draw_task(P8Task *);
extern u8 particle_apply_damage[];
extern u8 *D_01B05BA0;
extern P8PppMgr D_01B05BA8;
extern P8PObj D_01B05BF0;
extern P8PObj D_01B05D20;
extern u8 *D_01B05E50;
extern u8 *D_01B05E54;
extern u8 D_01B5BE40[];

void lancet_beam_init(void *a0, void *a1, void *a2);
int effect_target_get_chr_id(int a0);
void effect_target_get_pos(int a0, float *a1, int a2);
void effect_sound_seq_init(void *a0, void *a1, void *a2);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *a0);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void *particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float a6);
void vec3_dir_to_pitch_yaw(float *a0, float *a1, float *a2);
void vec3_add_rotated_offset(float *a0, float *a1, float *a2);

int lancet_scene_init(void)
{
    u8 *base = D_01B5BE40;
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    P8PppMgr *mgr;
    P8PObj *p;
    P8Task *t;
    float ang;

    D_01B05E50 = base;
    D_01B05E54 = base + 0x40000;
    D_01B05BA0 = base + 0x140000;
    D_01B05B58 = (Beam *)(base + 0x160000);

    mgr = &D_01B05BA8;
    mgr->cfg = P8ParticleConfig(D_01B0B670, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05E50, 0x40000);

    effect_target_get_pos(0, v20, 5);
    v20[1] -= 3.0f;
    effect_target_get_pos(-1, v30, 5);
    v30[1] -= 3.0f;

    vec3_dir_to_pitch_yaw(v00, v30, v20);
    v10[0] = 0.0f;
    v10[1] = 0.0f;
    v10[2] = 6.0f;
    vec3_add_rotated_offset(v00, v20, v10);

    p = &D_01B05D20;
    particle_mgr_start(mgr, p, 1, 0, 0, particle_apply_damage, 0.07f);
    MMI_COPY_VEC_A3(p->trans.f, v20);
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    p->rot.v.y = ang;
    p->param.chr = effect_target_get_chr_id(0);

    p = &D_01B05BF0;
    particle_mgr_start(mgr, p, 0, 0x12, 0, particle_apply_damage, 0.06f);
    MMI_COPY_VEC_A3(p->trans.f, v30);
    p->rot.v.y = v00[1];
    p->param.chr = effect_target_get_chr_id(-1);

    effect_sound_seq_init(D_01B05B60, D_01B0B670, D_01B00540);
    v10[2] = 3.0f;
    vec3_add_rotated_offset(v00, v30, v10);
    lancet_beam_init(v20, v30, v00);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(lancet_beam_draw_task);
    effect_task_enqueue(t);

    t = effect_task_alloc(effect_poll_particles_and_terminate);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
