/* One function shared by containers 09250, 09395, 09414, 09415, 09419, 09420, 09521, 09532, 09533, 09549, 09685, 09713; the includer declares the types and externs. */
AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *p, ShapeAnimation *a)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active == 0) {
            anim_particle_spawn(q, a);
            return q;
        }
    }
    return 0;
}
