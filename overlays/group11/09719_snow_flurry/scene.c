/* Effect 09719 (Snow Flurry, Black Ice): Init of the scene. It starts one particle with sound per hit, 20 frames
 * apart, each on the target of that hit; the particle deals the damage itself. Flying targets get a different
 * particle than those on the ground. The scene is darkened to half until the last hit, and the shared task of 09128
 * updates the particles every frame and ends the effect. */
#include "ffx/oef2.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/resident_api.h"

extern u8 g_heap_base[];
extern u8 *g_env_tri_packet_buf;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_hit_particles[16];
extern Oef2Hdr g_res_data;
extern u8 g_particle_prop_ops[];
extern ScriptSlotCallback g_ground_hit_slot_callbacks[];
extern ScriptSlotCallback g_flying_hit_slot_callbacks[];
extern P8SeqCmd g_hit_sound_cmds[];
extern P8Targets g_targets;
extern P8Fade g_screen_fades[2];
extern void effect_env_tri_draw_shape1(struct ScriptWork *, int);
extern void effect_env_tri_draw_shape8(struct ScriptWork *, int);
extern void effect_env_tri_particles_task(P8Task *);
extern void particle_apply_damage(P8PObj *);

extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int effect_targets_pick_weighted_hits(s8 *);
extern float effect_target_get_yaw(int);
extern int effect_target_is_flying(int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_target_get_pos(int, void *, int);
extern int effect_target_get_chr_id(int);
extern void effect_sound_seq_init(P8SoundSequence *, void *, P8SeqCmd *);
extern void vu0_env_tri_set_rot(float, float);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int snow_flurry_scene_init(void)
{
    s8 order[16];
    u8 *heap = g_heap_base;
    P8PppMgr *mgr;
    P8PObj *obj;
    int i;
    int delay = 0;
    float heading;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_env_tri_packet_buf = heap + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = op_oef2_a_get(&g_res_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(order);
    obj = g_hit_particles;
    heading = effect_target_get_yaw(-1);
    g_ground_hit_slot_callbacks[10] = effect_env_tri_draw_shape1;
    g_flying_hit_slot_callbacks[13] = effect_env_tri_draw_shape8;

    for (i = 0; i < g_targets.total; i++) {
        int slot = order[i];
        float scale = op_random_p(0.2f) * 0.2f + 0.2f;
        P8HitSound *hit;

        if (effect_target_is_flying(slot) == 0) {
            particle_mgr_start(mgr, obj, 0, scale, delay, 0x14, particle_apply_damage);
            effect_target_get_pos(slot, obj->trans.f, 7);
            obj->slotCallbacks = g_ground_hit_slot_callbacks;
            obj->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(mgr, obj, 1, scale, delay, 0x14, particle_apply_damage);
            effect_target_get_pos(slot, obj->trans.f, 5);
            obj->slotCallbacks = g_flying_hit_slot_callbacks;
        }
        obj->rot.v.y = heading;
        obj->param.chr = effect_target_get_chr_id(slot);
        delay += 0x14;
        hit = (P8HitSound *)(heap + 0x1C0000) + i;
        effect_sound_seq_init(&hit->sound, &g_res_data, g_hit_sound_cmds);
        obj->attachment = &hit->sound;
        obj++;
    }

    vu0_env_tri_set_rot(-0.2f, 0.0f);
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.5f, 8, 0);
    effect_screen_fade_gray_start(&g_screen_fades[1], 0.5f, 1.0f, 0x10, delay + 0x14);
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_env_tri_particles_task));
    return 0;
}
