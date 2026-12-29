/* One function shared by containers 09250, 09395, 09414, 09415, 09419, 09420, 09521, 09532, 09533, 09549, 09685, 09713; the includer declares the types and externs. */
void *anim_particle_pool_draw(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = particle_anim_draw_zbias(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}
