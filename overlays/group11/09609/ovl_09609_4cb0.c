#include "scene.h"

extern s32 D_01B00CE0[];
extern float D_01B00CF0[];

void func_01B04CB0(TrailFlight *arg0, s32 arg1) {
    particle_mgr_start(&D_01B0DEB0, &arg0->moving, D_01B00CE0[arg1], 0, 0, 0, D_01B00CF0[arg1]);
}
