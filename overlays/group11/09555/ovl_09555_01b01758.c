#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "effect_camera.h"
#include "p8_types.h"

#include "ovl_resident.h"
#include "vu0.h"

static inline void copy_q(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

static inline void copy_q2(void *dst, const void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct Ovl09555D1258 {
    u8 pad00[0x4];
    s32 w4;
    u8 pad08[0xD];
    u8 b15;
    u8 b16;
    u8 pad17[0x2D];
    /* DEBT(TYPE): alias-set-0 union keeps w44[idx] store ordered before w4 = 3. */
    union { void *p; s32 i; } w44[16];
} Ovl09555D1258;

typedef struct Ovl09555Work {
    u8 pad00[0x17C0];
    u8 f17C0[0x30];
    u_long128 q17F0;
    u8 f1800[0x30];
    u_long128 q1830;
    u8 f1840[0x30];
    u_long128 q1870;
    u8 f1880[0x30];
    u_long128 q18B0;
    u8 f18C0[0x30];
    u_long128 q18F0;
    u8 f1900[0x30];
    u_long128 q1930;
    u8 f1940[0x30];
    u_long128 q1970;
    u_long128 q1980;
    u_long128 q1990;
    u_long128 q19A0;
    u_long128 q19B0;
    u_long128 q19C0;
    u_long128 q19D0;
    u_long128 q19E0;
    u_long128 q19F0;
    u_long128 q1A00;
    u_long128 q1A10;
    u_long128 q1A20;
    u_long128 q1A30;
    u_long128 q1A40;
    u_long128 q1A50;
    u_long128 q1A60;
    u8 pad1A70[0x880];
    float f22F0;
    u8 pad22F4[0x18];
    s32 w230C;
} Ovl09555Work;

extern u8 D_01B00040[];
extern EffectScriptWord D_01B007D0[];
extern EffectScriptWord D_01B00D80[];
extern Ovl09555D1258 D_01B01258;
extern void *D_01B01464;
extern s32 D_01B0AA58;
extern P8PppMgr D_01B0AA60;
extern s32 D_01B0AAA0;
extern void *D_01B0AAA4;
extern EffectScript D_01B0AAA8;
extern EffectScript D_01B0AB08;
extern P8Motion D_01B0AB68;
extern s32 D_01B0AB7C;
extern P8Motion D_01B0AB88;
extern s32 D_01B0AB9C;
extern P8Motion D_01B0ABA8;
extern s32 D_01B0ABBC;
extern P8Motion D_01B0ABC8;
extern s32 D_01B0ABDC;
extern Ovl09555Work *D_01B0ABE8;
extern void *D_01B0ABEC;
extern u8 D_01B10320[];
extern u8 D_01BEC260[];
extern u8 D_01C510C0[];

void *memcpy(void *, const void *, u32);

void magus_summon_cleanup(void);
s32 effect_target_get_chr_id(s32);
float effect_target_get_yaw(s32);
void effect_target_get_pos(s32, void *, s32);
void effect_target_set_visible(s32, s32);
void effect_target_set_visible_appear(s32, s32);
void effect_target_set_org_mtx(s32, void *);
void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern int effect_motion_seq_update(P8Motion *);
void effect_set_map_color_mod(s32);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(void *);
void effect_task_enqueue(P8Task *);
void particle_mgr_init(void *, void *, void *, s32);
s32 particle_mgr_update(void *, void *);
void shape_draw_work_reset(void);
void effect_camera_init(s32);
void effect_camera_update_all(void);
EffectCamera *effect_camera_get_slot(s32);
void effect_script_start(EffectScript *, EffectScriptWord *);
s32 effect_script_run(EffectScript *);
void animated_particle_pool_init(void *, s32);

void magus_summon_script_task(P8Task *a0);
void magus_summon_particles_task(P8Task *);
void magus_summon_work_init(void);
void magus_summon_camera_init(void);

s32 magus_summon_scene_init(void)
{
    u8 *base;
    Ovl09555D1258 *d1258;
    P8PppMgr *mgr;
    s32 idx;
    P8Task *t;

    op_oef2_set2(D_01BEC260);
    base = D_01C510C0;
    D_01B0AAA0 = 0;
    D_01B0AAA4 = base + 0x40000;
    D_01B0ABEC = base + 0x140000;
    D_01B0ABE8 = (Ovl09555Work *)(base + 0x1A0000);

    d1258 = &D_01B01258;
    idx = effect_target_get_chr_id(-1);
    d1258->b15 = ++idx;
    d1258->w44[idx].p = MsGetChrHandle(idx);
    d1258->b16 = ++idx;
    d1258->w44[idx].p = MsGetChrHandle(idx);
    d1258->w4 = 3;

    mgr = &D_01B0AA60;
    mgr->cfg = P8ParticleConfig(D_01B10320, 0);
    particle_mgr_init(mgr, D_01B00040, base, 0x40000);
    magus_summon_work_init();
    magus_summon_camera_init();
    effect_script_start(&D_01B0AAA8, D_01B007D0);
    effect_script_start(&D_01B0AB08, D_01B00D80);
    effect_set_map_color_mod(1);
    t = effect_task_alloc(magus_summon_script_task);
    t->group = 1;
    effect_task_enqueue(t);
    animated_particle_pool_init(base + 0x180000, 0x400);
    t = effect_task_alloc(magus_summon_particles_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void magus_summon_script_task(P8Task *a0)
{
    Ovl09555Work *w = D_01B0ABE8;
    s32 ret;

    shape_draw_work_reset();
    D_01B01464 = D_01B0ABEC;
    ret = effect_script_run(&D_01B0AAA8);
    effect_script_run(&D_01B0AB08);
    if (ret == 0) {
        copy_q(&w->q17F0, &w->q1990);
        copy_q(&w->q1830, &w->q19B0);
        copy_q(&w->q1870, &w->q19D0);
        copy_q(&w->q18B0, &w->q19F0);
        copy_q(&w->q18F0, &w->q1A10);
        copy_q(&w->q1930, &w->q1A30);
        copy_q2(&w->q1970, &w->q1A50);
        effect_motion_seq_update(&D_01B0AB68);
        effect_motion_seq_update(&D_01B0AB88);
        effect_motion_seq_update(&D_01B0ABA8);
        effect_motion_seq_update(&D_01B0ABC8);
        effect_camera_update_all();
    } else {
        w->w230C = 1;
        magus_summon_cleanup();
        effect_task_free(a0);
    }
}

void magus_summon_particles_task(P8Task *task)
{
    Ovl09555Work *w = D_01B0ABE8;

    if (particle_mgr_update(&D_01B0AA60, D_01B0AAA4) == 1 && w->w230C == 1) {
        MsEffectTerminate(D_01B0AA58);
    }
}

void magus_summon_work_init(void)
{
    Ovl09555Work *w = D_01B0ABE8;
    float pos[4];
    float rot[4];

    effect_target_get_pos(0, pos, 0);
    copy_q(&w->q1A60, pos);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(0);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    copy_q2(&w->q1980, rot);
    copy_q(&w->q1990, pos);
    effect_target_set_org_mtx(0, w->f17C0);
    effect_target_make_scale_rot_mtx(0, w->f17C0, rot);
    copy_q(&w->q17F0, &w->q1990);

    copy_q(&w->q19A0, rot);
    copy_q(&w->q19B0, pos);
    effect_target_set_org_mtx(-1, w->f1800);
    effect_target_make_scale_rot_mtx(-1, w->f1800, rot);
    copy_q(&w->q1830, &w->q19B0);

    copy_q(&w->q19C0, rot);
    copy_q(&w->q19D0, pos);
    effect_target_set_org_mtx(1, w->f1840);
    effect_target_make_scale_rot_mtx(1, w->f1840, rot);
    copy_q(&w->q1870, &w->q19D0);

    copy_q(&w->q19E0, rot);
    copy_q(&w->q19F0, pos);
    effect_target_set_org_mtx(2, w->f1880);
    effect_target_make_scale_rot_mtx(2, w->f1880, rot);
    copy_q(&w->q18B0, &w->q19F0);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible_appear(1, 1);
    effect_target_set_visible_appear(2, 1);
    effect_target_set_visible(-1, 0);
    effect_target_set_visible(1, 0);
    effect_target_set_visible(2, 0);

    w->w230C = 0;
    w->f22F0 = rot[1];
    D_01B0AB7C = 1;
    D_01B0AB9C = 1;
    D_01B0ABBC = 1;
    D_01B0ABDC = 1;
}

void magus_summon_camera_init(void)
{
    Ovl09555Work *w = D_01B0ABE8;
    EffectCamera *obj;

    effect_camera_init(0);
    obj = effect_camera_get_slot(0);
    obj->useTransform = 1;
    sceVu0UnitMatrix(obj);
    sceVu0RotMatrixY(obj, obj, w->f22F0);
    copy_q(&obj->transform.q[3], &w->q1990);
}
