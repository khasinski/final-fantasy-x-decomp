    int i;
    P8Task *task;

    g_part_buf = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_part_cur = 0;
    g_part_max = count;
    g_part_unk = 0;
    task = effect_task_alloc(simple_particle_pool_update);
    effect_task_enqueue(task);
    return task;
