#include "effect_script.h"
#include "model_particle_scene.h"

extern u8 D_01BABFD0[];
/* Both scenes use the same arena layout. units.json relocates the symbols per scene. */
typedef struct {
    u8 heap[0x40000];
    u8 work[0x100000];
    u8 scriptBuffer[0x30000];
    u8 meshBuffer[0x80000];
    u8 scratch[0x10000];
    ParticleScene9607 scene;
} ParticleSceneArena;

extern ParticleSceneArena D_01BC7140;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B100E0;
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00810[];
extern EffectScriptWord D_01B009B0[];
extern P8PppMgr D_01B0A860[];
extern u32 D_01B0A8A0;
extern void *D_01B0A8A4;
extern EffectScript D_01B0A8A8;
extern EffectScript D_01B0A908;
extern ParticleScene9607 *D_01B0A988;
extern struct YiMesh1854D8 *D_01B0A98C;
extern u8 *D_01B0A990;

void op_oef2_set2(void *a0);
void *op_oef2_a_get(struct Oef2Hdr *a0, int a1, int a2);
void particle_mgr_init(P8PppMgr *a0, void *a1, void *a2, int a3);
void func_01B012B8(void);
void func_01B01A90(void);
void effect_set_map_color_mod(int a0);
void effect_script_start(EffectScript *, EffectScriptWord *);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *task);
void animated_particle_pool_init(void *a0, int a1);
void func_01B011A0(P8Task *task);
void model_particle_scene_particles_task(P8Task *task);

int model_particle_scene_init(void)
{
    ParticleSceneArena *arena;
    P8PppMgr *manager;
    P8Task *task;

    op_oef2_set2(D_01BABFD0);
    arena = &D_01BC7140;
    D_01B0A8A0 = 0;
    D_01B0A8A4 = arena->work;
    D_01B0A990 = arena->scriptBuffer;
    D_01B0A98C = (struct YiMesh1854D8 *)arena->meshBuffer;
    D_01B0A988 = &arena->scene;
    manager = D_01B0A860;
    manager->cfg = op_oef2_a_get(&D_01B100E0, 8, 0);
    particle_mgr_init(manager, D_01B00040, arena->heap, sizeof(arena->heap));
    func_01B012B8();
    func_01B01A90();
    effect_set_map_color_mod(1);
    effect_script_start(&D_01B0A8A8, D_01B00810);
    effect_script_start(&D_01B0A908, D_01B009B0);
    task = effect_task_alloc(func_01B011A0);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(arena->scratch, 0x200);
    task = effect_task_alloc(model_particle_scene_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
