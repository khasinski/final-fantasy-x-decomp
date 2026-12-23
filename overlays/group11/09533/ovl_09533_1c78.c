#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapCfg *D_01B006C8;
extern HeapMgr D_01B006D0;
extern Slot80 D_01B00A80[];
struct Chr;
struct Vec4;
extern struct Chr *D_01B00DB0;
extern struct Chr *D_01B00DB4;
extern int D_01B00E60;
extern char D_01B037E8[];
extern char D_01B03800[];


extern int func_01B02BC0(char *, ...);
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int ss_liki_dolphin_init(Slot80 *p)
{
    func_01B02BC0(D_01B037E8, D_01B00E60);
    g_PppCurrentHeapMgr = &D_01B006D0;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B006C8->parts, 3), 1);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.025f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int ss_liki_dolphin_update(Slot80 *p)
{
    if (g_pppUpdatePaused == 0) {
        if (p - D_01B00A80 == 0) {
            Ch_ElemGetPos(D_01B00DB0, 7, 0, (struct Vec4 *)&p->pose.position.x);
        } else {
            Ch_ElemGetPos(D_01B00DB4, 7, 0, (struct Vec4 *)&p->pose.position.x);
        }
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B006D0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_dolphin_close(Slot80 *p)
{
    func_01B02BC0(D_01B03800, D_01B00E60);
    g_PppCurrentHeapMgr = &D_01B006D0;
    _pppAllFreePObject(p);
    return 1;
}
