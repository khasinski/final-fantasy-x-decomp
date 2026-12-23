#include "ffx/oef2.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x2C];
    void *w2C;
    u8 pad30[0x10];
} Mgr9288;

extern u8 D_01B00040[];
extern u8 D_01B00428[];
extern void boss_appear_main_task(P8Task *);
extern Mgr9288 D_01B04688[];
extern P8PObj D_01B04710[];
extern u8 *D_01B04970[2];
extern void *D_01B04978[2];
extern u8 D_01B09CA0[];
extern u8 D_01B93CC0[];
extern u8 D_01C13CC0[];
extern u8 D_01C93CC0[];
extern u8 D_01D13CC0[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 boss_appear_scene_init(void)
{
    Mgr9288 *mgr = D_01B04688;
    P8PObj *sub;

    D_01B04970[0] = D_01B93CC0;
    D_01B04978[0] = D_01C13CC0;
    D_01B04970[1] = D_01C93CC0;
    D_01B04978[1] = D_01D13CC0;

    mgr->w2C = op_oef2_a_get((struct Oef2Hdr *)D_01B09CA0, 8, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B04970[0], 0x80000);
    sub = D_01B04710;
    particle_mgr_start(mgr, sub, 0, 0, 0, 0, 0.01f);
    sub->trans.f[0] = -90.0f;
    sub->trans.f[1] = -159.3f;
    sub->trans.f[2] = 566.0f;

    mgr++;
    mgr->w2C = op_oef2_a_get((struct Oef2Hdr *)D_01B09CA0, 8, 1);
    sub++;
    particle_mgr_init(mgr, D_01B00428, D_01B04970[1], 0x80000);
    particle_mgr_start(mgr, sub, 0, 0x8C, 0, 0, 0.09f);
    sub->trans.f[2] = 566.0f;
    sub->trans.f[0] = -90.0f;
    sub->trans.f[1] = -159.3f;
    sub->rot.v.y = -1.5707963705062866f;

    effect_task_enqueue(effect_task_alloc(boss_appear_main_task));
    return 0;
}
