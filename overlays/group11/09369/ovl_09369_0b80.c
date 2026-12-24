#include "p8_particle_setup.h"
typedef struct {
    unsigned char pad0[0x20];
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
    unsigned char a0;
    unsigned char r1;
    unsigned char g1;
    unsigned char b1;
    unsigned char a1;
    unsigned char pad28[0x0C];
    int w34;
    unsigned char pad38[0x08];
} Ovl09369Fade;

typedef struct {
    unsigned char pad0[0x14];
    int w14;
    unsigned char b18;
} Ovl09369Task;

extern unsigned char g_ovl_buf[];
extern unsigned char g_particle_prop_ops[];
extern int g_ovl_cfg[];
extern int g_effect_id;
extern Ovl09369Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern unsigned char *g_particle_heap_buf;
extern unsigned char *g_ppp_packet_buf;
extern unsigned char g_ovl_res[];

extern void boss_flash_death_burst_task(void);
extern void effect_targets_init_field(int);
extern void effect_set_map_color_mod(int);
extern Ovl09369Task *effect_task_alloc(void (*)(void));
extern void effect_task_enqueue(Ovl09369Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_screen_fade_gray_start(Ovl09369Fade *, float, float, int, int);

int boss_flash_death_scene_init(void) {
    unsigned char *p;
    P8PppMgr *mgr;
    Ovl09369Fade *f;
    Ovl09369Task *t;

    p = g_ovl_buf;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x80000;
    g_ovl_cfg[0] = 20;
    g_ovl_cfg[1] = 0;
    effect_targets_init_field(g_effect_id);

    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x80000);

    f = g_screen_fades;
    effect_screen_fade_gray_start(f, 1.0f, 0.5f, 64, 0);
    f->a0 = 128;
    f->b0 = 128;
    f->g0 = 128;
    f->r0 = 128;
    f->r1 = 144;
    f->a1 = 128;
    f->b1 = 128;
    f->g1 = 128;
    f->w34 = 1;

    f++;
    effect_screen_fade_gray_start(f, 0.5f, 1.0f, 64, 300);
    f->r0 = 144;
    f->a0 = 128;
    f->b0 = 128;
    f->g0 = 128;
    f->a1 = 128;
    f->b1 = 128;
    f->g1 = 128;
    f->r1 = 128;
    f->w34 = 1;

    effect_set_map_color_mod(1);
    t = effect_task_alloc(boss_flash_death_burst_task);
    t->w14 = 64;
    t->b18 = 2;
    effect_task_enqueue(t);
    return 0;
}
