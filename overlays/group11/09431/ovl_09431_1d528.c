#include "common.h"

extern u8 D_01B00AF0[], D_01B00B08[], D_01B00B28[], D_01B008E0[], D_01B008B0[];
extern int D_01B00640;
extern int func_001ACEA0(void);
extern void *func_002B49A0(int, int, int);
extern void func_01B1D1F0(void *);
extern void func_01B2CC48(void *);
extern void func_01B2D050(void *);
extern void func_01B1F268(void *);
extern void func_01B20038(void *);
extern void func_01B1EF88(void *);
extern void func_01B261F0(void *);
extern void func_01B28CC0(void *);
extern void func_01B1CFC0(void *, void *, void *);

typedef union {
    void *arg[10];
    struct {
        void *scratch[4];
        void *node;
        void *parent;
        void *buffer;
        u16 capacity, stride;
        void *source;
    } ring;
} InitArgs;

void ovl_09431_1d528(u8 *obj, void *source, void *target)
{
    InitArgs msg;
    u8 *ring = obj + 0x6C0;
    u8 *anchor = obj + 0xB50;
    u8 *scale = obj + 0x440;
    int bits;
    int sign = 1;

    msg.arg[0] = obj;
    msg.arg[1] = func_01B1D1F0;
    msg.arg[2] = obj;
    func_01B2CC48(msg.arg);
    msg.arg[0] = D_01B00AF0;
    msg.arg[1] = obj;
    func_01B2D050(msg.arg);

    {
        void *parent = D_01B00B08;
        void *node = ring;
        /* DEBT(REG): Keep the 64-slot capacity in v1 for its halfword store in the ring request. */
        register u16 capacity __asm__("$3") = 0x40;
        /* DEBT(REG): Keep the 16-byte stride in a1 while preparing the ring request. */
        register u16 stride __asm__("$5") = 0x10;
        u8 *args;

        /* DEBT(ORDER): Emit the stride store before filling the buffer pointer and capacity. */
        *(volatile u16 *)&msg.ring.stride = stride;
        msg.ring.buffer = obj + 0x40;
        msg.ring.capacity = capacity;
        msg.ring.source = source;
        msg.ring.node = node;
        args = (void *)&msg.ring.node;
        *(void **)(args + 4) = parent;
        func_01B1F268(args);
    }

    bits = func_001ACEA0();
    *(int *)(obj + 0x720) = (sign - (bits & 2)) * ((func_001ACEA0() & 0x1000) + 0x1800);
    {
        int y = (sign - ((bits >> 1) & 2)) * ((func_001ACEA0() & 0x1000) + 0x1800);
        void *resource;
        int handle = D_01B00640;

        *(int *)(obj + 0x724) = y;
        *(int *)(obj + 0x728) = 0;
        resource = func_002B49A0(handle, 9, 1);
        msg.arg[0] = obj + 0x750;
        msg.arg[1] = D_01B00B28;
        msg.arg[3] = resource;
        msg.arg[2] = ring;
    }
    func_01B20038(msg.arg);
    msg.arg[0] = anchor;
    msg.arg[1] = D_01B00B08;
    msg.arg[2] = ring;
    func_01B1EF88(msg.arg);
    msg.arg[0] = scale;
    msg.arg[1] = D_01B00B08;
    func_01B261F0(msg.arg);
    *(float *)(obj + 0x460) = 1.0f;
    *(float *)(obj + 0x464) = 1.0f;
    *(float *)(obj + 0x46C) = 0.5f;
    *(float *)(obj + 0x468) = 1.0f;
    msg.arg[0] = obj + 0x470;
    msg.arg[1] = D_01B00B08;
    msg.arg[2] = D_01B008E0;
    msg.arg[4] = D_01B008B0;
    msg.arg[5] = scale;
    msg.arg[3] = anchor;
    func_01B28CC0(msg.arg);
    func_01B1CFC0(obj + 0xBE0, anchor, target);
    *(int *)(obj + 0x18) = 0;
}
