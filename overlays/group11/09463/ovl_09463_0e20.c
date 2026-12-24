#include "animated_particle_slot.h"
#include "ffx/oef2.h"

#include "ovl_resident.h"
extern s32 g_detonation_timer;
extern Oef2Hdr g_effect_oef2_data;

extern void effect_target_get_bone_pos(int, int, int, AnimatedParticleSlot *);
extern void effect_task_free(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void bomb_self_destruct_emit_embers_task(void)
{
    int i;
    /* DEBT(REG): Keep v0 in $2 to preserve the EE register allocation. */
    register s32 v0 __asm__("$2") = g_detonation_timer;

    if (v0 <= 0) {
        effect_task_free();
        return;
    }
    i = 0;
    do {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        effect_target_get_bone_pos(-1, (rand() % 155) + 2, 0, p);
        p->velocity[0] = (frnd() - 1.5f) * 0.5f;
        p->velocity[1] = (frnd() - 1.0f) * 0.4f;
        p->velocity[2] = (frnd() - 1.5f) * 0.5f;
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = -0.02f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random_p(0.9f) + 0.1f) * 0.1f;
        p->life = 32;
        p->colorDuration = 32;
        p->startColor.rgba[0] = 0xD0;
        p->startColor.rgba[1] = 0x70;
        p->startColor.rgba[2] = 0x20;
        p->endColor.rgba[0] = 0xD0;
        p->endColor.rgba[1] = 0x70;
        p->endColor.rgba[2] = 0x20;
        p->endColor.rgba[3] = 0;
        i++;
    } while (i < 2);
}
