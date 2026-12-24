#include "common.h"

typedef struct {
    u8 pad0000[0x400];
    u8 sub400[0x18];   /* 0x400 */
    u8 sub418[0x18];   /* 0x418 */
    u8 sub430[0x110];  /* 0x430 */
    u8 sub540[0x2440]; /* 0x540 */
    u8 sub2980[0x20];  /* 0x2980 */
    float v29A0[4];    /* 0x29A0 */
    u8 sub29B0[0x30];  /* 0x29B0 */
    u8 sub29E0[SCENE_54A0_SUB29E0_SIZE]; /* 0x29E0 */
    s32 w2B30;         /* 0x2B30 */
    s32 w2B34;         /* 0x2B34 */
    s32 w2B38;         /* 0x2B38 */
    s32 w2B3C;         /* 0x2B3C */
    s32 w2B40;         /* 0x2B40 */
    u8 pad2B44[4];
    s32 w2B48;         /* 0x2B48 */
    float f2B4C;       /* 0x2B4C */
    s32 w2B50;         /* 0x2B50 */
} Obj54A0;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    union {
        void *p;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } u0C;
    void *p10;
    void *p14;
    void *p18;
    union {
        void *p;
        s32 i;
    } u1C;
} Msg54A0;

extern u8 energy_ray_beam_damage_task[];
extern u8 energy_ray_beam_motion_task[];
extern u8 g_task_tag[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_root_mat[];
extern u8 g_beam_aim_pos[];
extern u8 g_target_ego_chr[];
extern u8 g_beam_sweep_start[];
extern void *g_target_mdc;
struct Oef2Hdr;
extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_target_model_kind;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoLzrMv_init_with_mdc(void *);
extern void EgoLzr_init(void *);
extern void sceVu0CopyVector(void *, void *);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern s32 MsRnd(void);

void SCENE_54A0_FUNC(Obj54A0 *s1_arg, void *a1)
{
    void *c_3_0;
    Obj54A0 *s1 = s1_arg;
    void *unused[8];
    union {
        Msg54A0 m;
        struct {
            void *pad[4];
            void *w[6];
        } b;
    } u;
    struct {
        void *a1;
        s32 flag;
        void *sub418;
        void *sub430;
    } sp;
    Msg54A0 *p;
    void **q;
    register s32 s5_val __asm__("$21"); /* DEBT(REG): pin to match ee-gcc allocation */
    /* DEBT(TYPE): pinned $5 holds s32 16 then g_effect_root pointer. */
    register union { s32 i; void *p; } r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc allocation */
    u8 *s3_400;
    register u8 *s7_2980 __asm__("$23"); /* DEBT(REG): pin to match ee-gcc allocation */
    u8 *s8_29b0;
    u8 *s4_29e0;
    u8 *s6_830;
    void *r9;
    void *r4;

    p = &u.m;
    *(void *volatile *)&sp.a1 = a1;
    s5_val = 1;
    p->p04 = energy_ray_beam_damage_task;
    s3_400 = s1->sub400;
    {
        void *v0_418;
        v0_418 = s1->sub418;
        __asm__("" : "+r"(v0_418) : "m"(p->p04), "r"(s3_400)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.m.p00 = s3_400;
        __asm__("" : "+r"(s1) : "m"(u.m.p00)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s7_2980 = s1->sub2980;
        u.m.p08 = s1;
        s8_29b0 = s1->sub29B0;
        __asm__("" : "+r"(s1), "=m"(sp.sub418) : "r"(s8_29b0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(void *volatile *)&sp.sub418 = v0_418;
        s4_29e0 = s1->sub29E0;
        EgoTask_init(p);
    }

    u.m.p04 = s3_400;
    u.m.p00 = g_task_tag;
    EgoTaskTag_push_back(p);
    *(s32 volatile *)&s1->w2B3C = s5_val;

    {
        void *v0_5310 = energy_ray_beam_motion_task;
        c_3_0 = *(void *volatile *)&sp.sub418; /* DEBT(FAKE): volatile stack read steers load order */
        u.m.p00 = c_3_0;
        p->p04 = v0_5310;
        v0_5310 = s1->sub430;
        u.m.p08 = s1;
        sp.sub430 = v0_5310;
        EgoTask_init(p);
    }

    {
        void *a0p = p;
        c_3_0 = *(void**)&sp.sub418;
        __asm__("" : "+r"(a0p), "=m"(sp.flag) : "r"(c_3_0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(s32 volatile *)&sp.flag = s5_val;
        *(void *volatile *)&u.m.p00 = g_task_tag;
        s5_val = 90;
        __asm__("" :  : "r"(g_task_tag), "r"(s5_val)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.m.p04 = c_3_0;
        EgoTaskTag_push_back(a0p);
    }
    s1->w2B40 = 0;

    u.m.p00 = s7_2980;
    p->p04 = g_scene_root;
    EgoVec_init(p);

    { float f1 = 1.0f;
      __asm__("" : "+f"(f1), "=m"(u.m.p00)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
      u.m.p00 = s8_29b0;
      p->p04 = g_scene_root;
      s1->v29A0[0] = f1;
      s1->v29A0[1] = f1;
      s1->v29A0[2] = f1;
      s1->v29A0[3] = f1; }
    EgoIVec_init(p);

    q = u.b.w;
    u.b.w[0] = s4_29e0;
    q[3] = g_beam_aim_pos;
    s6_830 = g_root_mat;
    u.b.w[4] = s8_29b0;
    u.b.w[5] = s7_2980;
    q[1] = g_scene_root;
    q[2] = s6_830;
    EgoStdMat_init(q);

    {
        void *a2_a40 = g_target_mdc;
        u8 *v1_1380 = g_target_ego_chr;
        r5.i = 16;
        __asm__("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p04 = g_scene_root;
        u.m.u0C.h.h0 = 64;
        u.m.p10 = s4_29e0;
        u.m.u0C.h.h2 = r5.i;
        p->p18 = v1_1380;
        c_3_0 = *(void *volatile *)&sp.a1; /* DEBT(FAKE): volatile stack read steers load order */
        {
            void *v0_430 = *(void**)&sp.sub430;
            *(void *volatile *)&u.m.p08 = s1;
            *(void *volatile *)&u.m.u1C.p = a2_a40;
            u.m.p00 = v0_430;
            u.m.p14 = c_3_0;
            EgoLzrMv_init_with_mdc(p);
        }
    }

    sceVu0CopyVector(g_beam_aim_pos + 0x20, g_beam_sweep_start);

    {
        struct Oef2Hdr *d668 = g_effect_oef2;
        s32 cond = g_target_model_kind;
        s32 fl;
        __asm__("" : "+r"(cond) : "r"(d668)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        fl = sp.flag;
        if (cond != 1) {
            fl = 0;
        }
        sp.flag = fl;
        r9 = op_oef2_a_get(d668, 9, 0);
    }
    r4 = op_oef2_a_get(g_effect_oef2, 4, 0);
    {
        void *v1_540;
        s32 v0_fl;
        p->p08 = s6_830;
        v1_540 = s1->sub540;
        r5.p = g_effect_root;
        u.m.p00 = v1_540;
        p->p04 = r5.p;
        u.m.p18 = r4;
        v1_540 = *(void *volatile *)&sp.sub430; /* DEBT(FAKE): volatile stack read steers load order */
        v0_fl = *(s32 volatile *)&sp.flag; /* DEBT(FAKE): volatile stack read steers load order */
        u.m.u0C.p = v1_540;
        v1_540 = sp.a1;
        u.m.p14 = r9;
        u.m.p10 = v1_540;
        u.m.u1C.i = v0_fl;
        EgoLzr_init(p);
    }

    s1->w2B30 = ((MsRnd() % 20) << 14) / 90;
    s1->w2B34 = ((MsRnd() % 20) << 14) / 90;
    s1->w2B38 = ((MsRnd() % 20) << 14) / 90;
    s1->w2B48 = 0;
    s1->f2B4C = 1.6f;
    s1->w2B50 = 0;
}
