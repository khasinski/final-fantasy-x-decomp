#define BLUR_DRAW func_01B12260
#define BLUR_CAMERA D_01B00F00
#define BLUR_VISIBLE(node) (((node)->flags & 1) && (node)->v20[3] > 0.0f)
#define BLUR_INTERPOLATE(node) (((node)->flags & 2))
#include "../../blur_children.inc.c"
