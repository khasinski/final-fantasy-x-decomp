/* Overlay 09559: rank 352 actor matrix update helpers (0x01B04FC8..0x01B050E8). */
#include "scene_objects.h"

#include "shared/battle/resident_api.h"
void mtx_scale_3x3(void *, void *, float);

void scene_actor_build_matrix(SceneActor *actor) {
    u_long128 m[4];
    pppGetRotMatrixY(m, -actor->yaw - 0x4000);
    mtx_scale_3x3(actor->mtx.q, m, actor->scale);
    actor->mtx.q[3] = actor->position.quad;
}

void scene_actors_build_matrices(SceneActor *actor, int count) {
    while (count-- != 0) {
        scene_actor_build_matrix(actor);
        actor++;
    }
}

void scene_actors_apply_org_matrices(SceneActor *actor, int count) {
    while (count-- != 0) {
        if (actor->id != 0xFF) {
            scene_actor_build_matrix(actor);
            Ch_SetOrgMatrix(actor->handle, actor->mtx.q);
        }
        actor++;
    }
}
