#include "shared/script/rcef/rcef_overlay.h"
extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern u8 g_effect_oef2_packet[];
void aqua_breath_init_bone4a_seq(W3Task *task);
void aqua_breath_ready_seq(W3Task *task);
void aqua_breath_windup_m178_30f_seq(W3Task *task);
void rcef_seq_spawn_target_waves_wait_motion(W3Task *task);
void aqua_breath_sustain_m179_60f_seq(W3Task *task);
void aqua_breath_recover_m180_seq(W3Task *task);
void aqua_breath_finish_seq(W3Task *task);
void aqua_breath_task_end_seq(W3Task *task);

#define RCEF_FIRST_SEQ aqua_breath_init_bone4a_seq
#define RCEF_PAR_HEAP_SIZE 0xC0000
#include "shared/script/rcef/rcef_callbacks.inc.c"
