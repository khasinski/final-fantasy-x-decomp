#include "particle_runtime.h"

extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern Slot80 D_01B00AB0[];
extern int D_01B01258;
extern char D_01B044F8[];

int func_01B03858(char *, ...);
int func_002EFD78(void);

void geosgano_fallrock_init(Slot80 *p)
{
    int idx = p - D_01B00AB0;

    func_01B03858(D_01B044F8, D_01B01258);
    if (idx == 0) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 7), 1);
        p->pose.position.x = -37.05632782f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 55.41827393f;
        p->pose.position.w = 1.0f;
    } else if (idx == 1) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 8), 1);
        p->pose.position.x = 52.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 108.4182739f;
        p->pose.position.w = 1.0f;
    } else if (idx == 2) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 9), 1);
        p->pose.position.x = 44.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 53.41827393f;
        p->pose.position.w = 1.0f;
    } else if (idx == 3) {
        g_PppCurrentHeapMgr = &D_01B00880;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00878->parts, 7), 1);
        p->pose.position.x = 39.94366837f;
        p->pose.position.y = -122.0f;
        p->pose.position.z = 125.4182739f;
        p->pose.position.w = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.03f + 0.07f;
    p->pose.scale[3] = 1.0f;
}
