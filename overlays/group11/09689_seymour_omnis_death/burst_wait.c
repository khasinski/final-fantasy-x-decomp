#include "death_work.h"
#include "scene_state.h"

/* Frees the explosion as soon as its particle has ended. */
void ego_death_burst_wait_task(EgoTaskCall *call) {
    DeathBurst *burst = call->context;

    if (burst->state == 0 && (burst->particle.flags & 4)) {
        ego_vec_detach(&burst->position);
        ego_vec_free(&burst->position);
        ego_vec_detach(&burst->scale);
        ego_vec_free(&burst->scale);
        ego_std_mat_detach(&burst->transform);
        ego_std_mat_free(&burst->transform);
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        burst->state = 20000;
    }
}
