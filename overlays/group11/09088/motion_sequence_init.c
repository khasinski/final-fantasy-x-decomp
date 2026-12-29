#include "shared/target/target_list_scene.h"

extern void sceVu0UnitMatrix(float (*m)[4]);

void mtx_make_unit_scale_001(float (*m)[4])
{
    sceVu0UnitMatrix(m);
    m[2][2] = 0.01f;
    m[1][1] = 0.01f;
    m[0][0] = 0.01f;
}

void effect_motion_seq_init(int idx, MotionSequence *seq, MotionCommand *commands)
{
    seq->commands = commands;
    seq->chr = effect_target_get_chr_id(idx);
    seq->index = -1;
    seq->wait = 1;
    seq->finished = 0;
    seq->elapsed = 0;
}
