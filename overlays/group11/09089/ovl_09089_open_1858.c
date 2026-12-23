#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01858..0x01B019F4 (1 function).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern T6_PrOps D_01B00040[];
extern u8 D_01B00550[];
extern u8 D_01B00568[];
extern u8 D_01B00580[];
extern u8 D_01B00598[];
extern u8 *D_01B005E4;
extern u8 *D_01B005E8;
extern int D_01B005EC;
extern void *D_01B005F0;
extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern void *D_01B008B4;
extern void *D_01B008B8;
extern u8 D_01B00908[];
extern u8 D_01B00A18[];
extern u8 D_01B00B28[];
extern u8 D_01B00C38[];
extern char D_01B02C18[];
extern char D_01B02C28[];
extern u8 D_01B02D30[];
extern u8 D_01B57E90[];

extern void func_01B020A0(const char *);
extern void func_01B020D0(const char *);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int spring_effect_init(int arg)
{
    HeapCfg *c;

    func_01B020A0(D_01B02C18);
    D_01B005E4 = D_01B57E90;
    D_01B005E8 = D_01B005E4 + 0x80000;
    D_01B005F0 = D_01B02D30;
    D_01B005EC = arg;
    op_oef2_set2(D_01B005F0);
    op_oef2_tex_clut_cue_multi(D_01B005F0, 0, 0x3E8, 0x2000);
    D_01B005F4 = P8ParticleConfig(D_01B005F0, 0);
    _pppInitData(D_01B005F4, D_01B00040);
    pppInitEnv(&D_01B005F8, D_01B005F4, D_01B005E4, 0x80000);
    c = D_01B005F4;
    BindParticleResources(&D_01B005F8, c);
    timed_effect_ring_init(D_01B00908, D_01B00550, 1);
    timed_effect_ring_init(D_01B00A18, D_01B00568, 1);
    timed_effect_ring_init(D_01B00B28, D_01B00580, 1);
    timed_effect_ring_init(D_01B00C38, D_01B00598, 2);
    D_01B008B4 = AtelGetCharHandleFromBindPC2(1);
    if (D_01B008B4 == 0) {
        func_01B020D0(D_01B02C28);
    }
    D_01B008B8 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B008B8 == 0) {
        func_01B020D0(D_01B02C28);
    }
    return 1;
}
