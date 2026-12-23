#include "ego_init.h"

#include "ovl_resident.h"
extern int op_oef2_tex_clut_cue_check(int);
typedef struct {
    u8 pad00[0x18];
    u32 phase;          /* 0x18 */
    u8 pad1C[0x0C];
    int total;          /* 0x28 */
    int timer;          /* 0x2C */
} State20B8;

typedef struct {
    EgoTask *node;      /* 0x00 */
    State20B8 *state;   /* 0x04 */
} Arg20B8;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjA90;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    u8 a4;
} Call5B;

typedef struct {
    void *a0;
    void *a1;
    float a2;
    float a3;
} Call4F_09387_20b8;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
} Call3P_09387_20b8;

typedef struct {
    void *a0;
    void *a1;
} Call2_09387_20b8;

extern struct Oef2Hdr *g_668;
extern void *g_66c;
extern int g_670;
extern EgoVec g_790;
extern EgoIVec g_7f0;
extern EgoStdMat g_820;
extern EgoNode g_a48;
extern EgoNode g_a68;
extern ObjA90 g_a90;
extern u8 g_b50[];
extern EgoChr g_1090;
extern EgoVec g_1130[2];
extern EgoVec g_1190[2];
extern EgoVec g_11f0[2];
extern EgoStdMat g_1250;
extern EgoStdMat g_13a0;
extern EgoStdMat g_14f0;
extern EgoNdPart g_1640;
extern EgoNdPart g_1740;
extern EgoNdPart g_1840;
extern EgoSe g_1940;
extern EgoSe g_1978;
extern EgoSe g_19b0;
extern struct HeapMgr g_d390;
extern EgoPartRes *g_d3bc;

extern void EgoTgts_init(void *);
extern void func_1B07058(void *);
extern void func_1B03E90(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_1B03DB0(void *);
extern void func_1B03C60(void *);
extern void func_1B04130(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);

static inline void call_2d08(void *a0, void *a1, void *a2, void *a3, u8 a4) {
    Call5B c; c.a0 = a0; c.a1 = a1; c.a2 = a2; c.a3 = a3; c.a4 = a4; EgoTgts_init(&c);
}
static inline void call_7058(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; func_1B07058(&c);
}
static inline void call_3e90(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; func_1B03E90(&c);
}
static inline void call_7188(void *a0, void *a1, float a2) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; EgoBgVal_start_fade(&c);
}
static inline void call_3db0(void *a0, void *a1, void *a2) {
    Call3P_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; func_1B03DB0(&c);
}
static inline void call_3c60(void *a0, void *a1, float a2) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; func_1B03C60(&c);
}
static inline void call_4130(void *a0, void *a1) {
    Call2_09387_20b8 c; c.a0 = a0; c.a1 = a1; func_1B04130(&c);
}
static inline void call_7268(void *a0, void *a1, float a2, float a3) {
    Call4F_09387_20b8 c; c.a0 = a0; c.a1 = a1; c.a2 = a2; c.a3 = a3; EgoBgVal_start_fade_with_threshold(&c);
}

