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
void EgoCtrl_init(void *);
void EgoChr_get_scale_thunk(void *);
void EgoChr_set_clip_thunk(void *);
void EgoChr_get_yaw16_thunk(void *);
void EgoChr_init(void *);
void func_01B0F5A0(void *);
void EgoBonePos_init(void *);
void EgoSumVec_init(void *);
void func_01B11310(void *);
void EgoStdMat_init(void *);
void EgoTaskTag_init(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL1(EgoTaskTag_init)
DEF_CALL2(EgoCtrl_init)
DEF_CALL2(EgoChr_get_scale_thunk)
DEF_CALL2(EgoChr_set_clip_thunk)
DEF_CALL2(EgoChr_get_pos_thunk)
DEF_CALL2(EgoChr_get_yaw16_thunk)
DEF_CALL2(func_01B0F5A0)
DEF_CALL4(EgoBonePos_init)
DEF_CALL4(EgoSumVec_init)
DEF_CALL2(func_01B11310)
DEF_CALL6(EgoStdMat_init)

static __inline__ void init_origin_matrix(void *mat, EgoNode *root, void *parent, EgoVec *pos, void *rot, void *scale)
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

    {
        void *v1 = D_01B00B00;
        call_EgoTaskTag_init(v1);
    }

    call_EgoCtrl_init(&D_01B00B20, 0);
    D_01B00B20.b1B = 1;
    call_EgoCtrl_init(D_01B00B40, 0);

    ego_chr_init(&g_ego_chrs[0], &D_01B00B20, 0x14, 1);
    call_EgoChr_get_pos_thunk(&g_ego_chrs[0], &g_anima_start_pos);
    g_anima_start_pos.w = 1.0f;

    call_func_01B0F5A0(&g_above_anima_pos, &D_01B00B20);
    sceVu0CopyVector(&g_above_anima_pos.v, &g_anima_start_pos);
    g_above_anima_pos.v.y -= 600.0f;

    call_func_01B0F5A0(&g_scene_origin_pos, &D_01B00B20);
    call_EgoChr_get_pos_thunk(&g_ego_chrs[0], &g_scene_origin_pos.v);
    init_origin_matrix(D_01B00DE0, &D_01B00B20, D_01B008F0, &g_scene_origin_pos, g_root_rot, D_01B00890);

    call_EgoChr_set_clip_thunk(&g_ego_chrs[0], 0);

    call_func_01B0F5A0(&g_anima_pos, &D_01B00B20);
    ego_copy_vector(&g_anima_pos.v, &g_anima_start_pos);

    call_func_01B0F5A0(&g_anima_scale, &D_01B00B20);
    call_EgoChr_get_scale_thunk(&g_ego_chrs[0], &g_anima_scale.v);

    call_func_01B11310(&g_anima_rot, &D_01B00B20);
    call_EgoChr_get_yaw16_thunk(&g_ego_chrs[0], &g_anima_rot.v);

    call_EgoStdMat_init(&g_anima_mat, &D_01B00B20, D_01B008F0, &g_anima_pos, &g_anima_rot, &g_anima_scale);
    g_anima_mat.order = 1;

    call_EgoBonePos_init(D_01B022F0, &D_01B00B20, g_ego_chrs[0].chr, (void *)0x6B);

    call_func_01B11310(&g_scene_origin_rot, &D_01B00B20);
    g_scene_origin_rot.v.x = g_anima_rot.v.x;
    g_scene_origin_rot.v.y = g_anima_rot.v.y;
    g_scene_origin_rot.v.z = g_anima_rot.v.z;

    call_EgoStdMat_init(&g_scene_origin_mat, &D_01B00B20, D_01B008F0, &g_scene_origin_pos, &g_scene_origin_rot, D_01B00890);

    call_func_01B11310(&g_prop_rot, &D_01B00B20);
    g_prop_rot.v.x = 0;
    g_prop_rot.v.y = 0;
    g_prop_rot.v.z = 0;

    call_func_01B0F5A0(&g_prop_scale, &D_01B00B20);
    sceVu0CopyVector(&g_prop_scale.v, &g_anima_scale.v);

    call_func_01B0F5A0(&g_prop_pos_offset, &D_01B00B20);
    g_prop_pos_offset.v.x = 0.0f;
    g_prop_pos_offset.v.z = 0.0f;
    g_prop_pos_offset.v.y = g_anima_scale.v.y * -350.0f;
    g_prop_pos_offset.v.w = 0.0f;

    call_EgoSumVec_init(g_prop_pos, &D_01B00B20, &g_prop_pos_offset, &g_above_anima_pos);

    call_EgoStdMat_init(&D_01B01FC0, &D_01B00B20, D_01B008F0, g_prop_pos, &g_prop_rot, &g_prop_scale);
    D_01B01FC0.order = 1;

    anima_summon_event_camera_start(&g_camera_task);
    anima_summon_event_scene_start(&g_scene_work);
    return 0;
}
