#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/motion/motion_sequence.h"
#include "shared/yojimbo_scene.h"

extern P8Motion g_yuna_motion_seq;
extern P8Motion g_caster_motion_seq;

void *effect_target_get_handle(int target);
void effect_chr_dispose_with_mgrp(int model);
void effect_target_set_org_mtx(int target, int matrix);
void effect_motion_seq_end(P8Motion *seq, int motion);
void effect_target_set_visible(int target, int visible);
void effect_set_opponents_visible(int visible);
void effect_camera_free(void);
int particle_mgr_free_all(void *mgr);
void op_et_notice3_origin_on(void);

#define SCENE_CLEANUP yojimbo_summon_scene_cleanup
#define FULL_SCENE
#include "shared/yojimbo_scene_cleanup.inc.c"
