#include "../09688/scene.h"

extern s32 g_status_charge_particle_ids[];

extern void effect_caster_weapon_sync_pobj_pos(P8PObj *);

void reels_status_charge_start(EffectScript *script) {
    Scene9688 *work = g_scene;
    TrailVolley *sub = &work->status;
    s32 idx;
    s32 slotIdx;
    P8PObj *slot;

    idx = script->reg[0].number;
    sub->mode = idx;
    slotIdx = g_status_charge_particle_ids[idx];
    slot = &work->items[slotIdx];
    particle_mgr_start(&g_particle_mgr, slot, slotIdx, 0, 0, 0, 0.12f);
    sub->source = slot;
    slot->on_tick = effect_caster_weapon_sync_pobj_pos;
    *(slot->rot.f + 1) = work->heading;
}
