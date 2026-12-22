#include "model_particle_scene.h"

extern ParticleScene9351 *g_st_e828;
extern void g_sym_2860(P8Task *);

extern void effect_target_get_bone_pos(int, int, int, void *);
extern void g_fn_2ae0(BeamPath *, float *, float *, float);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_screen_blur_start(BlurTrack *, int);

void func_01B02CE0(void)
{
    float start[4];
    ParticleScene9351 *scene = g_st_e828;
    float *end;
    BlurTrack *blur;

    effect_target_get_bone_pos(-1, 17, 0, start);
    end = scene->groundCopy;
    g_fn_2ae0(&scene->beams[0], start, end, 90.0f);

    effect_target_get_bone_pos(-1, 55, 0, start);
    g_fn_2ae0(&scene->beams[1], start, end, -90.0f);

    effect_task_enqueue(effect_task_alloc(g_sym_2860));

    blur = &scene->beamBlur;
    blur->onFinish = 0;
    blur->start = 60;
    blur->delay = 2;
    blur->end = 0;
    effect_screen_blur_start(blur, 14);
}
