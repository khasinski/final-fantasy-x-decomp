#include "effect_script.h"
#include "ffx/oef2.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xD];
    u8 b15;
    u8 pad16[0xA6];
    void *pBC;
} WorkA90;

extern u8 D_01BFADC0[];
extern u8 D_01B00040[];
extern EffectScriptWord D_01B00810[];
extern EffectScriptWord D_01B00938[];
extern WorkA90 D_01B00A90;
extern P8PppMgr D_01B08948;
extern s32 D_01B08988;
extern void *D_01B0898C;
extern EffectScript D_01B08990;
extern EffectScript D_01B089F0;
extern void *D_01B08A90;
extern void *D_01B08A94;
extern Oef2Hdr D_01B0E1E0;

extern void *MsGetChrHandle(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void yojimbo_summon_short_init_state(void);
extern void yojimbo_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(int);
extern void particle_obj_pool_init(void *, int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_init(void *, int);
extern void yojimbo_summon_short_script_task(P8Task *);
extern void yojimbo_summon_particle_task(P8Task *);

int yojimbo_summon_short_scene_start(void)
{
    u8 *base = D_01BFADC0;
    P8Task *t;
    P8PppMgr *w;

    D_01B08988 = 0;
    D_01B0898C = base + 0x40000;
    D_01B08A94 = base + 0x140000;
    D_01B08A90 = base + 0x1D1400;

    D_01B00A90.b15 = 0x1E;
    {
        void *h = MsGetChrHandle(0x1E);
        w = &D_01B08948;
        D_01B00A90.w04 = 2;
        D_01B00A90.pBC = h;
    }
    w->cfg = op_oef2_a_get(&D_01B0E1E0, 8, 0);
    particle_mgr_init(w, D_01B00040, base, 0x40000);
    yojimbo_summon_short_init_state();
    yojimbo_summon_camera_init();
    effect_script_start(&D_01B08990, D_01B00810);
    effect_script_start(&D_01B089F0, D_01B00938);
    effect_set_map_color_mod(1);
    particle_obj_pool_init(base + 0x1D0000, 0x10);

    t = effect_task_alloc(yojimbo_summon_short_script_task);
    t->group = 1;
    effect_task_enqueue(t);

    animated_particle_pool_init(base + 0x1B0000, 0x400);

    t = effect_task_alloc(yojimbo_summon_particle_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
