#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_objects.h"

struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
float MsGetChrBtlDir(int);
float MsGetChrWidth(int);
float MsGetChrHeight(int);
int MsGetChrScale(int, float *);
float Ch_GetDataScale(void *);

void scene_actor_init_from_chr(SceneActor *actor)
{
    float chrScale[4];
    int yaw;

    if (actor->id == 255) {
        return;
    }
    actor->handle = MsGetChrHandle(actor->id);
    MsGetChrPos(actor->id, &actor->battlePos.quad);
    {
        u_long128 pos = actor->battlePos.quad;
        actor->position.quad = pos;
    }
    Ch_GetRootGlobalMatrix(actor->handle, actor->battleMtx);
    sceVu0CopyMatrix(actor->mtx.f, actor->battleMtx);
    yaw = (int)(MsGetChrBtlDir(actor->id) * 32768.0f / 3.1415927f);
    actor->yaw = yaw;
    actor->battleYaw = yaw;
    actor->width = MsGetChrWidth(actor->id);
    actor->height = MsGetChrHeight(actor->id);
    if (actor->height < actor->width) {
        actor->scale = actor->width;
    } else {
        actor->scale = actor->height;
    }
    if (actor->scale > 25.0f) {
        actor->scale = (float)(0.025 / (double)actor->scale);
    } else {
        actor->scale = 0.001f;
    }
    MsGetChrScale(actor->id, chrScale);
    actor->baseScale = actor->scale = actor->scale * (Ch_GetDataScale(actor->handle) * chrScale[1]);
}
