#include "shared/ego_ring_consume.h"

void EgoRing_pop_front(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
