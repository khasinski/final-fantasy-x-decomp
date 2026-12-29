#include "attach.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

void EgoRing_init(EgoRingInit *msg)
{
    EgoAttachRing(msg, &g_ego_ring_class);
}
