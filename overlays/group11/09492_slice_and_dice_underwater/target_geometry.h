#ifndef OVL_09492_TARGET_GEOMETRY_H
#define OVL_09492_TARGET_GEOMETRY_H

/* Intersect the line from start to end with the arena circle in the XZ plane.
 * Returns the number of intersections. The caller uses the forward point. */
int slice_dice_uw_intersect_arena(float *out, float *start, float *end);

#endif
