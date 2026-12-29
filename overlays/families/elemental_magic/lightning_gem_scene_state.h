#ifndef OVL_09726_ROLLING_THUNDER_BURST_H
#define OVL_09726_ROLLING_THUNDER_BURST_H

#include "shared/particle/burst_work.h"

extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;

#endif
