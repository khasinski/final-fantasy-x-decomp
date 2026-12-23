#include "scene.h"

void tornado_double_flash_start(void) {
    SceneWork_09441 *s = D_01B093A8;
    ColorTrack *p = &s->colors[1];

    p->end[2] = 0xFF;
    p->end[1] = 0xFF;
    p->end[0] = 0xFF;
    p->end[3] = 0x80;
    p->blend = 0x48;
    p->start[3] = 0;
    p->start[2] = 0;
    p->start[1] = 0;
    p->start[0] = 0;
    p->delay = 0;
    p->fix = 0;
    effect_color_flash_start(p, 0x1E);
    p->hold = 1;

    p = &s->colors[2];
    p->start[2] = 0xFF;
    p->start[1] = 0xFF;
    p->start[0] = 0xFF;
    p->start[3] = 0x80;
    p->blend = 0x48;
    p->end[3] = 0;
    p->end[2] = 0;
    p->end[1] = 0;
    p->end[0] = 0;
    p->fix = 0;
    p->delay = 0x1F;
    effect_color_flash_start(p, 0x3C);
}
