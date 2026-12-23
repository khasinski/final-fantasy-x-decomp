#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B04B50(void *);
extern void ego_effect_start_task(void *);

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B00708;
extern int D_01B00724;
extern u8 D_01B00730;
extern u8 D_01B00AE0[];
extern u8 D_01B00AF8[];
extern u8 D_01B00B18[];
extern u8 D_01B015C0[];
extern HeapMgr D_01B0EA60;
extern HeapCfg *D_01B0EA8C;
extern u8 D_01BCBF80[];
extern u8 D_01CCBF80[];

int ultima_fury_init(void)
{
    void *msg[2];
    void *msg2;
    int out;
    HeapCfg *p;
    int r;

    ego_targets_init_battle();
    D_01B0004C = D_01CCBF80;
    msg2 = D_01B00AE0;
    EgoTaskTag_init(&msg2);
    msg[0] = D_01B00AF8;
    msg[1] = 0;
    func_01B04B50(msg);
    D_01B00AF8[0x1B] = 1;
    msg[0] = D_01B00B18;
    msg[1] = 0;
    func_01B04B50(msg);
    op_oef2_set2(D_01B00708);
    p = P8ParticleConfig(D_01B00708, 0);
    D_01B0EA8C = p;
    _pppInitData(p, &D_01B00050);
    pppInitEnv(&D_01B0EA60, D_01B0EA8C, D_01BCBF80, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00708, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00708, 0, 1000, 2);
    ego_effect_start_task(D_01B015C0);
    r = MsGetDamageInfo(D_01B00724, D_01B00730, &out, &out, &out);
    MsEffectSetCameraBuf(0, (r - 1) * 85 + 292);
    func_0029A878();
    return 0;
}
