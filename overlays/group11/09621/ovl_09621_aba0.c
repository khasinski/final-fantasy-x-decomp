#include "p6_overlay.h"

extern EgoClass D_01B050F0; /* EgoBgValL */
extern void yiGetBackColor(void *);
extern void yiGetFogColor(void *);
extern void yiSetColorScale(void *);
extern void yiRenderEnable(int);

void func_01B0ABA0(EgoAttachArg *arg) {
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
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "vitof0.xyzw $vf30, $vf31\n"
                             "sqc2     $vf30, 0(%1)\n"
                             "vsub.xyzw $vf31, $vf0, $vf0\n"
                             "sqc2     $vf31, 0(%2)\n"
                             "sqc2     $vf31, 0(%3)\n"
                             "vaddw.xyz $vf31, $vf0, $vf0w\n"
                             "vmove.w  $vf31, $vf0\n"
                             "sqc2     $vf31, 0(%4)\n"
                             "sqc2     $vf31, 0(%5)\n"
                             "sqc2     $vf31, 0(%6)\n"
                             "sqc2     $vf31, 0(%7)"
                             :
                             : "r"(color), "r"(back), "r"(zero70), "r"(zero40), "r"(one50), "r"(one60), "r"(one20), "r"(one30)
                             : "memory");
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
