#include "common.h"

#include "ovl_resident.h"
#include "p8_motion.h"
#include "yojimbo_scene.h"
#include "externs.h"
extern P8Motion g_caster_motion_seq;

extern void effect_set_opponents_visible(int);
extern void effect_target_set_org_mtx(int, int);
extern void effect_chr_dispose_with_mgrp(int);
extern void effect_motion_seq_end(P8Motion *, int);
extern void particle_mgr_free_all(void *);
extern void effect_camera_free(void);

#define SCENE_CLEANUP yojimbo_summon_short_scene_cleanup
#include "../../yojimbo_scene_cleanup.inc.c"
