#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern u8 D_01CBA630[];
extern u8 D_01BBA630[];
extern T6_PrOps D_01B00050;
extern u8 D_01B00A30[];
extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern u8 D_01B02170[];
extern HeapMgr D_01B0E390;
extern void *D_01B0004C;
extern void *D_01B00668;
extern HeapCfg *D_01B0E3BC;
extern void *D_01B0E3C0;

void ego_targets_init_battle(void);
void EgoTaskTag_init(void *);
void func_01B05118(void *);
void ego_effect_start_task(void *);

int func_01B03F78(void)
{
    struct {
        void *a;
        void *b;
        u8 pad08[8];
        void *c;
    } arg;

    u8 *base;

    ego_targets_init_battle();
    base = D_01CBA630;
    D_01B0E3C0 = base;
    D_01B0004C = base + 0x40000;
    arg.c = D_01B00A30;
    EgoTaskTag_init(&arg.c);
    arg.b = 0;
    arg.a = D_01B00A48;
    func_01B05118(&arg);
    D_01B00A48[0x1B] = 1;
    arg.a = D_01B00A68;
    arg.b = 0;
    func_01B05118(&arg);
    op_oef2_set2(D_01B00668);
    D_01B0E3BC = P8ParticleConfig(D_01B00668, 0);
    _pppInitData(D_01B0E3BC, &D_01B00050);
    pppInitEnv(&D_01B0E390, D_01B0E3BC, D_01BBA630, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00668, 0, 0x3E8, 2);
    op_oef2_sound_cue_multi(D_01B00668, 0, 0x3E8, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00668, 6, 2), 0, 2);
    ego_effect_start_task(D_01B02170);
    return 0;
}
