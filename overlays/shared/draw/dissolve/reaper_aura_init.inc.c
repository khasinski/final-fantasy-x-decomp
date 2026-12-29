/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    HeapCfg *cfg = particle_data;
    PppPdt **arr = cfg->parts;
    float s;
    float y;

    g_PppCurrentHeapMgr = h;
    _pppStartPart(p, 0x1000, arr[2], 1);
    sceVu0CopyVector(&p->pose.position.x, g_reaper_anchor_pos);
    y = g_aura_offset_y;
    s = g_reaper_scale * g_aura_scale;
    p->pose.position.y += y;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
