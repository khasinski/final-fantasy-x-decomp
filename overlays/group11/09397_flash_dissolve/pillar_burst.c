#include "vu0.h"
#include "shared/task/task_vector.h"

#include "shared/battle/resident_api.h"
#include "shell_resources.h"

extern void particle_fade_out_60f_tick(P8PObj *);

void dissolve_death_arm_fade60_cb(P8PObj *particle)
{
    particle->param.countdown = 60;
    particle->on_tick = particle_fade_out_60f_tick;
}

void dissolve_death_pillar_burst_start(void)
{
    DissolveDeathWork *work = g_scene_work;
    float *transY;
    ColorTrack *flash;

    particle_mgr_start(&g_particle_mgr, &work->parts[0], 0, 0.3f, 0, 500, dissolve_death_arm_fade60_cb);
    P8CopyTaskVector(&work->parts[0].trans.q, &work->casterPos.q);
    transY = &work->parts[0].trans.v.y;
    *transY -= 20.0f;
    work->parts[0].rot.v.y = work->casterYaw;
    flash = &work->flashes[0];
    flash->delay = 0;
    flash->start[2] = 0xFF;
    flash->start[1] = 0xFF;
    flash->start[0] = 0xFF;
    flash->start[3] = 0x80;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->blend = 0x48;
    flash->fix = 0;
    effect_color_flash_start(flash, 60);
}

void dissolve_death_quake_start(void)
{
    ParticleShake *shake = &g_scene_work->shake;

    effect_screen_shake_start(shake, 85);
    shake->flags |= 3;
    shake->curve[0][0] = 0.2f;
    shake->curve[0][1] = 0.1f;
    shake->curve[1][0] = 5.0f;
    shake->curve[1][1] = 3.0f;
    shake->curve[1][2] = 0.0f;
    shake->curve[0][2] = 0.0f;
}

int dissolve_death_dissolve_sphere_step(void)
{
    DissolveDeathWork *work = g_scene_work;
    DissolveSphere *sphere = work->spheres;
    int finished = 1;
    int i;

    for (i = 0; i < 1; i++, sphere++) {
        if (sphere->phase == 0) {
            sphere->timer--;
            if (sphere->timer == 0) {
                int r;
                sphere->maxRadius = op_random_p(20.0f) + 20.0f;
                r = (rand() % 21) + 20;
                sphere->phase = 1;
                sphere->duration = r;
                sphere->timer = r;
            }
            sphere->radius = bezier_eval_quad(0.0f, sphere->maxRadius, 0.0f, (float)sphere->timer / (float)sphere->duration);
            finished = 0;
        } else {
            sphere->radius += 0.35f;
            if (sphere->radius > 190.0f) {
                sphere->radius = 190.0f;
            } else {
                finished = 0;
            }
        }
    }
    return finished;
}

void dissolve_death_dissolve_draw_task(P8Task *task)
{
    float root[4][4];
    float lightDir[4][4];
    float lightColor[4][4];
    DissolveDeathWork *work = g_scene_work;
    int finished;
    struct Chr *chr;

    finished = dissolve_death_dissolve_sphere_step();
    effect_target_get_root_mtx(-1, root);
    effect_target_get_root_light_mtx(-1, lightDir);
    effect_get_light_color_mtx(lightColor);
    chr = effect_target_get_handle(-1);
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    mesh_draw_influence_spheres(chr, g_caster_mdc, root, lightDir, lightColor, work->spheres, 1);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    if (finished == 1) {
        effect_task_free(task);
        work->dissolveTask = 0;
    }
}

void dissolve_death_dissolve_start(void)
{
    float v[4];
    DissolveDeathWork *s0;
    DissolveSphere *p;
    const u_long128 *vp;
    int one;
    int i;

    vp = (const u_long128 *)v;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = -90000.0f;
    one = 1;
    s0 = g_scene_work;
    p = s0->spheres;
    i = 0;
    v[3] = 1.0f;
    do {
        MMI_COPY_VEC_A3(&p->pos.q, vp);
        p->timer = one;
        p->radius = 0.0f;
        p->phase = 0;
        p++;
        i--;
    } while (i >= 0);
    s0->dissolveTask = effect_task_alloc(dissolve_death_dissolve_draw_task);
    effect_task_enqueue(s0->dissolveTask);
}

void dissolve_death_restore_lights_start(void)
{
    DissolveDeathWork *work = g_scene_work;
    LightMgr *lights = &work->lightMgr;

    effect_light_mgr_set_dir(lights, 0, lights->orig_angles[0], 30);
    effect_light_mgr_set_dir(lights, 1, lights->orig_angles[1], 30);
    effect_light_mgr_set_dir(lights, 2, lights->orig_angles[2], 30);
    effect_light_mgr_set_color(lights, 0, lights->orig_col[0], 30);
    effect_light_mgr_set_color(lights, 1, lights->orig_col[1], 30);
    effect_light_mgr_set_color(lights, 2, lights->orig_col[2], 30);
    effect_light_mgr_set_color(lights, 3, lights->orig_col[3], 30);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 30, 0);
    work->fades[1].start[0] = 0.65f;
}

void dissolve_death_stop_dissolve(void)
{
    DissolveDeathWork *work = g_scene_work;

    particle_mgr_free(&g_particle_mgr, &work->parts[0]);
    if (work->dissolveTask != 0) {
        effect_task_free(work->dissolveTask);
        work->dissolveTask = 0;
    }
}
