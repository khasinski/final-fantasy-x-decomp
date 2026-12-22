#include "scene.h"

extern s32 D_01B00B10[];
extern void D_01B06F08(P8PObj *);
extern void D_01B03820(P8PObj *);

void func_01B038C8(EffectScript *a0)
{
    Scene9688 *g = D_01B0DCA8;
    TrailGroup *sub = &g->subA;
    s32 mode = a0->reg[0].number;
    s32 idx;
    P8PObj *it;

    sub->mode = mode;
    idx = D_01B00B10[mode];
    it = &g->items[idx];
    particle_mgr_start(&D_01B0DBE0, it, idx, 0, 0, 0, 0.1f);
    it->on_tick = D_01B06F08;
    *(it->rot.f + 1) = g->heading;
    {
        s32 m = sub->mode;
        if (m == 2) {
            it = &g->items[9];
            particle_mgr_start(&D_01B0DBE0, it, 9, 0x14, 0, 0, 0.06f);
            it->mode = m;
            it->on_tick = D_01B03820;
        }
        sub->source = it;
    }
}
