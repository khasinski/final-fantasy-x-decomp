/* Effect 09405 (Munch, Chow Time): the caster goes to the first target, sucks it in, chews it twice and spits it out;
 * while it is held, the target follows a bone of the caster. The target bounces three times, gets the damage at the
 * first bounce, and a yellow tint on it fades away. This file has the entry points of the overlay; rcef_ovl_init
 * starts the first step in target_status_init.c. */
#include "shared/script/rcef/rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void munch_init_seq(W3Task *task);
#define RCEF_FIRST_SEQ munch_init_seq
#include "shared/script/rcef/rcef_callbacks.inc.c"
