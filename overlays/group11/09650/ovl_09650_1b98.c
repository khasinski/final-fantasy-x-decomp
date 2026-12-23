#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x9B0];
    float vec9B0[4];
    u8 pad9C0[0x10];
    float vec9D0[4];
    u8 pad9E0[0x58AC];
    int w628C;
} Ovl09650State;

extern void *D_01B00B74;
extern int D_01B0A348;
extern u8 D_01B0A350[];
extern void *D_01B0A394;
extern EffectScript D_01B0A398;
extern EffectScript D_01B0A3F8;
extern P8Motion D_01B0A458;
extern Ovl09650State *D_01B0A478;
extern void *D_01B0A480;

extern void MsEffectTerminate(int);
extern void diamond_dust_scene_cleanup(void);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(void *);
extern int particle_mgr_update(void *, void *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern int effect_script_run(EffectScript *);

void diamond_dust_script_task(void *a0)
{
    Ovl09650State *s = D_01B0A478;
    int r;

    shape_draw_work_reset();
    D_01B00B74 = D_01B0A480;
    r = effect_script_run(&D_01B0A398);
    effect_script_run(&D_01B0A3F8);
    if (r == 0) {
        copy_vec(s->vec9B0, s->vec9D0);
        effect_motion_seq_update(&D_01B0A458);
        effect_camera_update_all();
    } else {
        s->w628C = 1;
        diamond_dust_scene_cleanup();
        effect_task_free(a0);
    }
}

void diamond_dust_particle_task(void)
{
    Ovl09650State *s = D_01B0A478;

    if (particle_mgr_update(D_01B0A350, D_01B0A394) == 1 && s->w628C == 1) {
        MsEffectTerminate(D_01B0A348);
    }
}
