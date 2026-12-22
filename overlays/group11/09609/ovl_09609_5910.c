#include "scene.h"

void particle_fade_out_60f_tick(P8PObj *arg0) {
    s32 t = --arg0->param.countdown;
    s32 v = (t << 12) / 60;

    arg0->channels[3] = v;
    arg0->channels[2] = v;
    arg0->channels[1] = v;
    arg0->channels[0] = v;
    if (t == 0) {
        arg0->on_tick = 0;
    }
}
