#define BLUR_DRAW EgdBlur2_visit
#define BLUR_CAMERA g_ego_world_screen_mtx
#define BLUR_VISIBLE(node) (((node)->fade.flags & 1) && (node)->fade.currentColor[3] > 0.0f)
#define BLUR_INTERPOLATE(node) (((node)->fade.flags & 2))
#include "../../blur_children.inc.c"
