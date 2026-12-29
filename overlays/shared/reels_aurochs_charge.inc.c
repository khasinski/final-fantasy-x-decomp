/* Attack Reels end and Aurochs Reels begin: the particles round Wakka. The including file defines the numbers of the particles:
 *   REELS_ATTACK_AURA, REELS_AUROCHS_AURA, REELS_AUROCHS_BALL, REELS_AUROCHS_GROUND (names by role) */
void reels_attack_aura_free(void) {
    particle_mgr_free(&g_particle_mgr, &g_scene->objects[REELS_ATTACK_AURA]);
}

void reels_aurochs_charge_start(void) {
    P8PppMgr *manager;
    ReelsScene *scene = g_scene;
    P8PObj *w = &scene->objects[REELS_AUROCHS_AURA];

    manager = &g_particle_mgr;
    particle_mgr_start(manager, w, REELS_AUROCHS_AURA, 0.4f, 0, 0, 0);
    MMI_COPY_VEC_A3(&w->trans, &scene->origin);
    w->rot.v.y = scene->yaw;
    w->offset.v.z = -5.0f;

    w = &scene->objects[REELS_AUROCHS_BALL];
    particle_mgr_start(manager, w, REELS_AUROCHS_BALL, 0.08f, 0, 0, 0);
    w->rot.v.y = scene->yaw;
    w->on_tick = effect_caster_weapon_sync_pobj_pos;
}

void reels_aurochs_ground_aura_start(void) {
    ReelsScene *scene = g_scene;
    P8PObj *w = &scene->objects[REELS_AUROCHS_GROUND];

    particle_mgr_start(&g_particle_mgr, w, REELS_AUROCHS_GROUND, 0.2f, 0, 0, 0);
    MMI_COPY_VEC_A3(&w->trans, &scene->origin);
    w->rot.v.y = scene->yaw;
    w->offset.v.z = -17.0f;
}
