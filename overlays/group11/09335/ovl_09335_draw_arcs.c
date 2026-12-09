#define DRAW_ARCS func_01B07FE0
#define ARC_MARKERS
/* DEBT(REG): Select $16 for ARC_REG in this overlay’s shared implementation. */
#define ARC_REG "$16"
/* DEBT(REG): Select $20 for ARC_INDEX_REG in this overlay’s shared implementation. */
#define ARC_INDEX_REG "$20"
/* DEBT(REG): Select $19 for VERTEX_COUNT_REG in this overlay’s shared implementation. */
#define VERTEX_COUNT_REG "$19"
/* DEBT(REG): Select $8 for TOTAL_REG in this overlay’s shared implementation. */
#define TOTAL_REG "$8"
/* DEBT(REG): Select $17 for NEXT_ARC_REG in this overlay’s shared implementation. */
#define NEXT_ARC_REG "$17"
/* DEBT(REG): Select $16 for NEXT_INDEX_REG in this overlay’s shared implementation. */
#define NEXT_INDEX_REG "$16"
#include "draw_arcs.inc.c"
