#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "ffx/oef2.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x390];
    u8 sub390[0x30];
    Vec4 v3C0;
    u8 sub3D0[0x30];
    Vec4 v400;
    Vec4 v410;
    Vec4 v420;
    Vec4 v430;
    Vec4 v440;
    Vec4 v450;
    Vec4 v460;
    u8 pad470[0x2D0];
    float f740;
    u8 pad744[0x08];
    s32 w74C;
} Work09640_09640_0db0;

extern u8 D_01B00040[];
extern EffectScriptWord D_01B005B8[];
extern EffectScriptWord D_01B00738[];
extern void *D_01B00AA4;
extern int D_01B087F0;
extern P8PppMgr D_01B087F8;
extern s32 D_01B08838;
extern u8 *D_01B0883C;
extern EffectScript D_01B08840;
extern EffectScript D_01B088A0;
extern P8Motion D_01B08900;
extern s32 D_01B08914;
extern P8Motion D_01B08920;
extern s32 D_01B08934;
extern Work09640_09640_0db0 *D_01B08940;
extern u8 *D_01B08944;
extern Oef2Hdr D_01B0E0A0;
extern u8 D_01B89D80[];

extern void func_01B011F0(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, Vec4 *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern int particle_mgr_update(P8PppMgr *, void *);
extern void vec3_add_rotated_offset(Vec4 *, Vec4 *, Vec4 *);
extern void shape_draw_work_reset(void);
extern void effect_camera_init(int);
extern void effect_camera_update_all(void);
extern EffectCamera *effect_camera_get_slot(int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern int effect_script_run(EffectScript *);
extern void animated_particle_pool_init(void *, int);

void rock_swirl_script_task(P8Task *a0);
void rock_swirl_particles_task(P8Task *);
void rock_swirl_setup_anchors(void);
void rock_swirl_camera_init(void);

int rock_swirl_scene_init(void)
{
    u8 *heap = D_01B89D80;
    P8PppMgr *mgr = &D_01B087F8;
    P8Task *t;

    D_01B0883C = heap + 0x80000;
    D_01B08838 = 0;
    D_01B08944 = heap + 0x160000;
    D_01B08940 = (Work09640_09640_0db0 *)(heap + 0x1C0000);
    mgr->cfg = op_oef2_a_get(&D_01B0E0A0, 8, 0);
    particle_mgr_init(mgr, D_01B00040, heap + 0x60000, 0x20000);
    rock_swirl_setup_anchors();
    rock_swirl_camera_init();
    effect_script_start(&D_01B08840, D_01B005B8);
    effect_script_start(&D_01B088A0, D_01B00738);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(rock_swirl_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(heap + 0x1A0000, 1024);
    t = effect_task_alloc(rock_swirl_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void rock_swirl_script_task(P8Task *a0)
{
    Work09640_09640_0db0 *s1 = D_01B08940;
    int s0;

    shape_draw_work_reset();
    D_01B00AA4 = D_01B08944;
    s0 = effect_script_run(&D_01B08840);
    effect_script_run(&D_01B088A0);
    if (s0 == 0) {
        copy_vec(&s1->v400, &s1->v440);
        effect_motion_seq_update(&D_01B08900);
        effect_motion_seq_update(&D_01B08920);
        effect_camera_update_all();
    } else {
        s1->w74C = 1;
        func_01B011F0();
        effect_task_free(a0);
    }
}

void rock_swirl_particles_task(P8Task *task)
{
    Work09640_09640_0db0 *s0 = D_01B08940;

    if (particle_mgr_update(&D_01B087F8, D_01B0883C) == 1 && s0->w74C == 1) {
        MsEffectTerminate(D_01B087F0);
    }
}

void rock_swirl_setup_anchors(void)
{
    Vec4 position, rotation, offset;
    Work09640_09640_0db0 *work = D_01B08940;

    effect_target_get_pos(0, &position, 0);
    copy_vec(&work->v450, &position);
    rotation.x = 0.0f;
    rotation.y = effect_target_get_yaw(0);
    rotation.z = 0.0f;
    copy_vec(&work->v410, &rotation);
    copy_vec(&work->v420, &position);
    effect_target_set_org_mtx(0, work->sub390);
    effect_target_make_scale_rot_mtx(0, work->sub390, &rotation);
    copy_vec(&work->v3C0, &work->v420);
    copy_vec(&work->v430, &rotation);
    copy_vec(&work->v440, &position);
    work->v440.y += 47.0f;
    effect_target_set_org_mtx(-1, work->sub3D0);
    effect_target_make_scale_rot_mtx(-1, work->sub3D0, &rotation);
    copy_vec(&work->v400, &work->v440);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    work->f740 = rotation.y;
    copy_vec(&work->v460, &work->v420);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -5.0f;
    vec3_add_rotated_offset(&rotation, &work->v460, &offset);
    work->w74C = 0;
    D_01B08914 = 1;
    D_01B08934 = 1;
}

void rock_swirl_camera_init(void)
{
    Work09640_09640_0db0 *s1 = D_01B08940;
    EffectCamera *s0;

    effect_camera_init(0);
    s0 = effect_camera_get_slot(0);
    s0->useTransform = 1;
    sceVu0UnitMatrix(s0);
    sceVu0RotMatrixY(s0, s0, s1->f740);
    copy_vec(&s0->transform.m[3], &s1->v420);
}
