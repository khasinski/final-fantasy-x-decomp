#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    s32 w04;
    u8 pad08[0x0C];
    u8 b14;
    u8 pad15[0xA7];
    s32 wBC;
} Obj670;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    Vec4 pos;
    u8 padE0[0x50];
} Ovl09479Ctx;

extern u8 D_01B00040[];
extern Vec4 D_01B005E0[];
extern const P8MotCmd D_01B00620[];
extern const P8MotCmd D_01B00628[];
extern Obj670 D_01B00670;
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion D_01B04F88;
extern P8Motion D_01B04FA8;
extern Vec4 D_01B04FD0[];
extern float D_01B05010;
extern s32 D_01B05014;
extern s32 D_01B05018;
extern s32 D_01B0501C;
extern P8PppMgr D_01B05020;
extern Ovl09479Ctx D_01B05060;
extern u8 *D_01B05190;
extern u8 *D_01B05194;
extern u8 D_01B0A560[];
extern u8 D_01B48380[];

extern s32 effect_target_get_weapon_handle(int, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_yaw(int, float);
extern void effect_target_get_pos(int, Vec4 *, int);
extern void effect_target_set_pos(int, float *);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_transparent(int, int, float);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_motion_seq_init_sys(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_motion_seq_end(P8Motion *, int);
extern void effect_se_play(void *, int, int, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern int particle_mgr_update(void *, void *);
extern float float_table_sample_smooth(float, float *, int, int);
extern void vec3_dir_to_pitch_yaw(Vec4 *, Vec4 *, Vec4 *);
extern float angle_table_sample_smooth(float, float *, int, int);

void ovl_09479_0be0(P8Task *a0);
void ovl_09479_0cb8(void);
void ovl_09479_0e10(P8Task *a0);

int ovl_09479_0a68(void)
{
    u8 *p = D_01B48380;
    Obj670 *obj = &D_01B00670;
    u8 *res;
    P8PppMgr *mgr;
    Ovl09479Ctx *ctx;

    D_01B05194 = p + 0x40000;
    D_01B05190 = p;
    obj->wBC = effect_target_get_weapon_handle(-1, 0);
    obj->b14 = 30;
    obj->w04 = 1;

    res = D_01B0A560;
    mgr = &D_01B05020;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05190, 0x40000);
    ctx = &D_01B05060;
    particle_mgr_start(mgr, ctx, 0, 10, 0.8f, 0, 0);
    effect_target_get_pos(-1, &ctx->pos, 0);
    ctx->pos.y -= 0.5f;
    ctx->fC4 = effect_target_get_yaw(-1);
    ovl_09479_0cb8();
    D_01B05018 = 50;
    D_01B0501C = 0;
    effect_se_play(res, 0, 64, 256);
    effect_motion_seq_init(-1, &D_01B04F88, D_01B00620);
    effect_task_enqueue(effect_task_alloc(ovl_09479_0be0));
    return 0;
}

static inline void copy_vec(Vec4 *dst, Vec4 *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void ovl_09479_0be0(P8Task *a0)
{
    if (D_01B05018 > 0) {
        if (--D_01B05018 <= 0) {
            effect_target_set_visible(-1, 0);
        }
    }
    effect_motion_seq_update(&D_01B04F88);
    effect_motion_seq_update(&D_01B04FA8);
    if (particle_mgr_update(&D_01B05020, D_01B05194) == 1 && D_01B0501C == 1) {
        effect_motion_seq_end(&D_01B04F88, 2);
        effect_motion_seq_end(&D_01B04FA8, 0);
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void ovl_09479_0cb8(void)
{
    float mat[4][4];
    Vec4 v40;
    Vec4 v50;
    Vec4 v60;
    Vec4 v70;
    Vec4 *dst;
    Vec4 *src;
    int i;
    P8Task *t;

    effect_target_get_pos(0, &v40, 0);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, effect_target_get_yaw(0));
    copy_vec(&v50, &v40);
    dst = D_01B04FD0;
    copy_vec(dst, &v40);
    dst->w = effect_target_get_yaw(0);

    src = D_01B005E0;
    for (i = 0; i < 3; i++) {
        sceVu0ApplyMatrix(&v70, mat, src);
        dst++;
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz\n"
                         "sqc2     $vf1, 0(%2)"
                         :
                         : "r"(&v40), "r"(&v70), "r"(dst)
                         : "memory");
        vec3_dir_to_pitch_yaw(&v60, &v50, dst);
        dst->w = v60.y;
        copy_vec(&v50, dst);
        src++;
    }

    D_01B05014 = 40;
    *(s32 *)&D_01B05010 = 0;
    effect_motion_seq_init_sys(0, &D_01B04FA8, D_01B00628);
    t = effect_task_alloc(ovl_09479_0e10);
    t->group = 1;
    effect_task_enqueue(t);
}

void ovl_09479_0e10(P8Task *a0)
{
    float pos[4];
    float t;

    if (--D_01B05014 == 0) {
        D_01B0501C = 1;
        effect_task_free(a0);
        return;
    }
    if (D_01B05014 == 10) {
        effect_target_set_transparent(0, 10, 0.0f);
    }
    t = D_01B05010 + 0.1f;
    D_01B05010 = t;
    pos[0] = float_table_sample_smooth(t, &D_01B04FD0[0].x, 4, 4);
    pos[1] = D_01B04FD0[0].y;
    pos[2] = float_table_sample_smooth(t, &D_01B04FD0[0].z, 4, 4);
    pos[3] = 1.0f;
    effect_target_set_yaw(0, angle_table_sample_smooth(t, &D_01B04FD0[0].w, 4, 4));
    effect_target_set_pos(0, pos);
}
