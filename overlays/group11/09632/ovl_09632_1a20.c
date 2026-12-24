#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "externs.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0xB00];
    float vecB00[4];
    u8 padB10[0x30];
    float vecB40[4];
    u8 padB50[0x90];
    float vecBE0[4];
    u8 padBF0[0x10];
    float vecC00[4];
    u8 padC10[0x20C];
    int wE1C;
} Ovl09632State;

extern void *g_shape_packet_ptr;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_gate_motion_seq;
extern Ovl09632State *g_scene_work;

extern void MsEffectTerminate(int);
extern void dark_yojimbo_summon_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void dark_yojimbo_summon_script_task(void *a0)
{
    Ovl09632State *s = g_scene_work;
    int r;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    r = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (r == 0) {
        copy_vec(s->vecB00, s->vecBE0);
        copy_vec(s->vecB40, s->vecC00);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_motion_seq_update(&g_gate_motion_seq);
        effect_camera_update_all();
    } else {
        s->wE1C = 1;
        dark_yojimbo_summon_scene_cleanup();
        effect_task_free(a0);
    }
}

void yojimbo_summon_particle_task(void)
{
    Ovl09632State *s = g_scene_work;

    if (particle_mgr_update(g_particle_mgr, g_ppp_packet_buf) == 1 && s->wE1C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}
