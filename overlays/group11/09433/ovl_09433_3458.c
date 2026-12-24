#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x18];
    u32 phase;          /* 0x18 */
    u8 pad1C[0x0C];
    int timer;          /* 0x28 */
} State3458;

typedef struct {
    void *node;         /* 0x00 */
    State3458 *state;   /* 0x04 */
} Arg3458;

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
} Obj2CF0;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj2A40;

typedef struct {
    u8 pad00[0x54];
    void *p54;
    void *p58;
    u8 pad5C[0x08];
    u32 w64;
} Obj930;

typedef struct {
    void *a0;
    void *a1;
} Call2_09433_3458;

typedef struct {
    void *a0;
    void *a1;
    u32 a2;
    u8 a3;
} Call4B_09433_3458;

typedef struct {
    void *a0;
    void *a1;
    float a2;
    float a3;
} Call4F_09433_3458;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
} Call6_09433_3458;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    u16 a3;
    u16 a4;
    void *a5;
} Call4110;

typedef struct {
    void *a0;
    u32 out;
} Call5A80;

extern void *g_effect_oef2;
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern Obj930 g_anchored_billboards;
extern u8 g_spherimorph_ego_chr[];
extern Obj2A40 g_spawn_part_pos_scale[2];
extern u8 g_spawn_part_mat[];
extern u8 g_spawn_part[];
extern Obj2CF0 g_bg_light;
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoBgVal_init(void *);
extern void EgoChr_init(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoVec_init(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoAncBld_init_source(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoListItm_unlink(void *);

static inline void call_8d60(void *a0, void *a1)
{
    Call2_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    EgoBgVal_init(&c);
}

static inline void call_5fc0(void *a0, void *a1, u32 a2, u8 a3)
{
    Call4B_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    c.a2 = a2;
    c.a3 = a3;
    EgoChr_init(&c);
}

static inline void call_8e90(void *a0, void *a1, float a2)
{
    Call4F_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    c.a2 = a2;
    EgoBgVal_start_fade(&c);
}

static inline void call_5b60(void *a0, void *a1)
{
    Call2_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    EgoChr_play_motion_thunk(&c);
}

static inline void call_9a18(void *a0, void *a1)
{
    Call2_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    EgoVec_init(&c);
}

static inline void call_5e38(void *a0, void *a1)
{
    Call2_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    EgoChr_get_ground_pos_thunk(&c);
}

static inline void call_aba0(void *a0, void *a1, void *a3, Obj2A40 *pb, float f2C)
{
    Call6_09433_3458 c;
    register Call6_09433_3458 *p __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register void *r2 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    void *r4;
    float half = f2C;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    r2 = g_root_mat;
    c.a0 = a0;
    p = &c;
    pb->f28 = 1.0f;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    pb->f2C = half;
    __asm__("" :  : "r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    r4 = g_root_rot;
    p->a1 = a1;
    p->a2 = r2;
    {
        Call6_09433_3458 *a0r = p;
        __asm__ __volatile__("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        c.a3 = a3;
        p->a4 = r4;
        c.a5 = pb;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        pb->f24 = 1.0f;
        pb->f20 = 1.0f;
        EgoStdMat_init(a0r);
    }
}

static inline void call_c538(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    Call6_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    c.a2 = a2;
    c.a3 = a3;
    c.a4 = a4;
    c.a5 = a5;
    EgoNdPart_init(&c);
}

static inline void call_4110(void *a0, void *a5, void *a2, u16 a3, u16 a4, void *a1)
{
    Call4110 c;
    void *r5 = a5;
    void *r1 = a1;
    c.a0 = a0;
    c.a1 = r1;
    c.a2 = a2;
    c.a3 = a3;
    c.a4 = a4;
    c.a5 = r5;
    EgoAncBld_init_source(&c);
}

static inline void call_8f70(void *a0, void *a1, float a2, float a3)
{
    Call4F_09433_3458 c;
    c.a0 = a0;
    c.a1 = a1;
    c.a2 = a2;
    c.a3 = a3;
    EgoBgVal_start_fade_with_threshold(&c);
}

static inline u32 call_5a80(void *a0)
{
    Call5A80 c;
    c.a0 = a0;
    EgoChr_check_motion_thunk(&c);
    return c.out;
}

static inline void call_6060(void *a0)
{
    void *p = a0;
    EgoChr_restore_thunk(&p);
}

static inline void call_d590(void *a0)
{
    void *p = a0;
    EgoListItm_unlink(&p);
}

void spherimorph_spawn_scene_task(Arg3458 *arg)
{
    State3458 *s = arg->state;

top:
    switch (s->phase) {
    case 0: {
        void *a29a0 = g_spherimorph_ego_chr;
        call_8d60(&g_bg_light, g_effect_root);
        call_5fc0(a29a0, g_scene_root, 20, 1);
        s->phase = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10: {
        void *a29a0 = g_spherimorph_ego_chr;
        g_bg_light.f6C = 0.5f;
        g_bg_light.f68 = 0.5f;
        g_bg_light.f64 = 0.5f;
        g_bg_light.f60 = 0.5f;
        g_bg_light.f38 = 0.5f;
        g_bg_light.f34 = 0.5f;
        g_bg_light.f30 = 0.5f;
        call_8e90(&g_bg_light, 0, 0.01f);
        call_5b60(a29a0, (void *)0x10791000);
        s->phase++;
        s->timer = 0;
        break;
    }

    case 11: {
        Obj2A40 *pa;
        Obj2A40 *pb;
        void *p2aa0;
        void *p2bf0;
        if (s->timer < 30) {
            break;
        }
        pa = &g_spawn_part_pos_scale[0];
        pb = &g_spawn_part_pos_scale[1];
        p2aa0 = g_spawn_part_mat;
        p2bf0 = g_spawn_part;
        call_9a18(pa, g_scene_root);
        call_5e38(g_spherimorph_ego_chr, &pa->f20);
        pa->f24 -= 5.0f;
        pa->f2C = 1.0f;

        call_9a18(pb, g_scene_root);
        call_aba0(p2aa0, g_scene_root, pa, pb, 0.5f);
        call_c538(p2bf0, g_effect_root, p2aa0, g_particle_cfg, g_particle_heap_mgr, 0);
        s->phase = 20;
        s->timer = 0;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 20:
        if (s->timer < 150) {
            break;
        }
        call_4110(&g_anchored_billboards, g_spherimorph_ego_chr, 0, 0, 0, g_effect_root);
        g_anchored_billboards.p54 = op_oef2_a_get(g_effect_oef2, 9, 0);
        g_anchored_billboards.p58 = op_oef2_a_get(g_effect_oef2, 9, 0);
        s->phase++;
        s->timer = 0;
        break;

    case 21:
        if (s->timer < 90) {
            break;
        }
        g_bg_light.f6C = 1.0f;
        g_bg_light.f68 = 1.0f;
        g_bg_light.f64 = 1.0f;
        g_bg_light.f60 = 1.0f;
        g_bg_light.f38 = 1.0f;
        g_bg_light.f34 = 1.0f;
        g_bg_light.f30 = 1.0f;
        call_8f70(&g_bg_light, 0, 0.01f, 1.0f);
        g_anchored_billboards.w64 = 1;
        s->phase++;
        break;

    case 22:
        if (call_5a80(g_spherimorph_ego_chr) != 0) {
            s->phase = 10000;
        }
        break;

    case 10000:
        call_6060(g_spherimorph_ego_chr);
        call_d590(arg->node);
        break;
    }

    s->timer++;
}
