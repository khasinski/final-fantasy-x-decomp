#include "shared/ego/node/attach.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

void EgoRing_init(EgoRingInit *a)
{
    EgoAttachRing(a, &g_ego_ring_class);
}
