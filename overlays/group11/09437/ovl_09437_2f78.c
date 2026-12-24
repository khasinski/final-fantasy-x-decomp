#include "animated_particle_slot.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[4];
    float pos[4];
} Ctx2D40_09437_2f78;

typedef struct {
    u8 pad00[0x1C00];
    float vec1C00[4];
    u8 pad1C10[0x40];
    float vec1C50[4];
    u8 pad1C60[0x2C8];
    int w1F24;
} Work2D40_09437_2f78;

extern Work2D40_09437_2f78 *g_scene_work;
extern u8 g_particle_mgr[];

extern void particle_mgr_start(void *, void *, float, int, int, int, void *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern Ctx2D40_09437_2f78 *particle_obj_pool_alloc(void);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void blitz_ace_ball_shot_sparks_emit(void)
{
    Work2D40_09437_2f78 *s0 = g_scene_work;
    int i;

    if (--s0->w1F24 == 0) {
        Ctx2D40_09437_2f78 *s1 = particle_obj_pool_alloc();
        if (s1 != 0) {
            float s = (op_random(0.2f) + 1.0f) * 0.02f;
            particle_mgr_start(g_particle_mgr, s1, s, 11, 0, 0, 0);
            copy_vec(s1->pos, s0->vec1C00);
            s1->rot[0] = s0->vec1C50[0];
            s1->rot[1] = s0->vec1C50[1];
            s1->rot[2] = op_random(3.1415927410125732f);
        }
        s0->w1F24 = 3;
    }

    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            return;
        }
        shape_player_init(&p->animation, *particle_mgr_get_shape_anim(g_particle_mgr, 7));
        copy_vec(p->pos, s0->vec1C00);
        p->pos[0] += op_random(4.0f);
        p->pos[1] += op_random(4.0f);
        p->pos[2] += op_random(4.0f);
        p->velocity[0] = op_random(0.3f);
        p->velocity[1] = op_random(0.3f);
        p->velocity[2] = op_random(0.3f);
        p->angle = op_random(3.1415927410125732f);
        p->acceleration[0] = p->velocity[0] * -(op_random(0.01f) + 0.02f);
        p->acceleration[1] = p->velocity[1] * -(op_random(0.01f) + 0.02f);
        p->acceleration[2] = p->velocity[2] * -(op_random(0.01f) + 0.02f);
        p->accelerationScale = 1.0f;
        p->baseScale = (op_random(0.2f) + 1.0f) * 0.05f;
        p->colorDuration = 0;
        p->life = 31;
    }
}
