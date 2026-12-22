#include "p6_reserve.inc"

extern EgoClass D_01B08C10; /* EgoRing */

void EgoRing_init(EgoRingInit *a)
{
    EgoAttachRing(a, &D_01B08C10);
}

void EgoRing_reserve(EgoReservation *a)
{
    ReserveRing(a);
}
