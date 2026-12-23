/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B00E00..0x01B00ED8 (1 function).
 */
#include "particle_runtime.h"

extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern Slot80 D_01B007B0[];
extern int D_01B008B0;
extern char D_01B02B60[];

extern void func_01B020A0(const char *, int);

int spring_hamon2_init(Slot80 *o)
{
    func_01B020A0(D_01B02B60, D_01B008B0);
    g_PppCurrentHeapMgr = &D_01B005F8;
    _pppStartPart(o, 0x1000, PARTICLE_PART(D_01B005F4->parts, 13), 1);
    o->pose.position.x = 0.0f;
    o->pose.position.y = 0.0f;
    o->pose.position.z = 0.0f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    if (o - D_01B007B0 == 0) {
        o->pose.scale[0] = 0.0762439966f;
        o->pose.scale[1] = 0.0762439966f;
        o->pose.scale[2] = 0.0762439966f;
        o->pose.scale[3] = 1.0f;
    } else {
        o->pose.scale[0] = 0.0609951988f;
        o->pose.scale[1] = 0.0609951988f;
        o->pose.scale[2] = 0.0609951988f;
        o->pose.scale[3] = 1.0f;
    }
    return 1;
}
