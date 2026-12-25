/* Effect 09053 (Lancet): sets up the scene; the item Soul Spring uses it too. One particle part starts at the first
 * target at once, a second one at the caster after 18 frames, and each applies its own hit result to the character it
 * stands on. Between them ovl_09053_01b00f30.c moves four rotating shapes with trails in 20 frames from the target to
 * the caster. The effect ends when all particles are done. */
#include "rotating_beam.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 g_particle_prop_ops[];
extern u8 g_beam_sound_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void lancet_beam_draw_task(P8Task *);
extern void particle_apply_damage(P8PObj *);
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particle;
extern P8PObj g_target_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_work_mem[];

void lancet_beam_init(void *a0, void *a1, void *a2);
int effect_target_get_chr_id(int a0);
void effect_target_get_pos(int a0, float *a1, int a2);
void effect_sound_seq_init(void *a0, void *a1, void *a2);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *a0);
void particle_mgr_init(void *a0, void *a1, void *a2, int a3);
void *particle_mgr_start(void *a0, void *a1, int a2, float a6, int a3, int a4, void *a5);
void vec3_dir_to_pitch_yaw(float *a0, float *a1, float *a2);
void vec3_add_rotated_offset(float *a0, float *a1, float *a2);

int lancet_scene_init(void)
{
    u8 *base = g_work_mem;
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    P8PppMgr *mgr;
    P8PObj *p;
    P8Task *t;
    float ang;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_beam = (Beam *)(base + 0x160000);

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(0, v20, 5);
    v20[1] -= 3.0f;
    effect_target_get_pos(-1, v30, 5);
    v30[1] -= 3.0f;

    vec3_dir_to_pitch_yaw(v00, v30, v20);
    v10[0] = 0.0f;
    v10[1] = 0.0f;
    v10[2] = 6.0f;
    vec3_add_rotated_offset(v00, v20, v10);

    p = &g_target_particle;
    particle_mgr_start(mgr, p, 1, 0.07f, 0, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(p->trans.f, v20);
    ang = v00[1] + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    p->rot.v.y = ang;
    p->param.chr = effect_target_get_chr_id(0);

    p = &g_caster_particle;
    particle_mgr_start(mgr, p, 0, 0.06f, 0x12, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(p->trans.f, v30);
    p->rot.v.y = v00[1];
    p->param.chr = effect_target_get_chr_id(-1);

    effect_sound_seq_init(g_beam_sound_seq, g_effect_oef2_data, g_beam_sound_cmds);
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
