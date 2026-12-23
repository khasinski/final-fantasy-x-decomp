#include "particle_step.h"
/* Battle-effect overlay 09584: 0x01B010D8..0x01B01554 */
#include "particle_runtime.h"
#include "ffx/chr_shade.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"

extern HeapCfg *D_01B00920;
extern HeapMgr D_01B00928;
extern Slot80 D_01B00C60[];
extern char D_01B02788[];
extern char D_01B027A0[];
extern char D_01B027B0[];
extern char D_01B027C8[];
extern char D_01B027E0[];

int func_01B023F0(char *, ...);
void timed_effect_ring_update(void *);

void seymour_pyrefly_chr_fadeout_init(struct Chr **p)
{
    func_01B023F0(D_01B02788, D_01B00D60);
    Ch_SetTransparent(*p, 0.0f, 0x14);
}

int seymour_pyrefly_bghide_init(void)
{
    func_01B023F0(D_01B027A0, D_01B00D60);
    yiRenderDisable(1);
    return 1;
}

int func_01B01150(void)
{
    return 1;
}

int seymour_pyrefly_bghide_close(void)
{
    func_01B023F0(D_01B027B0, D_01B00D60);
    yiRenderEnable(1);
    return 1;
}

void seymour_pyrefly_before_ot_cb(void *arg0, void *arg1)
{
    g_pppPacketPtr = D_01B00910;
    timed_effect_ring_update(D_01B00DA0);
}

int seymour_pyrefly_dark_init(Slot80 *p)
{
    int i;

    func_01B023F0(D_01B027A0, D_01B00D60);
    g_PppCurrentHeapMgr = &D_01B00928;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 6), 1);
    p->pose.position.x = 0.200000003f;
    p->pose.position.y = -30.3999977f;
    p->pose.position.z = 139.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.175595999f;
    p->pose.scale[3] = 1.0f;
    for (i = 0; i < 9; i++) {
        Ch_DrawSetSituation(D_01B00D68[i], 1);
    }
    return 1;
}

int seymour_pyrefly_dark_update(Slot80 *p)
{
    func_002DA610(0, 0);
    op_zbuf_fill(0);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00928;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        Ch_DrawMainSituation(1);
        return 0;
    }
    Ch_DrawMainSituation(1);
    return 1;
}

int seymour_pyrefly_dark_close(Slot80 *p)
{
    int i;

    func_01B023F0(D_01B027C8, D_01B00D60);
    for (i = 0; i < 9; i++) {
        Ch_DrawSetSituation(D_01B00D68[i], 0);
    }
    g_PppCurrentHeapMgr = &D_01B00928;
    _pppAllFreePObject(p);
    return 1;
}

int seymour_pyrefly_seymour_init(Slot80 *p)
{
    func_01B023F0(D_01B027E0, D_01B00D60);
    if (p - D_01B00C60 == 0) {
        g_PppCurrentHeapMgr = &D_01B00928;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 3), 1);
        p->pose.position.x = -0.799998999f;
        p->pose.position.y = -1.99999702f;
        p->pose.position.z = 135.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0985959992f;
        p->pose.scale[3] = 1.0f;
    } else {
        g_PppCurrentHeapMgr = &D_01B00928;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00920->parts, 4), 1);
        p->pose.position.x = -0.799998999f;
        p->pose.position.y = -35.3996506f;
        p->pose.position.z = 135.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0795959979f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}
