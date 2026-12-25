/* Effect 09086: event version of the summoning of Anima. This init takes Anima from the actors that the event script
 * has placed, and starts the two tasks of the scene. The scene task drops the second model (0x300F, also used by the
 * battle version in 09577), then shows Anima and plays her motions; the camera task changes shots, map light and
 * screen blur on its orders. */
#include "ego_targets_init.h"
#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "scene.h"
#include "event_camera.h"
#include "ego_vector_copy.h"

extern void *g_packet_buf_start;
extern T6_PrOps g_particle_prop_ops;
extern EgoVec g_above_anima_pos;
extern EgoVec g_scene_origin_pos;
extern EgoIVec g_scene_origin_rot;
extern EgoStdMat g_scene_origin_mat;
extern EgoVec g_prop_scale;
extern EgoStdMat g_anima_mat;
extern AnimaScene g_scene_work;
extern AnimaEventCamera g_camera_task;
extern u8 g_work_mem[];
extern u8 g_packet_buf[];

void anima_summon_event_camera_start(AnimaEventCamera *);
void EgoBonePos_init(void *);
void EgoSumVec_init(void *);

static __inline__ void ego_bone_pos_init_handle(EgoVec *pos, EgoNode *parent, sptr chr, int bone)
{
    struct { EgoVec *pos; EgoNode *parent; sptr chr; int bone; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void ego_sum_vec_init(EgoVec *sum, EgoNode *parent, EgoVec *a, EgoVec *b)
{
    struct { EgoVec *sum; EgoNode *parent; EgoVec *a; EgoVec *b; } m;
    m.sum = sum;
    m.parent = parent;
    m.a = a;
    m.b = b;
    EgoSumVec_init(&m);
}

static __inline__ void init_origin_matrix(EgoStdMat *mat, EgoNode *root, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scale)
{
    EgoStdMatInit m;
    m.obj = mat;
    pos->v.w = 1.0f;
    m.ringParent = root;
    m.parent = parent;
    m.n0 = pos;
    m.n1 = rot;
    m.n2 = scale;
    EgoStdMat_init(&m);
}

s32 anima_summon_event_init(int id)
{
    ego_targets_init_simple(id);
    g_packet_buf_start = g_packet_buf;
    op_oef2_set2(g_effect_oef2);
    op_oef2_set2(g_model_se_oef2);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_work_mem, 0x100000);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0xB, 2);
    op_oef2_sound_cue_multi(g_model_se_oef2, 0, 0x3E8, 2);

    ego_task_tag_init(&D_01B00B00);

    ego_ctrl_init(&D_01B00B20, 0);
    D_01B00B20.b1B = 1;
    ego_ctrl_init(&D_01B00B40, 0);

    ego_chr_init(&g_ego_chrs[0], &D_01B00B20, 0x14, 1);
    ego_chr_get_pos(&g_ego_chrs[0], &g_anima_start_pos);
    g_anima_start_pos.w = 1.0f;

    ego_vec_init(&g_above_anima_pos, &D_01B00B20);
    sceVu0CopyVector(&g_above_anima_pos.v, &g_anima_start_pos);
    g_above_anima_pos.v.y -= 600.0f;

    ego_vec_init(&g_scene_origin_pos, &D_01B00B20);
    ego_chr_get_pos(&g_ego_chrs[0], &g_scene_origin_pos.v);
    init_origin_matrix(&D_01B00DE0, &D_01B00B20, &D_01B008F0, &g_scene_origin_pos, &g_root_rot, &D_01B00890);

    ego_chr_set_clip(&g_ego_chrs[0], 0);

    ego_vec_init(&g_anima_pos, &D_01B00B20);
    ego_copy_vector(&g_anima_pos.v, &g_anima_start_pos);

    ego_vec_init(&g_anima_scale, &D_01B00B20);
    ego_chr_get_scale(&g_ego_chrs[0], &g_anima_scale.v);

    ego_ivec_init(&g_anima_rot, &D_01B00B20);
    ego_chr_get_yaw16(&g_ego_chrs[0], &g_anima_rot.v);

    ego_std_mat_init(&g_anima_mat, &D_01B00B20, &D_01B008F0, &g_anima_pos, &g_anima_rot, &g_anima_scale);
    g_anima_mat.order = 1;

    ego_bone_pos_init_handle(&D_01B022F0, &D_01B00B20, g_ego_chrs[0].chr, 0x6B);

    ego_ivec_init(&g_scene_origin_rot, &D_01B00B20);
    g_scene_origin_rot.v.x = g_anima_rot.v.x;
    g_scene_origin_rot.v.y = g_anima_rot.v.y;
    g_scene_origin_rot.v.z = g_anima_rot.v.z;

    ego_std_mat_init(&g_scene_origin_mat, &D_01B00B20, &D_01B008F0, &g_scene_origin_pos, &g_scene_origin_rot, &D_01B00890);

    ego_ivec_init(&g_prop_rot, &D_01B00B20);
    g_prop_rot.v.x = 0;
    g_prop_rot.v.y = 0;
    g_prop_rot.v.z = 0;

    ego_vec_init(&g_prop_scale, &D_01B00B20);
    sceVu0CopyVector(&g_prop_scale.v, &g_anima_scale.v);

    ego_vec_init(&g_prop_pos_offset, &D_01B00B20);
    g_prop_pos_offset.v.x = 0.0f;
    g_prop_pos_offset.v.z = 0.0f;
    g_prop_pos_offset.v.y = g_anima_scale.v.y * -350.0f;
    g_prop_pos_offset.v.w = 0.0f;

    ego_sum_vec_init(&g_prop_pos, &D_01B00B20, &g_prop_pos_offset, &g_above_anima_pos);

    ego_std_mat_init(&D_01B01FC0, &D_01B00B20, &D_01B008F0, &g_prop_pos, &g_prop_rot, &g_prop_scale);
    D_01B01FC0.order = 1;

    anima_summon_event_camera_start(&g_camera_task);
    anima_summon_event_scene_start(&g_scene_work);
    return 0;
}
