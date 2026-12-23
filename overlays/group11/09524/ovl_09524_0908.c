#include "effect_script.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x2C];
    int w2c;
} SeqArg9524;

typedef struct {
    u8 pad00[0xC4];
    float fc4;
    u8 padc8[0x8];
    float posd0[4];
    u8 pade0[0x8];
    float fe8;
    u8 padec[0x44];
} SubObj9524;

typedef struct {
    float cur[4];
    float start[4];
    float end[4];
    int timer;
    int duration;
    u8 pad38[0x8];
} LightSlot9524_09524_0908;

typedef struct {
    LightSlot9524_09524_0908 dir[3];
    LightSlot9524_09524_0908 col[4];
} Light9524_09524_0908;

static __inline__ void set_light_col(Light9524_09524_0908 *l, int idx, float r, float g, float b)
{
    LightSlot9524_09524_0908 *s = &l->col[idx];
    s->cur[0] = r;
    s->cur[1] = g;
    s->cur[2] = b;
}

extern int g_440[2];
extern int g_6f70;
extern u8 g_heap_buf[];
extern void *g_7880;
extern void *g_7884;
extern P8PppMgr g_7840;
extern u8 g_res_data[];
extern u8 g_hdr_40[];
extern EffectScript g_7570;
extern EffectScriptWord g_3b0[];
extern Light9524_09524_0908 g_75d0;
extern SubObj9524 g_objs[];

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_light_mgr_init(void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern int effect_script_run(EffectScript *);
extern int particle_mgr_update(void *, void *);
extern void effect_light_mgr_restore(void *);
extern void effect_task_terminate_after_delay(P8Task *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_light_mgr_set_dir(void *, int, void *, int);
extern void effect_light_mgr_set_color(void *, int, void *, int);

void baaj_spark_main_task(P8Task *task);

int baaj_spark_scene_init(void)
{
    u8 *p = g_heap_buf;
    P8PppMgr *mgr;

    g_7880 = p;
    g_7884 = p + 0x40000;
    g_440[0] = 0;
    g_440[1] = 0;
    effect_targets_init_field(g_6f70);
    mgr = &g_7840;
    mgr->cfg = P8ParticleConfig(g_res_data, 0);
    particle_mgr_init(mgr, g_hdr_40, g_7880, 0x40000);
    effect_script_start(&g_7570, g_3b0);
    effect_light_mgr_init(&g_75d0);
    effect_task_enqueue(effect_task_alloc(baaj_spark_main_task));
    return 0;
}

void baaj_spark_main_task(P8Task *task)
{
    int a = effect_script_run(&g_7570);
    int b = particle_mgr_update(&g_7840, g_7884);

    if (b == 1 && a == 1) {
        P8Task *sub;
        effect_light_mgr_restore(&g_75d0);
        sub = task->top;
        task->arg.value = 3;
        sub->fn = effect_task_terminate_after_delay;
    }
}

void baaj_spark_flash_cb(SeqArg9524 *arg)
{
    float v0[4];
    float v1[4];
    SubObj9524 *obj = &g_objs[arg->w2c];
    float zero = 0.0f;

    particle_mgr_start(&g_7840, obj, 0, 0, 0, 0, 0.025f);
    effect_target_get_pos(-1, obj->posd0, 0);
    obj->posd0[1] -= 6.0f;
    obj->fe8 = -4.0f;
    obj->fc4 = effect_target_get_yaw(-1);
    arg->w2c++;

    v0[0] = 1.3962631f;
    v0[1] = zero;
    effect_light_mgr_set_dir(&g_75d0, 2, v0, 1);

    set_light_col(&g_75d0, 2, 0.8f, 0.7f, 0.7f);
    v1[0] = zero;
    v1[1] = zero;
    v1[2] = zero;
    effect_light_mgr_set_color(&g_75d0, 2, v1, 5);
}
