/* The ball in the hand of Wakka takes on an element. The including file defines REELS_WATER_CHARGE, the particle that element 2 has in addition. */
void reels_elem_charge_start(EffectScript *script) {
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    s32 element = script->reg[0].number;
    s32 id;
    P8PObj *object;

    group->mode = element;
    id = g_elem_charge_particle_ids[element];
    object = &scene->objects[id];
    particle_mgr_start(&g_particle_mgr, object, id, 0.1f, 0, 0, 0);
    object->on_tick = effect_caster_weapon_sync_pobj_pos;
    *(object->rot.f + 1) = scene->yaw;
    {
        s32 mode = group->mode;
        if (mode == 2) {
            object = &scene->objects[REELS_WATER_CHARGE];
            particle_mgr_start(&g_particle_mgr, object, REELS_WATER_CHARGE, 0.06f, 20, 0, 0);
            object->mode = mode;
            object->on_tick = effect_caster_weapon_sync_pobj_mtx;
        }
    }
    group->source = object;
}
