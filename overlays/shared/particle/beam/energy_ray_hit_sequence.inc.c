#include "common.h"
#include "shared/battle/resident_api.h"

typedef struct {
    u8 pad0[0x20];
    float vec20[4];
} VecNode5008;

typedef struct {
    u8 pad0[0x150];
} MtxNode5008;

typedef struct {
    u8 pad0[0x100];
} DrawNode5008;

typedef struct {
    u8 pad0[0x460];
    float f460[10][4];          /* 0x460 */
    u8 pad500[0x978];
    float fE78;                 /* 0xE78 */
    u8 padE7C[0x24];
    VecNode5008 fEA0[10];       /* 0xEA0 (stride 0x30) */
    MtxNode5008 f1080[10];      /* 0x1080 (stride 0x150) */
    DrawNode5008 f1DA0[10];     /* 0x1DA0 (stride 0x100) */
    VecNode5008 f27A0[10];      /* 0x27A0 (stride 0x30) */
    u8 pad2980[OVL_5008_PAD2980_SIZE];
    s32 f2C8C;
    s32 f2C90;
    s32 f2C94;
    float f2C98;
    float f2C9C;
} Obj5008;

typedef struct {
    void *task;
    Obj5008 *obj;
} TaskCtx5008;

extern s32 g_update_paused;
extern void *g_effect_oef2;
extern void *g_caster_id;
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_target_center[];
extern s32 g_target_model_kind;
extern u8 g_hit_ses[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoListItm_unlink(void *);

#define BASE30(s, i)  ((Obj5008 *)((uptr)((i) * 0x30) + (uptr)(s)))
#define BASE150(s, i) ((Obj5008 *)((uptr)((i) * 0x150) + (uptr)(s)))
#define BASE100(s, i) ((Obj5008 *)((uptr)((i) << 8) + (uptr)(s)))

typedef union {
    u8 b[4];
    void *p;
} AliasP5008;

void OVL_5008_TASK_FUNC(TaskCtx5008 *s7) {
    void *msg[10];
    void *m3[1];
    Obj5008 *s6 = s7->obj;

    if (g_update_paused == 0) {
    if (s6->f2C94 != 0) {
        s6->fE78 -= 0.04f;
        if (s6->fE78 < 0.0f) {
            s6->fE78 = 0.0f;
        }
    }

    {
    s32 state = s6->f2C8C;
    if (state == 1) {
        s6->f2C98 += (1.0f / 30.0f);
        if (s6->f2C98 >= s6->f2C9C) {
            if (s6->f2C94 >= 5) {
                MsSetDamage((int)g_caster_id, -5, 0);
            }
            if (s6->f460[s6->f2C94][3] > 0.0f) {
                Obj5008 *b30;

                msg[0] = &BASE30(s6, s6->f2C94)->f27A0[0];
                msg[1] = g_scene_root;
                EgoVec_init(msg);

                sceVu0CopyVector(BASE30(s6, s6->f2C94)->f27A0[0].vec20, s6->f460[s6->f2C94]);
                BASE30(s6, s6->f2C94)->f27A0[0].vec20[3] = 1.0f;

                msg[0] = &BASE30(s6, s6->f2C94)->fEA0[0];
                msg[1] = g_scene_root;
                EgoVec_init(msg);

                BASE30(s6, s6->f2C94)->fEA0[0].vec20[0] = 1.0f;
                BASE30(s6, s6->f2C94)->fEA0[0].vec20[1] = 1.0f;
                BASE30(s6, s6->f2C94)->fEA0[0].vec20[2] = 1.0f;

                if (g_target_model_kind == state) {
                    float f = frnd() - 1.0f;
                    register s32 idx __asm__("$3") = s6->f2C94; /* DEBT(REG): pin to match ee-gcc register allocation */
                    float c1 = 0.4f;
                    float c2 = 0.2f;
                    register void *p0 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    void *a1;
                    void *a2;
                    void *a3;
                    void *t0;
                    Obj5008 *b30_2;
                    void **m;
                    f = f * c1;
                    f = f + c2;
                    p0 = &BASE150(s6, idx)->f1080[0];
                    msg[4] = p0;
                    b30_2 = BASE30(s6, idx);
                    m = &msg[4];
                    b30_2->fEA0[0].vec20[3] = f;
                    ((AliasP5008 *)&m[1])->p = g_scene_root;
                    a3 = &b30_2->f27A0[0];
                    a2 = g_root_mat;
                    ((AliasP5008 *)&m[2])->p = a2;
                    t0 = &b30_2->fEA0[0];
                    msg[7] = a3;
                    a1 = g_root_rot;
                    m[4] = a1;
                    msg[9] = t0;
                    EgoStdMat_init(m);

                    {
                        s32 idx2 = s6->f2C94;
                        void *mtx = &BASE150(s6, idx2)->f1080[0];
                        msg[0] = &BASE100(s6, idx2)->f1DA0[0];
                        msg[1] = g_effect_root;
                        msg[2] = mtx;
                        msg[3] = g_particle_cfg;
                        msg[4] = g_particle_heap_mgr;
                        msg[5] = (void *)4;
                        EgoNdPart_init(msg);
                    }
                } else {
                    Obj5008 *b30_2;
                    float f;
                    s32 idx;

                    BASE30(s6, s6->f2C94)->f27A0[0].vec20[1] -= 1.0f;
                    f = (frnd() - 1.0f) * 0.2f + 0.1f;
                    idx = s6->f2C94;

                    b30_2 = BASE30(s6, idx);
                    msg[0] = &BASE150(s6, idx)->f1080[0];
                    b30_2->fEA0[0].vec20[3] = f;
                    msg[1] = g_scene_root;
                    msg[2] = g_root_mat;
                    msg[3] = &b30_2->f27A0[0];
                    msg[4] = g_root_rot;
                    msg[5] = &b30_2->fEA0[0];
                    EgoStdMat_init(msg);

                    {
                        s32 idx2 = s6->f2C94;
                        void *mtx = &BASE150(s6, idx2)->f1080[0];
                        msg[0] = &BASE100(s6, idx2)->f1DA0[0];
                        msg[1] = g_effect_root;
                        msg[2] = mtx;
                        msg[3] = g_particle_cfg;
                        msg[4] = g_particle_heap_mgr;
                        msg[5] = (void *)1;
                        EgoNdPart_init(msg);
                    }
                }
            }

            if (s6->f2C94 == 0) {
                msg[0] = g_hit_ses;
                msg[1] = g_scene_root;
                msg[2] = g_root_mat;
                msg[3] = g_target_center;
                msg[4] = g_effect_oef2;
                msg[5] = (void *)3;
                EgoSe_init(msg);

                msg[0] = g_hit_ses;
                msg[1] = 0;
                EgoSe_start_thunk(msg);

                msg[0] = g_hit_ses + 0x38;
                msg[1] = g_scene_root;
                msg[2] = g_root_mat;
                msg[3] = g_target_center;
                msg[4] = g_effect_oef2;
                msg[5] = (void *)4;
                EgoSe_init(msg);

                msg[0] = g_hit_ses + 0x38;
                msg[1] = 0;
                EgoSe_start_thunk(msg);
            }

            s6->f2C94++;
            if (s6->f2C94 >= 10) {
                m3[0] = s7->task;
                EgoListItm_unlink(m3);
            }
            s6->f2C9C += 0.1f;
        }
    }
    }
    }
}
