#include "common.h"

#include "shared/battle/resident_api.h"
#include "light_pulse.h"

extern void Sg_LightSetColor(s32, float *);
extern void sceVu0InterVector(float *, float *, float *, float);
extern s32 Sg_LightSetDir(s32, float *);

/* ego_task_unlink with the task in a struct: its store stays behind the float stores in front of the call. */
static __inline__ void unlink_task(EgoTask *task)
{
    struct { EgoTask *task; } m;
    m.task = task;
    EgoListItm_unlink(&m);
}

void draws_sword_light_pulse_task(EgoTaskCall *call)
{
    float value[4];
    LightPulse *pulse = call->context;

retry:
    switch (pulse->state) {
    case 0:
        pulse->pulses = 2;
        pulse->state++;
    case 1:
        pulse->ambientBlend += 0.2f;
        if (pulse->ambientBlend >= 1.0f) {
            pulse->ambientBlend = 1.0f;
            pulse->state++;
        }
        break;
    case 2:
        pulse->ambientBlend -= 0.05f;
        if (pulse->ambientBlend <= 0.0f) {
            pulse->ambientBlend = 0.0f;
            if (pulse->pulses-- != 0) {
                pulse->state = 1;
            } else {
                pulse->state = 50;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 50:
        pulse->state = 51;
    case 51:
        {
            float step = 0.02f;
            pulse->lightBlend += step;
            pulse->ambientBlend += step;
            if (pulse->lightBlend >= 1.0f) {
                pulse->ambientBlend = 1.0f;
                pulse->lightBlend = 1.0f;
                pulse->state = 10;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 10:
        pulse->timer = 240;
        pulse->state = 11;
    case 11:
        if (pulse->timer <= 0) {
            pulse->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        {
            float step = 0.02f;
            pulse->lightBlend -= step;
            pulse->ambientBlend -= step;
            if (pulse->lightBlend <= 0.0f) {
                pulse->lightBlend = pulse->ambientBlend = 0.0f;
                unlink_task(call->task);
                pulse->state = 20000;
            }
        }
        break;
    }

    sceVu0ScaleVector(value, pulse->ambientDelta, pulse->ambientBlend);
    sceVu0AddVector(value, pulse->ambientColor, value);
    Sg_LightSetColor(3, value);

    sceVu0ScaleVector(value, pulse->light2Delta, pulse->lightBlend);
    sceVu0AddVector(value, pulse->light2Color, value);
    Sg_LightSetColor(2, value);

    sceVu0ScaleVector(value, pulse->light1Delta, pulse->lightBlend);
    sceVu0AddVector(value, pulse->light1Color, value);
    Sg_LightSetColor(1, value);

    sceVu0ScaleVector(value, pulse->light0Delta, pulse->lightBlend);
    sceVu0AddVector(value, pulse->light0Color, value);
    Sg_LightSetColor(0, value);

    sceVu0InterVector(value, pulse->light2EndDir, pulse->light2StartDir, pulse->lightBlend);
    sceVu0Normalize(value, value);
    Sg_LightSetDir(2, value);

    pulse->timer--;
}
