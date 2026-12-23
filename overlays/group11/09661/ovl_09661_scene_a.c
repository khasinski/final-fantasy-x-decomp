#include "ffx/particle_step.h"
/* EE battle-effect overlay 09661: byte-exact C.
 * .text 0x01B008A0..0x01B00BB4.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern u8 *D_01B005BC;
extern u8 *D_01B005C0;
extern int D_01B005C4;
extern Oef2Hdr *D_01B005C8;
extern HeapCfg *D_01B005CC;
extern HeapMgr D_01B005D0;
extern char D_01B01548[];
extern void *D_01B00780;
extern char D_01B01580[];
void *AtelGetCharHandleFromBindPC2(int);
extern int D_01B00784;
extern TtRing D_01B00788;
extern TtEnt D_01B00568[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01600[];
extern u8 D_01B30F20[];
extern char D_01B01558[];
extern char D_01B01570[];


int func_01B011C0(char *fmt, ...);
void func_01B011F0(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int dome_death_dissolve_init(Slot80 *p)
{
    func_01B011C0(D_01B01548, D_01B00784);
    g_PppCurrentHeapMgr = &D_01B005D0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005CC->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 9.999999974752427e-07f;
    p->pose.position.z = 9.799854278564453f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.09459800273180008f;
    p->pose.scale[1] = 0.09459800273180008f;
    p->pose.scale[2] = 0.09459800273180008f;
    p->pose.scale[3] = 1.0f;
}

int dome_death_dissolve_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005D0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B005D0;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B005D0;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B005CC->parts, 0), 1);
    }
    return 1;
}

int dome_death_dissolve_close(Slot80 *p)
{
    func_01B011C0(D_01B01558, D_01B00784);
    g_PppCurrentHeapMgr = &D_01B005D0;
    _pppAllFreePObject(p);
    return 1;
}

int dome_death_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B011C0(D_01B01570);
    base = D_01B30F20;
    D_01B005BC = base;
    D_01B005C0 = base + 0x80000;
    D_01B005C4 = a;
    D_01B005C8 = (Oef2Hdr *)D_01B01600;
    op_oef2_set2(D_01B005C8);
    op_oef2_tex_clut_cue_multi(D_01B005C8, 0, 1000, 0x2000);
    D_01B005CC = op_oef2_a_get(D_01B005C8, 8, 0);
    _pppInitData(D_01B005CC, D_01B00040);
    pppInitEnv(&D_01B005D0, D_01B005CC, D_01B005BC, 0x80000);
    c = D_01B005CC;
    BindParticleResources(&D_01B005D0, c);
    timed_effect_ring_init(&D_01B00788, D_01B00568, 3);
    D_01B00780 = AtelGetCharHandleFromBindPC2(5);
    if (D_01B00780 == 0) {
        func_01B011F0(D_01B01580);
    }
    return 1;
}
