#include "common.h"

extern void EgoListItm_unlink(void *);

typedef struct {
    void *f0;
    u8 *f4;
} Arg2698;

void meteor_decal_wait_task(Arg2698 *arg) {
    u8 *s = arg->f4;

loop:
    switch (*(u32 *)(s + 0x18)) {
    case 0:
        *(s32 *)(s + 0x40) = 90;
        *(u32 *)(s + 0x18) += 1;
        break;
    case 1:
        if (*(s32 *)(s + 0x40) > 0) {
            break;
        }
        *(u32 *)(s + 0x18) = 10000;
        goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000: {
        void *p = arg->f0;
        EgoListItm_unlink(&p);
        break;
    }
    }
    *(s32 *)(s + 0x40) -= 1;
}
