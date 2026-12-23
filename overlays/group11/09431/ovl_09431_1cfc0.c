#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern u8 D_01B00AF0[], D_01B00B08[], D_01B008E0[], D_01B00B28[], D_01B2E0A8[], D_01B006C0[];
extern void total_annihilation_arc_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B271D8(void *);
extern void func_01B27870(void *);
extern void func_01B261F0(void *);
extern void func_01B28CC0(void *);
extern void func_01B2BC98(void *);
extern void EgoThCst_init(void *);

void total_annihilation_arc_start(u8 *obj, void *source, void *target)
{
    void *msg[10];
    u8 *position = obj + 0x3330;
    u8 *matrix = obj + 0x3130;
    u8 *rotation = obj + 0x3100;
    u8 *anchor = obj + 0x3280;
    u8 *state = obj + 0x20;
    u8 *scale = obj + 0x30D0;

    msg[0] = obj;
    msg[1] = total_annihilation_arc_task;
    msg[2] = obj;
    EgoTask_init(msg);
    msg[0] = D_01B00AF0;
    msg[1] = obj;
    EgoTaskTag_push_back(msg);

    msg[0] = position;
    msg[1] = D_01B00B08;
    msg[2] = source;
    msg[3] = 0;
    EgoThTgt_init(msg);
    *(float *)(obj + 0x3360) = 100.0f;
    *(float *)(obj + 0x3364) = 1.0f;
    *(float *)(obj + 0x3368) = 5.0f;
    msg[0] = anchor;
    msg[1] = D_01B00B08;
    msg[2] = target;
    func_01B271D8(msg);
    *(float *)(obj + 0x32B0) = 0.0f;
    *(float *)(obj + 0x32B4) = 0.0f;
    *(float *)(obj + 0x32B8) = 0.0f;
    msg[0] = rotation;
    msg[1] = D_01B00B08;
    func_01B27870(msg);
    *(int *)(obj + 0x3120) = 0;
    *(int *)(obj + 0x3124) = 0;
    *(int *)(obj + 0x3128) = 0;
    msg[0] = scale;
    msg[1] = D_01B00B08;
    func_01B261F0(msg);

    {
        void **q;
        float *scaleVector;
        float value;
        register u8 *transformType __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */

        scaleVector = (float *)(scale + 0x20);
        value = 0.4f;
        transformType = D_01B008E0;
        *(volatile float *)(obj + 0x30F8) = 1.0f;
        q = msg + 4;
        *(void *volatile *)&msg[4] = matrix;
        scaleVector[1] = 1.0f;
        scaleVector[0] = 1.0f;
        *(float *)(obj + 0x30FC) = value;
        ((u8 **)q)[1] = D_01B00B08;
        q[2] = transformType;
        msg[8] = rotation;
        msg[9] = scale;
        msg[7] = anchor;
        func_01B28CC0(q);
    }

    msg[0] = obj + 0x3380;
    msg[1] = D_01B00B28;
    msg[2] = matrix;
    msg[3] = D_01B2E0D4;
    msg[4] = D_01B2E0A8;
    msg[5] = (void *)1;
    func_01B2BC98(msg);
    KeThResHd_Init(state, 2, 0x80);
    msg[0] = obj + 0x32D0;
    msg[1] = D_01B00B28;
    msg[2] = position;
    msg[3] = anchor;
    msg[4] = state;
    msg[5] = D_01B006C0;
    msg[6] = target;
    EgoThCst_init(msg);
    obj[0x3304]|= 0x18;
    obj[0x3324]|= 1;
    *(int *)(obj + 0x18) = 0;
}
