#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B0044C;
extern void *D_01B00464;
extern void *D_01B00468;
extern int D_01B00730;
extern int D_01B00840;
extern int D_01B00950;
extern char D_01B02BC0[];
extern char D_01B02BD0[];
extern char D_01B02BE0[];
extern char D_01B02BF0[];

extern void *g_pppPacketPtr;

extern int func_01B01EB0(char *, ...);
extern void func_01B01F08(char *, ...);
extern void func_01B01F48(int, int);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);

int sahagin_eaten_effect_update(void)
{
    if (D_01B00448 == 0) {
        return 0;
    }
    g_pppPacketPtr = D_01B00464;
    D_01B0046C = D_01B00468;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B01F48(0x20, 0x1A);
        func_01B01F08(D_01B02BC0, D_01B00730);
        timed_effect_ring_update(&D_01B00730);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B01F48(0x20, 0x1B);
        func_01B01F08(D_01B02BD0, D_01B00840);
        timed_effect_ring_update(&D_01B00840);
    }
    if (AtelGetEffectFlag(2) != 0) {
        func_01B01F48(0x20, 0x1C);
        func_01B01F08(D_01B02BE0, D_01B00950);
        timed_effect_ring_update(&D_01B00950);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(&D_01B00730);
        timed_effect_ring_end(&D_01B00840);
        timed_effect_ring_end(&D_01B00950);
        func_01B01EB0(D_01B02BF0);
        MsEffectTerminate(D_01B0044C);
        return 1;
    }
    D_01B00458++;
    return 1;
}
