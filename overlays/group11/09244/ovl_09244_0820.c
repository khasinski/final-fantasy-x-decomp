/* Effect 09244 (Blades, Blade Shower): the caster runs up to the first target and hits it four times. This start
 * function starts the run and four hit particles with random angles and offsets around the target; the first three
 * only play the hit motion, the fourth deals the damage. The main task then sends the caster back to its battle
 * position and ends the effect. */
#include "p8_character_path.h"
#include "ffx/oef2.h"
#include "p8_effects.h"
/* EE Battle-Effect Overlay: group 0x11, file 09244 (0x01B00820..0x01B00AF4)
 * Load base: 0x01B00000, .text: 0x01B00820..0x01B00AF4 (1 function)
 */
#include "vu0.h"

#include "ovl_vec.h"
#include "externs.h"

extern u8 g_particle_prop_ops[];
extern int g_hit_particle_delay_frames[4];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern P8PObj g_hit_particles[4];
extern P8CharacterPath g_caster_paths[2];
extern P8SoundFollower g_caster_sound_follower;
extern P8PppMgr g_particle_mgr;
extern void *g_particle_heap_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void blades_main_task(void *);
extern void particle_apply_damage(void);
extern void particle_apply_hit_motion_only(void);

float op_random(float);
void particle_mgr_init(void *, void *, void *, int);
void effect_target_get_pos(int, void *, int);
void *particle_mgr_start(void *, void *, int, int, float, int, void *);
int effect_target_get_chr_id(int);
void vec3_dir_to_pitch_yaw(void *, void *, void *);
void vec3_add_rotated_offset(void *, void *, void *);
void effect_chr_path_start(P8CharacterPath *, int, void *, int, float, float, float);
void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);
void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
u8 *effect_task_alloc(void *);
void effect_task_enqueue(void *);

int blades_scene_init(void)
{
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    u8 *buf = g_work_mem;
    P8PppMgr *mgr;
    P8PObj *ctx;
    int i;
    u8 *t;

    g_particle_heap_buf = buf;
    g_ppp_packet_buf = buf + 0x40000;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = g_hit_particles;
    effect_target_get_pos(0, &v0, 1);
    for (i = 0; i < 4; i++) {
        particle_mgr_start(mgr, ctx, 0, g_hit_particle_delay_frames[i], 0.15f, 0,
                      (i == 3) ? particle_apply_damage : particle_apply_hit_motion_only);
        {
            float *vp = ctx->trans.f;
            MMI_COPY_VEC_A3(vp, &v0);
        }
        ctx->rot.v.x = op_random(6.2831855f);
        ctx->rot.v.y = op_random(6.2831855f);
        ctx->rot.v.z = op_random(6.2831855f);
        ctx->offset.v.x += op_random(4.0f);
        ctx->offset.v.y += op_random(3.0f);
        ctx->offset.v.z += op_random(4.0f);
        ctx->param.chr = effect_target_get_chr_id(0);
        ctx++;
    }

    v0.y = 0.0f;
    effect_target_get_pos(-1, &v1, 3);
    vec3_dir_to_pitch_yaw(&v2, &v1, &v0);
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 30.0f;
    v1.w = 0.0f;
    v2.x = 0.0f;
    v2.w = 0.0f;
    vec3_add_rotated_offset(&v2, &v0, &v1);

    effect_chr_path_start(&g_caster_paths[0], -1, &v0, 0x1E, 0.5f, 0.7f, 0.99f);
    g_return_started = 0;
    g_caster_paths[0].motion.done = 1;
    effect_sound_follower_start(&g_caster_sound_follower, &g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t = effect_task_alloc(blades_main_task);
    t[0x18] = 2;
    effect_task_enqueue(t);
    return 0;
}
