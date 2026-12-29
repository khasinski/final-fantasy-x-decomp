/* One function shared by containers 09459, 09578; the includer declares the types and externs. */
void fire_breath_smoke_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *s = (RcefObj *)t->frame[t->sp].count;
    float v[8];
    float ang;
    float sc;
    float u;
    float k;
    int ki;

    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    sc = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.15f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(v, s->pos);
    VEC3_COPY(&v[4], s->vel);
    k = 0.06f;
    VEC3_SCALE_L(&v[4], &v[4], k);
    u = (float)rand() * 4.656612873077393e-10f * 0.1f + 0.1f;
    v[5] -= u;
    o->rot[2] = ang;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->scale_vel[3] = 0;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    o->vel[0] = v[4];
    o->vel[1] = v[5];
    o->vel[2] = v[6];
    o->scale_vel[0] = 0.008f;
    o->scale_vel[1] = 0.008f;
    o->scale_vel[2] = 0.008f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, fire_breath_fade_out_12f);
    rcefTaskWait(t, 20);
}
