/* One function shared by containers 09286, 09411: the includer defines SHARED_FN and declares the types and externs. */
void *SHARED_FN(OvlPoolPart *buf, int count)
{
    int i;
    P8Task *task;

    g_simple_particle_pool = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_simple_particle_next_index = 0;
    g_simple_particle_pool_size = count;
    g_active_particle_count = 0;
    task = effect_task_alloc(simple_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}
