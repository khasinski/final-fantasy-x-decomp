#include "vu0.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

extern u8 *g_scene_work;
extern void *g_shape_packet_buf;
extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;

extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_camera_update_all(void);
extern void diamond_dust_scene_cleanup(void);
extern void effect_task_free(void *);

void diamond_dust_script_task(void *a0)
{
    u8 *s1 = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        MMI_COPY_VEC_A3(s1 + 0x9B0, s1 + 0x9D0);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        *(int *)(s1 + 0x62B0) = 1;
        diamond_dust_scene_cleanup();
        effect_task_free(a0);
    }
}
