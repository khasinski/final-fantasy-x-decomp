/* Effect 09136 (Blizzaga; also Arctic Wind): starts the scene once the battle code lets the effect begin. A target on
 * the ground gets one particle part and, 20 frames later, a second one at ground height; a flying target gets a
 * different single part. These last two draw a model with an environment map (vu0_env_tri_draw). The damage comes at
 * particle frame 18, while the map is dimmed with a blue tint. The underwater version is 09137. */
#include "vu0.h"
#include "vector_ops.h"
#include "ffx/oef2.h"
#include "p8_effects.h"

extern u8 g_heap_base[];
extern u8 *g_env_tri_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_hit_particles[];
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_ground_ice_slot_callbacks[];
extern ScriptSlotCallback g_flying_hit_slot_callbacks[];
extern u8 g_hit_sound_cmds[];
extern P8Fade g_screen_fades[];
extern void effect_env_tri_particles_task_slow(P8Task *);
extern void blizzaga_draw_ice_outer_cb(struct ScriptWork *, int);
extern void blizzaga_draw_ice_inner_cb(struct ScriptWork *, int);
extern void effect_apply_damage_all(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern int effect_target_is_flying(int);
extern int particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_sound_seq_init(void *, void *, void *);
extern float effect_target_get_ground_y(int);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int blizzaga_scene_init(void)
{
    P8Vec pos;
    u8 *s3 = g_heap_base;
    P8PppMgr *s2;
    P8PObj *s1;
    P8Fade *fade;
    float f20;

    g_particle_heap_buf = s3;
    g_ppp_packet_buf = s3 + 0x40000;
    g_env_tri_packet_buf = s3 + 0xC0000;
    s2 = &g_particle_mgr;
    s2->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(s2, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    f20 = effect_target_get_yaw(-1);
    effect_target_get_pos(0, &pos, 5);

    if (effect_target_is_flying(0) == 0) {
        u8 *s0;

        s1 = &g_hit_particles[1];
        particle_mgr_start(s2, s1, 1, 0.4f, 0, 0x12, effect_apply_damage_all);
        copy_vec(&s1->trans, &pos);
        *(s1->rot.f + 1) = f20;
        s0 = s3 + 0x140000;
        effect_sound_seq_init(s0, &g_res_data, g_hit_sound_cmds);
        s1->attachment = s0;

        s1 = &g_hit_particles[0];
        particle_mgr_start(s2, s1, 0, 0.3f, 0x14, 0, 0);
        copy_vec(&s1->trans, &pos);
        {
            float y = effect_target_get_ground_y(0) - 0.5f;
            ScriptSlotCallback *tbl = g_ground_ice_slot_callbacks;
            *(s1->rot.f + 1) = f20;
            *(s1->trans.f + 1) = y;
            tbl[30] = blizzaga_draw_ice_outer_cb;
            s1->slotCallbacks = tbl;
            vu0_env_tri_set_rot(0.94f, 0.0f);
        }
    } else {
        u8 *s0;

        s1 = &g_hit_particles[2];
        particle_mgr_start(s2, s1, 2, 0.3f, 0, 0x12, effect_apply_damage_all);
        copy_vec(&s1->trans, &pos);
        *(s1->rot.f + 1) = f20;
        s0 = s3 + 0x140000;
        effect_sound_seq_init(s0, &g_res_data, g_hit_sound_cmds);
        {
            ScriptSlotCallback *tbl = g_flying_hit_slot_callbacks;
            s1->attachment = s0;
            tbl[30] = blizzaga_draw_ice_inner_cb;
            s1->slotCallbacks = tbl;
            vu0_env_tri_set_rot(0.0f, 0.0f);
        }
    }

    fade = &g_screen_fades[0];
    effect_screen_fade_gray_start(fade, 8, 0, 1.0f, 0.33f);
    fade->end[2] = 0.45f;
    fade = &g_screen_fades[1];
    effect_screen_fade_gray_start(fade, 0x10, 0x46, 0.33f, 1.0f);
    fade->start[2] = 0.45f;
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task_slow));
    return 0;
}
