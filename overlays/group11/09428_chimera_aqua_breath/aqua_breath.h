#ifndef FFX_AQUA_BREATH_H
#define FFX_AQUA_BREATH_H

/* Common part of the water breath in 09428, 09465 and 09579: rings of water fly from the mouth of the caster and sweep
 * over the arc in which the targets stand. */
#include "shared/script/rcef/rcef_overlay.h"
#include "vu0.h"

extern float g_sweep_angles[3];     /* the middle, then the two ends of the arc */
extern float g_breath_distance;     /* to 20 behind the target farthest away */
extern float g_breath_height_delta;
extern float g_breath_alpha;
extern int g_breath_frame;
extern int g_breath_travel_frames;
extern int g_cast_done;
extern int g_target_count;
extern float g_target_ground_pos[16][4];
extern int g_target_hit_flags[16];

extern float rcefLerp(int mode, float start, float end, float t);
extern float rcAngleDiff(float a, float b);
extern float rcefTargetGetAngle(int index);
extern float rcefTargetGetDist(int index);
extern float rcefTargetGetHeight(int index);
extern float rcefTargetGetOriginAngle(void);
extern void rcefGetChrElemPos(int chr_id, int elem, float *offset, float *pos);
extern void rcefGetChrPosOptY0(int chr_id, int point, float *pos);

extern void aqua_breath_ready_seq(W3Task *task);
extern void aqua_breath_ring_particle_spawn(RcefObj *obj, float angle, int index, int count);
extern void rcef_spark_trail_parent_task(W3Task *task);
extern void rcef_spark_trail_parent_task_thunk(W3Task *task);
extern void rcef_kick_par_fade_in_task(W3Task *task);

#endif
