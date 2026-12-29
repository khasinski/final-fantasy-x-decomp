#include "sparks.h"

/* A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void ego_rise_and_drift_step(EgoTaskCall *call, EgoRiseAndDrift *drift)
{
    switch (drift->state) {
    case 0:
        drift->state = 20;
        ego_rise_and_drift_step(call, drift);
        return;
    case 20:
        drift->timer = 60;
        drift->speed = 7.0f;
        drift->state = 21;
    case 21:
        drift->speed *= 0.8f;
        drift->transform->positionNode->v.y += drift->speed;
        if (drift->timer > 0) {
            break;
        }
        drift->state = 10;
        ego_rise_and_drift_step(call, drift);
        return;
    case 10:
        drift->spinSpeed = 0;
        drift->state = 11;
        drift->speed = 0.0f;
        drift->riseSpeed = 0.0f;
    case 11:
        drift->speed += 0.006f;
        drift->riseSpeed += 0.003f;
        drift->spinSpeed += 2;
        drift->transform->positionNode->v.x -= drift->speed;
        drift->transform->rotationNode->v.y += drift->spinSpeed;
        drift->transform->positionNode->v.y -= drift->riseSpeed;
        drift->transform->positionNode->v.z += drift->speed;
        if (drift->spinSpeed >= 0x80) {
            drift->timer = 80;
            drift->state++;
        }
        break;
    case 12:
        drift->transform->positionNode->v.x -= drift->speed;
        drift->transform->rotationNode->v.y += drift->spinSpeed;
        drift->transform->positionNode->v.y -= drift->riseSpeed;
        drift->transform->positionNode->v.z += drift->speed;
        if (drift->timer <= 0) {
            drift->timer = 240;
            drift->state++;
        }
        break;
    case 13:
        drift->spinSpeed -= 4;
        drift->transform->rotationNode->v.y += drift->spinSpeed;
        if (drift->spinSpeed <= 0) {
            drift->state++;
        }
    case 14:
        drift->transform->positionNode->v.x -= drift->speed;
        drift->transform->positionNode->v.y -= drift->riseSpeed;
        drift->transform->positionNode->v.z += drift->speed;
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        drift->state = 20000;
        break;
    }
    drift->timer--;
}

void ego_rise_and_drift_task(EgoTaskCall *call)
{
    EgoRiseAndDrift *drift = call->context;

    ego_rise_and_drift_step(call, drift);
}
