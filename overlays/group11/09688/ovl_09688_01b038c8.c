#include "scene.h"

extern s32 g_elem_charge_particle_ids[];
extern void effect_caster_weapon_sync_pobj_pos(P8PObj *);
extern void effect_caster_weapon_sync_pobj_mtx(P8PObj *);

void reels_elem_charge_start(EffectScript *script)
{
    Scene9688 *g = g_scene;
    TrailGroup *sub = &g->elem;
    s32 mode = script->reg[0].number;
    s32 idx;
    P8PObj *it;

    sub->mode = mode;
    idx = g_elem_charge_particle_ids[mode];
    it = &g->items[idx];
    particle_mgr_start(&g_particle_mgr, it, idx, 0, 0, 0, 0.1f);
    it->on_tick = effect_caster_weapon_sync_pobj_pos;
    *(it->rot.f + 1) = g->heading;
    {
        s32 m = sub->mode;
        if (m == 2) {
            it = &g->items[9];
            particle_mgr_start(&g_particle_mgr, it, 9, 0x14, 0, 0, 0.06f);
            it->mode = m;
            it->on_tick = effect_caster_weapon_sync_pobj_mtx;
        }
        sub->source = it;
    }
}
