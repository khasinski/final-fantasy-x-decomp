#include "trail_scene.h"

extern s32 D_01B00928[];
extern void D_01B01230(P8PObj *);
extern void D_01B046A8(P8PObj *);

void func_01B012D8(EffectScript *arg0) {
    TrailScene *work = D_01B0B398;
    TrailGroup *blk = &work->group;
    s32 kind = arg0->reg[0].number;
    s32 id;
    P8PObj *sub;

    blk->mode = kind;
    id = D_01B00928[kind];
    sub = &work->objects[id];
    particle_mgr_start(&D_01B0B2D0, sub, id, 0, 0, 0, 0.1f);
    sub->on_tick = &D_01B046A8;
    *(sub->rot.f + 1) = work->yaw;
    {
        s32 kind2 = blk->mode;
        if (kind2 == 2) {
            sub = &work->objects[11];
            particle_mgr_start(&D_01B0B2D0, sub, 0xB, 0x14, 0, 0, 0.06f);
            sub->mode = kind2;
            sub->on_tick = &D_01B01230;
        }
    }
    blk->source = sub;
}
