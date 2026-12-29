#include "shared/ego/node/ring_consume.h"

void EgoRing_pop(EgoConsume *arg)
{
    ConsumeRingSegments(arg);
}
