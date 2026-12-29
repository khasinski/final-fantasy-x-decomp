#include "shared/battle/overdrive/shot_scene_resources.h"

void reels_elem_spawn_particles(s32 mode, float *position) {
    switch (mode) {
    case 0:
        reels_elem_spawn_fire_particles(position);
        break;
    case 1:
        break;
    case 2:
        reels_elem_spawn_ice_particles(position);
        break;
    case 3:
        reels_elem_spawn_water_particles(position);
        break;
    }
}
