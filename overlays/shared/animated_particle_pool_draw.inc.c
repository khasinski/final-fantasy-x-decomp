/* One function shared by containers 09250, 09395, 09414, 09415, 09419, 09420, 09521, 09532, 09533, 09549, 09685, 09713: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void *SHARED_FN(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = SHARED_S1(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}
