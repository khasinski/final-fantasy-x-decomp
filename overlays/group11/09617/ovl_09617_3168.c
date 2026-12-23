#include "effect_character.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    s32 timer1C;
    s32 cnt20;
    s32 idx24;
    float f28;
    EgoChr *chr2C;
    u8 f30[0x150];
    u8 f180[0x20];
    float f1A0;
    float f1A4;
    float f1A8;
    float f1AC;
    u8 f1B0[0x20];
    u8 f1D0[0x10];
    u8 f1E0[0x20];
    u8 f200[0x10];
} Ovl09617Work;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
} Args10;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
    void *p18;
    void *p1C;
} Args20_09617_3168;

extern void triumphant_grasp_caster_motion_task(void);

extern void func_01B05B50(void *);
extern int MsGetMotionNum(s32);

void triumphant_grasp_caster_motion_start(Ovl09617Work *a0, EgoChr *a1) {
    u8 pad00[0x10];
    Args10 a10;
    Args20_09617_3168 a20;
    Args10 *s0 = &a10;

    s0->p04 = triumphant_grasp_caster_motion_task;
    a10.p00 = a0;
    a10.p08 = a0;
    EgoTask_init(s0);

    a10.p00 = D_01B00B00;
    a10.p04 = a0;
    EgoTaskTag_push_back(s0);

    a10.p00 = a0->f180;
    s0->p04 = D_01B00B18;
    func_01B08CA8(s0);

    a10.p00 = a1;
    a10.p04 = &a0->f1A0;
    func_01B05B50(s0);

    a0->f28 = a0->f1A4;
    a0->f1AC = 1.0f;
    *(volatile void **)&a10.p00 = a0->f1E0;
    a0->f1A4 += 25.0f;
    s0->p04 = D_01B00B18;
    func_01B09DA0(s0);

    a10.p00 = a1;
    a10.p04 = a0->f200;
    func_01B05E98(s0);

    a10.p00 = a0->f1B0;
    s0->p04 = D_01B00B18;
    func_01B08CA8(s0);

    a10.p00 = a1;
    a10.p04 = a0->f1D0;
    func_01B05610(s0);

    {
        Args20_09617_3168 *p = &a20;
        a20.p00 = a0->f30;
        p->p04 = D_01B00B18;
        p->p08 = D_01B008F0;
        a20.p0C = a0->f180;
        a20.p10 = a0->f1E0;
        a20.p14 = a0->f1B0;
        func_01B0AA58(p);
    }

    a10.p00 = a1;
    a10.p04 = a0->f30;
    func_01B05808(s0);

    if (MsGetMotionNum(a1->id) == 201) {
        a0->idx24 = 0;
    } else {
        a0->idx24 = 1;
    }
    a0->chr2C = a1;
    a0->cnt20 = 0;
    a0->state18 = 0;
}
