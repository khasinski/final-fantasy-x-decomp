#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    u32 pad1C;
    u8 sub20[0x150];    /* 0x020 */
    u8 sub170[0x20];    /* 0x170 */
    float v190[4];      /* 0x190 */
    u8 sub1A0[0x20];    /* 0x1A0 */
    float v1C0[4];      /* 0x1C0 */
    u8 sub1D0[0x20];    /* 0x1D0 */
    s32 w1F0;           /* 0x1F0 */
    s32 w1F4;           /* 0x1F4 */
    s32 w1F8;           /* 0x1F8 */
} Obj4E70;

extern u8 razzia_slash_ring_task[];

extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void func_01B0B7B0(void *msg);
extern void func_01B0BC80(void *msg);
extern void func_01B0C938(void *msg);

void razzia_slash_ring_start(Obj4E70 *o, void *a1)
{
    void *m[10];        /* sp+0x00, sp+0x10 */
    register void *fn __asm__("$2") = razzia_slash_ring_task; /* DEBT(REG): pin to match ee-gcc register allocation */

    m[0] = o;
    m[1] = fn;
    m[2] = o;
    EgoTask_init(m);

    m[0] = g_sym_08d0;
    m[1] = o;
    EgoTaskTag_push_back(m);

    m[0] = o->sub170;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);
    o->v190[3] = 1.0f;
    o->v190[0] = 0.0f;
    o->v190[2] = 0.0f;
    o->v190[1] = -15.0f;

    m[0] = o->sub1D0;
    m[1] = g_sym_08e8;
    func_01B0BC80(m);
    o->w1F0 = 0;
    o->w1F4 = 0;
    o->w1F8 = 0;

    m[0] = o->sub1A0;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);
    {
        float f = 300.0f;
        void *sub20;
        register void **p1r __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        sub20 = o->sub20;
        o->v1C0[2] = 1.0f;
        p1r = m + 4;
        __asm__ volatile("" : "+r"(p1r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(volatile float *)&o->v1C0[0] = 1.0f;
        {
            void **a0r = p1r;
            *(volatile float *)&o->v1C0[1] = 1.0f;
            *(volatile float *)&o->v1C0[3] = f;
            m[4] = sub20;
            *(void * volatile *)&p1r[1] = g_sym_08e8;
            m[6] = a1;
            m[7] = o->sub170;
            m[8] = o->sub1D0;
            m[9] = o->sub1A0;
            func_01B0C938(a0r);
        }
    }

    o->state = 0;
}
