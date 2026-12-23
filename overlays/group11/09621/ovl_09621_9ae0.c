#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "jecht_shot.h"
#include "ovl_resident.h"

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern EgoTaskTag D_01B00B80;
extern EgoTaskTag D_01B00B98;
extern ScreenShake D_01B00C10;
extern JechtShotCamera D_01B00D20;
extern EgoChr D_01B015B0;               /* the caster */
extern JechtShot D_01B01650;
extern u8 D_01DF2BE0[];
extern u8 D_01CF2BE0[];

extern void ego_targets_init_battle(void);
extern void EgoShake_init(void *);
extern void jecht_shot_camera_start(JechtShotCamera *, EgoChr *, ScreenShake *);
extern void jecht_shot_scene_start(JechtShot *, EgoChr *, ScreenShake *);

static __inline__ void screen_shake_init(ScreenShake *shake, EgoNode *parent)
{
    struct { ScreenShake *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

s32 jecht_shot_init(void)
{
    ego_targets_init_battle();
    D_01B0004C = D_01DF2BE0;
    ego_task_tag_init(&D_01B00B80);
    ego_task_tag_init(&D_01B00B98);
    ego_ctrl_init(&D_01B00BB0, 0);
    D_01B00BB0.b1B = 1;
    ego_ctrl_init(&D_01B00BD0, 0);
    D_01B00BD0.b1B = 1;
    ego_ctrl_init(&D_01B00BF0, 0);
    ego_chr_init(&D_01B015B0, &D_01B00BB0, D_01B007BC, 0);
    screen_shake_init(&D_01B00C10, &D_01B00BB0);
    ego_blur_init(&D_01B00C60, &D_01B00BF0, &D_01B008E0, &D_01B00970);
    D_01B00C60.fade.currentColor[0] = D_01B00C60.fade.currentColor[1] = D_01B00C60.fade.currentColor[2] =
        D_01B00C60.fade.targetColor[0] = D_01B00C60.fade.targetColor[1] = D_01B00C60.fade.targetColor[2] = 128.0f;
    D_01B00C60.fade.currentColor[3] = D_01B00C60.fade.targetColor[3] = 0.0f;
    D_01B00C60.fade.targetScalar = D_01B00C60.fade.currentScalar = 1.0f;
    op_oef2_set2(D_01B00708);
    op_oef2_set2(D_01B0070C);
    {
        /* DEBT(REG): retain the high half of the config address across particle init */
        register u8 *s6 __asm__("$22") = (u8 *)0x01B10000;
        HeapCfg *config = P8ParticleConfig(D_01B00708, 0);

        *(HeapCfg **)(s6 + 0x7EB4) = config; /* D_01B17EB4 */
        _pppInitData(config, &D_01B00050);
        pppInitEnv(&D_01B17E88, *(HeapCfg **)(s6 + 0x7EB4), D_01CF2BE0, 0x00100000);
    }
    op_oef2_tex_clut_cue_multi(D_01B0070C, 0, 10, 2);
    op_oef2_sound_cue_multi(D_01B0070C, 0, 1000, 2);
    ChN_ReadSystemMGRPstart(0x301E, 1);
    Ch_DataRead(0x301E);
    jecht_shot_camera_start(&D_01B00D20, &D_01B015B0, &D_01B00C10);
    jecht_shot_scene_start(&D_01B01650, &D_01B015B0, &D_01B00C10);
    return 0;
}
