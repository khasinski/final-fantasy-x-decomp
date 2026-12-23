/* Battle-effect overlay 09705: 0x01B02A10..0x01B02B7C */
#include "particle_runtime.h"
#include "externs.h"

extern float D_01B008B0[][4];
extern float D_01B00990[][4];
extern HeapCfg *D_01B01064;
extern HeapMgr D_01B01068;
extern Slot80 D_01B011A0[];
extern char D_01B03BB0[];

void sceVu0CopyVector(float *, float *);
int celestial_mirror_find_active_slot(void);
int func_01B03748(char *, ...);
void func_01B03778(char *);

int celestial_mirror_sparkle_init(Slot80 *p)
{
    int idx;
    int slot;

    func_01B03748(D_01B03BB0, D_01B012A0);
    idx = p - D_01B011A0;
    g_PppCurrentHeapMgr = &D_01B01068;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B01064->parts, 2), 1);
    slot = celestial_mirror_find_active_slot();
    if (slot == -1) {
        func_01B03778(D_01B03B28);
    }
    if (idx == 0) {
        sceVu0CopyVector(&p->pose.position.x, D_01B008B0[slot]);
    } else {
        sceVu0CopyVector(&p->pose.position.x, D_01B00990[slot]);
    }
    if ((u32)(slot - 2) < 4) {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = -0x4000;
        p->pose.angles[3] = 1;
    } else if ((u32)(slot - 12) < 2) {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x4718;
        p->pose.angles[2] = 0x4718;
        p->pose.angles[3] = 1;
    } else {
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
    }
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
