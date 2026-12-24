#include "vu0.h"
#include "particle_shake.h"
#include "color_track.h"
#include "p8_task_vector.h"
#include "p8_types.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Slot9397_D {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float fD0;
    float fD4;
    float fD8;
    float fDC;
    u8 padE0[0x24];
    void (*p104)(struct Slot9397_D *);
    u8 pad108[0x18];
    int w120;
    u8 pad124[0xD1C];
} Slot9397_D;

typedef struct {
    float f00;
    u8 pad04[0x3C];
} Sub1150_9397_D;

typedef struct {
    u8 pad000[0x1C0];
    u8 sub1C0[0x10];
    u8 sub1D0[0x10];
    u8 sub1E0[0x40];
    u8 sub220[0x10];
    u8 sub230[0x10];
    u8 sub240[0x10];
    u8 sub250[0x20];
} Sub1190_9397_D;

typedef struct {
    u_long128 q00;
    u8 pad10[0x10];
    float f20;
    float f24;
    int w28;
    int w2C;
    int w30;
    u8 pad34[0xC];
} Sub1400_9397_D;

typedef struct {
    Slot9397_D slot0;
    int wE40;
    float fE44;
    int wE48;
    int wE4C;
    u_long128 qE50;
    ColorTrack subE60[4];
    ParticleShake sub10E0;
    u8 pad1110[0x40];
    Sub1150_9397_D sub1150;
    Sub1190_9397_D sub1190;
    Sub1400_9397_D sub1400[1];
    void *p1440;
} Obj9397_D;

extern Obj9397_D *g_scene_work;
extern void particle_fade_out_60f_tick(Slot9397_D *);

extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_screen_shake_start(ParticleShake *, int);
extern float bezier_eval_quad(float, float, float, float);
extern void effect_target_get_root_mtx(int, void *);
extern void effect_target_get_root_light_mtx(int, void *);
extern void effect_get_light_color_mtx(void *);
extern struct Chr *effect_target_get_handle(int);
extern void mesh_draw_influence_spheres(struct Chr *, void *, void *, void *, void *, void *, int);
extern void effect_task_free(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_light_mgr_set_dir(void *, int, void *, int);
extern void effect_light_mgr_set_color(void *, int, void *, int);
extern void particle_mgr_free(void *, void *);

void dissolve_death_arm_fade60_cb(Slot9397_D *a0)
{
    a0->w120 = 60;
    a0->p104 = particle_fade_out_60f_tick;
}

void dissolve_death_pillar_burst_start(void)
{
    Obj9397_D *s0 = g_scene_work;
    ColorTrack *v0;

    particle_mgr_start(g_particle_mgr, &s0->slot0, 0, 0.3f, 0, 500, dissolve_death_arm_fade60_cb);
    P8CopyTaskVector(&s0->slot0.fD0, &s0->qE50);
    s0->slot0.fD4 -= 20.0f;
    s0->slot0.fC4 = s0->fE44;
    v0 = &s0->subE60[0];
    v0->delay = 0;
    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->start[3] = 0x80;
    v0->end[3] = 0;
    v0->end[2] = 0;
    v0->end[1] = 0;
    v0->end[0] = 0;
    v0->blend = 0x48;
    v0->fix = 0;
    effect_color_flash_start(v0, 60);
}

void dissolve_death_quake_start(void)
{
    ParticleShake *s0 = &g_scene_work->sub10E0;

    effect_screen_shake_start(s0, 85);
    s0->flags |= 3;
    s0->curve[0][0] = 0.2f;
    s0->curve[0][1] = 0.1f;
    s0->curve[1][0] = 5.0f;
    s0->curve[1][1] = 3.0f;
    s0->curve[1][2] = 0.0f;
    s0->curve[0][2] = 0.0f;
}

int dissolve_death_dissolve_sphere_step(void)
{
    Obj9397_D *v1 = g_scene_work;
    Sub1400_9397_D *s0 = v1->sub1400;
    int a0 = 1;
    int i;

    for (i = 0; i < 1; i++, s0++) {
        if (s0->w30 == 0) {
            s0->w28--;
            if (s0->w28 == 0) {
                int r;
                s0->f24 = op_random_p(20.0f) + 20.0f;
                r = (rand() % 21) + 20;
                s0->w30 = 1;
                s0->w2C = r;
                s0->w28 = r;
            }
            s0->f20 = bezier_eval_quad(0.0f, s0->f24, 0.0f, (float)s0->w28 / (float)s0->w2C);
            a0 = 0;
        } else {
            s0->f20 += 0.35f;
            if (s0->f20 > 190.0f) {
                s0->f20 = 190.0f;
            } else {
                a0 = 0;
            }
        }
    }
    return a0;
}

void dissolve_death_dissolve_draw_task(P8Task *a0)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    Obj9397_D *s4 = g_scene_work;
    int s3;
    struct Chr *s0;

    s3 = dissolve_death_dissolve_sphere_step();
    effect_target_get_root_mtx(-1, m0);
    effect_target_get_root_light_mtx(-1, m1);
    effect_get_light_color_mtx(m2);
    s0 = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    mesh_draw_influence_spheres(s0, g_caster_mdc, m0, m1, m2, s4->sub1400, 1);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
    if (s3 == 1) {
        effect_task_free(a0);
        s4->p1440 = 0;
    }
}

void dissolve_death_dissolve_start(void)
{
    float v[4];
    Obj9397_D *s0;
    Sub1400_9397_D *p;
    const u_long128 *vp;
    int one;
    int i;

    vp = (const u_long128 *)v;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -90000.0f;
    one = 1;
    s0 = g_scene_work;
    p = s0->sub1400;
    i = 0;
    v[3] = 1.0f;
    do {
        MMI_COPY_VEC_A3(&p->q00, vp);
        p->w28 = one;
        p->f20 = 0.0f;
        p->w30 = 0;
        p++;
        i--;
    } while (i >= 0);
    s0->p1440 = effect_task_alloc(dissolve_death_dissolve_draw_task);
    effect_task_enqueue(s0->p1440);
}

void dissolve_death_restore_lights_start(void)
{
    Obj9397_D *s1 = g_scene_work;
    Sub1190_9397_D *s0 = &s1->sub1190;

    effect_light_mgr_set_dir(s0, 0, s0->sub1C0, 30);
    effect_light_mgr_set_dir(s0, 1, s0->sub1D0, 30);
    effect_light_mgr_set_dir(s0, 2, s0->sub1E0, 30);
    effect_light_mgr_set_color(s0, 0, s0->sub220, 30);
    effect_light_mgr_set_color(s0, 1, s0->sub230, 30);
    effect_light_mgr_set_color(s0, 2, s0->sub240, 30);
    effect_light_mgr_set_color(s0, 3, s0->sub250, 30);
    effect_screen_fade_gray_start(&s1->sub1150, 30, 0, 0.5f, 1.0f);
    s1->sub1150.f00 = 0.65f;
}

void dissolve_death_stop_dissolve(void)
{
    Obj9397_D *s0 = g_scene_work;

    particle_mgr_free(g_particle_mgr, &s0->slot0);
    if (s0->p1440 != 0) {
        effect_task_free(s0->p1440);
        s0->p1440 = 0;
    }
}
