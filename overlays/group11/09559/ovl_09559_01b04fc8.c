/* Overlay 09559: rank 352 actor matrix update helpers (0x01B04FC8..0x01B050E8). */
#include "scene_objects.h"

#include "ovl_resident.h"
void mtx_scale_3x3(void *, void *, float);

void scene_actor_build_matrix(SceneActor *a0) {
    u_long128 m[4];
    pppGetRotMatrixY(m, -a0->rotY - 0x4000);
    mtx_scale_3x3(a0->mat, m, a0->scale);
    a0->mat[3] = a0->position.quad;
}

void scene_actors_build_matrices(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        scene_actor_build_matrix(a0);
        a0++;
    }
}

void scene_actors_apply_org_matrices(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        if (a0->id != 0xFF) {
            scene_actor_build_matrix(a0);
            Ch_SetOrgMatrix(a0->handle, a0->mat);
        }
        a0++;
    }
}
