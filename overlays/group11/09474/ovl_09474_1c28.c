#include "effect_script.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 D_01B00040[];
extern EffectScriptWord D_01B00810[];
extern EffectScriptWord D_01B00B28[];
extern u8 D_01B00EA8[];
extern u8 D_01B0A2F8[];
extern s32 D_01B0A338;
extern u8 *D_01B0A33C;
extern EffectScript D_01B0A340;
extern EffectScript D_01B0A3A0;
extern u8 *D_01B0A488;
extern s32 D_01B0A48C;
extern u8 D_01B0FA30[];
extern u8 D_01C028C0[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void yojimbo_summon_capture_yuna_mdc(void);
extern void yojimbo_summon_init_state(void);
extern void yojimbo_summon_camera_init(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern void effect_set_map_color_mod(s32);
extern void particle_obj_pool_init(void *, s32);
extern u8 *effect_task_alloc(void *);
extern void effect_task_enqueue(void *);
extern void animated_particle_pool_init(void *, s32);
extern void yojimbo_summon_particle_task(void);

extern void yojimbo_summon_script_task(void);

s32 yojimbo_summon_scene_start(void) {
    u8 *base = D_01C028C0;
    P8PppMgr *t;
    u8 *p;

    D_01B0A338 = 0;
    D_01B0A33C = base + 0x40000;
    D_01B0A484 = base + 0x140000;
    {
        u8 *p18 = base + 0x180000;
        u8 *p1d = base + 0x1D1400;
        D_01B0A488 = p18;
        D_01B0A480 = p1d;
    }

    D_01B00EA8[0x15] = 0x1E;
    *(void **)(D_01B00EA8 + 0xBC) = MsGetChrHandle(0x1E);
    *(s32 *)(D_01B00EA8 + 0x4) = 2;

    t = (P8PppMgr *)D_01B0A2F8;
    t->cfg = P8ParticleConfig(D_01B0FA30, 0);
    particle_mgr_init(t, D_01B00040, base, 0x40000);

    yojimbo_summon_capture_yuna_mdc();
    yojimbo_summon_init_state();
    yojimbo_summon_camera_init();

    effect_script_start(&D_01B0A340, D_01B00810);
    effect_script_start(&D_01B0A3A0, D_01B00B28);
    effect_set_map_color_mod(1);

    D_01B0A48C = -1;
    particle_obj_pool_init(base + 0x1D0000, 0x10);

    p = effect_task_alloc((void *)yojimbo_summon_script_task);
    p[0x18] = 1;
    effect_task_enqueue(p);

    animated_particle_pool_init(base + 0x1B0000, 0x400);

    p = effect_task_alloc((void *)yojimbo_summon_particle_task);
    p[0x18] = 2;
    effect_task_enqueue(p);

    return 0;
}
