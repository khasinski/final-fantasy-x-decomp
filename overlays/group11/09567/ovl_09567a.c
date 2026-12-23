#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09567
 * Load base: 0x01B00000, .text: 0x01B01148..0x01B01D04
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapCfg *D_01B007A8;
extern HeapMgr D_01B007B0;
extern Slot80 D_01B00860[];
extern void *D_01B00DE4;
extern void *D_01B00DE0;
extern char D_01B01D10[];
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern int D_01B00760[];
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
extern int D_01B00DE8;


int func_01B019A0(char *fmt, ...);

extern float D_01B00F00[][4];

int func_01B00FB8(void)
{
    return 1;
}

void home_outside_part0_start(Slot80 *p)
{
    int index = p - D_01B00860;
    int i;
    g_PppCurrentHeapMgr = &D_01B007B0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007A8->parts, 0), 1);
    Ch_ElemGetPos(D_01B00DE4, D_01B00760[index], 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.013197f;
    p->pose.scale[1] = 0.013197f;
    p->pose.scale[2] = 0.013197f;
    p->pose.scale[3] = 1.0f;
    for (i = 0; i < 11; i++) {
        D_01B00F00[i][0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][1] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][2] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][3] = 1.0f;
    }
}

int home_outside_part0_update(Slot80 *p)
{
    int index = p - D_01B00860;
    Ch_ElemGetPos(D_01B00DE4, D_01B00760[index], 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B007B0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
int home_outside_part0_end(Slot80 *p)
{
    func_01B019A0(D_01B01D10, D_01B00DE8);
    g_PppCurrentHeapMgr = &D_01B007B0;
    _pppAllFreePObject(p);
    return 1;
}

void home_outside_part1_start(Slot80 *p)
{
    float s;
    g_PppCurrentHeapMgr = &D_01B007B0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007A8->parts, 1), 1);
    p->pose.position.x = 19.899818f;
    p->pose.position.y = -12.19992f;
    p->pose.position.z = 49.39981f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = (float)((double)((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f) * 0.037697 + 0.037697);
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 19.899818f, -12.19992f, 49.39981f, 1000.0f, 0xFF, 0, 0, 0);
    Ch_PLightSetEnable(D_01B00DE0, 1);
}
