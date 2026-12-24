/* Overlay 09559: rank 580 actor loop caller (0x01B051B0..0x01B05230). */
#include "scene_objects.h"

extern int g_target_count;
extern SceneActor g_target_actors[];

void scene_actor_set_draw_situation(struct Chr *, int);

void scene_targets_set_draw_situation(int situation) {
    int i;
    for (i = 0; i < g_target_count; i++) {
        scene_actor_set_draw_situation((&g_target_actors[i])->handle, situation);
    }
}
