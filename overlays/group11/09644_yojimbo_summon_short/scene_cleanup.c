#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/motion/motion_sequence.h"
#include "group11/09474_yojimbo_summon/yojimbo_scene.h"
#include "packet_state.h"
extern P8Motion g_caster_motion_seq;

extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(P8Motion *, int);
extern int particle_mgr_free_all(void *);
extern void effect_camera_free(void);

#define SCENE_CLEANUP yojimbo_summon_short_scene_cleanup
#include "group11/09474_yojimbo_summon/yojimbo_scene_cleanup.inc.c"
