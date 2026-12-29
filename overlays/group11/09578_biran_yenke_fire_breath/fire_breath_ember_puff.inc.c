/* One function shared by containers 09459, 09578; the includer declares the types and externs. */
void fire_breath_ember_puff_anime_task(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    RcefObj *s = (RcefObj *)t->frame[t->sp].count;
    float v[8];
    float ang;
    float sc;
    float k;
    int ki;

    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    sc = (float)rand() * 4.656612873077393e-10f * 0.15f + 0.25f;
    o->flagsBC |= 0x4000;
    VEC3_COPY(v, s->pos);
    VEC3_COPY(&v[4], s->vel);
    k = 0.1f;
    VEC3_SCALE(&v[4], &v[4], k);
    o->rot[2] = ang;
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->pos[0] = v[0];
    o->pos[1] = v[1];
    o->pos[2] = v[2];
    o->vel[0] = v[4];
    o->vel[1] = v[5];
    o->vel[2] = v[6];
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[3] = 0;
    o->scale[2] = sc;
    o->rgba[0] = 1.42f;
    o->rgba[1] = 1.11f;
    o->rgba[2] = 0.8f;
    o->rgba[3] = 1.0f;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 1);
    rcefTaskSetSeq(t, fire_breath_fade_out_6f);
    rcefTaskWait(t, 10);
}
