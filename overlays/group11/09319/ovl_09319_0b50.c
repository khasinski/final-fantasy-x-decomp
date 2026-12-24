#include "p8_motion.h"
#include "ffx/oef2.h"
#include "p8_effects.h"
#include "vu0.h"

#include "ovl_resident.h"
#define VEC_COPY(dst, src) do { MMI_COPY_VEC_A3((dst), (src)); } while (0)

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 vD0;
    u8 padE0[0x08];
    float fE8;
} ObjEff;

typedef struct {
    float w00;
    float f04;
    s32 w08;
    s32 w0C;
    Vec4 v10;
    u8 pad20[0x80];
    P8SoundFollower subA0;
    u8 padFC[0x0C];
    s32 w108;
    s32 w10C;
    s32 w110;
} Work09319_09319_0b50;

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void voodoo_main_task(P8Task *);
extern void voodoo_doll_task(P8Task *);
extern P8Motion g_caster_motion_seq;
extern u8 *g_clone_mdc;
extern Work09319_09319_0b50 *g_scene_work;
extern u8 *g_clone_hsv_palette;
extern P8PppMgr g_particle_mgr;
extern ObjEff g_clone_appear_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void voodoo_spawn_clone(void);
extern void voodoo_set_clone_scale(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, ObjEff *, int, float, int, int, void *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

static inline float wrap_angle(float a)
{
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

int voodoo_scene_init(void)
{
    float mat[16];
    Vec4 v40;
    u8 *heap = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    Work09319_09319_0b50 *w;
    ObjEff *eff;
    P8Task *t;
    float ang;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_clone_mdc = heap + 0x140000;
    g_clone_hsv_palette = heap + 0x190000;
    g_scene_work = (Work09319_09319_0b50 *)(heap + 0x194000);
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, 8, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    w = g_scene_work;
    ang = effect_target_get_yaw(-1);
    eff = &g_clone_appear_particle;
    particle_mgr_start(mgr, eff, 2, 0.05f, 50, 0, 0);
    effect_target_get_pos(-1, &eff->vD0, 3);
    eff->fC4 = ang;
    eff->fE8 = -6.0f;
    v40.x = 0.0f;
    v40.y = 0.0f;
    v40.z = -6.0f;
    v40.w = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, ang);
    sceVu0ApplyMatrix(&v40, mat, &v40);
    VEC_COPY(&w->v10, &eff->vD0);
    VU0_ADD_XYZ_INPLACE(&w->v10, &v40);
    eff->vD0.y -= 1.0f;
    w->w00 = 0.0f;
    w->f04 = wrap_angle(ang + 3.1415927f);
    w->w08 = 0;
    w->w0C = 0;
    w->w108 = 0;
    w->w110 = 0;
    w->w10C = 50;
    voodoo_spawn_clone();
    voodoo_set_clone_scale();
    {
        P8SoundFollower *sub = &w->subA0;
        effect_sound_follower_start(sub, &g_effect_oef2_data, g_caster_sound_cmds, 1);
        sub->target = -1;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(voodoo_doll_task));
    t = effect_task_alloc(voodoo_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
