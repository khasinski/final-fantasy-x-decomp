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

extern void *D_01B00D74;
extern EffectScript D_01B095A0;
extern EffectScript D_01B09600;
extern P8Motion D_01B09660;
extern P8Motion D_01B09680;
extern Ovl09632State *D_01B096A0;

extern void MsEffectTerminate(int);
extern void dark_yojimbo_summon_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void dark_yojimbo_summon_script_task(void *a0)
{
    Ovl09632State *s = D_01B096A0;
    int r;

    shape_draw_work_reset();
    D_01B00D74 = D_01B096A4;
    r = effect_script_run(&D_01B095A0);
    effect_script_run(&D_01B09600);
    if (r == 0) {
        copy_vec(s->vecB00, s->vecBE0);
        copy_vec(s->vecB40, s->vecC00);
        effect_motion_seq_update(&D_01B09660);
        effect_motion_seq_update(&D_01B09680);
        effect_camera_update_all();
    } else {
        s->wE1C = 1;
        dark_yojimbo_summon_scene_cleanup();
        effect_task_free(a0);
    }
}

void yojimbo_summon_particle_task(void)
{
    Ovl09632State *s = D_01B096A0;

    if (particle_mgr_update(D_01B09558, D_01B0959C) == 1 && s->wE1C == 1) {
        MsEffectTerminate(D_01B09550);
    }
}
