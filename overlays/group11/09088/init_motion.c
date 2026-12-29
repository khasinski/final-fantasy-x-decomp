#include "shared/target/target_list_scene.h"

extern void sceVu0UnitMatrix(float (*m)[4]);

void mtx_make_unit_scale_001(float (*m)[4])
{
    sceVu0UnitMatrix(m);
    m[2][2] = 0.01f;
    m[1][1] = 0.01f;
    m[0][0] = 0.01f;
}

void effect_motion_seq_init(int a0, MotionSequence *s, MotionCommand *commands)
{
    s->commands = commands;
    s->chr = effect_target_get_chr_id(a0);
    s->index = -1;
    s->wait = 1;
    s->finished = 0;
    s->elapsed = 0;
}
