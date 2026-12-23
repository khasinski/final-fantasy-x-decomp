#include "model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *D_01B0BC98;

void hellfire_bezier_beams_task(P8Task *task);
void func_01B025B8(BeamPath *a0, float *a1, float *a2, float a3);
void effect_target_get_bone_pos(int a0, int a1, int a2, float *a3);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_screen_blur_start(BlurTrack *a0, int a1);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void hellfire_bezier_beams_start(void)
{
    float v00[4];
    float v10[4];
    ParticleScene9607 *w = D_01B0BC98;
    BlurTrack *blur;

    copy_vec(v10, w->ground);
    v10[1] -= 30.0f;

    effect_target_get_bone_pos(-1, 0x11, 0, v00);
    func_01B025B8(&w->beams[0], v00, v10, 90.0f);

    effect_target_get_bone_pos(-1, 0x37, 0, v00);
    func_01B025B8(&w->beams[1], v00, v10, -90.0f);

    effect_task_enqueue(effect_task_alloc(hellfire_bezier_beams_task));

    blur = &w->beamBlur;
    blur->onFinish = 0;
    blur->start = 0x3C;
    blur->delay = 2;
    blur->end = 0;
    effect_screen_blur_start(blur, 0xE);
}
