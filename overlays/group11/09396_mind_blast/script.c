#include "shared/motion/motion_sequence.h"
/* EE Battle-Effect Overlay: group 0x11, file 09396 (0x01B00C58..0x01B00FBC)
 * .text: 8 functions (856 bytes)
 */
#include "shared/script/effect_script.h"
#include "scene.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#include "camera_particles.h"
typedef unsigned long u64;

extern u8 *g_ppp_packet_buf;
extern MindBlastWork *g_scene_work;
extern int g_effect_id;
extern int g_caster_motion_seq_done;
extern u8 g_particle_mgr[];
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;

u8 *particle_mgr_get_resource(void *mgr, int idx);
void op_md_tex0_reset(void *model, u64 tex0);

void mind_blast_cleanup_stub(void);

void mind_blast_script_task(P8Task *task)
{
    MindBlastWork *w = g_scene_work;
    int r0 = effect_script_run(&g_scene_script);
    int r1 = effect_motion_seq_update(&g_caster_motion_seq);

    if (r0 == 1 && r1 == 1) {
        w->finished = 1;
        mind_blast_cleanup_stub();
        effect_task_free(task);
    }
}

void mind_blast_particles_task(P8Task *task)
{
    MindBlastWork *w = g_scene_work;
    int r = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r == 1 && w->finished == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void mind_blast_work_init(void)
{
    MindBlastWork *w = g_scene_work;

    w->casterRot.v.x = 0.0f;
    w->casterRot.v.y = effect_target_get_yaw(-1);
    w->casterRot.v.z = 0.0f;
    w->casterRot.v.w = 0.0f;
    effect_target_get_pos(-1, w->casterPos.f, 3);
    w->finished = 0;
    g_caster_motion_seq_done = 1;
}

void mind_blast_rebind_shatter_tex0(void)
{
    int i;

    for (i = 3; i < 0x36; i++) {
        u8 *p = particle_mgr_get_resource(g_particle_mgr, i);
        op_md_tex0_reset(*(void **)(p + 0x1C), 0x000664A21A00ULL);
    }
}

void mind_blast_cleanup_stub(void)
{
}

void mind_blast_hand_emitters_start(void)
{
    MindBlastWork *w = g_scene_work;
    u8 *mgr = g_particle_mgr;
    P8PObj *hand = &w->hands[0];

    particle_mgr_start(mgr, hand, 0, 0.35f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x17, 0, hand->trans.f);
    hand->rot.v.y = w->casterRot.v.y;

    hand = &w->hands[1];
    particle_mgr_start(mgr, hand, 0, 0.35f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x1A, 0, hand->trans.f);
    hand->rot.v.y = w->casterRot.v.y;
}

float effect_camera_get_depth_scale(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}

void mind_blast_calc_camera_front_pose(void *mtx, float *pos)
{
    float m0[16];
    float m1[16];

    effect_copy_screen_camera_mtx(m0, m1);
    sceVu0InversMatrix(mtx, m1);
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 5.0f;
    pos[3] = 1.0f;
    sceVu0ApplyMatrix(pos, mtx, pos);
    pos[3] = 1.0f;
}

void mind_blast_follow_camera_cb(P8PObj *obj)
{
    mind_blast_calc_camera_front_pose(obj->basis.matrix, obj->trans.f);
}
