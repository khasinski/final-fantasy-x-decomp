#define BLUR_DRAW func_01B0B298
#define BLUR_CAMERA D_01B00A70
#define BLUR_VISIBLE(node) ((node)->fade.currentColor[3] > 0.0f)
#define BLUR_INTERPOLATE(node) ((node)->fade.flags)
#include "../../blur_children.inc.c"
