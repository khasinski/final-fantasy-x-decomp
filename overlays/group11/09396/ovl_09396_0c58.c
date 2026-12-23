#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00C58..0x01B00FBC)
 * .text: 8 functions (856 bytes)
 */
#include "effect_script.h"
#include "common.h"

#include "ovl_resident.h"
typedef unsigned long u64;

extern u8 *D_01B07AE4;
extern u8 *D_01B07B68;
extern int D_01B07A98;
extern int D_01B07B5C;
extern u8 D_01B07AA0[];
extern EffectScript D_01B07AE8;
extern P8Motion D_01B07B48;

int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void effect_task_free(void *a0);
int particle_mgr_update(void *a0, void *a1);
float effect_target_get_yaw(int a0);
void effect_target_get_pos(int a0, void *a1, int a2);
u8 *particle_mgr_get_resource(void *a0, int a1);
void op_md_tex0_reset(int a0, u64 a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_get_bone_pos(int a0, int a1, void *a2, void *a3);
float MsCameraGetScrDpt(void);
void effect_copy_screen_camera_mtx(void *a0, void *a1);

void func_01B00E18(void);
void mind_blast_calc_camera_front_pose(void *a0, float *a1);

void mind_blast_script_task(void *a0)
{
    u8 *w = D_01B07B68;
    int r0 = effect_script_run(&D_01B07AE8);
    int r1 = effect_motion_seq_update(&D_01B07B48);

    if (r0 == 1 && r1 == 1) {
        *(int *)(w + 0xC00) = 1;
        func_01B00E18();
        effect_task_free(a0);
    }
}

void mind_blast_particles_task(void)
{
    u8 *w = D_01B07B68;
    int r = particle_mgr_update(D_01B07AA0, D_01B07AE4);

    if (r == 1 && *(int *)(w + 0xC00) == 1) {
        MsEffectTerminate(D_01B07A98);
    }
}

void mind_blast_work_init(void)
{
    u8 *w = D_01B07B68;

    *(float *)(w + 0x980) = 0.0f;
    *(float *)(w + 0x984) = effect_target_get_yaw(-1);
    *(float *)(w + 0x988) = 0.0f;
    *(float *)(w + 0x98C) = 0.0f;
    effect_target_get_pos(-1, w + 0x990, 3);
    *(int *)(w + 0xC00) = 0;
    D_01B07B5C = 1;
}

void mind_blast_rebind_shatter_tex0(void)
{
    int i;

    for (i = 3; i < 0x36; i++) {
        u8 *p = particle_mgr_get_resource(D_01B07AA0, i);
        op_md_tex0_reset(*(int *)(p + 0x1C), 0x000664A21A00ULL);
    }
}

void func_01B00E18(void)
{
}

void mind_blast_hand_emitters_start(void)
{
    u8 *w = D_01B07B68;
    u8 *s0 = D_01B07AA0;
    u8 *s2 = w + 0x720;

    particle_mgr_start(s0, s2, 0, 0, 0, 0, 0.35f);
    effect_target_get_bone_pos(-1, 0x17, 0, w + 0x7F0);
    *(float *)(s2 + 0xC4) = *(float *)(w + 0x984);

    s2 = w + 0x850;
    particle_mgr_start(s0, s2, 0, 0, 0, 0, 0.35f);
    effect_target_get_bone_pos(-1, 0x1A, 0, w + 0x920);
    *(float *)(s2 + 0xC4) = *(float *)(w + 0x984);
}

float effect_camera_get_depth_scale(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}

void mind_blast_calc_camera_front_pose(void *a0, float *a1)
{
    float m0[16];
    float m1[16];

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(a0, m1);
    a1[0] = 0.0f;
    a1[1] = 0.0f;
    a1[2] = 5.0f;
    a1[3] = 1.0f;
    sceVu0ApplyMatrix(a1, a0, a1);
    a1[3] = 1.0f;
}

void mind_blast_follow_camera_cb(u8 *a0)
{
    mind_blast_calc_camera_front_pose(a0 + 0x80, (float *)(a0 + 0xD0));
}
