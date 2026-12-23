#include "p8_character_path.h"
#include "task_transition.h"
#include "shape_particle.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    int count;
} Ovl09294Hdr;

extern Ovl09294Hdr g_04d8;
extern P8CharacterPath g_6a40[];
extern P8Motion g_6a18;
extern int g_7f84;
extern P8PppMgr g_7ba8;
extern void effect_task_terminate_after_delay(P8Task *);

extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, int);
extern ShapeParticle *simple_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void thwack_main_task(P8Task *task)
{
    int ok;
    int i;
    int r0;
    int r1;

    ok = 1;
    for (i = 0; i < g_04d8.count + 1; i++) {
        if (!(g_6a40[i].flags & P8_PATH_COMPLETE)) {
            ok = 0;
            break;
        }
    }
    r0 = effect_motion_seq_update(&g_6a18);
    r1 = particle_mgr_update(&g_7ba8, g_7f84);
    if (r1 == 1 && ok == 1 && r0 == 1) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}

void thwack_path_dust_cb(P8CharacterPath *arg)
{
    float pos[4];
    ShapeParticle *p;

    if (arg->remaining & 1) {
        return;
    }
    p = simple_particle_pool_alloc();
    if (p == 0) {
        return;
    }
    MsGetChrPos(arg->characterId, pos);
    shape_player_init(&p->animation, *particle_mgr_get_shape_anim(&g_7ba8, 3));
    p->position[0] = pos[0];
    p->position[1] = pos[1] - 4.0f;
    p->position[2] = pos[2];
    p->position[3] = 1.0f;
    p->velocity[0] = 0.0f;
    p->velocity[2] = 0.0f;
    p->velocity[1] = -0.2f;
    p->angle = op_random(3.1415927f);
    p->scale = (op_random_p(0.4f) + 1.0f) * 0.3f;
    p->life = 16;
    p->colorDuration = 8;
    p->colorFrame = -8;
    p->startColor.rgba[3] = 64;
    p->endColor.rgba[3] = 0;
}
