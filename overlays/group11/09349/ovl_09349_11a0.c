#include "animated_particle_slot.h"
/* 09349 particle spawner callback (400 B). */

#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xD0];
    u8 pos[0x10];
} Ovl09349Obj_11a0;

extern u8 g_ovl_mgr[];

extern ShapeAnimation **fn_ovl_45a0(void *, int);
extern void fn_ovl_53d8(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *fn_ovl_6078(void);

void ovl_09349_11a0(Ovl09349Obj_11a0 *obj)
{
    u8 *pos = obj->pos;
    int i;

    for (i = 0; i < 4; i++) {
        AnimatedParticleSlot *part = fn_ovl_6078();
        if (part == 0) {
            break;
        }
        fn_ovl_53d8(&part->animation, *fn_ovl_45a0(g_ovl_mgr, 3));
        MMI_COPY_VEC_A3(part, pos);
        part->pos[0] += func_002B3DB0(4.0f);
        part->pos[1] += func_002B3DB0(4.0f);
        part->pos[2] += func_002B3DB0(4.0f);
        part->velocity[0] = func_002B3DB0(0.5f);
        part->velocity[1] = func_002B3DB0(0.5f);
        part->velocity[2] = func_002B3DB0(0.5f);
        part->angle = func_002B3DB0(3.1415927410125732f);
        part->acceleration[0] = 0.0f;
        part->acceleration[1] = -0.05f;
        part->acceleration[2] = 0.0f;
        part->accelerationScale = 1.0f;
        part->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.06f;
        part->scaleFactor = 0.0f;
        part->scaleDuration = 16;
        part->scaleFrame = 0;
        part->life = 16;
        part->colorDuration = 0;
    }
}
