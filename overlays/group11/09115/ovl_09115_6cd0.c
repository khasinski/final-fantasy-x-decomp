#include "p6_attach.h"

extern EgoClass D_01B02E00; /* EgoRing */

void EgoRing_init(EgoRingInit *a)
{
    EgoAttachRing(a, &D_01B02E00);
}
