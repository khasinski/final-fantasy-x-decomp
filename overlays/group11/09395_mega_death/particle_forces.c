#include "shared/particle/animated/animated_particle.h"
#include "shared/draw/vu0_overlay.h"

void anim_particle_pool_set_forces(AnimatedParticlePool *pool, float gravity, float drag, float *matrix)
{
    float *destination = pool->matrix;
    /* DEBT(REG): Test the matrix in a2 while a1 retains the copy source. */
    register float *source __asm__("$6") = matrix;
    float zero = 0.0f;

    if (gravity != zero) {
        pool->gravity_on = 1;
        pool->gravity = gravity;
    } else {
        pool->gravity_on = 0;
        /* DEBT(ORDER): Reload zero on the disabled gravity path. */
        __asm__("" : : : "$f0");
    }
    zero = 0.0f;

    /* DEBT(FAKE): Reproduce the explicit nop before the drag comparison. */
    MIPS_NOP();
    if (drag != zero) {
        pool->drag_on = 1;
        pool->drag = drag;
    } else {
        pool->drag_on = 0;
    }

    if (source != 0) {
        pool->matrix_on = 1;
        sceVu0CopyMatrix(destination, matrix);
    } else {
        pool->matrix_on = 0;
    }
}
