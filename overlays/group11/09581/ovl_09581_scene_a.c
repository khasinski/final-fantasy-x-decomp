#include "ffx/particle_step.h"
/* EE battle-effect overlay 09581: byte-exact C.
 * .text 0x01B007B0..0x01B00BD4, .rodata 0x01B012F8.
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern int D_01B004C8[];
extern float D_01B00500[][4];
extern HeapCfg *D_01B0053C;
extern HeapMgr D_01B00540;
extern Slot80 D_01B00570[];
extern int D_01B00694;
extern char D_01B01300[];
extern char D_01B01310[];


int func_01B00F88(char *fmt, ...);

int func_01B007B0(void)
{
    return 1;
}

void home_pyreflies_lerp_origin(void)
{
    D_01B00500[0][0] = (float)((double)D_01B00500[0][0] + (double)(D_01B00500[1][0] - D_01B00500[0][0]) * 0.2);
    D_01B00500[0][1] = (float)((double)D_01B00500[0][1] + (double)(D_01B00500[1][1] - D_01B00500[0][1]) * 0.2);
    D_01B00500[0][2] = (float)((double)D_01B00500[0][2] + (double)(D_01B00500[1][2] - D_01B00500[0][2]) * 0.2);
}

void home_pyreflies_part_start(Slot80 *p)
{
    float s;
    g_PppCurrentHeapMgr = &D_01B00540;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0053C->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * (0.1f - 0.07f) + 0.07f;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
}

int home_pyreflies_slot_start(int *arg)
{
    /* DEBT(PADDING): unused local matching original 0x80 stack frame. */
    float pad[16];
    int idx;
    (void)pad;
    func_01B00F88(D_01B01300);
    idx = arg - D_01B004C8;
    home_pyreflies_part_start(&D_01B00570[idx]);
    D_01B00500[idx][0] *= 10.0f;
    D_01B00500[idx][1] *= -10.0f;
    D_01B00500[idx][2] *= -10.0f;
    sceVu0CopyVector(&D_01B00570[idx].pose.position.x, D_01B00500[idx]);
    return 1;
}

int home_pyreflies_part_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00540;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00540;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00540;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B0053C->parts, 0), 1);
    }
    return 1;
}

int home_pyreflies_slot_update(int *arg)
{
    int idx = arg - D_01B004C8;
    home_pyreflies_part_update(&D_01B00570[idx]);
    return 1;
}

int home_pyreflies_slot_end(int *arg)
{
    int idx;
    func_01B00F88(D_01B01310, D_01B00694);
    idx = arg - D_01B004C8;
    g_PppCurrentHeapMgr = &D_01B00540;
    _pppAllFreePObject(&D_01B00570[idx]);
    return 1;
}
