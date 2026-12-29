#include "shared/script/effect_script.h"
#include "shared/particle/model_particle_scene.h"
#include "ffx/oef2.h"

extern u8 g_se_oef2_data[];
/* Both scenes use the same arena layout. units.json relocates the symbols per scene. */
typedef struct {
    u8 heap[0x40000];
    u8 work[0x100000];
    u8 scriptBuffer[0x30000];
    u8 meshBuffer[0x80000];
    u8 scratch[0x10000];
    ParticleScene9607 scene;
} ParticleSceneArena;

extern ParticleSceneArena g_work_mem;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern EffectScriptWord g_camera_script_code[];
extern P8PppMgr g_particle_mgr[];
extern u32 g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern EffectScript g_camera_script;
extern ParticleScene9607 *g_scene_work;
extern struct YiMesh1854D8 *g_ground_slab_mesh;
extern u8 *g_shape_packet_buf;

void op_oef2_set2(void *file);
void *op_oef2_a_get(struct Oef2Hdr *base, int kind, int index);
void particle_mgr_init(P8PppMgr *mgr, void *data, void *buf, int size);
void dark_hellfire_init_arena_layout(void);
void hellfire_camera_init(void);
void effect_set_map_color_mod(int on);
void effect_script_start(EffectScript *, EffectScriptWord *);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *task);
void *animated_particle_pool_init(void *slots, int count);
void dark_hellfire_script_task(P8Task *task);
void model_particle_scene_particles_task(P8Task *task);

int model_particle_scene_init(void)
{
    ParticleSceneArena *arena;
    P8PppMgr *manager;
    P8Task *task;

    op_oef2_set2(g_se_oef2_data);
    arena = &g_work_mem;
    g_particle_heap_buf = 0;
    g_ppp_packet_buf = arena->work;
    g_shape_packet_buf = arena->scriptBuffer;
    g_ground_slab_mesh = (struct YiMesh1854D8 *)arena->meshBuffer;
    g_scene_work = &arena->scene;
    manager = g_particle_mgr;
    manager->cfg = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_PARTICLES, 0);
    particle_mgr_init(manager, g_particle_prop_ops, arena->heap, sizeof(arena->heap));
    dark_hellfire_init_arena_layout();
    hellfire_camera_init();
    effect_set_map_color_mod(1);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_script_start(&g_camera_script, g_camera_script_code);
    task = effect_task_alloc(dark_hellfire_script_task);
    task->group = 1;
    effect_task_enqueue(task);
    animated_particle_pool_init(arena->scratch, 0x200);
    task = effect_task_alloc(model_particle_scene_particles_task);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
