#include "particle_runtime.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern Slot80 D_01B00AA0[];
extern int D_01B01058;
extern char D_01B04168[];

extern int func_01B03408(char *, ...);

void geosgano_escape_s2_splash_init(Slot80 *p)
{
    func_01B03408(D_01B04168, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007E0->parts, 1), 1);
    if (p - D_01B00AA0 == 0) {
        p->pose.position.x = 10.0f;
        p->pose.position.y = -14.99999142f;
        p->pose.position.z = 73.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01549699996f;
        p->pose.scale[3] = 1.0f;
    } else if (p - D_01B00AA0 == 1) {
        p->pose.position.x = 4.0f;
        p->pose.position.y = -14.99999142f;
        p->pose.position.z = 54.0f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.02749699913f;
        p->pose.scale[3] = 1.0f;
    } else if (p - D_01B00AA0 == 2) {
        p->pose.position.x = -3.900002003f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 9.599928856f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = -0x5000;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03449700028f;
        p->pose.scale[3] = 1.0f;
    } else if (p - D_01B00AA0 == 3) {
        p->pose.position.x = 11.09999466f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 20.29986572f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03749699891f;
        p->pose.scale[3] = 1.0f;
    } else if (p - D_01B00AA0 == 4) {
        p->pose.position.x = 11.09999466f;
        p->pose.position.y = -15.09998035f;
        p->pose.position.z = 20.29986572f;
        p->pose.position.w = 1.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.03749699891f;
        p->pose.scale[3] = 1.0f;
    }
}
