/* Overlay 09559: rank 387 actor circle placement (0x01B05460..0x01B05550). */
#include "scene_objects.h"
#include "shared/battle/resident_globals.h"


void scene_actors_place_in_circle(SceneActor *actor, int count, float *center, u16 startAngle, u16 yawOffset, float radius) {
    int i;
    if (count == 1) {
        actor->position.pos[0] = center[0];
        actor->yaw = yawOffset;
        actor->position.pos[1] = center[1];
        actor->position.pos[2] = center[2];
        actor->position.pos[3] = 1.0f;
        return;
    }
    for (i = 0; i < count; i++, actor++) {
        u16 ang = startAngle + (i * 0x10000) / count;
        actor->yaw = ang + yawOffset;
        actor->position.pos[0] = center[0] + eff_sin_t[((u16)(ang + 0x4000)) >> 4] * radius;
        actor->position.pos[2] = center[2] + eff_sin_t[ang >> 4] * radius;
        actor->position.pos[1] = center[1];
        actor->position.pos[3] = 1.0f;
    }
}
