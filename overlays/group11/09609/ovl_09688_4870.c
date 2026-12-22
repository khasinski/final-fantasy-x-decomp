#include "../09688/scene.h"

extern s32 D_01B00C78[];

extern void func_01B06F08(P8PObj *);

void reels_status_charge_start(EffectScript *arg0) {
    Scene9688 *work = D_01B0DCA8;
    DirectGroup *sub = &work->subB;
    s32 idx;
    s32 slotIdx;
    P8PObj *slot;

    idx = arg0->reg[0].number;
    sub->mode = idx;
    slotIdx = D_01B00C78[idx];
    slot = &work->items[slotIdx];
    particle_mgr_start(&D_01B0DBE0, slot, slotIdx, 0, 0, 0, 0.12f);
    sub->source = slot;
    slot->on_tick = func_01B06F08;
    *(slot->rot.f + 1) = work->heading;
}
