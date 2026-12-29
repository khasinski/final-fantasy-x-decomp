#include "shared/particle/model_particle_scene.h"
#include "vu0.h"

extern ParticleScene9607 *g_scene_work;

void hellfire_bezier_beams_task(P8Task *task);
void hellfire_bezier_beam_init(BeamPath *path, float *start, float *end, float speed);
void effect_target_get_bone_pos(int idx, int bone, void *offset, float *out);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void effect_screen_blur_start(BlurTrack *track, int frames);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void hellfire_bezier_beams_start(void)
{
    float bonePos[4];
    float target[4];
    ParticleScene9607 *scene = g_scene_work;
    BlurTrack *blur;

    copy_vec(target, scene->ground);
    target[1] -= 30.0f;

    effect_target_get_bone_pos(-1, 0x11, 0, bonePos);
    hellfire_bezier_beam_init(&scene->beams[0], bonePos, target, 90.0f);

    effect_target_get_bone_pos(-1, 0x37, 0, bonePos);
    hellfire_bezier_beam_init(&scene->beams[1], bonePos, target, -90.0f);

    effect_task_enqueue(effect_task_alloc(hellfire_bezier_beams_task));

    blur = &scene->beamBlur;
    blur->onFinish = 0;
    blur->start = 0x3C;
    blur->delay = 2;
    blur->end = 0;
    effect_screen_blur_start(blur, 0xE);
}
