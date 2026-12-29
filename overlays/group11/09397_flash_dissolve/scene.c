/* Effect 09397: an actor of an event scene dissolves; no command uses this effect. The init takes the actor that the
 * event script has bound, and the scene script then shows white flashes, sparks and a scrolling texture on the actor,
 * a burst of particles and a loss of colour. At the end a growing sphere makes the part of the model inside it
 * invisible, the lights come back and the actor is hidden. */
#include "ffx/model_work.h"
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/battle/effect_types.h"

#include "shared/battle/resident_api.h"
#include "shell_resources.h"

extern u8 g_work_mem[];
extern u8 g_particle_prop_ops[];
extern EffectScriptWord g_scene_script_code[];
extern P8Targets g_targets;
extern int g_effect_id;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern int g_caster_motion_seq_done;
extern u8 *g_caster_hsv_palette;
extern u8 g_effect_oef2_data[];

struct Chr;
extern void Ch_ClutCreate(struct Chr *);
struct T6_PackBuf;
extern void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);

void dissolve_death_script_task(P8Task *task);
void dissolve_death_particles_task(P8Task *);
void dissolve_death_work_init(void);
void dissolve_death_cleanup(void);
void dissolve_death_build_mdc(void);
void dissolve_death_init_hsv(void);

int dissolve_death_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *s0;
    P8Task *task;

    g_particle_heap_buf = 0;
    g_ppp_packet_buf = base + 0x40000;
    g_caster_mdc = base + 0x180000;
    g_caster_hsv_palette = base + 0x1C0000;
    g_scene_work = (DissolveDeathWork *)(base + 0x1C6800);
    g_targets.chr = 0x14;
    g_targets.count = 0;
    effect_targets_init_field(g_effect_id);

    s0 = &g_particle_mgr;
    s0->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(s0, g_particle_prop_ops, base, 0x40000);
    dissolve_death_work_init();
    dissolve_death_build_mdc();
    dissolve_death_init_hsv();
    particle_obj_pool_init(base + 0x1C4000, 0x20);
    effect_script_start(&g_scene_script, g_scene_script_code);
    effect_set_map_color_mod(1);

    task = effect_task_alloc(dissolve_death_script_task);
    task->group = 1;
    effect_task_enqueue(task);

    effect_light_mgr_init(&g_scene_work->lightMgr);

    task = effect_task_alloc(dissolve_death_particles_task);
    task->group = 2;
    effect_task_enqueue(task);

    return 0;
}

void dissolve_death_script_task(P8Task *task)
{
    DissolveDeathWork *s1 = g_scene_work;
    int s0 = effect_script_run(&g_scene_script);

    effect_motion_seq_update(&g_caster_motion_seq);
    if (s0 == 1) {
        s1->done = 1;
        dissolve_death_cleanup();
        effect_task_free(task);
    }
}

void dissolve_death_particles_task(P8Task *task)
{
    DissolveDeathWork *s0 = g_scene_work;

    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && s0->done == 1) {
        MsEffectTerminate(g_effect_id);
    }
}

void dissolve_death_work_init(void)
{
    DissolveDeathWork *s0 = g_scene_work;

    s0->casterPitch = 0.0f;
    s0->casterYaw = effect_target_get_yaw(-1);
    s0->casterRoll = 0.0f;
    s0->casterRotW = 0.0f;
    effect_target_get_pos(-1, &s0->casterPos, 3);
    s0->dissolveTask = 0;
    s0->done = 0;
    g_caster_motion_seq_done = 1;
}

void dissolve_death_cleanup(void)
{
    effect_light_mgr_restore(&g_scene_work->lightMgr);
    Ch_ClutDispose(effect_target_get_handle(-1));
    effect_target_set_calc_norm(-1, 0);
    effect_target_set_draw_en_effect(-1, 0);
}

void dissolve_death_build_mdc(void)
{
    struct Chr *s0 = effect_target_get_handle(-1);

    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_caster_mdc, s0, 1, 0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
    effect_target_set_calc_norm(-1, 1);
}

void dissolve_death_init_hsv(void)
{
    struct Chr *s0 = effect_target_get_handle(-1);

    Ch_ClutCreate(s0);
    op_chara_hsv_make(s0, (struct T6_PackBuf *)g_caster_hsv_palette);
}
