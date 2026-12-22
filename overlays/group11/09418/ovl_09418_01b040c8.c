#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x110];
    u32 state110;
} OvlA_09418_01b040c8;


extern void func_01B03C58(void *);

void func_01B040C8(OvlA_09418_01b040c8 *a0) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg;

    arg.p00 = a0;
    arg.p04 = func_01B03C58;
    arg.p08 = a0;
    EgoTask_init(&arg);

    arg.p00 = &D_01B00B40;
    arg.p04 = a0;
    EgoTaskTag_push_back(&arg);

    a0->state110 = 0;
}
