#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Node9CD8;

typedef struct {
    void *p00;
    void *p04;
} PairPtr;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B006E0;
extern u8 D_01B00AB0[];
extern Node9CD8 D_01B00AC8;
extern Node9CD8 D_01B00AE8;
extern u8 D_01B08BA0[];
extern HeapMgr D_01B14860;
extern HeapCfg *D_01B1488C;
extern u8 D_01B9CAE0[];
extern u8 D_01C9CAE0[];

extern void ego_targets_init_battle(void);
extern void ego_group_effect_start(void *);
extern void func_01B0BE58(PairPtr *);
extern void EgoTaskTag_init(void **);

int func_01B09CD8(void)
{
    PairPtr pair;
    void *p10;

    ego_targets_init_battle();
    D_01B0004C = D_01C9CAE0;
    p10 = D_01B00AB0;
    EgoTaskTag_init(&p10);

    pair.p00 = &D_01B00AC8;
    pair.p04 = 0;
    func_01B0BE58(&pair);
    D_01B00AC8.b1B = 1;

    pair.p00 = &D_01B00AE8;
    pair.p04 = 0;
    func_01B0BE58(&pair);

    op_oef2_set2(D_01B006E0);
    D_01B1488C = P8ParticleConfig(D_01B006E0, 1);
    _pppInitData(D_01B1488C, &D_01B00050);
    pppInitEnv(&D_01B14860, D_01B1488C, D_01B9CAE0, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B006E0, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B006E0, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B006E0, 6, 2), 0, 2);
    ego_group_effect_start(D_01B08BA0);
    return 0;
}
