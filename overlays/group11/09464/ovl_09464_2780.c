#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "particle_scene_410.h"
#include "effect.h"
#include "ovl_resident.h"
#include "externs.h"

extern void *D_01B0004C;                /* end of the memory of the overlay */
extern T6_PrOps D_01B00050;
extern u8 D_01B73C20[];                 /* particle memory */
extern u8 D_01C73C20[];

extern int MsSetChrRot(s32, float);
extern float ego_vec_angle_xz(EgoFloat4 *);
extern void ego_targets_init_battle(void);
extern void func_01B01EF8(void);
extern void func_01B025C0(void);
extern void ego_effect_start_task_clear_frame(void);

int ronso_seed_cannon_init(void)
{
    /* DEBT(REG): keep the overlay base in s7 across resource lookups. */
    register ParticleScene410 *scene __asm__("$23") = (ParticleScene410 *)0x01B00000;

    ego_targets_init_battle();
    D_01B0004C = D_01C73C20;

    ego_task_tag_init(&D_01B007E0);
    ego_ctrl_init(&D_01B007F8, 0);
    D_01B007F8.b1B = 1;
    ego_ctrl_init(&D_01B00818, 0);

    ego_chr_init(&D_01B00CA0[0], &D_01B007F8, D_01B00418, 0);
    ego_chr_init(&D_01B00CA0[1], &D_01B007F8, D_01B00428, 0);

    ego_chr_pos_init(&D_01B00840, &D_01B007F8);
    ego_chr_ang_init(&D_01B00880, &D_01B007F8);
    ego_chr_scl_init(&D_01B008C0, &D_01B007F8);
    D_01B00840.chrId = D_01B00418;
    D_01B00880.chrId = D_01B00418;
    D_01B008C0.chrId = D_01B00418;
    ego_std_mat_init(&D_01B00910, &D_01B007F8, &D_01B005D0, &D_01B00840.base, &D_01B00880.base, &D_01B008C0.base);

    ego_vec_init(&D_01B00A60, &D_01B007F8);
    ego_chr_get_optpos17(&D_01B00CA0[1], &D_01B00A60.v);
    D_01B00A60.v.w = 1.0f;
    ego_chr_ang_init(&D_01B00A90, &D_01B007F8);
    ego_chr_scl_init(&D_01B00AD0, &D_01B007F8);
    D_01B00A90.chrId = D_01B00428;
    D_01B00AD0.chrId = D_01B00428;
    ego_std_mat_init(&D_01B00B20, &D_01B007F8, &D_01B005D0, &D_01B00A60, &D_01B00A90.base, &D_01B00AD0.base);

    {
        /* Turn the caster to the target. */
        EgoFloat4 pos, targetPos;

        MsGetChrPos(D_01B00418, &pos);
        MsGetChrPos(D_01B00428, &targetPos);
        sceVu0SubVector(&pos, &targetPos, &pos);
        MsSetChrRot(D_01B00418, ego_vec_angle_xz(&pos));

        ego_vec_init(&D_01B00C70, &D_01B007F8);
        D_01B00C70.v.x = 1.0f;
        D_01B00C70.v.y = 1.0f;
        D_01B00C70.v.z = 1.0f;
        D_01B00C70.v.w = 2.0f;
    }

    op_oef2_set2(scene->resource);
    D_01B0F7A4 = (EgoPartRes *)P8ParticleConfig(scene->resource, 0);
    _pppInitData(&D_01B0F7A4->config, &D_01B00050);
    pppInitEnv(&D_01B0F778, &D_01B0F7A4->config, D_01B73C20, 0x100000);
    op_oef2_tex_clut_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_sound_cue_multi(scene->resource, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(scene->resource, 6, 2), 0, 2);
    func_01B01EF8();
    func_01B025C0();
    ego_effect_start_task_clear_frame();
    return 0;
}
