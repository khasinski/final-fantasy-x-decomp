#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    void *a;
    void *b;
} PairArg;

typedef struct {
    u8 pad00[0x1B];
    u8 flag1B;
} Node1B;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B005F0;
extern u8 D_01B00A80;
extern Node1B D_01B00A98;
extern u8 D_01B00AB8;
extern u8 D_01B017C0;
extern HeapMgr D_01B0E280;
extern HeapCfg *D_01B0E2AC;
extern u8 D_01B80B30;
extern u8 D_01C80B30;

extern void ego_targets_init_battle(void);
extern void holy_scene_start(void *);
extern void func_01B03C88(PairArg *);
extern void EgoTaskTag_init(void **);

int holy_init(void)
{
    PairArg p;
    void *arg10;

    ego_targets_init_battle();
    D_01B0004C = &D_01C80B30;
    arg10 = &D_01B00A80;
    EgoTaskTag_init(&arg10);
    p.a = &D_01B00A98;
    p.b = 0;
    func_01B03C88(&p);
    D_01B00A98.flag1B = 1;
    p.a = &D_01B00AB8;
    p.b = 0;
    func_01B03C88(&p);
    op_oef2_set2(D_01B005F0);
    D_01B0E2AC = P8ParticleConfig(D_01B005F0, 0);
    _pppInitData(D_01B0E2AC, &D_01B00050);
    pppInitEnv(&D_01B0E280, D_01B0E2AC, &D_01B80B30, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B005F0, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B005F0, 0, 1000, 2);
    holy_scene_start(&D_01B017C0);
    func_0029A878();
    return 0;
}
