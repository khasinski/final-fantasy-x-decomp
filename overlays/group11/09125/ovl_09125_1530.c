#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* EE Battle-Effect Overlay: group 0x11, file 09125 (shared by 9120..9125)
 * .text: 0x01B01530..0x01B01664 (1 function, 308B).
 */
#include "p6_overlay.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;             /* 0x1B */
} Ovl9125S0;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern void *D_01B00460;
extern u8 D_01B00830[];
extern Ovl9125S0 D_01B00848;
extern u8 D_01B00868[];
extern u8 D_01B009A0[];
extern HeapMgr D_01B0B000;
extern HeapCfg *D_01B0B02C;
extern u8 D_01B69B80[];
extern u8 D_01C69B80[];

extern void ego_targets_init_battle(void);
extern void EgoTaskTag_init(void *);
extern void func_01B01DA8(void *);
extern void elemental_spell_ego_scene_init(void *);

static __inline__ void call_9f60(void *a0)
{
    void *m[1];
    m[0] = a0;
    EgoTaskTag_init(m);
}

int ego_effect_init_with_stream_1m(void)
{
    void *m0[2];

    ego_targets_init_battle();
    D_01B0004C = D_01C69B80;

    call_9f60(D_01B00830);

    m0[0] = &D_01B00848;
    m0[1] = 0;
    func_01B01DA8(m0);
    D_01B00848.b1B = 1;

    m0[0] = D_01B00868;
    m0[1] = 0;
    func_01B01DA8(m0);

    op_oef2_set2(D_01B00460);
    D_01B0B02C = P8ParticleConfig(D_01B00460, 0);
    _pppInitData(D_01B0B02C, &D_01B00050);
    pppInitEnv(&D_01B0B000, D_01B0B02C, D_01B69B80, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B00460, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B00460, 0, 1000, 2);
    op_oef2_stream_cue(op_oef2_a_get(D_01B00460, 6, 1), 0, 2);
    elemental_spell_ego_scene_init(D_01B009A0);
    return 0;
}
