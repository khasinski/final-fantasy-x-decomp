#include "shared/particle/model_particle_scene.h"
#include "shared/battle/effect_api.h"

extern ParticleScene9351 *g_scene_work;
extern void hellfire_bezier_beams_task(P8Task *);

extern void hellfire_bezier_beam_init(BeamPath *, float *, float *, float);

void hellfire_bezier_beams_start(void)
{
    float start[4];
    ParticleScene9351 *scene = g_scene_work;
    float *end;
    BlurTrack *blur;

    effect_target_get_bone_pos(-1, 17, 0, start);
    end = scene->groundCopy;
    hellfire_bezier_beam_init(&scene->beams[0], start, end, 90.0f);

    effect_target_get_bone_pos(-1, 55, 0, start);
    hellfire_bezier_beam_init(&scene->beams[1], start, end, -90.0f);

    effect_task_enqueue(effect_task_alloc(hellfire_bezier_beams_task));

    blur = &scene->beamBlur;
    blur->onFinish = 0;
    blur->start = 60;
    blur->delay = 2;
    blur->end = 0;
    effect_screen_blur_start(blur, 14);
}
