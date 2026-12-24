#include "effect_character.h"
#include "externs.h"

typedef struct Ovl09245Entry {
    u8 data[0xA0];
} Ovl09245Entry;

typedef struct Ovl09245Table_09245_01b03308 {
    u8 pad00[0x20];
    Ovl09245Entry entries[8];
    s32 count;
} Ovl09245Table_09245_01b03308;

typedef struct Ovl09245Task {
    u8 pad00[0x18];
    s32 w18;
    EgoChr *p1C;
    s32 w20;
    Ovl09245Table_09245_01b03308 *p24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
} Ovl09245Task;

typedef struct Ovl09245Sub1000 {
    u8 pad00[0x30];
    u8 f30[0x20];
    u8 f50[0x10];
    u8 f60[0x20];
    s32 w80;
    s32 w84;
    s32 w88;
} Ovl09245Sub1000;

typedef struct Ovl09245Sub1260 {
    u8 pad00[0x30];
    u8 f30[0x20];
    float f50;
    float f54;
    float f58;
    float f5C;
    u8 f60[0x20];
    u8 f80[0x10];
} Ovl09245Sub1260;

typedef struct Ovl09245Node_09245_01b03308 {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09245Node_09245_01b03308;

typedef struct Ovl09245A30 {
    u8 f00[0x18];
    u8 f18[0x20];
} Ovl09245A30;

extern Ovl09245A30 g_task_tag;
extern Ovl09245Sub1000 g_launch_rots;
extern Ovl09245Sub1260 g_launch_vecs;
extern Ovl09245Node_09245_01b03308 g_target_spin_mat;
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
void EgoIVec_init(void *);
void func_01B09E70(void *);
void EgoTask_init(void *);
void EgoTaskTag_push_back(void *);

typedef struct {
    void *a;
    u8 b;
    u8 pad[3];
} Msg5768;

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
    Msg5768 m;
    m.b = b;
    m.a = a;
    EgoChr_set_draw_situation_thunk(&m);
}

void heave_launch_start(Ovl09245Task *a0, EgoChr *a1, Ovl09245Table_09245_01b03308 *a2, s32 a3)
{
    s32 i;

    call_EgoTask_init(a0, heave_launch_task, a0);
    call_EgoTaskTag_push_back(g_task_tag.f00, a0);

    a0->w20 = a3;
    a0->p1C = a1;
    a0->p24 = a2;

    call_EgoChr_play_motion_loop_thunk(a1, (void *)0x10);

    for (i = 0; i < a2->count; i++) {
        call_EgoChr_set_draw_situation_thunk(&a2->entries[i], 0xFF);
    }

    call_EgoChrDraw_init(g_chr_draw, g_effect_root, a2, (void *)0xFF);
    call_func_01B08CE8(g_launch_vecs.f30, g_task_tag.f18);
    call_EgoChr_get_pos_thunk(a1, &g_launch_vecs.f50);
    g_launch_vecs.f5C = 1.0f;

    call_EgoIVec_init(g_launch_rots.f30, g_task_tag.f18);
    call_EgoChr_get_yaw16_thunk(a1, g_launch_rots.f50);
    call_func_01B08CE8(g_launch_vecs.f60, g_task_tag.f18);
    call_EgoChr_get_scale_thunk(a1, g_launch_vecs.f80);
    call_func_01B09E70(g_target_base_mat, g_task_tag.f18, g_root_mat, g_launch_vecs.f30, g_launch_rots.f30, g_launch_vecs.f60);

    call_EgoIVec_init(g_launch_rots.f60, g_task_tag.f18);
    g_launch_rots.w80 = 0;
    g_launch_rots.w84 = 0;
    g_launch_rots.w88 = 0;

    call_func_01B09E70(&g_target_spin_mat, g_task_tag.f18, g_target_base_mat, g_root_pos, g_launch_rots.f60, g_ego_unit_scale);
    g_target_base_mat[-4] = 4;

    call_EgoChr_set_org_mtx_thunk(a1, &g_target_spin_mat);

    a0->f2C = a0->f38 = g_launch_vecs.f54;
    a0->f2C -= MsGetChrBtlPosHeight(a1->id);
    a0->f2C += -MsGetChrHeight(a1->id) * 0.2f;
    a0->f34 = 1.0f;
    a0->f30 = 0.05f;
    a0->f28 = 25.0f;
    a0->w18 = 0;
    g_launch_vecs.f54 -= 25.0f;
}
