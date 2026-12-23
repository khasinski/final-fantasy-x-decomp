/* Overlay 09559: rank 52 sprite pool init, tick and alloc (0x01B05638..0x01B056E0). */
#include "scene_objects.h"

extern SceneSprite D_01B0F590[32];
extern SceneSprite D_01B0F7A0[29];

void scene_curve_pool_init(void) {
    int i;
    for (i = 31; i >= 0; i--) {
        D_01B0F590[i].used = 0;
    }
}

void scene_curve_pool_tick(void) {
    int i;
    for (i = 0; i < 32; i++) {
        D_01B0F590[i].age++;
    }
}

SceneSprite *scene_curve_pool_alloc(void) {
    SceneSprite *p = D_01B0F7A0;
    do {
        if (p->used == 0) {
            return p;
        }
        p++;
    } while (p < &D_01B0F7A0[29]);
    return 0;
}
