#include "p6_attach.h"

extern EgoClass g_vt_fb80; /* EgoRing */

void func_01B0FB80(EgoRingInit *a)
{
    EgoAttachRing(a, &g_vt_fb80);
}
