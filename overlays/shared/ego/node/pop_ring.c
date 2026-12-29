#include "ring_consume.h"

void EgoRing_pop(EgoConsume *msg)
{
    ConsumeRingSegments(msg);
}
