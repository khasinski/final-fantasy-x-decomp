#include "common.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
typedef struct {
    float f[4];
} VecF_09086_effect_sequence;

typedef union {
    float f[4];
    s32 w[4];
    u_long128 q;
} Vec6C38;

/* Scene object: an effect node whose transform vector sits at 0x20. */
typedef struct {
    u8 pad00[0x20];
    Vec6C38 v20;
} Obj6C38;

typedef union {
    void *p;
} Msg1_09086;

typedef struct {
    u8 pad00[0x58];
    void *chr;
    u8 pad5C[0xA0 - 0x5C];
} Actor6C38;

/* DEBT(TYPE): Integer zero/constant stores go through (s32 *) casts of the float vector; a union view
 * here lets the scheduler pin them against the message stores and breaks the original order. */
typedef struct {
    u8 pad00[0x20];
    VecF_09086_effect_sequence v20;
} Node30;

typedef struct {
    s32 w[4];
} VecI;

typedef struct {
    u8 pad00[0x20];
    VecF_09086_effect_sequence v20;
} ElemF;

typedef struct {
    u8 pad00[0x20];
    VecI v20;
} ElemI;

typedef struct {
    Node30 n00;                 /* 0x000 */
    Node30 n30;                 /* 0x030 */
    Node30 n60;                 /* 0x060 */
    ElemF a090[4];              /* 0x090 */
    ElemF a150[4];              /* 0x150 */
    ElemF a210[4];              /* 0x210 */
    ElemI a2D0[4];              /* 0x2D0 */
    ElemI a390[4];              /* 0x390 */
    u8 a450[4][0x150];          /* 0x450 */
    struct {
        u8 pad00[0x27];
        u8 b27;
    } a990[4];                  /* 0x990 */
    Node30 nA30;                /* 0xA30 */
    Node30 nA60;                /* 0xA60 */
    u8 nA90[0xBE0 - 0xA90];     /* 0xA90 */
    u8 nBE0[0xCE0 - 0xBE0];     /* 0xBE0 */
    u8 nCE0[0xDE0 - 0xCE0];     /* 0xCE0 */
    u8 nDE0[0xF30 - 0xDE0];     /* 0xDE0 */
    Node30 nF30;                /* 0xF30 */
    Node30 nF60;                /* 0xF60 */
    u8 padF90[0x2B78 - 0xF90];
    u32 state;                  /* 0x2B78 */
    float time;                 /* 0x2B7C */
    float timer;                /* 0x2B80 */
    s32 index;                  /* 0x2B84 */
    s32 frames;                 /* 0x2B88 */
} Work6C38;

typedef struct {
    void *f00;
    Work6C38 *work;
} Arg6C38;

typedef struct {
    void *a;
    void *b;
    s32 c;
    u8 d;
} MsgBB48_09086;

typedef struct {
    void *a;
    void *b;
    void *c;
    s16 d;
    s16 e;
    void *f;
} Msg9640;

extern struct Oef2Hdr *g_effect_oef2;
extern void *g_model_se_oef2;
extern Obj6C38 D_01B00860;
extern u8 g_ego_unit_scale_vec[];
extern s32 D_01B00B18;
extern u8 D_01B00B20[];
extern u8 g_anima_start_pos[];
extern u8 g_above_anima_pos_vec[];
extern u8 g_anima_bone_mat[];
extern u8 g_prop_trails[][36];
extern u8 g_prop_trail_history_bufs[][1024];
extern u8 g_prop_trail_histories[][60];
extern u8 g_prop_trail_sum_pos[][64];
extern Obj6C38 g_prop_trail_local_pos[];
extern u8 g_prop_trail_pos[][64];
extern void *g_prop_pos_base;
extern Obj6C38 g_prop_pos_offset;
extern Obj6C38 g_prop_rot;
extern u8 D_01B01FC0[];
extern void *g_prop_parent_mat;
extern u8 g_prop_world_pos[];
extern Obj6C38 g_anima_scale;
extern Obj6C38 g_anima_pos;
extern u8 g_anima_rot[];
extern Actor6C38 g_ego_chrs[2];
extern u8 g_opening_se[];
extern struct { u8 pad[0x2C]; u32 f2C; } g_prop_landing_se, g_prop_rise_se;
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern struct Chr *AtelGetCharHandleFromBindPC(s32);
extern void Ch_GetPos(void *, float *, float *, float *);
extern void Ch_ResetMotion(void *);
extern s32 Ch_SetHideEvent(void *, s32);
extern void Ch_MotionSetHokan(void *, s32);
extern signed char Ch_GetWaitMotion(void *);
extern s32 op_oef2_sound_cue_check(s32);
struct Oef2Hdr;

