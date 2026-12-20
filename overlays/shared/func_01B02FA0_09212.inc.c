/* One function shared by containers 09212, 09643: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    FadeScene *scene = (FadeScene *)SHARED_S1;
    void *s4;
    ModelTrail *trail;
    FadeActor *first;
    FadeActor *second;
    float ang;
    P8Task *t;
    int i;

    s4 = *SHARED_S2(SHARED_S3, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        SHARED_S4(trail, s4);
        trail->steps = 0x96;
        trail->spacing = 2.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    SHARED_S5(SHARED_S3, &scene->actors[1]);
    first = &scene->actors[6];
    SHARED_S6(SHARED_S3, first, 6, 0, 0, 0, 0.3f);
    {
        u8 *dst = (u8 *)scene->actors[6].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    first->position[1] += -850.0f;
    first->rotation[1] = scene->set.yaw;
    first->scale[1] *= 1.5f;
    second = &scene->actors[7];
    SHARED_S6(SHARED_S3, second, 7, 0, 0, 0, 0.075f);
    {
        u8 *dst = (u8 *)scene->actors[7].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    second->position[1] += -1070.0f;
    second->rotation[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1] - 1100.0f;
    ang = scene->set.yaw + 2.8274333f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    SHARED_S7(-1, scene->model, scene->angles);
    INIT_TRAIL_LIGHTING(scene);
    scene->set.state = 1;
    scene->set.fadeFrames = 100;
    t = SHARED_S8(SHARED_S9);
    scene->set.drawTask = t;
    SHARED_S10(t);
}
