/* One needle of 1000 Needles (09400) and 10000 Needles (09401): it flies to a random point of the target, and every second one shows
 * a hit there. The including file defines
 *   NEEDLES_PROJECTILE_TASK, NEEDLES_HIT_TASK   the two tasks
 *   NEEDLES_PROJECTILE_HITS(r)                  whether the needle with the random number r hits
 *   NEEDLES_HIT_SIZE                            smallest scale of the hit; the largest is twice as much */
void NEEDLES_PROJECTILE_TASK(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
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

    randomX = RCEF_RANDOM();
    randomHeight = RCEF_RANDOM();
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
    flags = obj->flagsBC | RCEF_OBJ_FACE_VELOCITY;
    obj->flagsBC = flags;
    obj->pos[0] = start[0];
    obj->pos[1] = start[1];
    obj->pos[2] = start[2];
    obj->vel[0] = step[0];
    obj->vel[1] = step[1];
    obj->vel[2] = step[2];
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->scale[3] = 0;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.01f;
    rcefObjSetupDraw(&g_RcefMainCtx, obj, 1);
    *(u8 *)&obj->draw.draw.request.alphaBlend = 66; /* low byte only */
    random = rand();
    if (NEEDLES_PROJECTILE_HITS(random)) {
        rcefTaskSetSeq(task, needles_spawn_hit_anime);
        rcefTaskWait(task, 15);
    } else {
        rcefTaskSetSeq(task, rcef_seq_task_finish);
        rcefTaskWait(task, 30);
    }
}

void needles_spawn_hit_anime(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, NEEDLES_HIT_TASK);
    task->flags |= RCEF_TASK_END;
}

void NEEDLES_HIT_TASK(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float target_mtx[16];
    float pos[4];
    int target = g_RcefMainCtx.targets[0];
    float eyeHeight, width, offsetX, randomHeight, angle, scale;

    rcefGetChrMatrixOpt(target, 0, target_mtx);
    eyeHeight = rcefGetChrEyeHeight(target);
    width = rcefGetChrWidth(target);
    offsetX = RCEF_RANDOM();
    offsetX = offsetX * width;
    offsetX = offsetX + offsetX;
    pos[0] = offsetX - width;
    randomHeight = RCEF_RANDOM();
    pos[3] = 1.0f;
    pos[2] = -width * 0.5f;
    pos[1] = randomHeight * -eyeHeight;
    sceVu0ApplyMatrix(pos, target_mtx, pos);
    angle = RCEF_RANDOM() * 360.0f;
    scale = RCEF_RANDOM() * NEEDLES_HIT_SIZE + NEEDLES_HIT_SIZE;
    obj->rot[2] = angle;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    obj->pos[3] = 0;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->pos[0] = pos[0];
    obj->pos[1] = pos[1];
    obj->pos[2] = pos[2];
    obj->scale[2] = obj->scale[1] = obj->scale[0] = scale;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitAnimeEndSeq);
}

