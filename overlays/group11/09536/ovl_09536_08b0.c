#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"
#include "ovl_resident.h"

typedef struct {
    int pad0[121];
    int count;
} Ovl09536Ctx;

typedef struct {
    float r0;
    float g0;
    float b0;
    float r1;
    float g1;
    float b1;
    int t0;
    int d0;
    int t1;
    int d1;
    int id;
    int d2;
    unsigned short flags;
} Ovl09536ColorFade;

typedef struct {
    unsigned char pad0[0x04];
    float f04;
    unsigned char pad08[0x0C];
    float f14;
    unsigned char pad18[0x28];
} Ovl09536Fade;

typedef struct {
    unsigned char pad0[0x18];
    unsigned char b18;
} Ovl09536Task;

extern unsigned char g_ovl_buf[];
extern unsigned char *g_ovl_ptr_5c00;
extern unsigned char *g_ovl_ptr_5c04;
extern unsigned char g_ovl_dat_0040[];
extern unsigned char g_ovl_dat_0450[];
extern P8MotCmd g_ovl_cam_cfg[];
extern Ovl09536Ctx g_ovl_ctx;
extern unsigned char particle_apply_damage[];
extern P8Motion g_ovl_dat_4808;
extern Ovl09536Fade g_ovl_fades[];
extern Ovl09536ColorFade *g_ovl_cfade_p;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_objs[];
extern unsigned char g_ovl_dat_c870[];

extern int bio_fury_main_task(void);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, P8Vec *, int);
extern int effect_target_is_flying(int);
extern int effect_targets_pick_weighted_hits(signed char *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern Ovl09536Task *effect_task_alloc(int (*)(void));
extern void effect_task_enqueue(Ovl09536Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern void particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, void *, float);
extern void effect_screen_fade_gray_start(Ovl09536Fade *, float, float, int, int);
extern void effect_target_shade_pulse_start(Ovl09536ColorFade *);

int bio_fury_scene_init(void) {
    signed char targets[16];
    int i;
    int delay;
    int end_delay;
    unsigned char *p;
    P8PppMgr *mgr;
    P8PObj *obj;
    Ovl09536ColorFade *cf;
    Ovl09536Fade *f;
    Ovl09536Task *t;
    float base_f;

    p = g_ovl_buf;
    mgr = &g_ovl_mgr;
    g_ovl_ptr_5c04 = p + 0x40000;
    g_ovl_ptr_5c00 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_dat_c870, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5c00, 0x40000);
    effect_targets_pick_weighted_hits(targets);

    obj = g_ovl_objs;
    cf = (Ovl09536ColorFade *)(p + 0x140400);
    delay = 0;
    base_f = effect_target_get_yaw(-1);

    for (i = 0; i < g_ovl_ctx.count; i++) {
        int id = targets[i];
        float scale = (op_random_p(0.2f) + 1.0f) * 0.12f;
        void *slot;

        if (effect_target_is_flying(id) == 0) {
            particle_mgr_start(mgr, obj, 0, delay, 30, particle_apply_damage, scale);
            effect_target_get_pos(id, &obj->trans, 7);
            obj->trans.v.y -= 0.5f;
        } else {
            particle_mgr_start(mgr, obj, 1, delay, 30, particle_apply_damage, scale);
            effect_target_get_pos(id, &obj->trans, 5);
        }

        obj->rot.v.y = base_f;
        obj->param.chr = effect_target_get_chr_id(id);
        slot = p + ((i << 6) + 0x140000);
        effect_sound_seq_init(slot, g_ovl_dat_c870, g_ovl_dat_0450);
        obj->attachment = slot;

        cf->r0 = 0.5f;
        cf->g0 = 1.3f;
        cf->b0 = 0.5f;
        cf->t0 = 32;
        cf->d0 = delay + 12;
        cf->t1 = 16;
        cf->d1 = 58;
        cf->id = id;
        effect_target_shade_pulse_start(cf);
        g_ovl_cfade_p = cf;

        obj++;
        delay += 60;
        cf++;
    }

    end_delay = delay - 60;
    g_ovl_cam_cfg[0].arg = end_delay;
    effect_motion_seq_init(-1, &g_ovl_dat_4808, (end_delay > 0) ? &g_ovl_cam_cfg[0] : &g_ovl_cam_cfg[1]);

    f = g_ovl_fades;
    effect_screen_fade_gray_start(&f[0], 1.0f, 0.5f, 8, 0);
    f[0].f14 = 0.7f;
    effect_screen_fade_gray_start(&f[1], 0.5f, 1.0f, 16, delay + 20);
    f[1].f04 = 0.7f;

    effect_set_map_color_mod(1);
    t = effect_task_alloc(bio_fury_main_task);
    t->b18 = 2;
    effect_task_enqueue(t);
    return 0;
}
