#include "particle_runtime.h"
#include "ovl_resident.h"

extern const float D_01B00970;
extern HeapCfg *D_01B009D0;
extern HeapMgr D_01B009D8;
extern u8 D_01B01010[];
extern int D_01B011F0;


int mega_death_flash_part4_init(Slot80 *a0)
{
    HeapCfg *cfg = D_01B009D0;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float f;

    SelectParticleHeap(&D_01B009D8);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[4]), 1);
    sceVu0CopyVector(&a0->pose.position.x, D_01B01010);
    a0->pose.angles[0] = 0;
    f = D_01B00970;
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    ((volatile Slot80 *)a0)->pose.angles[1] = 0;
    ((volatile Slot80 *)a0)->pose.angles[3] = 1;
    ((volatile Slot80 *)a0)->pose.angles[2] = 0;
    ((volatile Slot80 *)a0)->pose.scale[3] = 1.0f;
    ((volatile Slot80 *)a0)->pose.scale[2] = f; /* DEBT(FAKE): volatile cast steers store order */
    ((volatile Slot80 *)a0)->pose.scale[0] = f;
    /* DEBT(ORDER): Keep f, a0->pose.scale[0] live across the preceding stores. */
    __asm__("" : "+f"(f));
    a0->pose.scale[1] = f;
    D_01B011F0 = 0x80;
    return 1;
}
