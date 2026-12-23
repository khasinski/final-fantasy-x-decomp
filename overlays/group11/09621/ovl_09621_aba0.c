#include "p6_overlay.h"
#include "vu0_overlay.h"

extern EgoClass D_01B050F0; /* EgoBgValL */
extern void yiGetBackColor(void *);
extern void yiGetFogColor(void *);
extern void yiSetColorScale(void *);
extern void yiRenderEnable(int);

void EgoBgValL_init(EgoAttachArg *arg) {
    int color[4];
    EgoNode *obj = arg->node;
    EgoNode *parent = arg->parent;
    char *base = (char *)obj;
    obj->klass = &D_01B050F0;
    obj->mark = 0xff;
    obj->last = obj;
    obj->first = obj;
    obj->parent = parent;
    obj->b1B = 0;
    if (parent) {
        obj->next = parent;
        obj->prev = parent->last;
        if (parent->last == parent) {
            parent->first = obj;
        } else
            parent->last->next = obj;
        parent->last = obj;
        parent->count++;
    }
    yiGetBackColor(base + 0xc0);
    yiGetFogColor(color);
    {
        char *one50 = base + 0x50;
        char *back = base + 0x80;
        char *one60 = base + 0x60;
        char *zero70 = base + 0x70;
        char *one20 = base + 0x20;
        {
            char *one30 = base + 0x30;
            char *zero40 = base + 0x40;
            OVL_LIGHT_INIT(color, back, zero70, zero40, one50, one60, one20, one30);
            yiSetColorScale(one20);
        }
    }
    yiRenderEnable(4);
    {
        float one = 1.0f;
        float step = 0.005f;
        *(float *)(base + 0xd8) = one;
        *(int *)(base + 0xe8) = 1;
        *(float *)(base + 0xdc) = step;
        *(float *)(base + 0xd4) = one;
    }
}
