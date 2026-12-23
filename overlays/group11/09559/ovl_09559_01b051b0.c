/* Overlay 09559: rank 580 actor loop caller (0x01B051B0..0x01B05230). */
#include "scene_objects.h"

extern int D_01B0D260;
extern SceneActor D_01B0D510[];

void scene_actor_set_draw_situation(struct Chr *, int);

void scene_targets_set_draw_situation(int a0) {
    int i;
    for (i = 0; i < D_01B0D260; i++) {
        scene_actor_set_draw_situation((&D_01B0D510[i])->handle, a0);
    }
}
