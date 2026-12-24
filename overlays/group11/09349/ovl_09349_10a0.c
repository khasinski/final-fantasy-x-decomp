#include "p8_motion.h"
#include "p8_types.h"
/* 09349 main update + tail-call helper (232 B + 20 B). */

typedef struct {
    u8 pad00[0xD0];
    u8 sD0[0x10];
} Ovl09349Obj_10a0;

extern u8 g_ovl_res[];
extern P8Motion g_caster_motion_seq;
extern unsigned short g_meteor_projectile_flags;
extern int g_meteor_vibrate_delay_frames;
extern int g_hit_vibrate_delay_frames;
extern u8 g_ovl_mgr[];
extern void *g_ppp_packet_buf;

extern void effect_task_terminate_after_delay(P8Task *);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_vibrate_stream_play(void *, int, int);
extern int particle_mgr_update(void *, void *);

void meteor_strike_main_task(P8Task *task)
{
    int r;

    if (g_meteor_vibrate_delay_frames > 0) {
        g_meteor_vibrate_delay_frames--;
        if (g_meteor_vibrate_delay_frames == 0) {
            effect_vibrate_stream_play(g_ovl_res, 0, 0);
        }
    }
    if (g_hit_vibrate_delay_frames > 0) {
        g_hit_vibrate_delay_frames--;
        if (g_hit_vibrate_delay_frames == 0) {
            effect_vibrate_stream_play(g_ovl_res, 0, 1);
        }
    }
    r = effect_motion_seq_update(&g_caster_motion_seq);
    if (particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf) == 1 && (g_meteor_projectile_flags & 0x8000) && r == 1) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void meteor_strike_attach_bone92_cb(Ovl09349Obj_10a0 *obj)
{
    effect_target_get_bone_pos(-1, 92, 0, obj->sD0);
}
