/* Effect 09345 (All): two volleys at all targets, built from chained tasks of the resident RCEF library. The caster
 * turns to the first target and fires two projectiles from bones 0x18 and 0x25, then turns to the last target and
 * fires two more. They land near these two targets; every target takes its damage in two steps. This file starts the
 * scene, the steps are in the other files. */
#include "shared/script/rcef/rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern u8 g_effect_oef2_packet[];
void all_attack_init_targets_seq(W3Task *t);

#define RCEF_FIRST_SEQ all_attack_init_targets_seq
#include "shared/script/rcef/rcef_callbacks.inc.c"
