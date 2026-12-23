/* Overlay 09559: rank 518 actor pos/rot apply loop (0x01B05108..0x01B051A8). */
#include "scene_objects.h"

int MsSetChrPos(int, float *);
void MsSetChrDirF(int, float);

void scene_actors_restore_battle_pos(SceneActor *a0, int a1) {
    while (a1-- != 0) {
        MsSetChrPos(a0->id, a0->battlePos);
        MsSetChrDirF(a0->id, (float)a0->battleYaw * 3.1415927f * 3.0517578125e-5f);
        a0++;
    }
}
