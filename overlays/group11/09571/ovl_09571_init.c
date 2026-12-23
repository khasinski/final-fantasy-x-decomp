/* EE Battle-Effect Overlay: group 0x11, file 09571
 * .text: 0x01B007E0..0x01B00894 (1 function: ppp part init).
 */
#include "particle_runtime.h"

extern int D_01B005F8;
extern HeapCfg *D_01B00608;
extern HeapMgr D_01B00610;
extern Slot80 D_01B00640;
extern char D_01B01190[];

extern int func_01B00E20(char *, ...);

int celestial_sphere_part0_start(void)
{
    func_01B00E20(D_01B01190, D_01B005F8);
    g_PppCurrentHeapMgr = &D_01B00610;
    _pppStartPart(&D_01B00640, 0x1000, PARTICLE_PART(D_01B00608->parts, 0), 1);
    D_01B00640.pose.position.x = 0.0f;
    D_01B00640.pose.position.y = 0.0f;
    D_01B00640.pose.position.z = 0.0f;
    D_01B00640.pose.position.w = 1.0f;
    D_01B00640.pose.angles[0] = 0;
    D_01B00640.pose.angles[1] = 0;
    D_01B00640.pose.angles[2] = 0;
    D_01B00640.pose.angles[3] = 1;
    D_01B00640.pose.scale[0] = 0.14f;
    D_01B00640.pose.scale[1] = 0.14f;
    D_01B00640.pose.scale[2] = 0.14f;
    D_01B00640.pose.scale[3] = 1.0f;
    return 1;
}
