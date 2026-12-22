#include "p6_reserve.inc"

extern EgoClass D_01B08C10; /* EgoRing */

void func_01B0A4F8(EgoRingInit *a)
{
    EgoAttachRing(a, &D_01B08C10);
}

void func_01B0A588(EgoReservation *a)
{
    ReserveRing(a);
}
