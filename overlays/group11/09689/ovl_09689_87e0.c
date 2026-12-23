#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern void ego_death_burst_spawner_task(void *);

extern u8 D_01B009E0[];

typedef struct {
    void *a;
    void *b;
    void *c;
} Args3_09689_87e0;

void ego_death_burst_spawner_start(u8 *a0, void *a1) {
    float mat[16];
    float vec[4];
    Args3_09689_87e0 arg;
    s32 i;
    register u8 *sp_ __asm__("$29"); /* DEBT(REG): pin to match ee-gcc register allocation */

    {
        Args3_09689_87e0 *p = &arg;
        p->b = (void *)ego_death_burst_spawner_task;
        arg.a = a0 + 0x10;
        arg.c = a0;
        EgoTask_init(p);

        arg.a = D_01B009E0;
        arg.b = a0 + 0x10;
        EgoTaskTag_push_back(p);
    }

    for (i = 1; i >= 0; i--) {
        *(s32 *)(a0 + 0x58 + i * 0x2D0) = 20000;
    }

    {
        u8 *v0 = (u8 *)0x01B10000;
        float f0;
        float f1;
        void *a0p;
        f0 = 1.0f;
        __asm__ volatile("" : "+r"(sp_), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        f1 = *(float *)(v0 + 0x2CF0);
        a0p = sp_ + 80;
        *(void * volatile *)(sp_ + 80) = a1;
        vec[2] = f1;
        *(volatile float *)&vec[3] = f0;
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        *(void **)(sp_ + 84) = mat;
        func_01B0A708(a0p);
    }

    sceVu0ApplyMatrix(a0, mat, vec);
    *(void **)(a0 + 0x34) = a1;
    *(s32 *)(a0 + 0x30) = 0;
    *(s32 *)(a0 + 0x2C) = 0;
    *(s32 *)(a0 + 0x28) = 0;
}
