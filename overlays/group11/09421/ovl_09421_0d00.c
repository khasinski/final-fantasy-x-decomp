#include "animated_particle_slot.h"
/* 09421 particle spawner callback (512 B). */

#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0xD0];
    u8 pos[0x10];
    u8 padE0[0x24];
    int w104;
    u8 pad108[0x10];
    int w118;
} Ovl09421Obj;

extern u8 g_ovl_mgr[];

extern void **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);

void pollen_emit_spores_cb(Ovl09421Obj *obj)
{
    u8 *pos;
    int i;

    if (obj->w118 >= 26) {
        obj->w104 = 0;
    }
    pos = obj->pos;
    for (i = 0; i < 4; i++) {
        AnimatedParticleSlot *part = animated_particle_pool_alloc();
        int r;
        if (part == 0) {
            break;
        }
        shape_player_init(&part->animation, *particle_mgr_get_shape_anim(g_ovl_mgr, 0));
        MMI_COPY_VEC_A3(part, pos);
        part->pos[0] += op_random(4.0f);
        part->pos[1] += op_random(2.0f) + 4.0f;
        part->pos[2] += op_random(4.0f);
        part->velocity[0] = op_random(0.6f);
        part->velocity[1] = op_random_p(0.2f);
        part->velocity[2] = op_random(0.6f);
        part->angle = op_random(3.1415927410125732f);
        part->acceleration[0] = 0.0f;
        part->acceleration[1] = -0.03f;
        part->acceleration[2] = 0.0f;
        part->accelerationScale = 1.0f;
        part->baseScale = 0.07f;
        part->scaleFactor = 10.0f;
        part->scaleFrame = 0;
        part->life = 80;
        part->colorDuration = 80;
        part->scaleDuration = 32;
        part->startColor.rgba[0] = 176;
        part->startColor.rgba[1] = 176;
        r = func_002EFD78() % 16 + 56;
        part->startColor.rgba[2] = r;
        part->startColor.rgba[3] = 96;
        part->endColor.rgba[0] = part->startColor.rgba[0];
        part->endColor.rgba[1] = part->startColor.rgba[1];
        part->endColor.rgba[2] = r;
        part->endColor.rgba[3] = 0;
        part->delay = 0;
    }
}
