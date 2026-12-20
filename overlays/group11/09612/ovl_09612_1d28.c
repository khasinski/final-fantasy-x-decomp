#include "p8_motion.h"
#include "p9_vm.h"
#include "particle_part_scene.h"
#include "externs.h"

typedef unsigned int u128 __attribute__((mode(TI)));

extern PartScene9612 *D_01B0A568;
extern u8 *D_01B01874;
extern P9Vm D_01B0A488;
extern P9Vm D_01B0A4E8;
extern P8Motion D_01B0A548;

extern void func_01B07038(void);
extern s32 func_01B09260(P9Vm *);
extern int func_01B04E30(P8Motion *);
extern void func_01B02010(void);
extern void func_01B059D0(void *);

void func_01B01D28(void *a0) {
    PartScene9612 *s = D_01B0A568;
    s32 r;

    func_01B07038();
    D_01B01874 = D_01B0A56C;
    r = func_01B09260(&D_01B0A488);
    func_01B09260(&D_01B0A4E8);
    if (r == 0) {
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(s->vec14E0), "r"(s->vec1500) : "$7", "memory");
        func_01B04E30(&D_01B0A548);
        func_01B07860();
    } else {
        s->finished = 1;
        func_01B02010();
        func_01B059D0(a0);
    }
}
