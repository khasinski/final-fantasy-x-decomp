#define DRAW_ARCS func_01B08430
/* DEBT(REG): Select $11 for ARC_REG in this overlay’s shared implementation. */
#define ARC_REG "$11"
/* DEBT(REG): Select $13 for ARC_INDEX_REG in this overlay’s shared implementation. */
#define ARC_INDEX_REG "$13"
/* DEBT(REG): Select $12 for VERTEX_COUNT_REG in this overlay’s shared implementation. */
#define VERTEX_COUNT_REG "$12"
/* DEBT(REG): Select $10 for TOTAL_REG in this overlay’s shared implementation. */
#define TOTAL_REG "$10"
/* DEBT(REG): Select $9 for NEXT_ARC_REG in this overlay’s shared implementation. */
#define NEXT_ARC_REG "$9"
/* DEBT(REG): Select $8 for NEXT_INDEX_REG in this overlay’s shared implementation. */
#define NEXT_INDEX_REG "$8"
#include "draw_arcs.inc.c"
