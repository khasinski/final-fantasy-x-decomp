#include "point_distance.h"

float vec3_distance(void *a, void *b)
{
    return pointDistance(a, b, 1);
}
