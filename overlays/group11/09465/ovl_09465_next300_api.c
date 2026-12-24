/* Battle-effect overlay 9465: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void aqua_breath_init_bone0b_seq(W3Task *task);
#define RCEF_FIRST_SEQ aqua_breath_init_bone0b_seq
#define RCEF_PAR_HEAP_SIZE 0xC0000
#include "../../rcef_ovl_api.inc.c"
