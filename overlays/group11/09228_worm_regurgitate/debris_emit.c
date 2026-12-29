#include "shared/particle/frame_particle.h"
#include "vu0.h"

extern FrameParticle *regurgitate_debris_alloc(void);

void regurgitate_debris_emit(float *base, int n, float k0, float k1)
{
    int c = n - 1;
    FrameParticle *p;
    float r;
    float t1;
    float t0;
    float r3;

    if (n == 0) {
        return;
    }
    do {
        p = regurgitate_debris_alloc();
        if (p == 0) {
            return;
        }
        VU0_RAND_UNIT(r);
        r -= 0.5f;
        t1 = r * k0;
        p->position[0] = base[0] + t1;
        VU0_RAND_UNIT(r);
        t1 = r * k0;
        p->position[1] = base[1] - t1;
        VU0_RAND_UNIT(r);
        r -= 0.5f;
        t0 = r * k0;
        p->position[2] = base[2] + t0;
        p->position[3] = 1.0f;
        VU0_RAND_UNIT(r3);
        p->scale = (float)(((double)r3 + 1.0) * (double)k1);
        p->timer = 0;
        p->frame = 0;
    } while (--c != -1);
}
