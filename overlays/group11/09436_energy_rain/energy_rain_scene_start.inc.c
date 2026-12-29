/* One function shared by containers 09436, 09493: the includer defines SHARED_INIT_STATE and SHARED_PARTICLE_TASK and declares the types and externs. */
int energy_rain_scene_start(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *t;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    g_scene_work = p + 0x1C0000;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, p, 0x40000);
    SHARED_INIT_STATE();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(energy_rain_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(SHARED_PARTICLE_TASK);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
