#ifndef FFX_RCEF_SEQ_H
#define FFX_RCEF_SEQ_H

#include "rcef_overlay.h"

/* Shared prototypes for common W3Task sequence steps used across RCEF
 * battle-effect overlays. */

void rcef_seq_task_finish(W3Task *t);
void rcef_seq_ready0_wait_motion(W3Task *t);
void rcef_seq_apply_damage_wait_only(W3Task *t);
void rcef_seq_ready_wait_motion(W3Task *t);
void rcef_seq_reset_caster_motion(W3Task *t);
void rcef_seq_restore_color_wait(W3Task *t);
void rcef_seq_reset_caster_wait_only(W3Task *t);
void rcef_seq_spawn_target_par_darken(W3Task *t);
void rcef_seq_dispatch_finish(W3Task *t);
void rcef_seq_reset_caster_wait_sound(W3Task *t);

#endif /* FFX_RCEF_SEQ_H */
