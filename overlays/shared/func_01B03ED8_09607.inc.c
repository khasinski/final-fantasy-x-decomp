/* One function shared by containers 09607, 09656: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    ParticleScene9607 *scene = SHARED_S1;
    P8Task *task;

    yiRectToOMD_maketex(SHARED_S2, scene->bounds.min, scene->bounds.max, 128,
                  0x201D0UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = SHARED_S3(SHARED_S4);
    SHARED_S5(task);
    scene->updateTask = task;

    task = SHARED_S3(SHARED_S6);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    SHARED_S5(task);
}