extern void EgoVecStk_detach(void *);
extern void EgoVecStk_init(void *);
extern void EgoDttTail_init(void *);
extern void EgoDttTail_detach(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoVec_detach_thunk(void *);
extern void EgoAddVec_init(void *);
extern void EgoAddVec_detach_thunk(void *);
extern void EgoSumVec_init(void *);
extern void EgoSumVec_detach_thunk(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos_detach_thunk(void *);
extern void EgoAddIVec_init(void *);
extern void EgoAddIVec_detach_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoOmd_init(void *);
extern void EgoOmd_detach_thunk(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(void *);

#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }

DEF_CALL2(EgoChr_set_clip_thunk)
DEF_CALL2(EgoChr_set_org_mtx_thunk)
DEF_CALL2(EgoChr_play_motion_thunk)
DEF_CALL2(func_01B0F5A0)
DEF_CALL2(EgoAddVec_init)
DEF_CALL2(func_01B11310)
DEF_CALL2(EgoAddIVec_init)
DEF_CALL2(EgoSe_start_thunk)
DEF_CALL4(EgoSumVec_init)
DEF_CALL4(EgoRtPos_init)
DEF_CALL4(EgoOmd_init)
DEF_CALL6(EgoStdMat_init)
DEF_CALL6(EgoSe_init)
DEF_CALL6(EgoNdPart_init)

static __inline__ void call_EgoChr_init(void *a, void *b, s32 c, u8 d)
{
    MsgBB48_09086 m;
    m.c = c;
    m.d = d;
    m.a = a;
    m.b = b;
    EgoChr_init(&m);
}

static __inline__ void call_EgoVecStk_init(void *a, void *b, void *c, s16 d, s16 e, void *f)
{
    Msg9640 m;
    m.a = a;
    m.f = f;
    m.c = c;
    m.b = b;
    m.d = d;
    m.e = e;
    EgoVecStk_init(&m);
}

static __inline__ void call_EgoDttTail_init(void *a, void *b, void *c)
{
    void *m[3];
    m[0] = a;
    m[2] = c;
    m[1] = b;
    EgoDttTail_init(m);
}

/* Tier 1.5: dst.xyz = src.xyz through vf1/vf2, dst.w kept. */
#define VU0_6C38_COPY_XYZ(dst, src) \
    OVL_COPY_XYZ(dst, src)

void anima_summon_event_scene_task(Arg6C38 *arg)
{
    Work6C38 *w = arg->work;
    s32 i;
    float t;
    float u;
    s32 n;

    t = w->time + (1.0f / 30.0f);
    u = w->timer + (1.0f / 30.0f);
    n = w->frames + 1;
    w->time = t;
    w->timer = u;
    w->frames = n;

again:
    switch (w->state) {
    case 0:
        w->state = 100;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 100:
        call_EgoSe_init(g_opening_se, D_01B00B20, D_01B00DE0, &D_01B00860, g_model_se_oef2, 0);
        call_EgoSe_start_thunk(g_opening_se, 0);
        call_func_01B0F5A0(&w->nA30, D_01B00B20);
        Ch_GetPos(AtelGetCharHandleFromBindPC(22), &w->nA30.v20.f[0], &w->nA30.v20.f[1], &w->nA30.v20.f[2]);
        w->nA30.v20.f[3] = 1.0f;
        call_func_01B0F5A0(&w->nA60, D_01B00B20);
        w->nA60.v20.f[0] = 1.0f;
        w->nA60.v20.f[1] = 1.0f;
        w->nA60.v20.f[2] = 1.0f;
        w->nA60.v20.f[3] = 1.0f;
        call_EgoStdMat_init(w->nA90, D_01B00B20, D_01B008F0, &w->nA30, g_root_rot, &w->nA60);
        call_EgoNdPart_init(w->nBE0, D_01B00B40, w->nA90, g_particle_cfg, g_particle_heap_mgr, (void *)5);
        w->frames = 0;
        w->state++;
        break;

    case 101:
        if (w->frames < 25) {
            break;
        }
        TkSetVibrateStream(7, 1, op_oef2_a_get(g_model_se_oef2, 5, 0));
        w->state++;
        break;

    case 102:
        if (w->frames < 85) {
            break;
        }
        w->time = 0.0f;
        w->state = 90;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 90:
        call_func_01B0F5A0(&w->nF30, D_01B00B20);
        sceVu0CopyVector(&w->nF30.v20, g_above_anima_pos_vec);
        call_func_01B0F5A0(&w->nF60, D_01B00B20);
        w->nF60.v20.f[0] = 1.0f;
        w->nF60.v20.f[3] = 0.9f;
        w->nF60.v20.f[1] = 1.0f;
        w->nF60.v20.f[2] = 1.0f;
        call_EgoStdMat_init(w->nDE0, D_01B00B20, D_01B008F0, &w->nF30, g_root_rot, &w->nF60);
        call_EgoNdPart_init(w->nCE0, D_01B00B40, w->nDE0, g_particle_cfg, g_particle_heap_mgr, (void *)4);
        D_01B00B18 = 90;
        w->state++;

    case 91:
        if (w->time < 2.2f) {
            break;
        }
        {
            call_EgoChr_init(&g_ego_chrs[1], D_01B00B20, 21, 1);
            Ch_ResetMotion(g_ego_chrs[1].chr);
            call_EgoChr_set_clip_thunk(&g_ego_chrs[1], 0);
            call_EgoChr_set_org_mtx_thunk(&g_ego_chrs[1], D_01B01FC0);
            Ch_SetHideEvent(g_ego_chrs[1].chr, 0);
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1002);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            call_EgoAddIVec_init(&w->n60, &g_prop_rot);
            ((s32 *)w->n60.v20.f)[0] = 0;
            ((s32 *)w->n60.v20.f)[1] = 1024;
            ((s32 *)w->n60.v20.f)[2] = 0;
            call_EgoAddVec_init(w, &g_prop_pos_offset);
            ((s32 *)w->n00.v20.f)[0] = 0;
            ((s32 *)w->n00.v20.f)[2] = 0;
            ((s32 *)w->n00.v20.f)[3] = 0;
            w->n00.v20.f[1] = 3.0f;
            call_EgoAddVec_init(&w->n30, w);
            w->n30.v20.f[1] = 0.45000002f;
            ((s32 *)w->n30.v20.f)[0] = 0;
            ((s32 *)w->n30.v20.f)[2] = 0;
            ((s32 *)w->n30.v20.f)[3] = 0;
            for (i = 0; i < 2; i++) {
                call_func_01B0F5A0(&g_prop_trail_local_pos[i], D_01B00B20);
                g_prop_trail_local_pos[i].v20.f[1] = 81250.0f;
                g_prop_trail_local_pos[i].v20.f[3] = 1.0f;
                call_EgoSumVec_init(g_prop_trail_sum_pos[i], D_01B00B20, &g_prop_trail_local_pos[i], g_prop_pos);
                call_EgoRtPos_init(g_prop_trail_pos[i], D_01B00B20, &g_prop_trail_local_pos[i], D_01B01FC0);
                call_EgoVecStk_init(g_prop_trail_histories[i], D_01B00B20, g_prop_trail_history_bufs[i], 64, 16, g_prop_trail_pos[i]);
                call_EgoDttTail_init(g_prop_trails[i], D_01B00B40, g_prop_trail_histories[i]);
                *(s16 *)(g_prop_trails[i] + 32) = i * 3 + 4;
            }
            g_prop_trail_local_pos[0].v20.f[0] = -6000.0f;
            g_prop_trail_local_pos[0].v20.f[2] = 3000.0f;
            g_prop_trail_local_pos[1].v20.f[0] = 4000.0f;
            g_prop_trail_local_pos[1].v20.w[2] = 0;
            w->state = 20;
            w->index = 0;
            w->frames = 0;
            w->timer = 0.0f;
        }

    case 20:
        if (w->index < 4 && w->timer >= 0.17f) {
            u32 r = MsRnd();

            call_func_01B0F5A0(&w->a090[w->index], D_01B00B20);
            sceVu0CopyVector(&w->a090[w->index].v20, g_prop_world_pos);
            ((float *)&w->a090[w->index])[9] += 320.0f;
            call_func_01B0F5A0(&w->a150[w->index], D_01B00B20);
            sceVu0CopyVector(&w->a150[w->index].v20, g_ego_unit_scale_vec);
            ((float *)&w->a150[w->index])[9] = 2.0f;
            ((float *)&w->a150[w->index])[11] = 0.0f;
            call_func_01B11310(&w->a2D0[w->index], D_01B00B20);
            ((s32 *)&w->a2D0[w->index])[8] = 0x8000;
            ((s32 *)&w->a2D0[w->index])[9] = r & 0xFFFF;
            ((s32 *)&w->a2D0[w->index])[10] = 0;
            call_EgoAddIVec_init(&w->a390[w->index], &w->a2D0[w->index]);
            ((s32 *)&w->a390[w->index])[8] = 0;
            ((s32 *)&w->a390[w->index])[9] = (r & 0x400) + 512;
            ((s32 *)&w->a390[w->index])[10] = 0;
            call_EgoAddVec_init(&w->a210[w->index], &w->a150[w->index]);
            sceVu0CopyVector(&w->a210[w->index].v20, &D_01B00860.v20);
            ((float *)&w->a210[w->index])[11] = (frnd() - 0.99f) * 0.0004f + 0.0001f;
            call_EgoStdMat_init(w->a450[w->index], D_01B00B20, D_01B008F0, &w->a090[w->index], &w->a2D0[w->index], &w->a150[w->index]);
            call_EgoOmd_init(&w->a990[w->index], D_01B00B40, w->a450[w->index], op_oef2_a_get(g_model_se_oef2, 4, 0));
            w->a990[w->index].b27 = 64;
            w->timer = 0.0f;
            w->index++;
        }
        if (Ch_GetWaitMotion(g_ego_chrs[1].chr)) {
            break;
        }
        {
            void *m32[1];
            void *m36[1];
            void *m40[1];
            void *m44[1];
            void *m48[1];
            void *m52[1];

            D_01B00B18 = 10;
            {
                float *dst = g_prop_pos_offset.v20.f;
                float *src = D_01B00860.v20.f;

                VU0_6C38_COPY_XYZ(dst, src);
            }
            g_prop_pos_offset.v20.f[1] += -200.0f;
            g_prop_pos_base = &D_01B00860;
            g_prop_parent_mat = D_01B00DE0;
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1003);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            for (i = 0; i < 4; i++) {
                /* DEBT(FAKE): An extra use of i keeps gcc from reversing this loop into a count-down. */
                __asm__("" : : "r"(i));
                m32[0] = &w->a990[i];
                EgoOmd_detach_thunk(m32);
            }
            for (i = 0; i < 2; i++) {
                /* DEBT(FAKE): Extra uses of i keep the loop counting up and let the g_prop_trails base hoist out of it. */
                __asm__("");
                __asm__("" : : "r"(i));
                m36[0] = &g_prop_trail_local_pos[i];
                EgoVec_detach_thunk(m36);
                m40[0] = g_prop_trail_sum_pos[i];
                EgoSumVec_detach_thunk(m40);
                m44[0] = g_prop_trail_pos[i];
                EgoRtPos_detach_thunk(m44);
                m48[0] = g_prop_trail_histories[i];
                EgoVecStk_detach(m48);
                m52[0] = g_prop_trails[i];
                EgoDttTail_detach(m52);
            }
            w->timer = 0.0f;
            w->frames = 0;
            w->state = 30;
        }
        break;

    case 30:
        w->state = 31;
        break;

    case 31:
        if (g_anima_pos.v20.f[1] <= g_prop_pos_offset.v20.f[1]) {
            Msg1_09086 m56[1];

            g_prop_pos_offset.v20.w[1] = 0;
            ((s32 *)w->n30.v20.f)[1] = 0;
            ((s32 *)w->n00.v20.f)[1] = 0;
            sceVu0CopyVector(&w->nF30.v20, g_anima_start_pos);
            w->nF30.v20.f[1] -= 0.1f;
            w->nF60.v20.f[3] = 0.2f;
            m56[0].p = w->nCE0;
            EgoNdPart_free(m56);
            call_EgoNdPart_init(w->nCE0, D_01B00B40, w->nDE0, g_particle_cfg, g_particle_heap_mgr, (void *)1);
            call_EgoSe_init(&g_prop_landing_se, D_01B00B20, w->nDE0, &D_01B00860, g_model_se_oef2, (void *)1);
            g_prop_landing_se.f2C |= 6;
            call_EgoSe_start_thunk(&g_prop_landing_se, 0);
            D_01B00B18 = 100;
            w->state++;
        }
        break;

    case 32:
        if (((s32 *)w->n60.v20.f)[1] >= 0) {
            ((s32 *)w->n60.v20.f)[1] -= 64;
            break;
        }
        if (Ch_GetWaitMotion(g_ego_chrs[1].chr)) {
            break;
        }
        {
            Msg1_09086 m60[1];

            m60[0].p = &w->n60;
            EgoAddIVec_detach_thunk(m60);
            g_prop_pos_offset.v20.f[1] -= g_anima_scale.v20.f[1] * 150.0f;
            ((s32 *)w->n00.v20.f)[1] = 0;
            w->n30.v20.f[1] = -0.009f;
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1000);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            call_EgoSe_init(&g_prop_rise_se, D_01B00B20, w->nDE0, &D_01B00860, g_model_se_oef2, (void *)2);
            g_prop_rise_se.f2C |= 6;
            call_EgoSe_start_thunk(&g_prop_rise_se, 0);
            D_01B00B18 = 20;
            w->state = 40;
            w->timer = 0.0f;
        }
        break;

    case 40:
        if (w->timer < 1.6f) {
            break;
        }
        {
            Msg1_09086 m64[1];
            Msg1_09086 m68[1];

            m64[0].p = &w->n30;
            EgoAddVec_detach_thunk(m64);
            w->n00.v20.f[1] = -0.7f;
            m68[0].p = w->nCE0;
            EgoNdPart_free(m68);
            call_EgoNdPart_init(w->nCE0, D_01B00B40, w->nDE0, g_particle_cfg, g_particle_heap_mgr, (void *)3);
            w->state = 50;
        }

    case 50:
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        w->state = 200;
        break;

    case 200:
        Ch_SetHideEvent(g_ego_chrs[0].chr, 0);
        call_EgoChr_play_motion_thunk(&g_ego_chrs[0], (void *)0x3007105A);
        Ch_MotionSetHokan(g_ego_chrs[0].chr, 0);
        w->state++;
        w->frames = 0;
        w->timer = 0.0f;
        break;

    case 201:
        if (w->frames < 2) {
            break;
        }
        D_01B00B18 = 60;
        w->state = 202;
        break;

    case 202:
        {
            Msg1_09086 m72[1];

            call_EgoStdMat_init(g_anima_bone_mat, D_01B00B20, D_01B008F0, D_01B022F0, g_anima_rot, D_01B00890);
            ((s32 *)w->n00.v20.f)[1] = 0;
            {
                float *d = (float *)&g_prop_pos_offset;

                g_prop_parent_mat = (void *)g_anima_bone_mat;
                /* DEBT(TYPE): Zeroed as an int through the float view to keep the original store order. */
                *(s32 *)&g_prop_rot.v20.f[1] = 0;
                d[8] = g_anima_scale.v20.f[0] + g_anima_scale.v20.f[0];
                d[10] = g_anima_scale.v20.f[2] * 15.0f;
                g_prop_pos_base = D_01B00860.pad00;
                d[9] = g_anima_scale.v20.f[1] * -317.0f;
            }
            call_EgoChr_play_motion_thunk(&g_ego_chrs[1], (void *)0x300F1001);
            Ch_MotionSetHokan(g_ego_chrs[1].chr, 0);
            w->nF60.v20.f[3] = 0.35f;
            m72[0].p = w->nCE0;
            EgoNdPart_free(m72);
            call_EgoNdPart_init(w->nCE0, D_01B00B40, w->nDE0, g_particle_cfg, g_particle_heap_mgr, (void *)2);
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 12, 12, 2);
            w->state++;
        }

    case 203:
        if (w->timer < 2.0f) {
            break;
        }
        D_01B00B18 = 70;
        w->state++;

    case 204:
        if (w->timer < 4.3f) {
            break;
        }
        w->n00.v20.f[2] = -0.4f;
        w->n00.v20.f[1] = -1.0f;
        w->state = 70;
        break;

    case 70:
        w->state = 71;
        w->timer = 0.0f;

    case 71:
        D_01B00B18 = 80;
        w->state++;

    case 72:
        if (Ch_GetWaitMotion(g_ego_chrs[0].chr)) {
            break;
        }
        if (op_oef2_sound_cue_check(2)) {
            break;
        }
        call_EgoChr_play_motion_thunk(&g_ego_chrs[0], (void *)0x3007105B);
        Ch_MotionSetHokan(g_ego_chrs[0].chr, 0);
        D_01B00B18 = 110;
        w->state = 80;
        break;

    case 80:
        w->state = 81;
        w->timer = 0.0f;

    case 81:
        if (w->timer < 4.0f) {
            break;
        }

    case 10000:
        {
            Msg1_09086 m76[1];

            D_01B00B18 = 10000;
            m76[0].p = arg->f00;
            EgoListItm_unlink(m76);
        }
        break;
    }
}
