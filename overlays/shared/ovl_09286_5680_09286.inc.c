/* One function shared by containers 09286, 09411: the includer defines SHARED_FN and declares the types and externs. */
OvlPoolPart *SHARED_FN(void)
{
    int i;
    int idx = g_simple_particle_next_index;

    for (i = 0; i < g_simple_particle_pool_size; i++) {
        OvlPoolPart *p = &g_simple_particle_pool[idx];
        idx++;
        if (idx >= g_simple_particle_pool_size) {
            idx = 0;
        }
        if (!p->active) {
            p->active = 1;
            p->w44 = 0x80808080;
            p->w40 = 0;
            p->w48 = 0x80808080;
            g_simple_particle_next_index = idx;
            p->h50 = 0;
            return p;
        }
    }
    return 0;
}
