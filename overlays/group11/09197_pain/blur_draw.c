#define BLUR_DRAW EgdBlur_visit
#define BLUR_CAMERA g_ego_world_screen_mtx
#define BLUR_VISIBLE(node) ((node)->fade.currentColor[3] > 0.0f)
#define BLUR_INTERPOLATE(node) ((node)->fade.flags)
#include "shared/draw/blur/blur_children.inc.c"
