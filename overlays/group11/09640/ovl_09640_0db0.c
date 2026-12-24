#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "ffx/oef2.h"
#include "p8_types.h"
#include "vu0.h"

#include "ovl_resident.h"
#define VEC_COPY(dst, src) do { MMI_COPY_VEC_A3((dst), (src)); } while (0)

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

extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern void *g_shape_packet_ptr;
extern int g_effect_id;
extern P8PppMgr g_particle_mgr;
extern s32 g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern P8Motion g_target_motion_seq;
extern s32 g_target_motion_seq_done;
extern P8Motion g_caster_motion_seq;
extern s32 g_caster_motion_seq_done;
extern Work09640_09640_0db0 *g_scene_work;
extern u8 *g_shape_packet_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void effect_camera_free_thunk(void);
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
    u8 *heap = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8Task *t;

    g_ppp_packet_buf = heap + 0x80000;
    g_particle_heap_buf = 0;
    g_shape_packet_buf = heap + 0x160000;
    g_scene_work = (Work09640_09640_0db0 *)(heap + 0x1C0000);
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, 8, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, heap + 0x60000, 0x20000);
    rock_swirl_setup_anchors();
    rock_swirl_camera_init();
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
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
    Work09640_09640_0db0 *s1 = g_scene_work;
    int s0;

    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
    s0 = effect_script_run(&g_scene_script);
    effect_script_run(&g_camera_script);
    if (s0 == 0) {
        VEC_COPY(&s1->v400, &s1->v440);
        effect_motion_seq_update(&g_target_motion_seq);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        s1->w74C = 1;
        effect_camera_free_thunk();
        effect_task_free(a0);
    }
}

void rock_swirl_particles_task(P8Task *task)
{
    Work09640_09640_0db0 *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->w74C == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void rock_swirl_setup_anchors(void)
{
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    Work09640_09640_0db0 *s1 = g_scene_work;
    Vec4 *pv1;
    Vec4 *p420;
    Vec4 *p440;

    {
        int z = 0;
        Vec4 *p0 = &v0;
        /* DEBT(ORDER): Keep z live at this point to preserve instruction scheduling. */
        __asm__("" : "+r"(z) : "r"(s1));
        effect_target_get_pos(z, p0, 0);
    }
    VEC_COPY(&s1->v450, &v0);
    v1.x = 0.0f;
    v1.y = effect_target_get_yaw(0);
    {
        Vec4 *v410 = &s1->v410;
        v1.z = 0.0f;
        pv1 = &v1;
        VEC_COPY(v410, pv1);
    }
    p420 = &s1->v420;
    VEC_COPY(p420, &v0);
    {
        u8 *sub1 = s1->sub390;
        /* DEBT(ORDER): Keep sub1 live at this point to preserve instruction scheduling. */
        __asm__("" : "+r"(sub1), "+r"(pv1), "+r"(p420));
        effect_target_set_org_mtx(0, sub1);
        effect_target_make_scale_rot_mtx(0, sub1, pv1);
    }
    VEC_COPY(&s1->v3C0, p420);
    VEC_COPY(&s1->v430, pv1);
    p440 = &s1->v440;
    VEC_COPY(p440, &v0);
    {
        float fy = s1->v440.y;
        u8 *sub2 = s1->sub3D0;
        /* DEBT(ORDER): Preserve the boundary between the preceding and following updates. */
        __asm__("" :  : "r"(sub2));
        s1->v440.y = fy + 47.0f;
        effect_target_set_org_mtx(-1, sub2);
        effect_target_make_scale_rot_mtx(-1, sub2, pv1);
    }
    VEC_COPY(&s1->v400, p440);
    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);
    {
        Vec4 *p460 = &s1->v460;
        s1->f740 = v1.y;
        VEC_COPY(p460, p420);
        /* DEBT(ORDER): Keep pv1 live at this point to preserve instruction scheduling. */
        __asm__("" : "+r"(pv1), "=m"(v2.x));
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = -5.0f;
        vec3_add_rotated_offset(pv1, p460, &v2);
    }
    s1->w74C = 0;
    g_target_motion_seq_done = 1;
    g_caster_motion_seq_done = 1;
}

void rock_swirl_camera_init(void)
{
    Work09640_09640_0db0 *s1 = g_scene_work;
    EffectCamera *s0;

    effect_camera_init(0);
    s0 = effect_camera_get_slot(0);
    s0->useTransform = 1;
    sceVu0UnitMatrix(s0);
    sceVu0RotMatrixY(s0, s0, s1->f740);
    VEC_COPY(&s0->transform.m[3], &s1->v420);
}
