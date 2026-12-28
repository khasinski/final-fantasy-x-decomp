/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    DISC_WORD(PppPdt) *arr = DISC_PTR(DISC_WORD(PppPdt), particle_data->parts);
    float s;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(p, 0x1000, DISC_PTR(PppPdt, arr[3]), 1);
    g_reaper_part3_local_pos[0] = 0.0f;
    g_reaper_part3_local_pos[1] = 4.999995231628418f;
#ifdef FFX_EFFECT_JP
    g_reaper_part3_local_pos[2] = -8.599927f;
#else
    g_reaper_part3_local_pos[2] = -8.5999275f;
#endif
    g_reaper_part3_local_pos[3] = 1.0f;
    sceVu0CopyVector(&p->pose.position.x, g_reaper_anchor_pos);
    s = g_reaper_scale * g_reaper_part3_scale;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[3] = 1;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
