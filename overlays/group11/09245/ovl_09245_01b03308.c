#include "scene.h"
#include "externs.h"

extern HeaveTaskTagSlot g_task_tag;
extern EgoIVec g_launch_rots[3];
extern EgoVec g_launch_vecs[3];
extern EgoStdMat g_target_spin_mat;
extern u8 g_target_base_mat[];

float MsGetChrHeight(s32);
float MsGetChrBtlPosHeight(s32);
void heave_launch_task(void *);
void EgoChrDraw_init(void *);
void EgoChr_get_scale_thunk(void *);
void EgoChr_set_draw_situation_thunk(void *);
void EgoChr_set_org_mtx_thunk(void *);
void EgoChr_play_motion_loop_thunk(void *);
void EgoChr_get_pos_thunk(void *);
void EgoChr_get_yaw16_thunk(void *);
void func_01B08CE8(void *);
void func_01B09E70(void *);

#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL3(name) static __inline__ void call_##name(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[3] = d; m[5] = f; m[0] = a; m[1] = b; m[4] = e; m[2] = c; name(m); }

DEF_CALL3(EgoTask_init)
DEF_CALL2(EgoTaskTag_push_back)
DEF_CALL2(EgoChr_play_motion_loop_thunk)
DEF_CALL4(EgoChrDraw_init)
DEF_CALL2(func_01B08CE8)
DEF_CALL2(EgoChr_get_pos_thunk)
DEF_CALL2(EgoIVec_init)
DEF_CALL2(EgoChr_get_yaw16_thunk)
DEF_CALL2(EgoChr_get_scale_thunk)
DEF_CALL6(func_01B09E70)
DEF_CALL2(EgoChr_set_org_mtx_thunk)

static __inline__ void call_EgoChr_set_draw_situation_thunk(void *a, u8 b)
{
    struct {
        void *a;
        u8 b;
        u8 pad[3];
    } m;
    m.b = b;
    m.a = a;
    EgoChr_set_draw_situation_thunk(&m);
}

void heave_launch_start(HeaveLaunchWork *a0, EgoChr *a1, EgoTgts *a2, EgoChr *a3)
{
    s32 i;

    call_EgoTask_init(a0, heave_launch_task, a0);
    call_EgoTaskTag_push_back(&g_task_tag.tag, a0);

    a0->caster = a3;
    a0->target = a1;
    a0->targets = a2;

    call_EgoChr_play_motion_loop_thunk(a1, (void *)0x10);

    for (i = 0; i < a2->count; i++) {
        call_EgoChr_set_draw_situation_thunk(&a2->chrs[i], 0xFF);
    }

    call_EgoChrDraw_init(g_chr_draw, g_effect_root, a2, (void *)0xFF);
    call_func_01B08CE8(&g_launch_vecs[1], &g_task_tag.sceneRoot);
    call_EgoChr_get_pos_thunk(a1, &g_launch_vecs[1].v);
    g_launch_vecs[1].v.w = 1.0f;

    call_EgoIVec_init(&g_launch_rots[1], &g_task_tag.sceneRoot);
    call_EgoChr_get_yaw16_thunk(a1, &g_launch_rots[1].v);
    call_func_01B08CE8(&g_launch_vecs[2], &g_task_tag.sceneRoot);
    call_EgoChr_get_scale_thunk(a1, &g_launch_vecs[2].v);
    call_func_01B09E70(g_target_base_mat, &g_task_tag.sceneRoot, g_root_mat, &g_launch_vecs[1], &g_launch_rots[1], &g_launch_vecs[2]);

    call_EgoIVec_init(&g_launch_rots[2], &g_task_tag.sceneRoot);
    g_launch_rots[2].v.x = 0;
    g_launch_rots[2].v.y = 0;
    g_launch_rots[2].v.z = 0;

    call_func_01B09E70(&g_target_spin_mat, &g_task_tag.sceneRoot, g_target_base_mat, g_root_pos, &g_launch_rots[2], g_ego_unit_scale);
    g_target_base_mat[-4] = 4;

    call_EgoChr_set_org_mtx_thunk(a1, &g_target_spin_mat);

    a0->f2C = a0->f38 = g_launch_vecs[1].v.y;
    a0->f2C -= MsGetChrBtlPosHeight(a1->id);
    a0->f2C += -MsGetChrHeight(a1->id) * 0.2f;
    a0->f34 = 1.0f;
    a0->f30 = 0.05f;
    a0->f28 = 25.0f;
    a0->state = 0;
    g_launch_vecs[1].v.y -= 25.0f;
}
