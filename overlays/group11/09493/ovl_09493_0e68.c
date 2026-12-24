#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xD40];
    u_long128 vD40;
    u8 padD50[0x210];
    u_long128 vF60;
    u8 padF70[0x47C0];
    int w5730;
} Ovl09493Work_0e68;

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern Ovl09493Work_0e68 *g_scene_work;
extern void *g_shape_packet_buf;

extern void energy_rain_uw_cleanup_stub(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern void shape_draw_work_reset(void);
extern int effect_script_run(EffectScript *);

void energy_rain_script_task(void *a0)
{
    Ovl09493Work_0e68 *s1 = g_scene_work;
    int s0;
    int v0;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    v0 = effect_motion_seq_update(&g_caster_motion_seq);
    if (s0 != 0 && v0 != 0) {
        s1->w5730 = 1;
        energy_rain_uw_cleanup_stub();
        effect_task_free(a0);
    } else {
        MMI_COPY_VEC_A3(&s1->vD40, &s1->vF60);
    }
}
