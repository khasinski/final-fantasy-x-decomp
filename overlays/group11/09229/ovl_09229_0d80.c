#include "../frame_particle.h"
#include "../particle_random.h"

#include "ovl_resident.h"
/* DEBT(FAKE): Keep soft-double calls explicit to extend 0.3f at runtime. */
extern double func_002EBBB0(double, double);
extern double func_002EBC70(double, double);

extern FrameParticle *earthquake_debris_alloc(void);
extern int D_01D01ED0;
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
    int odd;
    double d;

    earthquake_yaw_to_dir(v, D_01D01ED0);
    v[0] = v[0] * -40.0f;
    v[2] = v[2] * -40.0f;
    do {
        p = earthquake_debris_alloc();
        if (p == 0) {
            return;
        }
        PARTICLE_RANDOM_FLOAT(r);
        odd = c & 1;
        /* DEBT(ORDER): Compute parity before converting the random angle. */
        __asm__("");
        a = (int)(r * 8192.0f);
        if (odd) {
            a = -a;
        }
        {
            /* DEBT(REG): Load the base angle into $6 before adding the signed offset. */
            register int e __asm__("$6") = D_01D01ED0;
            earthquake_yaw_to_dir(w, e + a);
        }
        PARTICLE_RANDOM_FLOAT(r);
        len = r * 20.0f + 30.0f;
        p->position[0] = base[0] + v[0] + w[0] * len;
        p->position[1] = base[1] - 5.0f;
        p->position[2] = base[2] + v[2] + w[2] * len;
        p->position[3] = 1.0f;
        PARTICLE_RANDOM_FLOAT(r);
        c--;
        /* DEBT(ORDER): Decrement before calculating the scale. */
        __asm__("");
        d = func_002EBBB0(func_002ED038(r * 3.0f), 1.0);
        p->scale = func_002EC440(func_002EBC70(d, func_002ED038(0.3f)));
        p->timer = 0;
        p->frame = 0;
    } while (c != -1);
}
