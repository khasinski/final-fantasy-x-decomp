#include "common.h"

#include "shared/battle/resident_api.h"
#include "light_pulse.h"

extern EgoTaskTag g_task_tag;

extern void draws_sword_light_pulse_task(EgoTaskCall *);
extern void Sg_LightGetColor(s32 idx, float *out);
extern void Sg_LightGetDir(s32 idx, float *out);

void draws_sword_light_pulse_start(LightPulse *pulse, EgoChr *caster, EgoStdMat *mat)
{
    float target_color[4];

    ego_task_init(&pulse->task, draws_sword_light_pulse_task, pulse);
    ego_task_push_back(&g_task_tag, &pulse->task);

    Sg_LightGetColor(3, pulse->ambientColor);
    target_color[0] = 0.3f;
    target_color[1] = 0.3f;
    target_color[2] = 0.3f;
    target_color[3] = 0.3f;
    sceVu0SubVector(pulse->ambientDelta, target_color, pulse->ambientColor);

    Sg_LightGetColor(2, pulse->light2Color);
    target_color[0] = 0.45f;
    target_color[1] = 0.15f;
    target_color[2] = 0.1f;
    target_color[3] = 1.0f;
    sceVu0SubVector(pulse->light2Delta, target_color, pulse->light2Color);

    Sg_LightGetColor(1, pulse->light1Color);
    target_color[0] = 0.0f;
    target_color[1] = 0.0f;
    target_color[2] = 0.0f;
    target_color[3] = 1.0f;
    sceVu0SubVector(pulse->light1Delta, target_color, pulse->light1Color);

    Sg_LightGetColor(0, pulse->light0Color);
    target_color[0] = 0.0f;
    target_color[1] = 0.0f;
    target_color[2] = 0.0f;
    target_color[3] = 1.0f;
    sceVu0SubVector(pulse->light0Delta, target_color, pulse->light0Color);

    Sg_LightGetDir(2, pulse->light2StartDir);
    sceVu0Normalize(pulse->light2StartDir, pulse->light2StartDir);

    pulse->light2EndDir[0] = 0.5f;
    pulse->light2EndDir[1] = -1.0f;
    pulse->light2EndDir[2] = 0.0f;
    pulse->light2EndDir[3] = 1.0f;
    sceVu0Normalize(pulse->light2EndDir, pulse->light2EndDir);

    pulse->ambientBlend = 0.0f;
    pulse->lightBlend = 0.0f;
    pulse->state = 0;
}
