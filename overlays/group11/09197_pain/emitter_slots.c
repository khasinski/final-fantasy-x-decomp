#include "shared/ego_ring_reserve.inc"
#include "shared/ego_ring_consume.h"

void EgoAncBld_reserve(EgoReservation *a)
{
    ReserveRing(a);
}

void EgoAncBld_pop(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
