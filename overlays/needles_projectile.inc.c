/* One needle of 1000 Needles (09400) and 10000 Needles (09401): it flies to a random point of the target, and every second one shows
 * a hit there. The including file defines
 *   NEEDLES_PROJECTILE_TASK, NEEDLES_HIT_TASK   the two tasks
 *   NEEDLES_PROJECTILE_HITS(r)                  whether the needle with the random number r hits
 *   NEEDLES_HIT_SIZE                            smallest scale of the hit; the largest is twice as much */
void NEEDLES_PROJECTILE_TASK(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float caster_mtx[16];
    float target_mtx[16];
    float start[4];
    float end[4];
    float step[4];
    int caster = g_RcefMainCtx.caster;
    int target = g_RcefMainCtx.targets[0];
    float randomX, randomHeight, casterEyeHeight, targetEyeHeight, casterWidth, targetWidth, back;
    float rate;
    int flags;
    int random;

    randomX = (float)rand() * 4.656612873077393e-10f;
    randomHeight = (float)rand() * 4.656612873077393e-10f;
    rcefGetChrMatrixOpt(caster, 0, caster_mtx);
    rcefGetChrMatrixOpt(target, 0, target_mtx);
    casterEyeHeight = rcefGetChrEyeHeight(caster);
    targetEyeHeight = rcefGetChrEyeHeight(target);
    casterWidth = rcefGetChrWidth(caster);
    targetWidth = rcefGetChrWidth(target);
    start[3] = 1.0f;
    end[3] = 1.0f;
    end[2] = -targetWidth;
    end[0] = (randomX * targetWidth + randomX * targetWidth) - targetWidth;
    start[0] = (randomX * casterWidth + randomX * casterWidth) - casterWidth;
    start[1] = -randomHeight * casterEyeHeight;
    back = -casterWidth;
    start[2] = back + back;
    end[1] = -randomHeight * targetEyeHeight;
    sceVu0ApplyMatrix(start, caster_mtx, start);
    sceVu0ApplyMatrix(end, target_mtx, end);
    VEC3_SUB(step, end, start);
    rate = 0.06666667f;
    VEC3_SCALE(step, step, rate);
    flags = o->flagsBC | 0x2000;
    o->flagsBC = flags;
    o->pos[0] = start[0];
    o->pos[1] = start[1];
    o->pos[2] = start[2];
    o->vel[0] = step[0];
    o->vel[1] = step[1];
    o->vel[2] = step[2];
    o->pos[3] = 0;
    o->vel[3] = 0;
    o->scale[3] = 0;
    o->scale[2] = o->scale[1] = o->scale[0] = 0.01f;
    rcefObjSetupDraw(&g_RcefMainCtx, o, 1);
    *(u8 *)&o->draw.draw.request.drawId = 66; /* low byte only */
    random = rand();
    if (NEEDLES_PROJECTILE_HITS(random)) {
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
    float target_mtx[16];
    float pos[4];
    int target = g_RcefMainCtx.targets[0];
    float eyeHeight, width, offsetX, randomHeight, angle, scale;

    rcefGetChrMatrixOpt(target, 0, target_mtx);
    eyeHeight = rcefGetChrEyeHeight(target);
    width = rcefGetChrWidth(target);
    offsetX = (float)rand() * 4.656612873077393e-10f;
    offsetX = offsetX * width;
    offsetX = offsetX + offsetX;
    pos[0] = offsetX - width;
    randomHeight = (float)rand() * 4.656612873077393e-10f;
    pos[3] = 1.0f;
    pos[2] = -width * 0.5f;
    pos[1] = randomHeight * -eyeHeight;
    sceVu0ApplyMatrix(pos, target_mtx, pos);
    angle = (float)rand() * 4.656612873077393e-10f * 360.0f;
    scale = (float)rand() * 4.656612873077393e-10f * NEEDLES_HIT_SIZE + NEEDLES_HIT_SIZE;
    o->rot[2] = angle;
    o->flagsBC |= 0x4000;
    o->pos[3] = 0;
    o->rot[0] = 0;
    o->rot[1] = 0;
    o->rot[3] = 0;
    o->scale[3] = 0;
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->scale[2] = o->scale[1] = o->scale[0] = scale;
    rcefObjAnimeStart(&g_RcefMainCtx, o, 0);
    rcefTaskSetSeq(t, rcef_seq_task_finish);
    rcefTaskCallSeq(t, rcefTaskWaitAnimeEndSeq);
}

