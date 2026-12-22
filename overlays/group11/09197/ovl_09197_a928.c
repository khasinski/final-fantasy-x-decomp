#include "p6_reserve.inc"
#include "p6_consume.h"

void EgoAncBld_reserve(EgoReservation *a)
{
    ReserveRing(a);
}

void EgoAncBld_pop(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
