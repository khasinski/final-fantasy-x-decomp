#include "p8_motion.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    s32 w04;
} Cfg578_09218_0970;

typedef struct {
    u8 pad00[0x68];
    float f68;
} PartObj_09218_0970;

typedef struct {
    u8 pad00[0x80];
    float mat80[4][4];
    u8 padC0[0x10];
    Vec4 pos;
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x08];
    void *p110;
    u8 pad114[0x04];
    s32 w118;
    u8 pad11C[0x04];
    s32 w120;
    u8 pad124[0x02];
    u8 b126;
    u8 pad127[0x09];
    Vec4 v130;
    Vec4 v140;
    float f150;
    s32 w154;
    s32 w158;
    u8 pad15C[0x04];
} OvlCtx_09218_0970;

typedef struct {
    u8 pad00[0x80];
    float mat80[4][4];
    u8 padC0[0x10];
    Vec4 pos;
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x08];
    void *p110;
    u8 pad114[0x04];
    s32 w118;
    u8 pad11C[0x0A];
    u8 b126;
    u8 pad127[0x09];
} OvlCtxSmall;

extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern Cfg578_09218_0970 g_targets;
extern void effect_task_terminate_after_delay(P8Task *);
extern u8 particle_apply_damage[];
extern P8Motion g_caster_motion_seq;
extern OvlCtx_09218_0970 g_target_hits[];
extern P8PppMgr g_particle_mgr;
extern OvlCtxSmall g_breath_particles[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern float atan2f(float, float);
extern double sqrt(double);

extern s32 effect_target_get_chr_id(int);
extern void effect_target_get_pos(int, Vec4 *, int);
extern float effect_target_get_ground_y(int);
extern void effect_target_get_bone_pos(int, int, int, Vec4 *);
extern void effect_target_get_bone_mtx_unscaled(int, int, float (*)[4]);
extern void effect_target_set_shade_color(int, float, float, float, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern PartObj_09218_0970 *particle_mgr_start(void *, void *, float, int, int, int, void *);
extern int particle_mgr_update(void *, void *);

void shade_breath_main_task(P8Task *a0);
int shade_breath_update_targets(void);
void shade_breath_attach_mouth_cb(OvlCtxSmall *a0);
void shade_breath_attach_ground_cb(OvlCtxSmall *a0);

static inline void copy_vec(Vec4 *dst, Vec4 *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

int shade_breath_scene_init(void)
{
    u8 *p = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr = &g_particle_mgr;
    OvlCtxSmall *ctx;
    PartObj_09218_0970 *obj;
    Vec4 tmp;
    Vec4 vec10;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = &g_breath_particles[0];
    obj = particle_mgr_start(mgr, ctx, 0.04f, 0, 16, 0, 0);
    effect_target_get_pos(-1, &ctx->pos, 1);
    obj->f68 *= 1.9f;
    ctx->p104 = (void *)shade_breath_attach_mouth_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    ctx->p110 = p;

    ctx += 2;
    obj = particle_mgr_start(mgr, ctx, 0.09f, 2, 16, 0, 0);
    effect_target_get_pos(-1, &ctx->pos, 3);
    obj->f68 *= 1.2f;
    ctx->p104 = (void *)shade_breath_attach_ground_cb;

    effect_target_get_pos(-1, &vec10, 3);
    {
        OvlCtx_09218_0970 *e = g_target_hits;
        for (i = 0; i < g_targets.w04; i++, e++) {
            effect_target_get_pos(i, &e->v130, 3);
            copy_vec(&e->v140, &vec10);
            sceVu0SubVector(&tmp, &vec10, &e->v130);
            e->f150 = (float)sqrt((double)(tmp.x * tmp.x + tmp.z * tmp.z));
            e->w158 = 0;
        }
    }

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(shade_breath_main_task));
    return 0;
}

void shade_breath_main_task(P8Task *a0)
{
    int r = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    int i;

    shade_breath_update_targets();
    if (effect_motion_seq_update(&g_caster_motion_seq) == 1 && r == 1) {
        for (i = 0; i < g_targets.w04; i++) {
            effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 1);
        }
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

int shade_breath_update_targets(void)
{
    Vec4 tmp;
    Vec4 diff;
    OvlCtxSmall *ctx = &g_breath_particles[0];
    int ret;
    int i;

    if (ctx->w118 <= 0) {
        return 0;
    }
    ret = 1;
    {
        OvlCtx_09218_0970 *e = g_target_hits;
        for (i = 0; i < g_targets.w04; i++, e++) {
            if (e->w158 == 1) {
                if (e->w154 > 0) {
                    if (--e->w154 == 0) {
                        effect_target_set_shade_color(i, 1.0f, 1.0f, 1.0f, 8);
                    }
                    ret = 0;
                } else if (e->w154 >= -7) {
                    e->w154--;
                    ret = 0;
                }
            } else {
                ret = 0;
                ctx->mat80[3][0] = 0.0f;
                ctx->mat80[3][1] = 0.0f;
                ctx->mat80[3][2] = 0.0f;
                ctx->mat80[3][3] = 1.0f;
                tmp.x = 0.0f;
                tmp.y = 0.0f;
                tmp.z = -e->f150;
                tmp.w = 1.0f;
                sceVu0ApplyMatrix(&tmp, ctx->mat80, &tmp);
                sceVu0AddVector(&tmp, &tmp, &e->v140);
                sceVu0SubVector(&diff, &tmp, &e->v130);
                if ((float)sqrt((double)(diff.x * diff.x + diff.z * diff.z)) < e->f150 * e->f150 * 0.0018f) {
                    particle_mgr_start(&g_particle_mgr, e, 0.1f, 1, 0, 0, particle_apply_damage);
                    effect_target_get_pos(i, &e->pos, 1);
                    e->w120 = effect_target_get_chr_id(i);
                    e->w154 = 40;
                    e->w158 = 1;
                    effect_target_set_shade_color(i, 0.5f, 0.5f, 0.5f, 8);
                }
            }
        }
    }
    return ret;
}

void shade_breath_attach_mouth_cb(OvlCtxSmall *a0)
{
    float mat[4][4];

    if (a0->w118 >= 81) {
        a0->p104 = 0;
        return;
    }
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, 0.095993116f);
    mat[3][2] = 3.0f;
    effect_target_get_bone_mtx_unscaled(-1, 21, a0->mat80);
    sceVu0MulMatrix(a0->mat80, a0->mat80, mat);
    {
        Vec4 *dst = &a0->pos;
        Vec4 *src = (Vec4 *)a0->mat80[3];
        /* DEBT(REG): Keep two in $3 to avoid an extra move. */
        MMI_COPY_VEC_A3(dst, src);
        a0->b126 = 2;
    }
}

void shade_breath_attach_ground_cb(OvlCtxSmall *a0)
{
    float mat[4][4];
    Vec4 in;
    Vec4 out;
    float ang;

    if (a0->w118 >= 81) {
        a0->p104 = 0;
        return;
    }
    effect_target_get_bone_mtx_unscaled(-1, 21, mat);
    in.x = -1000.0f;
    in.z = in.y = mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
    in.w = 1.0f;
    sceVu0ApplyMatrix(&out, mat, &in);
    ang = 3.1415927f - atan2f(out.z, out.x);
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    sceVu0UnitMatrix(a0->mat80);
    sceVu0RotMatrixY(a0->mat80, a0->mat80, ang);
    effect_target_get_bone_pos(-1, 21, 0, &a0->pos);
    a0->pos.y = effect_target_get_ground_y(-1) - 0.1f;
    a0->b126 = 2;
}
