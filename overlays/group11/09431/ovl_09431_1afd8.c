#include "common.h"

extern u8 D_01B00AF0[], D_01B00B08[], D_01B00880[], D_01B008E0[], D_01B00B28[], D_01B2E0A8[];
extern void *D_01B2E0D4;
extern float D_01B006A8[];
extern int D_01B006B0[];
extern void total_annihilation_bolt_volley_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B261F0(void *);
extern void func_01B27870(void *);
extern void func_01B22728(void *);
extern void func_01B28CC0(void *);
extern void func_01B2BC98(void *);

/* DEBT(TYPE): pinned $16 carries D_01B00B08 before the loop and i*4 -> &D_01B006B0[i] inside the loop. */
typedef union {
    u8 *p;
    int *ip;
    s32 i;
} Reg1AFD8;

typedef struct {
    void *p0;
    void *p1;
    void *p2;
    void *p3;
    void *p4;
    int variant;
} MsgBC98;

void total_annihilation_bolt_volley_start(u8 *obj, void *source, void *target, void *parent)
{
    void *msg[12];
    register u8 *rotation __asm__("$19") = obj + 0x6440; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *base = obj + 0x64A0;
    register Reg1AFD8 s0_val __asm__("$16");
    register u8 *matrix __asm__("$21") = obj + 0x6620;
    u8 *basis = obj + 0x68C0;
    u8 *common;
    register u8 *model __asm__("$23") = obj + 0x6A10; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *owner = parent;
    register u8 *scale __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float *angles;
    u8 *pos;
    int i;

    msg[0] = obj;
    msg[1] = total_annihilation_bolt_volley_task;
    msg[2] = obj;
    EgoTask_init(msg);
    msg[0] = D_01B00AF0;
    msg[1] = obj;
    EgoTaskTag_push_back(msg);
    i = 0;
    s0_val.p = D_01B00B08;

    msg[0] = base;
    msg[1] = s0_val.p;
    func_01B27870(msg);
    common = s0_val.p;
    msg[0] = source;
    msg[1] = obj + 0x64C0;
    func_01B22728(msg);
    {
        void **q;
        register u8 *type __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *defaultScale __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */

        type = D_01B008E0;
        msg[7] = owner;
        q = msg + 4;
        msg[4] = basis;
        q[2] = type;
        defaultScale = D_01B00880;
        msg[8] = base;
        q[5] = defaultScale;
        q[1] = s0_val.p;
        scale = obj + 0x64D0;
        func_01B28CC0(q);
    }
    pos = obj + 0x6530;
    angles = D_01B006A8;
    while (i < 2) {
        s0_val.i = i * 4;
        i++;
        msg[0] = pos;
        msg[1] = common;
        func_01B261F0(msg);
        {
            float *next = angles;
            *(float *)(pos + 0x20) = *next++;
            angles = next;
        }
        *(float *)(pos + 0x24) = -33.0f;
        *(float *)(pos + 0x28) = 0.0f;
        *(float *)(pos + 0x2C) = 1.0f;
        msg[0] = rotation;
        msg[1] = common;
        func_01B27870(msg);
        {
            int angle;
            angle = -0x700;
            *(int *)(rotation + 0x20) = angle;
            *(int *)(rotation + 0x24) = 0;
            s0_val.ip = (int *)((u8 *)D_01B006B0 + s0_val.i);
            *(int *)(rotation + 0x28) = *s0_val.ip;

            msg[0] = scale;
            msg[1] = common;
        }
        func_01B261F0(msg);
        *(float *)(scale + 0x20) = 1.0f;
        *(float *)(scale + 0x24) = 1.0f;
        *(float *)(scale + 0x28) = 1.0f;
        *(float *)(scale + 0x2C) = 0.22f;
        msg[0] = matrix;
        msg[1] = common;
        msg[2] = basis;
        msg[3] = pos;
        pos += 0x30;
        msg[4] = rotation;
        rotation += 0x30;
        msg[5] = scale;
        scale += 0x30;
        func_01B28CC0(msg);
        {
            MsgBC98 *m = (MsgBC98 *)msg;
            u8 *type;
            u8 *desc;
            int variant;
            desc = D_01B2E0A8;
            m->p0 = model;
            m->p2 = matrix;
            m->p3 = D_01B2E0D4;
            type = D_01B00B28;
            variant = 4;
            model += 0x100;
            m->p1 = type;
            m->p4 = desc;
            m->variant = variant;
            func_01B2BC98(m);
            matrix += 0x150;
        }
    }
    {
        int value = 0x2000;
        for (i = 7; i >= 0; i--) {
            *(int *)(obj + i * 0xC80 + 0x58) = value;
        }
    }
    *(void **)(obj + 0x30) = target;
    *(void **)(obj + 0x2C) = source;
    *(int *)(obj + 0x1C) = 0x14;
    *(int *)(obj + 0x24) = 0;
    *(int *)(obj + 0x18) = 0;
}
