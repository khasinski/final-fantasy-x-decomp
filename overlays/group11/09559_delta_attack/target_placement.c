#include "scene_objects.h"

extern int g_is_battle_395_70;
void scene_actors_place_in_circle(SceneActor *, int, float *, u16, u16, float);

void delta_attack_place_targets(SceneActor *arr, int count, float *base, u16 startAngle, u16 dir, float radius)
{
    int i;
    SceneActor *p;

    if (g_is_battle_395_70 != 0) {
        p = arr;
        for (i = 0; i < count; i++, p++) {
            if (i == 0) {
                p->position.pos[0] = base[0];
                p->position.pos[1] = base[1];
                p->position.pos[2] = base[2];
                p->position.pos[3] = 1.0f;
            } else {
                float k = (arr[0].scale / arr[0].baseScale) * 0.5f;
                p->position.pos[0] = base[0] + (p->battlePos.pos[0] - arr[0].battlePos.pos[0]) * k;
                p->position.pos[1] = base[1] + (p->battlePos.pos[1] - arr[0].battlePos.pos[1]) * k;
                p->position.pos[2] = base[2] + (p->battlePos.pos[2] - arr[0].battlePos.pos[2]) * k;
                p->position.pos[3] = 1.0f;
            }
            p->yaw = dir;
        }
    } else {
        scene_actors_place_in_circle(arr, count, base, startAngle, dir, radius);
    }
}
