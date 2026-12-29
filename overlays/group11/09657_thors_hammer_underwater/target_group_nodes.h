#ifndef OVL_09657_EXTERNS_H
#define OVL_09657_EXTERNS_H

#include "shared/ego/task_and_control_init.h"

/* Shared extern declarations for overlay container 09657. */
extern EgoVec g_ego_unit_scale;               /* scale 1 */
extern EgoNode g_scene_root;
extern EgoNode g_precam_scene_root;
extern EgoVec g_target_group_pos;               /* center of the targets */
extern void EgoListItm_unlink(void *);

#endif /* OVL_09657_EXTERNS_H */
