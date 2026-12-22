#include "p6_attach.h"

extern EgoClass D_01B02E00; /* EgoRing */

void func_01B03D98(EgoRingInit *a)
{
    EgoAttachRing(a, &D_01B02E00);
}
