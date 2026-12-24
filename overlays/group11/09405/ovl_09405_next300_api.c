/* Battle-effect overlay 9405: byte-exact C helpers and callbacks. */
#include "rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void munch_init_seq(W3Task *task);
#define RCEF_FIRST_SEQ munch_init_seq
#include "../../rcef_ovl_api.inc.c"
