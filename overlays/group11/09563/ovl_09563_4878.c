#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 g_particle_groups[];
extern u8 g_effect_oef2_data[];
extern u8 g_preload_tex_oef2_data[];

extern void event_particle_group_reset(void *);
extern void effect_cue_tex_clut_all(void *);
extern void effect_camera_init_prio8(int);
extern void effect_camera_set_active(int);

int event_scene_ovl_init(int a0) {
    u8 *p = g_particle_groups;
    g_effect_id = a0;
    event_particle_group_reset(p);
    event_particle_group_reset(p + 0x790);
    event_particle_group_bind_chr(p, 0x20EE);
    effect_cue_tex_clut_all(g_preload_tex_oef2_data);
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    effect_camera_init_prio8(0);
    effect_camera_set_active(0);
    MsEffectCameraEnd(0);
    g_camera_keyframe = 0;
    g_effect_frame = g_particle_env_ready = 0;
    g_flag0_frame = g_flag1_frame = g_flag2_frame = g_flag3_frame = g_flag4_frame = g_flag5_frame = g_flag6_frame = g_flag7_frame = -1;
    return 0;
}
