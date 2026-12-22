#include "vu0.h"

#include "ovl_resident.h"
extern void EgoNode_detach(void *);
extern void yiRenderDisable(int);
extern void yiRenderEnable(int);
extern void yiSetFogColor(void *);

void ovl_09621_01b0acb0(char **a0)
{
    int vec0[4];
    int vec1[4];
    void *arg[4];
    char *p;
    char *src;
    int *v1;

    arg[0] = *a0;
    EgoNode_detach(arg);
    p = *a0;
    v1 = vec1;
    src = p + 0x80;
    __asm__ volatile("vaddw.xyz $vf31, $vf0, $vf0w\n"
                     "vmove.w  $vf31, $vf0\n"
                     "sqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf31, 0(%1)\n"
                     "vftoi0.xyzw $vf31, $vf31\n"
                     "sqc2     $vf31, 0(%2)"
                     :
                     : "r"(vec0), "r"(src), "r"(v1)
                     : "memory");
    yiSetBackColor(p + 0xC0);
    yiSetColorScale(vec0);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(v1);
}
