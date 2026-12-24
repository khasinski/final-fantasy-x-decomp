#include "vu0.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0xB00];
    u_long128 vB00;
    u8 padB10[0x30];
    u_long128 vB40;
    u8 padB50[0x30];
    u_long128 vB80;
    u8 padB90[0x30];
    u_long128 vBC0;
    u8 padBD0[0x90];
    u_long128 vC60;
    u8 padC70[0x10];
    u_long128 vC80;
    u8 padC90[0x10];
    u_long128 vCA0;
    u8 padCB0[0x10];
    u_long128 vCC0;
    u8 padCD0[0x20C];
    int wEDC;
} Ovl09644Work;

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;
extern Ovl09644Work *g_scene;

extern void yojimbo_summon_short_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void yojimbo_summon_short_script_task(void *s2)
{
    Ovl09644Work *s1 = g_scene;
    int s0;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (s0 == 0) {
        {
            u_long128 *dst = &s1->vB00;
            u_long128 *src = &s1->vC60;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &s1->vB40;
            u_long128 *src = &s1->vC80;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &s1->vB80;
            u_long128 *src = &s1->vCA0;
            MMI_COPY_VEC_A3(dst, src);
        }
        {
            u_long128 *dst = &s1->vBC0;
            u_long128 *src = &s1->vCC0;
            MMI_COPY_VEC_A3(dst, src);
        }
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        s1->wEDC = 1;
        yojimbo_summon_short_scene_cleanup();
        effect_task_free(s2);
    }
}
