#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

void ego_death_cluster_task(EgoTaskCall *call) {
    DeathCluster *cluster = call->context;

    cluster->position.v.x = cluster->originX + (0.5f - (frnd() - 0.99f)) * 3.0f;
    cluster->position.v.z = cluster->originZ + (0.5f - (frnd() - 0.99f)) * 3.0f;

retry:
    switch (cluster->state) {
    case 0:
        cluster->timer = 30;
        cluster->state = 1;
        break;
    case 1:
        if (cluster->timer <= 0) {
            cluster->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        cluster->fallAcceleration = 0.005f;
        cluster->fallSpeed = 0.05f;
        cluster->timer = 180;
        cluster->state = 21;
        /* fallthrough */
    case 21:
        if (cluster->timer <= 0) {
            ego_chr_set_transparent(cluster->source, 0.0f, 64);
            cluster->sprites.fading = 1;
            cluster->timer = 64;
            cluster->state++;
        }
        /* fallthrough */
    case 22:
        cluster->fallSpeed += cluster->fallAcceleration;
        cluster->position.v.y += cluster->fallSpeed;
        cluster->rotation.v.z += 0x20;
        if (cluster->timer <= 0) {
            cluster->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        cluster->state = 20000;
        break;
    }
    cluster->timer--;
}
