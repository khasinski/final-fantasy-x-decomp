#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B0004C;
extern u8 D_01CC0330[];
extern u8 D_01BC0330[];
extern u8 D_01B009C0[];
extern void *D_01B005F0;
extern HeapCfg *D_01B106CC;
extern T6_PrOps D_01B00050;
extern HeapMgr D_01B106A0;
extern u8 D_01B02068[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B055B8(void *);
extern void ego_effect_start_task(void *);

static __inline__ void call_f608(void *a) { void *m[1]; m[0] = a; EgoTaskTag_init(m); }
static __inline__ void call_55b8(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; func_01B055B8(m); }

int blast_punch_init(void)
{
    HeapCfg *v0;

    ego_targets_init_battle();
    D_01B0004C = D_01CC0330;
    call_f608(D_01B009C0);
    call_55b8(D_01B009D8, 0);
    D_01B009D8[0x1B] = 1;
    call_55b8(D_01B009F8, 0);
    op_oef2_set2(D_01B005F0);
    v0 = P8ParticleConfig(D_01B005F0, 0);
    D_01B106CC = v0;
    _pppInitData(v0, &D_01B00050);
    pppInitEnv(&D_01B106A0, D_01B106CC, D_01BC0330, 0x00100000);
    op_oef2_tex_clut_cue_multi(D_01B005F0, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B005F0, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B005F0, 6, 2), 0, 2);
    ego_effect_start_task(D_01B02068);
    return 0;
}
