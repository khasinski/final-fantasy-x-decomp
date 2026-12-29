#include "shared/ego/node/ring_reserve.inc"
#include "shared/ego/node/ring_consume.h"

void EgoAncBld_reserve(EgoReservation *a)
{
    ReserveRing(a);
}

void EgoAncBld_pop(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
