/* Effect 09465 (Aqua Breath): entry points of the overlay, which hand the scene to the rcef system of the main
 * program. sweep_init.c measures the fan that covers all targets; the caster then sweeps a spray of water
 * from bone 11 over it and back. A target gets its damage and a splash when a spray particle comes near it
 * (splash.c). The spray tasks are shared with 09579 (Aqua Breath 60A3). */
#include "shared/script/rcef/rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void aqua_breath_init_bone0b_seq(W3Task *task);
#define RCEF_FIRST_SEQ aqua_breath_init_bone0b_seq
#define RCEF_PAR_HEAP_SIZE 0xC0000
#include "shared/script/rcef/rcef_callbacks.inc.c"
