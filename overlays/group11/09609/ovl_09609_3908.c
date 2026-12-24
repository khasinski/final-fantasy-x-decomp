#include "scene.h"

extern s32 g_elem_charge_particle_ids[];
extern void effect_caster_weapon_sync_pobj_mtx(P8PObj *);
extern void effect_caster_weapon_sync_pobj_pos(P8PObj *);

void reels_elem_charge_start(EffectScript *script) {
    FlightScene *work = g_scene;
    TrailGroup *blk = &work->group;
    s32 kind = script->reg[0].number;
    s32 id;
    P8PObj *sub;

    blk->mode = kind;
    id = g_elem_charge_particle_ids[kind];
    sub = &work->objects[id];
    particle_mgr_start(&g_particle_mgr, sub, id, 0, 0, 0, 0.1f);
    sub->on_tick = &effect_caster_weapon_sync_pobj_pos;
    *(sub->rot.f + 1) = work->yaw;
    if (blk->mode == 2) {
        sub = &work->objects[10];
        particle_mgr_start(&g_particle_mgr, sub, 10, 20, 0, 0, 0.06f);
        sub->mode = 2;
        sub->on_tick = &effect_caster_weapon_sync_pobj_mtx;
    }
    blk->source = sub;
}
