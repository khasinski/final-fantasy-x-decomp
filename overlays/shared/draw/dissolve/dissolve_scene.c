#include "vu0.h"
#include "ffx/model_work.h"
#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/particle/shape_particle.h"

#include "shared/battle/resident_api.h"
#include "dissolve_scene_globals.h"
#include "shared/battle/effect_api.h"

typedef struct DissolveSphere {
    u_long128 pos;
    u8 pad10[0x10];
    float radius;
    float maxRadius;
    int timer;
    int duration;
    int phase;
    u8 pad34[0xC];
} DissolveSphere;

extern u_long128 g_dissolve_sphere_centers[];
extern P8Motion g_caster_motion_seq;
extern DissolveSphere g_dissolve_spheres[];
extern u8 *g_caster_mdc;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;

struct Chr;

int death_aura_draw_update(void);
int death_aura_nodes_step(void);
void death_aura_start_fade_out_cb(P8PObj *particle);

void death_effect_update_task(P8Task *task)
{
    int motionDone;
    int auraDone;
    int particlesDone;

    motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    auraDone = death_aura_draw_update();
    particlesDone = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);
    if (particlesDone == 1 && motionDone == 1 && auraDone == 1) {
        effect_target_set_draw_en_effect(-1, 0);
        effect_target_set_texture_base(-1, -1, -1);
        effect_target_set_visible(-1, 0);
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void death_blade_spark_emitter_task(P8Task *task)
{
    float pos[4];
    ShapeParticle *p;
    int i;

    if (task->arg.half[0] != 0) {
        task->arg.half[0]--;
        return;
    }
    if (--task->arg.half[1] == 0) {
        effect_task_free(task);
        return;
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

void death_sync_par_to_bone45_cb(P8PObj *particle)
{
    float pos[4];

    pos[0] = 600.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    effect_target_get_bone_pos(-1, 0x45, pos, particle->trans.f);
    effect_target_get_bone_mtx_unscaled(-1, 0x45, particle->basis.mtx);
    particle->mode = 2;
}

void death_aura_activate_cb(P8PObj *particle)
{
    g_dissolve_started = 1;
    particle->on_frame = death_aura_start_fade_out_cb;
    particle->trigger = 0x50;
}

void death_aura_start_fade_out_cb(P8PObj *particle)
{
    (void)particle;
    g_dissolve_final_growth = 1;
}

void death_aura_nodes_init(void)
{
    int i;
    DissolveSphere *d = g_dissolve_spheres;
    u_long128 *s = g_dissolve_sphere_centers;

    for (i = 0; i < 6; i++) {
        MMI_COPY_VEC_A3(&d->pos, s);
        d->timer = 1;
        s++;
        d->radius = 0.0f;
        d->phase = 0;
        d++;
    }
}

void death_target_apply_tex_and_mdc(void)
{
    void *chr = effect_target_get_handle(-1);

    effect_target_set_texture_base(-1, 0x3C00, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, chr, 1, 0);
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
    DissolveSphere *p;
    int i;
    int ret;

    if (g_dissolve_started == 0) {
        return 0;
    }
    ret = 1;
    p = g_dissolve_spheres;
    for (i = 0; i < 6; i++, p++) {
        if (p->phase == 0) {
            if (--p->timer == 0) {
                p->maxRadius = op_random_p(20.0f) + 20.0f;
                p->timer = p->duration = rand() % 21 + 20;
                if (g_dissolve_final_growth == 1) {
                    p->phase = 1;
                }
            }
            p->radius = bezier_eval_quad(0.0f, p->maxRadius, 0.0f, (float)p->timer / (float)p->duration);
            ret = 0;
        } else {
            p->radius += 0.75f;
            if (p->radius > 100.0f) {
                p->radius = 100.0f;
            } else {
                ret = 0;
            }
        }
    }
    return ret;
}