void ego_vanish_death_scene_task(Arg20B8 *arg)
{
    State20B8 *s = arg->state;

    switch (s->phase) {
    case 0: {
        void *pb50 = g_b50;
        EgoNode *pa48 = &g_a48;
        EgoChr *p1090;
        call_2d08(pb50, pa48, g_66c, 0, 1);
        p1090 = &g_1090;
        ego_chr_init(p1090, pa48, g_670, 0);
        call_7058(&g_a90, &g_a68);
        call_3e90(p1090, (void *)0x49);
        s->phase = 10;
        break;
    }

    case 10: {
        EgoVec *pa;
        EgoVec *pb;
        EgoNode *pa48;
        EgoStdMat *p1250;
        EgoNdPart *p1640;
        EgoSe *p1940;

        g_a90.f6C = 0.5f;
        g_a90.f68 = 0.5f;
        g_a90.f64 = 0.5f;
        g_a90.f60 = 0.5f;
        g_a90.f38 = 0.5f;
        g_a90.f34 = 0.5f;
        g_a90.f30 = 0.5f;
        call_7188(&g_a90, 0, 0.02f);

        pa = &g_1130[0];
        pb = &g_1130[1];
        pa48 = &g_a48;
        p1250 = &g_1250;
        p1640 = &g_1640;

        ego_vec_init(pa, pa48);
        call_3db0(&g_1090, (void *)1, &pa->v);
        pa->v.w = 1.0f;

        ego_vec_init(pb, pa48);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.26f;

        ego_std_mat_init(p1250, pa48, &g_820, pa, &g_7f0, pb);

        p1250->order = 1;
        ego_part_init(p1640, &g_a68, p1250, g_d3bc, &g_d390, 1);

        p1940 = &g_1940;
        ego_se_init(p1940, pa48, p1250, &g_790, g_668, 0);
        ego_se_start(p1940, 0);

        s->timer = 0;
        s->phase = 30;
        break;
    }

    case 30:
        if (s->timer < 170) {
            break;
        }
        MsEffectSetMotion(g_670, 0x4A);
        op_oef2_tex_clut_cue_multi(g_668, 8, 10, 2);
        s->timer = 0;
        s->phase = 60;
        break;

    case 60: {
        EgoVec *pa;
        EgoVec *pb;
        EgoNode *pa48;
        EgoStdMat *p13a0;
        EgoNdPart *p1740;
        EgoSe *p1978;

        if (s->timer < 0) {
            break;
        }
        if (op_oef2_tex_clut_cue_check(2) != 0) {
            break;
        }

        pa = &g_1190[0];
        pb = &g_1190[1];
        pa48 = &g_a48;
        p13a0 = &g_13a0;
        p1740 = &g_1740;

        ego_vec_init(pa, pa48);
        call_3db0(&g_1090, (void *)1, &pa->v);
        pa->v.w = 1.0f;

        ego_vec_init(pb, pa48);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.25f;

        ego_std_mat_init(p13a0, pa48, &g_820, pa, &g_7f0, pb);

        p13a0->order = 1;
        ego_part_init(p1740, &g_a68, p13a0, g_d3bc, &g_d390, 0);

        p1978 = &g_1978;
        ego_se_init(p1978, pa48, p13a0, &g_790, g_668, 1);
        ego_se_start(p1978, 0);

        s->timer = 0;
        s->phase = 50;
        break;
    }

    case 50: {
        float buf[4];
        if (s->total < 280) {
            break;
        }
        func_002EF0D0(buf, 0, 16);
        buf[1] = 30.0f;
        call_3c60(&g_1090, buf, 0.02f);

        s->phase++;
        s->timer = 0;
        break;
    }

    case 51: {
        EgoVec *pa;
        EgoVec *pb;
        EgoStdMat *p14f0;
        EgoNdPart *p1840;

        if (s->total < 330) {
            break;
        }

        pa = &g_11f0[0];
        p14f0 = &g_14f0;
        p1840 = &g_1840;

        ego_vec_init(pa, &g_a48);
        call_4130(&g_1090, &pa->v);
        pa->v.w = 1.0f;
        pa->v.y -= 4.0f;

        pb = &g_11f0[1];
        ego_vec_init(pb, &g_a48);
        pb->v.x = 1.0f;
        pb->v.y = 1.0f;
        pb->v.z = 1.0f;
        pb->v.w = 0.35f;

        ego_std_mat_init(p14f0, &g_a48, &g_820, pa, &g_7f0, pb);

        p14f0->order = 1;
        ego_part_init(p1840, &g_a68, p14f0, g_d3bc, &g_d390, 2);

        ego_se_init(&g_19b0, &g_a48, p14f0, &g_790, g_668, 2);
        ego_se_start(&g_19b0, 0);

        s->phase++;
        s->timer = 0;
        break;
    }

    case 52:
        if (s->timer < 90) {
            break;
        }
        g_a90.f6C = 1.0f;
        g_a90.f68 = 1.0f;
        g_a90.f64 = 1.0f;
        g_a90.f60 = 1.0f;
        g_a90.f38 = 1.0f;
        g_a90.f34 = 1.0f;
        g_a90.f30 = 1.0f;
        call_7268(&g_a90, 0, 0.01f, 1.0f);

        s->phase++;
        break;

    case 53:
        if (s->timer < 120) {
            break;
        }
        ego_chr_set_transparent(&g_1090, 0.0f, 30);

        s->timer = 0;
        s->phase = 10000;
        break;

    case 10000:
        if (s->timer < 30) {
            break;
        }
        ego_chr_detach(&g_1090);
        ego_chr_restore(&g_1090);
        ego_task_unlink(arg->node);
        break;
    }

    s->total++;
    s->timer++;
}
