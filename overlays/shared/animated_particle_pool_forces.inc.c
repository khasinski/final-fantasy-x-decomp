/* One function shared by containers 09250, 09414, 09415, 09419, 09420, 09521, 09532, 09533, 09549, 09685, 09713: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(AnimatedParticlePool *p, float *matrix, float gravity, float drag)
{
    if (gravity != 0.0f) {
        p->gravity_on = 1;
        p->gravity = gravity;
    } else {
        p->gravity_on = 0;
    }
    if (drag != 0.0f) {
        p->drag_on = 1;
        p->drag = drag;
    } else {
        p->drag_on = 0;
    }
    if (matrix != 0) {
        p->matrix_on = 1;
        sceVu0CopyMatrix(p->matrix, matrix);
    } else {
        p->matrix_on = 0;
    }
}
