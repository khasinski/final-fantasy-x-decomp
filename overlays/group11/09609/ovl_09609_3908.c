#include "scene.h"

extern s32 D_01B00B38[];
extern void effect_caster_weapon_sync_pobj_mtx(P8PObj *);
extern void D_01B071D8(P8PObj *);

void reels_elem_charge_start(EffectScript *arg0) {
    FlightScene *work = D_01B0DF78;
    TrailGroup *blk = &work->group;
    s32 kind = arg0->reg[0].number;
    s32 id;
    P8PObj *sub;

    blk->mode = kind;
    id = D_01B00B38[kind];
    sub = &work->objects[id];
    particle_mgr_start(&D_01B0DEB0, sub, id, 0, 0, 0, 0.1f);
    sub->on_tick = &D_01B071D8;
    *(sub->rot.f + 1) = work->yaw;
    if (blk->mode == 2) {
        sub = &work->objects[10];
        particle_mgr_start(&D_01B0DEB0, sub, 10, 20, 0, 0, 0.06f);
        sub->mode = 2;
        sub->on_tick = &effect_caster_weapon_sync_pobj_mtx;
    }
    blk->source = sub;
}
