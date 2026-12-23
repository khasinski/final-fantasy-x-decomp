/* Overlay 09559: rank 595 actor flag batch setter (0x01B04F10..0x01B04F88). */
#include "scene_objects.h"

int MsSetChrVisible(int, int);

void scene_actors_set_visible(SceneActor *a0, int a1, int a2) {
    while (a1-- != 0) {
        if (a0->id != 0xFF) {
            MsSetChrVisible(a0->id, a2);
        }
        a0++;
    }
}
