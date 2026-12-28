#include "point_distance.h"

float vec3_distance_xz(void *a, void *b)
{
    return pointDistance(a, b, 0);
}
