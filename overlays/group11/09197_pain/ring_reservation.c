#include "shared/ego/node/ring_reserve.inc"

extern EgoClass g_ego_ring_class; /* EgoRing */

void EgoRing_init(EgoRingInit *a)
{
    EgoAttachRing(a, &g_ego_ring_class);
}

void EgoRing_reserve(EgoReservation *a)
{
    ReserveRing(a);
}
