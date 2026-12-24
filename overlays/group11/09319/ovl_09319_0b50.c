/* Effect 09319 (Voodoo): makes a doll of the first target and crushes it. The init creates a second character with
 * the target's model and darker colors; ovl_09319_0e80.c lets it grow to a small size in front of the caster, starts
 * a particle at the doll and one at the target that applies the damage to all targets, and at the end presses the
 * doll flat until it vanishes. The size of the doll depends on which character is the target. */
#include "p8_motion.h"
#include "ffx/oef2.h"
#include "scene.h"
#include "vu0.h"

#include "ovl_resident.h"
#define VEC_COPY(dst, src) do { MMI_COPY_VEC_A3((dst), (src)); } while (0)

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern void voodoo_main_task(P8Task *);
extern void voodoo_doll_task(P8Task *);
extern P8Motion g_caster_motion_seq;
extern u8 *g_clone_mdc;
extern VoodooWork *g_scene_work;
extern u8 *g_clone_hsv_palette;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_clone_appear_particle;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern Oef2Hdr g_effect_oef2_data;
extern u8 g_work_mem[];

extern void voodoo_spawn_clone(void);
extern void voodoo_set_clone_scale(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, void *);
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
    P8Vec v40;
    u8 *heap = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    VoodooWork *w;
    P8PObj *eff;
    P8Task *t;
    float ang;

    g_particle_heap_buf = heap;
    g_ppp_packet_buf = heap + 0x40000;
    g_clone_mdc = heap + 0x140000;
    g_clone_hsv_palette = heap + 0x190000;
    g_scene_work = (VoodooWork *)(heap + 0x194000);
    mgr->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    w = g_scene_work;
    ang = effect_target_get_yaw(-1);
    eff = &g_clone_appear_particle;
    particle_mgr_start(mgr, eff, 2, 0.05f, 50, 0, 0);
    effect_target_get_pos(-1, &eff->trans, 3);
    eff->rot.v.y = ang;
    eff->offset.v.z = -6.0f;
    v40.v.x = 0.0f;
    v40.v.y = 0.0f;
    v40.v.z = -6.0f;
    v40.v.w = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, ang);
    sceVu0ApplyMatrix(&v40, mat, &v40);
    VEC_COPY(&w->clonePos, &eff->trans);
    VU0_ADD_XYZ_INPLACE(&w->clonePos, &v40);
    eff->trans.v.y -= 1.0f;
    w->cloneRot.v.x = 0.0f;
    w->cloneRot.v.y = wrap_angle(ang + 3.1415927f);
    w->cloneRot.v.z = 0.0f;
    w->cloneRot.v.w = 0.0f;
    w->phase = 0;
    w->finished = 0;
    w->timer = 50;
    voodoo_spawn_clone();
    voodoo_set_clone_scale();
    {
        P8SoundFollower *sub = &w->soundFollower;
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
