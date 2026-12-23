#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09583
 * .text: 0x01B00FB8..0x01B013B0 (6 functions: two ppp part init/run/free triples).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"

extern T6_PrOps D_01B004A0[];
extern void *D_01B00BAC;
extern void *D_01B00BB8;
extern HeapCfg *D_01B00BBC;
extern HeapCfg *D_01B00BC0;
extern HeapMgr D_01B00BC8;
extern Slot80 D_01B00D00;
extern int D_01B00D84;
extern int D_01B00E98;
extern char D_01B01B28[];
extern char D_01B01B40[];
extern char D_01B01B58[];
extern char D_01B01B70[];
extern u8 D_01B30E00[];

extern int func_01B017B8(char *, ...);
extern void op_oef2_tex_clut_cue_trans(int);

int func_01B00FB0(void)
{
    return 1;
}

void evrae_pyreflies_part0_start(Slot80 *o)
{
    func_01B017B8(D_01B01B28, D_01B00D84);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B00BBC->parts, 0), 1);
    o->pose.position.x = 977.0f;
    o->pose.position.y = -31.0f;
    o->pose.position.z = -1463.5f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0x8400;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.0625f;
    o->pose.scale[1] = 0.0625f;
    o->pose.scale[2] = 0.0625f;
    o->pose.scale[3] = 1.0f;
}

int evrae_pyreflies_part0_update(Slot80 *o)
{
    pppSetMatrix(o);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        return 0;
    }
    return D_01B00E98 != 0x1F;
}

int evrae_pyreflies_part0_end(Slot80 *o)
{
    func_01B017B8(D_01B01B40, D_01B00D84);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    _pppAllFreePObject(o);
    return 1;
}

void evrae_pyreflies_part1_start(void)
{
    HeapCfg *c;

    func_01B017B8(D_01B01B58, D_01B00D84);
    D_01B00BB8 = D_01B30E00;
    op_oef2_set2(D_01B30E00);
    op_oef2_tex_clut_cue_multi(D_01B00BB8, 0, 0x3E8, 0x2000);
    op_oef2_tex_clut_cue_trans(0x2000);
    D_01B00BC0 = P8ParticleConfig(D_01B00BB8, 0);
    _pppInitData(D_01B00BC0, D_01B004A0);
    pppInitEnv(&D_01B00BC8, D_01B00BC0, D_01B00BAC, 0x80000);
    c = D_01B00BC0;
    BindParticleResources(&D_01B00BC8, c);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    _pppStartPart(&D_01B00D00, 0x1000, PARTICLE_PART(c->parts, 0), 1);
    D_01B00D00.pose.position.x = 1153.0f;
    D_01B00D00.pose.position.y = -30.0f;
    D_01B00D00.pose.position.z = -1444.0f;
    D_01B00D00.pose.position.w = 1.0f;
    D_01B00D00.pose.angles[0] = 0;
    D_01B00D00.pose.angles[1] = 0;
    D_01B00D00.pose.angles[2] = 0;
    D_01B00D00.pose.angles[3] = 1;
    D_01B00D00.pose.scale[0] = 0.1f;
    D_01B00D00.pose.scale[1] = 0.1f;
    D_01B00D00.pose.scale[2] = 0.1f;
    D_01B00D00.pose.scale[3] = 1.0f;
}

int evrae_pyreflies_part1_update(void)
{
    pppSetMatrix(&D_01B00D00);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    return _pppRunPart(&D_01B00D00, PARTICLE_STEP_CALLBACKS) == 0;
}

int evrae_pyreflies_part1_end(void)
{
    func_01B017B8(D_01B01B70, D_01B00D84);
    g_PppCurrentHeapMgr = &D_01B00BC8;
    _pppAllFreePObject(&D_01B00D00);
    return 1;
}
