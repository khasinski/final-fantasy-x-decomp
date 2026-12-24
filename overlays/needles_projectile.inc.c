/* One needle of 1000 Needles (09400) and 10000 Needles (09401): it flies to a random point of the target, and every second one shows
 * a hit there. The including file defines
 *   NEEDLES_PROJECTILE_TASK, NEEDLES_HIT_TASK   the two tasks
 *   NEEDLES_PROJECTILE_HITS(r)                  whether the needle with the random number r hits
 *   NEEDLES_HIT_SIZE                            smallest scale of the hit; the largest is twice as much */
void NEEDLES_PROJECTILE_TASK(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float caster_mtx[16];
    float tgt_mtx[16];
    float va[4];
    float vb[4];
    float d[4];
    int caster = g_RcefMainCtx.caster;
    int tgt = g_RcefMainCtx.targets[0];
    float a, b, lc, lt, hc, ht, x;
    float k;
    int ki;
    int r;

    a = (float)rand() * 4.656612873077393e-10f;
    b = (float)rand() * 4.656612873077393e-10f;
    rcefGetChrMatrixOpt(caster, 0, caster_mtx);
    rcefGetChrMatrixOpt(tgt, 0, tgt_mtx);
    lc = rcefGetChrEyeHeight(caster);
    lt = rcefGetChrEyeHeight(tgt);
    hc = rcefGetChrWidth(caster);
    ht = rcefGetChrWidth(tgt);
    va[3] = 1.0f;
    vb[3] = 1.0f;
    vb[2] = -ht;
    vb[0] = (a * ht + a * ht) - ht;
    va[0] = (a * hc + a * hc) - hc;
    va[1] = -b * lc;
    x = -hc;
    va[2] = x + x;
    vb[1] = -b * lt;
    sceVu0ApplyMatrix(va, caster_mtx, va);
    sceVu0ApplyMatrix(vb, tgt_mtx, vb);
    VEC3_SUB(d, vb, va);
    k = 0.06666667f;
    VEC3_SCALE(d, d, k);
    ki = o->flagsBC | 0x2000;
    o->flagsBC = ki;
    o->pos[0] = va[0];
    o->pos[1] = va[1];
    o->pos[2] = va[2];
    o->vel[0] = d[0];
    o->vel[1] = d[1];
    o->vel[2] = d[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.01f;
    rcefObjSetupDraw(&g_RcefMainCtx, o, 1);
    *(u8 *)&o->draw.draw.request.drawId = 66; /* low byte only */
    r = rand();
    if (NEEDLES_PROJECTILE_HITS(r)) {
        rcefTaskSetSeq(t, needles_spawn_hit_anime);
        rcefTaskWait(t, 15);
    } else {
        rcefTaskSetSeq(t, rcef_seq_task_finish);
        rcefTaskWait(t, 30);
    }
}

void needles_spawn_hit_anime(W3Task *t)
{
    rcefMainCreateTask(&g_RcefMainCtx, NEEDLES_HIT_TASK);
    t->flags |= 4;
}

void NEEDLES_HIT_TASK(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float m[16];
    float w[4];
    int tgt = g_RcefMainCtx.targets[0];
    float l, h, x, y, ang, z;

    rcefGetChrMatrixOpt(tgt, 0, m);
    l = rcefGetChrEyeHeight(tgt);
    h = rcefGetChrWidth(tgt);
    x = (float)rand() * 4.656612873077393e-10f;
    x = x * h;
    x = x + x;
    w[0] = x - h;
    y = (float)rand() * 4.656612873077393e-10f;
    w[3] = 1.0f;
    w[2] = -h * 0.5f;
    w[1] = y * -l;
    sceVu0ApplyMatrix(w, m, w);
    ang = (float)rand() * 4.656612873077393e-10f * 360.0f;
    z = (float)rand() * 4.656612873077393e-10f * NEEDLES_HIT_SIZE + NEEDLES_HIT_SIZE;
    o->rot[2] = ang;
    o->flagsBC |= 0x4000;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = w[0];
    o->pos[1] = w[1];
    o->pos[2] = w[2];
    o->scale[2] = o->scale[1] = o->scale[0] = z;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

