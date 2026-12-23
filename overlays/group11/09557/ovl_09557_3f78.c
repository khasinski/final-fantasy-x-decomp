#include "particle_runtime.h"
#include "camisade.h"
#include "ovl_resident.h"

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern SceneController D_01B00B70;
extern u8 D_01BADF80[];
extern u8 D_01CADF80[];

extern void ego_targets_init_battle(void);
extern void camisade_scene_task(EgoTaskCall *);
extern void EgoShake_init(void *);
extern void effect_clear_screen_offset(void *);

static __inline__ void screen_shake_init(ScreenShake *shake, EgoNode *parent)
{
    struct { ScreenShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void screen_shake_clear_offset(ScreenShake *shake)
{
    ScreenShake *m = shake;
    effect_clear_screen_offset(&m);
}

void camisade_scene_start(SceneController *w)
{
    ego_task_init(&w->task, camisade_scene_task, w);
    ego_task_push_back(&D_01B00A10, &w->task);

    w->frame = 0;
    w->state = 0;
}

int camisade_effect_init(void)
{
    ego_targets_init_battle();
    D_01B0004C = D_01CADF80;
    ego_task_tag_init(&D_01B00A10);
    ego_ctrl_init(&D_01B00A28, 0);
    D_01B00A28.b1B = 1;
    ego_ctrl_init(&D_01B00A48, 0);
    screen_shake_init(&D_01B00A68, &D_01B00A28);
    op_oef2_set2(D_01B00640);
    D_01B1055C = op_oef2_a_get(D_01B00640, 8, 0);
    _pppInitData(&D_01B1055C->config, &D_01B00050);
    pppInitEnv(&D_01B10530, &D_01B1055C->config, D_01BADF80, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00640, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00640, 0, 1000, 2);
    camisade_scene_start(&D_01B00B70);
    return 0;
}

int camisade_effect_fini(void)
{
    ego_node_detach(&D_01B00A68.node);
    screen_shake_clear_offset(&D_01B00A68);
    return 0;
}
