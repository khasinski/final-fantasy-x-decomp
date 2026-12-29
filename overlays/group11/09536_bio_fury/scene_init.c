/* Effect 09536 (Bio Fury): sets up the scene. The hits are dealt out to the targets at random and follow each other
 * every 60 frames. Each hit starts a particle effect with sound that applies its damage, one kind for targets on the
 * ground and another for flying ones, and tints the target green for a while. The map is darkened until the last hit
 * is over. */
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shade_pulse.h"
#include "shared/battle/resident_api.h"

extern unsigned char g_ovl_buf[];
extern unsigned char *g_particle_heap_buf;
extern unsigned char *g_ppp_packet_buf;
extern unsigned char g_particle_prop_ops[];
extern unsigned char g_hit_sound_cmds[];
extern P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_ovl_ctx;
extern unsigned char particle_apply_damage[];
extern P8Motion g_caster_motion_seq;
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_hit_particles[];
extern unsigned char g_effect_oef2_data[];

extern void bio_fury_main_task(P8Task *);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern int effect_target_is_flying(int);
extern int effect_targets_pick_weighted_hits(signed char *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, void *);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);
extern void effect_target_shade_pulse_start(TargetShadePulse *);

int bio_fury_scene_init(void) {
    signed char targets[16];
    int i;
    int delay;
    int end_delay;
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    TargetShadePulse *cf;
    P8Fade *f;
    P8Task *t;
    float base_f;

    p = g_ovl_buf;
    mgr = &g_ovl_mgr;
    g_ppp_packet_buf = p + 0x40000;
    g_particle_heap_buf = p;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_targets_pick_weighted_hits(targets);

    obj = g_hit_particles;
    cf = (TargetShadePulse *)(p + 0x140400);
    delay = 0;
    base_f = effect_target_get_yaw(-1);

    for (i = 0; i < g_ovl_ctx.total; i++) {
        int id = targets[i];
        float scale = (op_random_p(0.2f) + 1.0f) * 0.12f;
        void *slot;

        if (effect_target_is_flying(id) == 0) {
            particle_mgr_start(mgr, obj, 0, scale, delay, 30, particle_apply_damage);
            effect_target_get_pos(id, &obj->trans, 7);
            obj->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(mgr, obj, 1, scale, delay, 30, particle_apply_damage);
            effect_target_get_pos(id, &obj->trans, 5);
        }

        obj->rot.v.y = base_f;
        obj->param.chr = effect_target_get_chr_id(id);
        slot = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(slot, g_effect_oef2_data, g_hit_sound_cmds);
        obj->attachment = slot;

        cf->inner[0] = 0.5f;
        cf->inner[1] = 1.3f;
        cf->inner[2] = 0.5f;
        cf->inDuration = 32;
        cf->inDelay = delay + 12;
        cf->outDuration = 16;
        cf->outDelay = 58;
        cf->target = id;
        effect_target_shade_pulse_start(cf);
        g_last_target_shade_pulse = cf;

        obj++;
        delay += 60;
        cf++;
    }

    end_delay = delay - 60;
    g_caster_motion_cmds[0].arg = end_delay;
    effect_motion_seq_init(-1, &g_caster_motion_seq, (end_delay > 0) ? &g_caster_motion_cmds[0] : &g_caster_motion_cmds[1]);

    f = g_screen_fades;
    effect_screen_fade_gray_start(&f[0], 1.0f, 0.5f, 8, 0);
    f[0].end[1] = 0.7f;
    effect_screen_fade_gray_start(&f[1], 0.5f, 1.0f, 16, delay + 20);
    f[1].start[1] = 0.7f;

    effect_set_map_color_mod(1);
    t = effect_task_alloc(bio_fury_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
