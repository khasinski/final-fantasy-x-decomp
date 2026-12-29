/* Effect 09053 (Lancet): sets up the scene; the item Soul Spring uses it too. One particle part starts at the first
 * target at once, a second one at the caster after 18 frames, and each applies its own hit result to the character it
 * stands on. Between them beam_draw.c moves four rotating shapes with trails in 20 frames from the target to
 * the caster. The effect ends when all particles are done. */
#include "rotating_beam.h"
#include "shared/particle/particle_config.h"
#include "shared/math/effect_interpolation.h"
#include "vu0.h"
#include "shared/particle/beam/beam_scene_globals.h"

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

void lancet_beam_init(void *origin, void *end, void *angles);
int effect_target_get_chr_id(int idx);
void effect_target_get_pos(int idx, float *out, int kind);
void effect_sound_seq_init(void *seq, void *res, void *cmds);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *task);
void particle_mgr_init(void *mgr, void *data, void *buf, int size);
void *particle_mgr_start(void *mgr, void *obj, int idx, float scale, int delay, int trigger, void *on_frame);
void vec3_dir_to_pitch_yaw(float *out, float *from, float *to);
void vec3_add_rotated_offset(float *rot, float *pos, float *offset);

int lancet_scene_init(void)
{
    u8 *base = g_work_mem;
    float angles[4];
    float offset[4];
    float targetPos[4];
    float casterPos[4];
    P8PppMgr *mgr;
    P8PObj *p;
    P8Task *t;

    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x40000;
    g_shape_packet_buf = base + 0x140000;
    g_beam = (Beam *)(base + 0x160000);

    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_target_get_pos(0, targetPos, 5);
    targetPos[1] -= 3.0f;
    effect_target_get_pos(-1, casterPos, 5);
    casterPos[1] -= 3.0f;

    vec3_dir_to_pitch_yaw(angles, casterPos, targetPos);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 6.0f;
    vec3_add_rotated_offset(angles, targetPos, offset);

    p = &g_target_particle;
    particle_mgr_start(mgr, p, 1, 0.07f, 0, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(p->trans.f, targetPos);
    p->rot.v.y = wrapped_angle(angles[1] + 3.1415927f);
    p->param.chr = effect_target_get_chr_id(0);

    p = &g_caster_particle;
    particle_mgr_start(mgr, p, 0, 0.06f, 0x12, 0, particle_apply_damage);
    MMI_COPY_VEC_A3(p->trans.f, casterPos);
    p->rot.v.y = angles[1];
    p->param.chr = effect_target_get_chr_id(-1);

    effect_sound_seq_init(g_beam_sound_seq, g_effect_oef2_data, g_beam_sound_cmds);
    offset[2] = 3.0f;
    vec3_add_rotated_offset(angles, casterPos, offset);
    lancet_beam_init(targetPos, casterPos, angles);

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
