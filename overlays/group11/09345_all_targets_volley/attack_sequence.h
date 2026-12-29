#ifndef OVL_09345_EXTERNS_H
#define OVL_09345_EXTERNS_H

#include "shared/script/rcef/rcef_overlay.h"

/* Shared extern declarations for overlay container 09345. */
extern void rcefSetChrDirTarget2(int, int, int, int);
extern void rcefGetChrElemPos(int chr, int bone, float *in_off, float *out_pos);

extern void all_attack_ready_seq(W3Task *t);
extern void all_attack_second_volley_motion_seq(W3Task *t);
extern void all_attack_recover_motion_seq(W3Task *t);
extern void all_attack_projectile_launch_seq(W3Task *t);
extern void all_attack_damage_delay_seq(W3Task *t);
extern void all_attack_spawn_muzzle_pair_seq(W3Task *t);
extern void all_attack_task_end_seq(W3Task *t);

#endif /* OVL_09345_EXTERNS_H */
