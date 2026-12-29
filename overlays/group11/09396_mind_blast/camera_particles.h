#ifndef OVL_09396_EXTERNS_H
#define OVL_09396_EXTERNS_H

#include "shared/battle/effect_api.h"

/* Shared extern declarations for overlay container 09396. */
extern unsigned long g_GsEnvInitPacket[];
extern unsigned char g_particle_mgr[];
extern void mind_blast_follow_camera_cb(P8PObj *);
extern float effect_camera_get_depth_scale(void);
extern void mind_blast_calc_camera_front_pose(void *mtx, float *pos);

#endif /* OVL_09396_EXTERNS_H */
