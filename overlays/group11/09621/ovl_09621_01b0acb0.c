#include "vu0.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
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
    OVL_ONE_FTOI0(vec0, src, v1);
    yiSetBackColor(p + 0xC0);
    yiSetColorScale(vec0);
    yiRenderDisable(4);
    yiRenderEnable(1);
    yiSetFogColor(v1);
}
