#include "vu0.h"
#include "ffx/model_work.h"
#include "p8_motion.h"
#include "p8_types.h"
#include "shape_particle.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct Ovl09293Sub {
    u8 pad00[0x14];
    s16 h14;
    s16 h16;
} Ovl09293Sub;

typedef struct Ovl09293Node {
    u_long128 q00;
    u8 pad10[0x10];
    float f20;
    float f24;
    int w28;
    int w2C;
    int w30;
    u8 pad34[0xC];
} Ovl09293Node;

extern u_long128 g_dissolve_sphere_centers[];
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_caster_motion_seq;
extern Ovl09293Node g_dissolve_spheres[];
extern u8 *g_caster_mdc;
extern u8 g_particle_mgr[];
extern int g_ppp_packet_buf;

struct Chr;

void mesh_draw_influence_spheres(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5, int a6);
void *effect_target_get_handle(int a0);
void effect_target_get_bone_pos(int a0, int a1, float *a2, float *a3);
void effect_target_get_root_mtx(int a0, void *a1);
void effect_target_get_bone_mtx_unscaled(int a0, int a1, void *a2);
void effect_target_set_visible(int a0, int a1);
void effect_target_set_draw_en_effect(int a0, int a1);
void effect_target_get_root_light_mtx(int a0, void *a1);
void effect_get_light_color_mtx(void *a0);
void effect_target_set_texture_base(int a0, int a1, int a2);
extern int effect_motion_seq_update(P8Motion *);
void effect_task_free(void);
int particle_mgr_update(void *a0, int a1);
float bezier_eval_quad(float a0, float a1, float a2, float a3);
void shape_player_init(ShapeParticle *a0, void *a1);
ShapeParticle *simple_particle_pool_alloc(void);

int death_aura_draw_update(void);
int death_aura_nodes_step(void);
void death_aura_start_fade_out_cb(void);

void death_effect_update_task(P8Task *a0)
{
    int s0;
    int s1;
    int v1;

    s0 = effect_motion_seq_update(&g_caster_motion_seq);
    s1 = death_aura_draw_update();
    v1 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    if (v1 == 1 && s0 == 1 && s1 == 1) {
        effect_target_set_draw_en_effect(-1, 0);
        effect_target_set_texture_base(-1, -1, -1);
        effect_target_set_visible(-1, 0);
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void death_blade_spark_emitter_task(Ovl09293Sub *a0)
{
    float pos[4];
    ShapeParticle *p;
    int i;

    if (a0->h14 != 0) {
        a0->h14--;
        return;
    }
    {
        int v = (u16)a0->h16 - 1;
        int t = v << 16;
        /* DEBT(ORDER): Keep v separate from t so sh fills the branch delay slot. */
        __asm__("");
        a0->h16 = v;
        if (t == 0) {
            effect_task_free();
            return;
        }
    }
    p = simple_particle_pool_alloc();
    if (p != 0) {
        shape_player_init(p, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        pos[0] = 1200.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        effect_target_get_bone_pos(-1, 0x45, pos, p->position);
        p->velocity[0] = p->velocity[1] = p->velocity[2] = 0.0f;
        p->angle = op_random(3.1415927f);
        p->scale = 0.5f;
        p->life = 0x20;
        p->colorDuration = 0;
        p->endColor.rgba[3] = 0x40;

        i = 0;
        {
            int c20 = 0x20;
            int c40 = 0x40;
            do {
                p = simple_particle_pool_alloc();
                if (p == 0) {
                    break;
                }
                i++;
                shape_player_init(p, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
                pos[0] = 1200.0f;
                pos[1] = op_random(500.0f);
                pos[2] = op_random(500.0f);
                pos[3] = 1.0f;
                effect_target_get_bone_pos(-1, 0x45, pos, p->position);
                p->velocity[0] = op_random(0.3f);
                p->velocity[1] = op_random(0.3f);
                p->velocity[2] = op_random(0.3f);
                p->angle = op_random(3.1415927f);
                p->scale = 0.1f;
                p->life = c20;
                p->colorDuration = 0;
                p->endColor.rgba[3] = c40;
            } while (i < 3);
        }
    }
}

void death_sync_par_to_bone45_cb(u8 *a0)
{
    float pos[4];

    pos[0] = 600.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    effect_target_get_bone_pos(-1, 0x45, pos, (float *)(a0 + 0xD0));
    effect_target_get_bone_mtx_unscaled(-1, 0x45, a0 + 0x80);
    a0[0x126] = 2;
}

void death_aura_activate_cb(u8 *a0)
{
    g_dissolve_started = 1;
    *(void (**)(void))(a0 + 0x100) = death_aura_start_fade_out_cb;
    *(int *)(a0 + 0x11C) = 0x50;
}

void death_aura_start_fade_out_cb(void)
{
    g_dissolve_final_growth = 1;
}

void death_aura_nodes_init(void)
{
    int i;
    Ovl09293Node *d = g_dissolve_spheres;
    u_long128 *s = g_dissolve_sphere_centers;

    for (i = 0; i < 6; i++) {
        MMI_COPY_VEC_A3(&d->q00, s);
        d->w28 = 1;
        s++;
        d->f20 = 0.0f;
        d->w30 = 0;
        d++;
    }
}

void death_target_apply_tex_and_mdc(void)
{
    void *s0 = effect_target_get_handle(-1);

    effect_target_set_texture_base(-1, 0x3C00, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, s0, 1, 0);
}

int death_aura_draw_update(void)
{
    float m0[16];
    float m1[16];
    float m2[16];
    int ret;

    ret = death_aura_nodes_step();
    effect_target_get_root_mtx(-1, m0);
    effect_target_get_root_light_mtx(-1, m1);
    effect_get_light_color_mtx(m2);
    mesh_draw_influence_spheres(effect_target_get_handle(-1), g_caster_mdc, m0, m1, m2, g_dissolve_spheres, 6);
    return ret;
}

int death_aura_nodes_step(void)
{
    Ovl09293Node *p;
    int i;
    int ret;

    if (g_dissolve_started == 0) {
        return 0;
    }
    ret = 1;
    p = g_dissolve_spheres;
    for (i = 0; i < 6; i++, p++) {
        if (p->w30 == 0) {
            if (--p->w28 == 0) {
                p->f24 = op_random_p(20.0f) + 20.0f;
                p->w28 = p->w2C = rand() % 21 + 20;
                if (g_dissolve_final_growth == 1) {
                    p->w30 = 1;
                }
            }
            p->f20 = bezier_eval_quad(0.0f, p->f24, 0.0f, (float)p->w28 / (float)p->w2C);
            ret = 0;
        } else {
            p->f20 += 0.75f;
            if (p->f20 > 100.0f) {
                p->f20 = 100.0f;
            } else {
                ret = 0;
            }
        }
    }
    return ret;
}
