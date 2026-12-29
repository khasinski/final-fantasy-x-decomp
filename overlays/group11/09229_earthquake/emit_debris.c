#include "shared/particle/frame_particle.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
extern FrameParticle *earthquake_debris_alloc(void);
extern int g_caster_yaw16;
extern void earthquake_yaw_to_dir(float *, int);

void earthquake_debris_emit(float *base)
{
    float v[4];
    float w[4];
    int c = 3;
    FrameParticle *p;
    float r;
    float len;
    int a;
    float s = 0.3f;

    earthquake_yaw_to_dir(v, g_caster_yaw16);
    v[0] *= -40.0f;
    v[2] *= -40.0f;
    do {
        p = earthquake_debris_alloc();
        if (p == 0) {
            return;
        }
        VU0_RAND_UNIT(r);
        a = (int)(r * 8192.0f);
        if (c & 1) {
            a = -a;
        }
        earthquake_yaw_to_dir(w, g_caster_yaw16 + a);
        VU0_RAND_UNIT(r);
        len = r * 20.0f + 30.0f;
        p->position[0] = base[0] + v[0] + w[0] * len;
        p->position[1] = base[1] - 5.0f;
        p->position[2] = base[2] + v[2] + w[2] * len;
        p->position[3] = 1.0f;
        VU0_RAND_UNIT(r);
        p->scale = (r * 3.0f + 1.0) * s;
        p->timer = 0;
        p->frame = 0;
        c--;
    } while (c != -1);
}
