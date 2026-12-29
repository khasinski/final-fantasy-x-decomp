/* One function shared by containers 09237, 09460; the includer declares the types and externs. */
void bad_breath_cloud_puff_spawn_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float ang;
    float sc;
    float spd;
    float s;

    t->frame[t->sp].count = 0;
    t->frame[t->sp].arg1 = rand() % 256;
    /* t->frame[t->sp].arg2 = 0 differs by 1 insn in 09237 and 09460; keep portable offsetof arithmetic. */
    *(int *)((t->sp * sizeof(W3Frame)) + (sptr)t + offsetof(W3Task, frame) + offsetof(W3Frame, arg2)) = 0;
    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    sc = (float)rand() * 4.656612873077393e-10f * 0.2f + 0.1f;
    spd = 0.2f / (float)g_cloud_life_frames;
    o->flagsBC |= 0x4000;
    o->pos[0] = g_breath_start_pos[0];
    o->pos[1] = g_breath_start_pos[1];
    o->pos[2] = g_breath_start_pos[2];
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[2] = ang;
    o->rot[3] = 0;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->scale[3] = 0;
    o->scale_vel[0] = spd;
    o->scale_vel[1] = spd;
    o->scale_vel[2] = spd;
    o->scale_vel[3] = 0;
    s = (float)rand() * 4.656612873077393e-10f * 0.4f + 0.6f;
    o->vel[0] = g_cloud_velocity[0] * s;
    o->vel[1] = g_cloud_velocity[1] * s;
    o->vel[2] = g_cloud_velocity[2] * s;
    o->vel[3] = 0;
    o->rgba_vel[3] = 0;
    o->rgba[0] = 0.609375f;
    o->rgba[1] = 0.6640625f;
    o->rgba[2] = 0.4140625f;
    o->rgba[3] = 1.0f;
    o->rgba_vel[0] = -0.546875f / (float)g_cloud_life_frames;
    o->rgba_vel[1] = -0.5859375f / (float)g_cloud_life_frames;
    o->rgba_vel[2] = -0.390625f / (float)g_cloud_life_frames;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeqCont(t, bad_breath_cloud_puff_wave_tick);
}
