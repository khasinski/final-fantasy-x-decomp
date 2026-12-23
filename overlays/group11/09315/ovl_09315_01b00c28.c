#include "haze_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef float Vec4[4] __attribute__((aligned(16)));

extern void karma_trail_update_task(P8Task *);
extern P8PObj g_hit_particle;
extern void effect_apply_damage_all(P8PObj *);
extern u8 g_hit_sound_cmds[];

void seeded_trail_init(SeededTrail *, ShapeAnimation *);
void effect_target_get_pos(s32, Vec4, s32);
float effect_target_get_ground_y(s32);
void vec3_dir_to_pitch_yaw(Vec4, Vec4, Vec4);
void sceVu0InterVectorXYZ(Vec4, Vec4, Vec4, float);
void effect_sound_seq_init(void *, void *, void *);

void karma_spawn_trails_task(P8Task *arg0) {
    float mat[16];
    Vec4 sp40;
    Vec4 sp50;
    HazeScene *w = g_scene_work;
    HazeParticle *e;
    ShapeAnimation *tex;
    float ang;
    float lim;

    w->spawnDelay--;
    if (w->spawnDelay > 0) {
        return;
    }

    w->pending--;
    tex = op_oef2_a_get(&g_effect_oef2_data, 9, 1);
    e = &w->particles[w->pending];
    {
        SeededTrail *sub = &e->trail;
        seeded_trail_init(sub, tex);
        sub->steps = 16;
        sub->spacing = 1.5f;
        sub->endScale = 0.7f;
    }
    karma_trail_anchor_bone24_cb(e);

    effect_target_get_pos(0, e->control[3].f, 1);
    e->control[3].f[1] += op_random(5.0f);

    sp50[0] = 0.0f;
    sp50[1] = 0.0f;
    sp50[2] = op_random_p(2.0f) + 1.0f;
    sp50[3] = 1.0f;
    sceVu0UnitMatrix(mat);

    ang = w->yaw + op_random(1.41371667f);
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    sceVu0RotMatrixY(mat, mat, ang);
    sceVu0ApplyMatrix(sp50, mat, sp50);

    e->control[3].f[0] += sp50[0];
    e->control[3].f[2] += sp50[2];

    lim = effect_target_get_ground_y(0) + 5.0f;
    vec3_dir_to_pitch_yaw(sp40, e->control[0].f, e->control[3].f);

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, op_random(1.5707964f));
    sceVu0RotMatrixY(mat, mat, sp40[1]);

    sp50[0] = 0.0f;
    sp50[1] = op_random(40.0f);
    sp50[2] = 0.0f;
    sp50[3] = 1.0f;
    sceVu0ApplyMatrix(sp50, mat, sp50);

    sceVu0InterVectorXYZ(e->control[1].f, e->control[0].f, e->control[3].f, 0.33f);
    VU0_ADD_XYZ_INPLACE(e->control[1].f, sp50);
    e->control[1].f[3] = 1.0f;
    if (e->control[1].f[1] > lim) {
        e->control[1].f[1] = lim;
    }

    sceVu0InterVectorXYZ(e->control[2].f, e->control[0].f, e->control[3].f, 0.66f);
    sp50[0] = -sp50[0];
    sp50[1] = -sp50[1];
    sp50[2] = -sp50[2];
    VU0_ADD_XYZ_INPLACE(e->control[2].f, sp50);
    e->control[2].f[3] = 1.0f;
    if (e->control[2].f[1] > lim) {
        e->control[2].f[1] = lim;
    }

    e->remaining = 30;
    e->unk3C4 = 0;
    {
        P8Task *t = effect_task_alloc(karma_trail_update_task);
        t->arg.value = w->pending;
        effect_task_enqueue(t);
    }

    w->spawnDelay = (rand() % 6) + 1;
    if (w->pending <= 0) {
        P8PObj *s0 = &g_hit_particle;
        u8 *b1f00;
        float *v;
        particle_mgr_start(&g_particle_mgr, s0, 1, 0x23, 0, effect_apply_damage_all, 0.18f);
        b1f00 = w->attachment;
        v = w->fades[1].start;
        {
            s32 z = 0;
            /* DEBT(ORDER): Materialize the fade address before the position lookup. */
            effect_target_get_pos(z, s0->trans.f, 0);
        }
        s0->trans.f[1] -= 3.0f;
        s0->rot.v.y = w->yaw;
        effect_sound_seq_init(b1f00, &g_effect_oef2_data, g_hit_sound_cmds);
        {
            float f05 = 0.5f;
            float f10;
            f10 = 1.0f;
            /* DEBT(ORDER): Load the fade endpoint before attaching the script. */
            s0->attachment = b1f00;
            effect_screen_fade_gray_start(&w->fades[1], 16, 60, f05, f10);
        }
        w->finished = 1;
        w->fades[1].start[0] = 0.7f;
        v[2] = 0.7f;
        effect_task_free(arg0);
    }
}
