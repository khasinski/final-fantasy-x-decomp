#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B060A0[];
extern u8 D_01BE4940[];
extern u8 D_01CAC030[];

extern void event_particle_group_reset(void *);
extern void effect_cue_tex_clut_all(void *);
extern void effect_camera_init_prio8(int);
extern void effect_camera_set_active(int);

int event_scene_ovl_init(int a0) {
    u8 *p = D_01B060A0;
    D_01B06060 = a0;
    event_particle_group_reset(p);
    event_particle_group_reset(p + 0x790);
    event_particle_group_bind_chr(p, 0x20EE);
    effect_cue_tex_clut_all(D_01CAC030);
    D_01B06FC0 = D_01BE4940;
    op_oef2_set2(D_01BE4940);
    effect_camera_init_prio8(0);
    effect_camera_set_active(0);
    MsEffectCameraEnd(0);
    D_01B07CD4 = 0;
    D_01B06FC4 = D_01B06FC8 = 0;
    D_01B06FCC = D_01B06FD0 = D_01B06FD4 = D_01B06FD8 = D_01B06FDC = D_01B06FE0 = D_01B06FE4 = D_01B06FE8 = -1;
    return 0;
}
