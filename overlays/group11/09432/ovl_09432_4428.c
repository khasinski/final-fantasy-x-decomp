#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 w18;
    u32 pad1C;
    u8 sub20[0x150];
    u8 sub170[0x20];
    u8 sub190[0x0C];
    float f19C;
    u8 sub1A0[0x20];
    volatile float f1C0; /* DEBT(FAKE): volatile field steers load/store order */
    volatile float f1C4; /* DEBT(FAKE): volatile field steers load/store order */
    volatile float f1C8; /* DEBT(FAKE): volatile field steers load/store order */
    volatile float f1CC; /* DEBT(FAKE): volatile field steers load/store order */
    u8 sub1D0[0x10];
} OvlObj4428;

extern u8 D_01B00B50[];
extern u8 ego_spark_cleanup_task[];
extern void *D_01B0FA7C;


void ego_spark_spawn(OvlObj4428 *obj, void *a1, float f12)
{
    union {
        void *w[10];
        struct {
            void *pad[4];
            void *m2[6];
        } s;
    } msg;
    void *v940;
    register void *v910 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *p170 = obj->sub170;
    u8 *p1a0 = obj->sub1A0;
    u8 *p20 = obj->sub20;
    void **p2;

    msg.w[0] = obj;
    msg.w[1] = ego_spark_cleanup_task;
    msg.w[2] = obj;
    EgoTask_init(&msg);

    msg.w[0] = D_01B00B50;
    msg.w[1] = obj;
    EgoTaskTag_push_back(&msg);

    msg.w[0] = p170;
    msg.w[1] = D_01B00B68;
    func_01B09D38(&msg);

    sceVu0CopyVector(obj->sub190, a1);
    obj->f19C = 1.0f;

    msg.w[0] = p1a0;
    msg.w[1] = D_01B00B68;
    func_01B09D38(&msg);

    v940 = D_01B00940;
    obj->f1C8 = 1.0f;
    p2 = msg.s.m2;
    f12 *= 0.25f;
    msg.s.m2[0] = p20;
    v910 = D_01B00910;
    obj->f1C0 = 1.0f;
    p2[1] = D_01B00B68;
    f12 += 0.1f;
    obj->f1C4 = 1.0f;
    p2[2] = v940;
    obj->f1CC = f12;
    msg.s.m2[3] = p170;
    *(void *volatile *)&p2[4] = v910;
    msg.s.m2[5] = p1a0;
    func_01B0B558(p2);

    msg.w[0] = obj->sub1D0;
    msg.w[1] = D_01B00B88;
    msg.w[2] = p20;
    msg.w[3] = D_01B0FA7C;
    msg.w[4] = D_01B0FA50;
    msg.w[5] = 0;
    func_01B0D6B8(&msg);

    obj->w18 = 0;
}
