#include "ffx/particle_step.h"
/* EE battle-effect overlay 09531: byte-exact C.
 * .text 0x01B00A40..0x01B00E74 (4 functions).
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern T6_PrOps D_01B00040[];
extern TtEnt D_01B00400[];
extern TtEnt D_01B00418[];
extern float D_01B00430[4];
extern void *D_01B00454;
extern void *D_01B0045C;
extern u8 *D_01B00460;
extern HeapCfg *D_01B00468;
extern HeapMgr D_01B00470;
extern Slot80 D_01B00520;
extern TtRing D_01B00640;
extern TtRing D_01B00750;
extern float D_01B00860;
extern float D_01B00870[4];
extern float D_01B00880;
extern char D_01B01530[];
extern char D_01B01548[];
extern char D_01B01560[];
extern char D_01B01570[];
extern char D_01B01580[];
extern u8 D_01B015F0[];
extern u8 D_01B39EE0[];


void *AtelGetCharHandleFromBindPC2(int a);

float vec3_normalize_len(float *v);
int func_01B01190(char *fmt, ...);
void func_01B011C0(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

int besaid_swim_wake_start(void)
{
    func_01B01190(D_01B01530, D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00470;
    _pppStartPart(&D_01B00520, 0x1000, PARTICLE_PART(D_01B00468->parts, 0), 1);
    D_01B00520.pose.position.x = 0.0f;
    D_01B00520.pose.position.y = 0.0f;
    D_01B00520.pose.position.z = 0.0f;
    D_01B00520.pose.position.w = 1.0f;
    D_01B00520.pose.angles[0] = 0;
    D_01B00520.pose.angles[1] = 0x8000;
    D_01B00520.pose.angles[2] = 0;
    D_01B00520.pose.angles[3] = 1;
    D_01B00860 = 0.7f;
    D_01B00870[0] = -206.43983f;
    D_01B00870[1] = -6.149711f;
    D_01B00870[2] = -87.749146f;
    D_01B00870[3] = 0.0f;
    vec3_normalize_len(D_01B00430);
    D_01B00880 = 5.0f;
    return 1;
}

int besaid_swim_wake_update(void)
{
    float s;
    D_01B00870[0] += D_01B00430[0] * D_01B00880;
    D_01B00870[2] += D_01B00430[2] * D_01B00880;
    D_01B00880 += 0.4f;
    D_01B00520.pose.position.x = D_01B00870[0];
    D_01B00520.pose.position.z = D_01B00870[2];
    D_01B00520.pose.position.y = -3.0f;
    D_01B00860 += 0.051999997f;
    s = D_01B00860 * 0.03125f;
    D_01B00520.pose.scale[0] = s;
    D_01B00520.pose.scale[1] = s;
    D_01B00520.pose.scale[2] = s;
    D_01B00520.pose.scale[3] = 1.0f;
    pppSetMatrix(&D_01B00520);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00470;
    if (_pppRunPart(&D_01B00520, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00470;
        _pppAllFreePObject(&D_01B00520);
        g_PppCurrentHeapMgr = &D_01B00470;
        _pppStartPart(&D_01B00520, 0x1000, PARTICLE_PART(D_01B00468->parts, 0), 1);
    }
    return 1;
}

int besaid_swim_wake_end(void)
{
    g_PppCurrentHeapMgr = &D_01B00470;
    _pppAllFreePObject(&D_01B00520);
    func_01B01190(D_01B01548, D_01B00458);
    return 1;
}

int func_01B00D08(void)
{
    return 1;
}

int besaid_swim_init(int a0)
{
    func_01B01190(D_01B01560);
    D_01B0044C = a0;
    D_01B00460 = D_01B39EE0;
    D_01B00464 = D_01B00460 + 0x80000;
    D_01B0045C = D_01B015F0;
    op_oef2_set2(D_01B015F0);
    op_oef2_tex_clut_cue_multi(D_01B0045C, 0, 0x3E8, 0x2000);
    D_01B00468 = op_oef2_a_get(D_01B0045C, 8, 0);
    _pppInitData(D_01B00468, D_01B00040);
    pppInitEnv(&D_01B00470, D_01B00468, D_01B00460, 0x80000);
    BindParticleResources(&D_01B00470, D_01B00468);
    timed_effect_ring_init(&D_01B00640, D_01B00418, 1);
    timed_effect_ring_init(&D_01B00750, D_01B00400, 1);
    D_01B00454 = AtelGetCharHandleFromBindPC2(0);
    if (D_01B00454 == 0) {
        func_01B011C0(D_01B01570);
    }
    D_01B00450 = AtelGetCharHandleFromBindPC2(0x15);
    if (D_01B00450 == 0) {
        func_01B011C0(D_01B01580);
    }
    return 1;
}
