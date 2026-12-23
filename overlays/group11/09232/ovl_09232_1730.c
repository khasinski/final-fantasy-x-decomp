#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"

extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern Oef2SoundCue *D_01B007F8;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern float D_01B009D0[4];


s32 doom_finger_beam_part0_init(Slot80 *s0) {
    float pos[4];
    /* DEBT(REG): retain the configuration in a2 until the part table load. */
    register HeapCfg *cfg __asm__("$6") = D_01B00800;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&D_01B00808);
    _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    s0->pose.angles[0] = 0;
    f = D_01B007A0;
    s0->pose.scale[3] = 1.0f;
    s0->pose.angles[3] = 1;
    s0->pose.scale[2] = s0->pose.scale[1] = s0->pose.scale[0] = f;
    s0->pose.angles[2] = 0;
    s0->pose.angles[1] = 0;
    sceVu0CopyVector(pos, D_01B009D0);
    pos[1] = D_01B009D0[1] + D_01B007A4 * D_01B00798;
    op_oef2_se_3d_on(D_01B007F8, pos, 0x100);
    return 1;
}
