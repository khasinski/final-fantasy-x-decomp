/* Effect 09137 (Blizzaga, underwater; also Arctic Wind): starts the scene once the battle code lets the effect begin.
 * One particle part starts at the first target, with its sounds; its ice model is drawn with an environment map by
 * vu0_env_tri_draw. The damage comes at particle frame 18, while the map is dimmed with a blue tint. The version for
 * dry land, 09136, has separate parts for targets on the ground and in the air. */
#include "ffx/oef2.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/battle/effect_api.h"

extern u8 g_heap_base[];
extern u8 *g_env_tri_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_hit_particle;
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_hit_slot_callbacks[];
extern u8 g_hit_sound_cmds[];
extern P8Fade g_screen_fades[];
extern void effect_env_tri_particles_task_slow(P8Task *);
extern void blizzaga_uw_draw_ice_cb(struct ScriptWork *, int);

extern void vu0_env_tri_set_rot(float, float);

int blizzaga_uw_scene_init(void)
{
    u8 *s0 = g_heap_base;
    P8PppMgr *particles;
    P8PObj *particle;

    g_particle_heap_buf = s0;
    g_ppp_packet_buf = s0 + 0x40000;
    g_env_tri_packet_buf = s0 + 0xC0000;
    particles = &g_particle_mgr;
    particles->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    particle = &g_hit_particle;
    particle_mgr_start(particles, particle, 0, 0.3f, 0, 0x12, effect_apply_damage_all);
    effect_target_get_pos(0, &particle->trans, 5);

    s0 = s0 + 0x140000;
    effect_sound_seq_init(s0, &g_res_data, g_hit_sound_cmds);
    {
        ScriptSlotCallback *tbl = g_hit_slot_callbacks;
        particle->attachment = s0;
        tbl[30] = blizzaga_uw_draw_ice_cb;
        particle->slotCallbacks = tbl;
        vu0_env_tri_set_rot(0.0f, 0.0f);
    }
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.33f, 8, 0);
    g_screen_fades[0].end[2] = 0.45f;
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.33f, 1.0f, 0x10, 0x46);
    g_screen_fades[1].start[2] = 0.45f;
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task_slow));
    return 0;
}
