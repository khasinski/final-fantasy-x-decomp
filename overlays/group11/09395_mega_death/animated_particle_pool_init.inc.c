/* One function shared by containers 09250, 09395, 09414, 09415, 09419, 09420, 09521, 09532, 09533, 09549, 09685, 09713; the includer declares the types and externs. */
void anim_particle_pool_init(AnimatedParticlePool *p, AnimatedParticle *items, int n)
{
    int i;
    memset(p, 0, sizeof(*p));
    p->count = n;
    p->items = items;
    p->gravity_on = 0;
    p->drag_on = 0;
    p->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        anim_particle_reset(items);
    }
}
