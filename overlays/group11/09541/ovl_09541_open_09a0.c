#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09541
 * .text: 0x01B009A0..0x01B00AD4 (1 function).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040[];
extern u8 D_01B00388[];
extern u8 *D_01B003C8;
extern u8 *D_01B003CC;
extern void *D_01B003D0;
extern void *D_01B003D4;
extern HeapCfg *D_01B003D8;
extern HeapMgr D_01B003E0;
extern char D_01B02318[];
extern char D_01B02328[];
extern u8 D_01B03480[];
extern u8 D_01B163E0[];

extern void func_01B010B8(const char *);
extern void func_01B010E8(const char *);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int bevelle_transform_init(void *arg)
{
    HeapCfg *c;

    func_01B010B8(D_01B02318);
    D_01B003C8 = D_01B163E0;
    D_01B003CC = D_01B003C8 + 0x80000;
    D_01B003D4 = D_01B03480;
    D_01B003D0 = arg;
    op_oef2_set2(D_01B003D4);
    op_oef2_tex_clut_cue_multi(D_01B003D4, 0, 0x3E8, 0x2000);
    D_01B003D8 = P8ParticleConfig(D_01B003D4, 0);
    _pppInitData(D_01B003D8, D_01B00040);
    pppInitEnv(&D_01B003E0, D_01B003D8, D_01B003C8, 0x80000);
    c = D_01B003D8;
    BindParticleResources(&D_01B003E0, c);
    timed_effect_ring_init(D_01B004B0, D_01B00388, 2);
    D_01B00494 = AtelGetCharHandleFromBindPC2(7);
    if (D_01B00494 == 0) {
        func_01B010E8(D_01B02328);
    }
    return 1;
}
