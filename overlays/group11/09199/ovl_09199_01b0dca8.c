#include "particle_tracker.h"

extern void func_01B0F768(ParticlePositionQuery *);

void func_01B0DCA8(P6Iter *a0)
{
    P6Node *node = a0->cur;

    if (node->mark == a0->mark) {
        a0->done = 0;
    } else {
        P6Node *c = node->last;
        while (c != node) {
            a0->cur = c;
            c = c->prev;
            a0->cur->vt->fn[7](a0);
        }
        a0->cur = node;
        node->mark = a0->mark;
        a0->done = 1;
    }

    if (a0->done & 1) {
        ParticleTracker *s0 = (ParticleTracker *)a0->cur;
        if (s0->particle != 0) {
            ParticlePositionQuery m;
            m.particle = s0->particle;
            m.position = s0->position;
            m.sampleTime = s0->sampleTime;
            func_01B0F768(&m);
            if (m.atEnd != 0) {
                s0->flags |= 1;
            } else {
                s0->flags &= ~1;
            }
        }
    }
}
