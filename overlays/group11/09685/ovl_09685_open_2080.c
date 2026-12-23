#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B02080..0x01B02250 (1 function).
 */
#include "particle_runtime.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps D_01B00040[];
extern u8 D_01B00338[];
extern u8 D_01B00368[];
extern u8 *D_01B00458;
extern u8 *D_01B0045C;
extern u8 *D_01B00460;
extern u8 *D_01B00468;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern u8 *D_01B00DF0;
extern char D_01B044A0[];
extern char D_01B044B0[];
extern char D_01B044C0[];
extern char D_01B044D8[];
extern char D_01B044F0[];
extern u8 D_01B05770[];
extern u8 D_01B4F690[];

extern void jecht_shot_window_before_wot_cb(void *arg0, void *arg1);
extern void func_01B02910(const char *, ...);
extern void timed_effect_ring_init(void *, void *, int);

int jecht_shot_effect_init(void *arg)
{
    HeapCfg *c;

    func_01B02910(D_01B044A0);
    D_01B00458 = D_01B4F690;
    D_01B0045C = D_01B00458 + 0x80000;
    D_01B00460 = D_01B0045C + 0x80000;
    D_01B00468 = D_01B00460 + 0x80000;
    func_01B02910(D_01B044B0, D_01B00458);
    func_01B02910(D_01B044C0, D_01B0045C);
    func_01B02910(D_01B044D8, D_01B00460);
    func_01B02910(D_01B044F0, D_01B00468);
    D_01B00DF0 = D_01B00468;
    D_01B0046C = arg;
    D_01B00470 = D_01B05770;
    op_oef2_set2(D_01B00470);
    op_oef2_tex_clut_cue_multi(D_01B00470, 0, 0x3E8, 0x2000);
    D_01B00474 = P8ParticleConfig(D_01B00470, 0);
    _pppInitData(D_01B00474, D_01B00040);
    pppInitEnv(&D_01B00478, D_01B00474, D_01B00458, 0x80000);
    c = D_01B00474;
    BindParticleResources(&D_01B00478, c);
    timed_effect_ring_init(D_01B00F98, D_01B00338, 2);
    timed_effect_ring_init(D_01B010A8, D_01B00368, 1);
    D_01B00E74 = op_func_before_wot_set(jecht_shot_window_before_wot_cb, 0, 0, 0);
    op_wot_triger(1);
    return 1;
}
