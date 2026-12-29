#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/formation/formation_camera_state.h"
#include "scene_objects.h"

struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
float MsGetChrBtlDir(int);
float MsGetChrWidth(int);
float MsGetChrHeight(int);
int MsGetChrScale(int, float *);
float Ch_GetDataScale(void *);

void scene_actor_init_from_chr(SceneActor *c)
{
    float sc[4];

    if (c->id != 0xFF) {
        c->handle = MsGetChrHandle(c->id);
        MsGetChrPos(c->id, &c->battlePos.quad);
        {
            u_long128 pos = c->battlePos.quad;
            c->position.quad = pos;
        }
        Ch_GetRootGlobalMatrix(c->handle, c->battleMtx);
        sceVu0CopyMatrix(c->mtx.f, c->battleMtx);
        c->battleYaw = c->yaw = (int)(MsGetChrBtlDir(c->id) * 32768.0f / 3.1415927f);
        c->width = MsGetChrWidth(c->id);
        c->height = MsGetChrHeight(c->id);
        if (c->height < c->width) {
            c->scale = c->width;
        } else {
            c->scale = c->height;
        }
        if (c->scale > 25.0f) {
            if (g_is_battle_565_0 != 0) {
                c->scale = 0.025 / (double)c->scale;
            } else if (g_is_battle_566_0 != 0) {
                c->scale = 0.025 / (double)c->scale;
#ifndef FFX_EFFECT_EARLY_DELTA
            } else if (g_is_battle_395_70 != 0) {
                c->scale = 0.0005f;
#endif
            } else {
                c->scale = (0.025 / (double)c->scale) * 0.66f;
            }
        } else {
            c->scale = 0.001f;
        }
        MsGetChrScale(c->id, sc);
        c->baseScale = c->scale = c->scale * (Ch_GetDataScale(c->handle) * sc[1]);
    }
}
