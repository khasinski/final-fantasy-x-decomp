#include "flight.h"
#include "ovl_resident.h"
#include "externs.h"
extern void effect_apply_damage_all(P8PObj *);
extern u8 D_01B06030[];
extern u8 D_01B00400[];

extern FlightParticle *simple_particle_pool_alloc(void);

void water_spurt_trail_cb(Flight *flight)
{
    s32 i = 0;

    do {
        FlightParticle *p = simple_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(&D_01B06078, 1));
        sceVu0CopyVector(&p->pos.x, &flight->pos);
        p->pos.x += op_random(1.0f);
        p->pos.y += op_random(1.0f);
        p->pos.z += op_random(1.0f);
        p->velocity[0] = (frnd() - 1.5f) * 0.5f;
        p->velocity[1] = (frnd() - 1.5f) * 0.5f;
        p->velocity[2] = (frnd() - 1.5f) * 0.5f;
        p->rotZ = 0;
        {
            float sz = (op_random_p(0.5f) + 1.0f) * 0.05f;
            p->endColor.rgba[3] = 0;
            p->life = 16;
            p->colorDuration = 16;
            p->scale = sz;
        }
        i++;
    } while (i < 4);
}

void water_spurt_impact_cb(Flight *flight)
{
    P8PObj *s1 = &D_01B060C0[1];
    float ang;

    particle_mgr_start(&D_01B06078, s1, 1, 0, 0, effect_apply_damage_all, 0.03f);
    sceVu0CopyVector(s1->trans.f, &flight->target);
    ang = D_01B060C0[0].rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s1->rot.v.y = ang;
    effect_sound_seq_init(D_01B06030, D_01B0B910, D_01B00400);
    s1->attachment = D_01B06030;
    D_01B06074 = 1;
}
