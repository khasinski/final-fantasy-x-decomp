#include "p8_particle_setup.h"
#include "particle_runtime.h"
/* Shared P6 -O2 init helper (hash cf2484, 276B). */
#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
extern EgoNode D_01B008B8;
extern EgoNode D_01B008D8;
extern struct EgoGroupEffect D_01B02580;
extern HeapMgr D_01B0CC90;
extern HeapCfg *D_01B0CCBC;
extern u8 D_01B4DB70[];
extern u8 D_01C4DB70[];

extern void func_01B02A60(void);
extern void func_01B02F38(struct EgoGroupEffect *);
extern void func_01B03A40(void *);
extern void EgoTaskTag_init(EgoTaskTag **);

int ego_effect_init(void)
{
    void *msg[2];
    EgoTaskTag *root;
    HeapCfg *p;

    func_01B02A60();
    D_01B0004C = D_01C4DB70;
    root = &D_01B008A0;
    EgoTaskTag_init(&root);

    msg[0] = &D_01B008B8;
    msg[1] = 0;
    func_01B03A40(msg);
    D_01B008B8.b1B = 1;

    msg[0] = &D_01B008D8;
    msg[1] = 0;
    func_01B03A40(msg);

    op_oef2_set2(D_01B004D8);
    p = P8ParticleConfig(D_01B004D8, 0);
    D_01B0CCBC = p;
    _pppInitData(p, &D_01B00050);
    pppInitEnv(&D_01B0CC90, D_01B0CCBC, D_01B4DB70, 0x100000);
    op_oef2_tex_clut_cue_multi(D_01B004D8, 0, 1000, 2);
    op_oef2_sound_cue_multi(D_01B004D8, 0, 1000, 2);
    func_01B02F38(&D_01B02580);
    return 0;
}
