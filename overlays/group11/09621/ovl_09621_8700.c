#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    u8 *p00;
    void *p04;
    struct Obj9621 *p08;
    u8 b0C;
    u8 pad0D[3];
} Msg10;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
    u8 pad18[8];
} Msg20;

typedef struct {
    u8 pad00[0x20];
    int w20;
    int w24;
    int w28;
} Sub148;

typedef struct {
    u8 pad00[0xA0];
    u8 bA0[0xA8];
    Sub148 *p148;
} Arg2_09621;

typedef struct Obj9621 {
    u8 pad00[0x40];
    u8 b40[0x10];
    u8 b50[0x10];
    int w60;
    u8 pad64[0x24];
    int w88;
    Arg2_09621 *p8C;
    u8 b90[0x20];
    u8 bB0[0xF0];
    u8 b1A0[0x20];
    float f1C0;
    float f1C4;
    float f1C8;
    float f1CC;
    u8 pad1D0[0xF0];
    u8 b2C0[0x20];
    int w2E0;
    int w2E4;
    int w2E8;
    u8 pad2EC[0x34];
    u8 b320[0x20];
    int w340;
    int w344;
    int w348;
    u8 pad34C[4];
    u8 b350[0x14C];
    u8 b49C;
    u8 pad49D[0x53];
    u8 b4F0[0x898];
    int wD88;
} Obj9621;

extern u8 D_01B00CF0[];
extern u8 D_01B00D00[];
extern u8 jecht_shot_meteor_task[];

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B0DE08(void *);
extern void func_01B0D5A0(void *);
extern void func_01B11C78(void *);
extern void EgoMovMat_init_scaled(void *);
extern void *Ch_Allocate(int);

void jecht_shot_meteor_start(Obj9621 *s0, int a1, Arg2_09621 *a2, int a3) {
    Vec4 v0;
    Vec4 v1;
    Msg10 m1;
    Msg20 m2;
    Msg10 *p1 = &m1;
    void *part;

    m1.p00 = s0->b90;
    p1->p04 = jecht_shot_meteor_task;
    m1.p08 = s0;
    EgoTask_init(p1);

    m1.p00 = D_01B00B80;
    m1.p04 = s0->b90;
    EgoTaskTag_push_back(p1);

    part = s0->b350;
    ChN_ReadSystemMGRP(0x301E, 1);
    m1.p08 = Ch_Allocate(0x301E);
    m1.p00 = s0->bB0;
    p1->p04 = D_01B00BB0;
    m1.b0C = 0;
    func_01B0DE08(p1);

    m1.p00 = s0->bB0;
    m1.p04 = 0;
    func_01B0D5A0(p1);

    m1.p00 = s0->bB0;
    m1.p04 = 0;
    m1.p08 = 0;
    func_01B0D840(p1);

    m1.p00 = s0->b2C0;
    p1->p04 = D_01B00BB0;
    func_01B116C0(p1);

    m1.p04 = s0->b2C0;
    s0->w2E0 = a2->p148->w20 - 0x2000;
    p1->p00 = s0->b320;
    s0->w2E4 = a2->p148->w24 + 0x4000;
    s0->w2E8 = a2->p148->w28;
    func_01B11C78(p1);

    s0->w340 = 0;
    s0->w344 = 0;
    s0->w348 = -0x800;
    m1.p00 = s0->b1A0;
    p1->p04 = D_01B00BB0;
    func_01B10B58(p1);

    s0->f1C0 = 1.0f;
    s0->f1C4 = 1.0f;
    s0->f1C8 = 1.0f;
    s0->f1CC = 0.004f;

    {
        Msg20 *p2 = &m2;
        p2->p04 = D_01B00BB0;
        p2->p08 = D_01B00970;
        m2.p00 = part;
        m2.p0C = s0->b2C0;
        m2.p10 = s0->b1A0;
        m2.p14 = s0->bB0;
        EgoMovMat_init_scaled(p2);
    }

    s0->b49C = 4;
    v0[0] = 0.0f;
    v0[1] = -75000.0f;
    v0[2] = -25000.0f;
    v0[3] = 1.0f;
    sceVu0ApplyMatrix(s0->b50, a2->bA0, v0);

    v1[0] = 0.0f;
    v1[1] = -600000.0f;
    v1[2] = -450000.0f;
    v1[3] = 1.0f;
    sceVu0ApplyMatrix(s0->b40, a2->bA0, v1);

    sceVu0CopyVector(s0->b4F0, s0->b40);
    sceVu0CopyVector(D_01B00CF0, s0->b40);
    sceVu0SubVector(D_01B00D00, v1, v0);

    m1.p00 = s0->bB0;
    m1.p04 = part;
    func_01B0D6B8(p1);

    s0->p8C = a2;
    s0->w60 = 0;
    s0->w88 = a1;
    s0->wD88 = a3;
}
