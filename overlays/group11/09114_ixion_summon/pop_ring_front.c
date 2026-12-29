#include "shared/ego/node/ring_consume.h"

void EgoRing_pop_front(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
