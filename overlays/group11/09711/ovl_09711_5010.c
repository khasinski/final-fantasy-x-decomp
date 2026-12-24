#include "common.h"

#include "ovl_resident.h"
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
    int ang;

    if (c->id == 255) {
        return;
    }
    c->handle = MsGetChrHandle(c->id);
    MsGetChrPos(c->id, &c->battlePos.quad);
    {
        u_long128 pos = c->battlePos.quad;
        c->position.quad = pos;
    }
    Ch_GetRootGlobalMatrix(c->handle, c->battleMtx);
    sceVu0CopyMatrix(c->mtx.f, c->battleMtx);
    ang = (int)(MsGetChrBtlDir(c->id) * 32768.0f / 3.1415927f);
    c->yaw = ang;
    c->battleYaw = ang;
    c->width = MsGetChrWidth(c->id);
    c->height = MsGetChrHeight(c->id);
    if (c->height < c->width) {
        c->scale = c->width;
    } else {
        c->scale = c->height;
    }
    if (c->scale > 25.0f) {
        c->scale = (float)(0.025 / (double)c->scale);
    } else {
        c->scale = 0.001f;
    }
    MsGetChrScale(c->id, sc);
    c->baseScale = c->scale = c->scale * (Ch_GetDataScale(c->handle) * sc[1]);
}
