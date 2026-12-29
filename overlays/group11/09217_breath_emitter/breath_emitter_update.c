#define OVL_9190_FUNC EgoThCst_visit
#define OVL_9190_ROT_FN g_ego_rot_mtx_funcs
#define OVL_9190_DATA0 g_ego_world_screen_mtx
#define OVL_9190_DATA1 g_ego_packet_ptr
#define OVL_9190_HELPER EgoThCst_add_bp
#define OVL_9190_DIR_INIT 0.0f, 0.0f, -1.0f, 1.0f
#define OVL_9190_ROT_AFTER_HELPER
#include "shared/ego/particle/homing_path_update.inc.c"
