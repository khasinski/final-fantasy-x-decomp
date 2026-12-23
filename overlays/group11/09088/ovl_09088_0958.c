#include "p8_particle_setup.h"
#include "scene.h"


extern u8 D_01B6F3C0[];
extern u8 *D_01B02DB0;
extern u8 *D_01B02DB4;
extern u8 D_01B07A10[];
extern u8 D_01B00040[];
extern void effect_poll_particles_and_terminate(P8Task *);
extern SceneParticle D_01B02C80;
extern ParticleManager D_01B02C48;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int effect_simple_single_particle_start(void)
{
    u8 *p = D_01B6F3C0;
    ParticleManager *mgr = &D_01B02C48;
    D_01B02DB4 = p + 0x40000;
    D_01B02DB0 = p;
    mgr->cfg = P8ParticleConfig(D_01B07A10, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B02DB0, 0x40000);
    particle_mgr_start(mgr, &D_01B02C80, 0, 0, 0, 0, 0.06f);
    effect_target_get_pos(0, D_01B02C80.translation, 1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
