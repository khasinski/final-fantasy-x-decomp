#define DRAW_ARCS opus_arcs_draw_hooked
#define ARC_MARKERS
#define ARC_REG "$16"
#define ARC_INDEX_REG "$20"
#define VERTEX_COUNT_REG "$19"
#define TOTAL_REG "$8"
#define NEXT_ARC_REG "$17"
#define NEXT_INDEX_REG "$16"
#include "shared/draw/arcs_draw.inc.c"
