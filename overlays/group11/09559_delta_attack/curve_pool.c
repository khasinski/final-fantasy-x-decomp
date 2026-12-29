/* Overlay 09559: rank 52 sprite pool init, tick and alloc (0x01B05638..0x01B056E0). */
#include "camera_script.h"

extern SceneCurve g_curve_pool_dynamic[29];

void scene_curve_pool_init(void) {
    int i;
    for (i = 31; i >= 0; i--) {
        g_curve_pool[i].shape = 0;
    }
}

void scene_curve_pool_tick(void) {
    int i;
    for (i = 0; i < 32; i++) {
        g_curve_pool[i].frame++;
    }
}

SceneCurve *scene_curve_pool_alloc(void) {
    SceneCurve *p = g_curve_pool_dynamic;
    do {
        if (p->shape == 0) {
            return p;
        }
        p++;
    } while (p < &g_curve_pool_dynamic[29]);
    return 0;
}
