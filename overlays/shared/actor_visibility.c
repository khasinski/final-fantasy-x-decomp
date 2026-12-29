/* Overlay 09559: rank 595 actor flag batch setter (0x01B04F10..0x01B04F88). */
#include "scene_objects.h"

int MsSetChrVisible(int, int);

void scene_actors_set_visible(SceneActor *actor, int count, int visible) {
    while (count-- != 0) {
        if (actor->id != 0xFF) {
            MsSetChrVisible(actor->id, visible);
        }
        actor++;
    }
}
