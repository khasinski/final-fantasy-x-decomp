/* Overlay 09559: rank 134 actor batch helpers (0x01B04B18..0x01B04E08). */
#include "scene_objects.h"

extern int g_target_count;
extern SceneActor g_caster_actors[3];
extern SceneActor g_target_actors[];

int op_et_bindeff_draw_off(struct Chr *key);
int op_et_bindeff_draw_on(struct Chr *key);
int MsSetChrVisible(int, int);
int MsSetChrShadow(int, int);
float atan2f(float y, float x);

void scene_actors_bindeff_draw_off(SceneActor *actor, int count) {
    while (count-- != 0) {
        if (actor->id != 0xFF) {
            op_et_bindeff_draw_off(actor->handle);
        }
    }
}

void scene_actors_bindeff_draw_on(SceneActor *actor, int count) {
    while (count-- != 0) {
        if (actor->id != 0xFF) {
            op_et_bindeff_draw_on(actor->handle);
        }
    }
}

void scene_targets_set_visible(int visible) {
    int i;
    for (i = 0; i < g_target_count; i++) {
        if (g_target_actors[i].id != 0xFF) {
            MsSetChrVisible(g_target_actors[i].id, visible);
        }
    }
}

void scene_actors_hide_shadows(void) {
    int i;
    for (i = 0; i < g_target_count; i++) {
        MsSetChrShadow(g_target_actors[i].id, 0);
    }
    for (i = 0; i < 3; i++) {
        MsSetChrShadow(g_caster_actors[i].id, 0);
    }
}

void scene_actors_restore_shadows(void) {
    int i;
    for (i = 0; i < g_target_count; i++) {
        MsSetChrShadow(g_target_actors[i].id, -1);
    }
    for (i = 0; i < 3; i++) {
        MsSetChrShadow(g_caster_actors[i].id, -1);
    }
}

u16 atan2_to_u16_angle(float y, float x) {
    return (u16)(atan2f(y, x) * 32768.0f / 3.1415927f);
}
