#include "p6_attach.h"

extern EgoClass g_vt_fb80; /* EgoRing */

void EgoRing_init(EgoRingInit *a)
{
    EgoAttachRing(a, &g_vt_fb80);
}
