/* Overlay 09559: rank 352 actor matrix update helpers (0x01B04FC8..0x01B050E8). */
#include "scene_objects.h"

#include "ovl_resident.h"
void func_01B049B8(void *, void *, float);

void func_01B04FC8(SceneActor *a0) {
    u_long128 m[4];
    pppGetRotMatrixY(m, -a0->rotY - 0x4000);
    func_01B049B8(a0->mat, m, a0->scale);
    a0->mat[3] = a0->position.quad;
}

void func_01B05018(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        func_01B04FC8(a0);
        a0++;
    }
}

void func_01B05070(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        if (a0->id != 0xFF) {
            func_01B04FC8(a0);
            Ch_SetOrgMatrix(a0->handle, a0->mat);
        }
        a0++;
    }
}
