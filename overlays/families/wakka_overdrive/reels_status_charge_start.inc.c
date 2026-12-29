/* The ball in the hand of Wakka takes on a status. */
void reels_status_charge_start(EffectScript *script) {
    ReelsScene *scene = g_scene;
    TrailVolley *volley = &scene->volley;
    s32 status = script->reg[0].number;
    s32 id;
    P8PObj *object;

    volley->mode = status;
    id = g_status_charge_particle_ids[status];
    object = &scene->objects[id];
    particle_mgr_start(&g_particle_mgr, object, id, 0.12f, 0, 0, 0);
    volley->source = object;
    object->on_tick = effect_caster_weapon_sync_pobj_pos;
    *(object->rot.f + 1) = scene->yaw;
}
