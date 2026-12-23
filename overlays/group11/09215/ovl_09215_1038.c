/* 09215 particle burst callback (560 B). */

#include "shape_particle.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0xD0];
    u8 pos[0x10];
    u8 padE0[0x290];
    float sx;
    float sy;
    float sz;
} Ovl09215Obj;

extern u8 g_ovl_mgr[];

extern void **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(void *, void *);
extern ShapeParticle *simple_particle_pool_alloc(void);

void burst_breath_emit_sparks_cb(Ovl09215Obj *obj)
{
    int i;

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = simple_particle_pool_alloc();
        if (part == 0) {
            return;
        }
        shape_player_init(part, *particle_mgr_get_shape_anim(g_ovl_mgr, 0));
        sceVu0CopyVector(&part->position[0], obj->pos);
        part->velocity[0] = (frnd() - 1.5f) * 0.6f;
        part->velocity[1] = (frnd() - 1.5f) * 0.6f;
        part->velocity[2] = (frnd() - 1.5f) * 0.6f;
        part->angle = 0.0f;
        part->scale = 0.008f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = simple_particle_pool_alloc();
        if (part == 0) {
            return;
        }
        shape_player_init(part, *particle_mgr_get_shape_anim(g_ovl_mgr, 1));
        sceVu0CopyVector(&part->position[0], obj->pos);
        part->position[0] += obj->sx * (frnd() - 1.5f);
        part->position[1] += obj->sy * (frnd() - 1.5f);
        part->position[2] += obj->sz * (frnd() - 1.5f);
        part->velocity[0] = (frnd() - 1.5f) * 0.6f;
        part->velocity[1] = (frnd() - 1.5f) * 0.6f;
        part->velocity[2] = (frnd() - 1.5f) * 0.6f;
        part->angle = op_random(3.1415927410125732f);
        part->scale = 0.15f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }
}
