/* Ends the particle of the charge and starts the flash of the throw. */
void reels_elem_throw_flash_start_free_all(void)
{
    ReelsScene *scene = g_scene;
    TrailGroup *group = &scene->group;
    s32 id;
    P8PObj *object;

    particle_mgr_free(&g_particle_mgr, group->source);
    id = g_elem_throw_flash_particle_ids[group->mode];
    object = &scene->objects[id];
    particle_mgr_start(&g_particle_mgr, object, id, 0.2f, 0, 0, 0);
    effect_caster_weapon_get_pos(object->trans.f);
    object->rot.v.y = scene->yaw;
    object->offset.v.y = 3.0f;
    object->offset.v.z = -3.0f;
}
