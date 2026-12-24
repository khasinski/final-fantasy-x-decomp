/* Effect 09369 (Death 602C): init of the scene in which the dying caster disappears. It dims the map, and after 64
 * frames the burst task starts: one particle at the caster, then six bursts at different places around it. After 180
 * more frames a last particle starts, a white flash fills the screen and the caster is made invisible. The two tasks
 * are in the other two files. */
#include "p8_effects.h"
#include "p8_particle_setup.h"

extern unsigned char g_ovl_buf[];
extern unsigned char g_particle_prop_ops[];
extern P8Targets g_ovl_cfg;
extern int g_effect_id;
extern P8Fade g_screen_fades[];
extern P8PppMgr g_ovl_mgr;
extern unsigned char *g_particle_heap_buf;
extern unsigned char *g_ppp_packet_buf;
extern unsigned char g_ovl_res[];

extern void boss_flash_death_burst_task(P8Task *);
extern void effect_targets_init_field(int);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void effect_screen_fade_gray_start(P8Fade *, float, float, int, int);

int boss_flash_death_scene_init(void) {
    unsigned char *p;
    P8PppMgr *mgr;
    P8Fade *f;
    P8Task *t;

    p = g_ovl_buf;
    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x80000;
    g_ovl_cfg.chr = 20;
    g_ovl_cfg.count = 0;
    effect_targets_init_field(g_effect_id);

    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x80000);

    f = g_screen_fades;
    effect_screen_fade_gray_start(f, 1.0f, 0.5f, 64, 0);
    f->backgroundStart[3] = 128;
    f->backgroundStart[2] = 128;
    f->backgroundStart[1] = 128;
    f->backgroundStart[0] = 128;
    f->backgroundEnd[0] = 144;
    f->backgroundEnd[3] = 128;
    f->backgroundEnd[2] = 128;
    f->backgroundEnd[1] = 128;
    f->changeBackground = 1;

    f++;
    effect_screen_fade_gray_start(f, 0.5f, 1.0f, 64, 300);
    f->backgroundStart[0] = 144;
    f->backgroundStart[3] = 128;
    f->backgroundStart[2] = 128;
    f->backgroundStart[1] = 128;
    f->backgroundEnd[3] = 128;
    f->backgroundEnd[2] = 128;
    f->backgroundEnd[1] = 128;
    f->backgroundEnd[0] = 128;
    f->changeBackground = 1;

    effect_set_map_color_mod(1);
    t = effect_task_alloc(boss_flash_death_burst_task);
    t->arg.value = 64;
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
