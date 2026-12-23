#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
#include "vu0_overlay.h"
typedef struct PPool_09521_main3 {
    u8 data[0x70];
} PPool_09521_main3;

extern void *g_pppPacketPtr;

extern void *D_01B00500;
extern u8 D_01B009D0[];

extern PPool_09521_main3 D_01B18100[2];

extern char D_01B1B108[];

int func_01B1A348(char *, ...);
void anim_particle_pool_update(void *);
void *anim_particle_pool_draw(void *, void *, void *, float);
int timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);

void besaid_splash_busy_wait_delay(void)
{
    int i;

    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
    i = 1000000;
    do { i--; MIPS_NOP(); } while (i != 0);
}

int besaid_splash_effect_update(void)
{
    int i;

    if (Sg_GetCurExecFrames() == 0 || D_01B004F0 == 0) {
        return 0;
    }
    g_pppPacketPtr = D_01B004F8;
    D_01B00500 = D_01B004FC;
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(D_01B181F0);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(D_01B18300);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_update(D_01B18410);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_update(D_01B18520);
    }
    if (AtelGetEffectFlag(5) != 0) {
        if (timed_effect_ring_update(D_01B18630) == 0) {
            func_01B1A348(D_01B1B108, D_01B181E8);
            MsEffectTerminate(D_01B00504);
            return 1;
        }
    }
    if (AtelGetEffectFlag(6) != 0) {
        timed_effect_ring_end_quiet(D_01B18630);
        func_01B1A348(D_01B1B108, D_01B181E8);
        MsEffectTerminate(D_01B00504);
        return 1;
    }
    for (i = 0; i < 2; i++) {
        anim_particle_pool_update(&D_01B18100[i]);
        D_01B00500 = anim_particle_pool_draw(&D_01B18100[i], D_01B009D0, D_01B00500, 0.0f);
    }
    D_01B181E8++;
    return 1;
}
