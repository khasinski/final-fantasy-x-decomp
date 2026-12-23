#include "particle_runtime.h"
#include "common.h"
#include "ffx/oef2_sound.h"

extern Oef2SoundCue *D_01B007F8;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern float D_01B009C0[4];

void sceVu0CopyVector(void *, void *);

s32 doom_finger_beam_part0_init(Slot80 *s0) {
    float v[4];
    float s;

    {
        DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), D_01B007FC->parts);
        g_PppCurrentHeapMgr = &D_01B00800;
        _pppStartPart(s0, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    }
    s = D_01B007A0;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = s;
    s0->pose.scale[1] = s;
    s0->pose.scale[2] = s;
    s0->pose.scale[3] = 1.0f;
    sceVu0CopyVector(v, D_01B009C0);
    v[1] = D_01B009C0[1] + D_01B007A4 * D_01B00798;
    op_oef2_se_3d_on(D_01B007F8, v, 256);
    return 1;
}
