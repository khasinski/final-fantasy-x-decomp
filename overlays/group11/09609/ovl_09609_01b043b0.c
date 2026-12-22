#include "scene.h"

extern s32 D_01B00B48[];

extern void func_01B069A8(float *);

void func_01B043B0(void) {
    FlightScene *work = D_01B0DF78;
    TrailGroup *blk = &work->group;
    s32 id;
    P8PObj *item;

    particle_mgr_free(&D_01B0DEB0, blk->source);
    id = D_01B00B48[blk->mode];
    item = &work->objects[id];
    particle_mgr_start(&D_01B0DEB0, item, id, 0, 0, 0, 0.2f);
    func_01B069A8(item->trans.f);
    item->rot.v.y = work->yaw;
    item->offset.v.y = 3.0f;
    item->offset.v.z = -3.0f;
}
