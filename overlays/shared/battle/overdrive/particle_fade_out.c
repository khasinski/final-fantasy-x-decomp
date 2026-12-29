#include "reels_scene_work.h"

void particle_fade_out_60f_tick(P8PObj *obj) {
    s32 t = --obj->param.countdown;
    s32 v = (t << 12) / 60;

    obj->channels[3] = v;
    obj->channels[2] = v;
    obj->channels[1] = v;
    obj->channels[0] = v;
    if (t == 0) {
        obj->on_tick = 0;
    }
}
