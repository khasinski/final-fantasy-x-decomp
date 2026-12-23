#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    u32 pad1C;
    s32 timer;          /* 0x020 */
    u8 pad24[0x0C];
    u8 sub30[0x150];    /* 0x030 */
    u8 sub180[0x20];    /* 0x180 */
    float v1A0[4];      /* 0x1A0 */
    u8 sub1B0[0x20];    /* 0x1B0 */
    float v1D0[4];      /* 0x1D0 */
    u8 sub1E0[0x20];    /* 0x1E0 */
    s32 w200;           /* 0x200 */
    s32 w204;           /* 0x204 */
    s32 w208;           /* 0x208 */
} Obj4300;

extern u8 razzia_lance_aura_task[];

extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void func_01B0B7B0(void *msg);
extern void func_01B0BC80(void *msg);
extern void func_01B0C938(void *msg);

void razzia_lance_aura_start(Obj4300 *o, void *a1, s32 a2)
{
    void *m[10];        /* sp+0x00, sp+0x10 */
    u8 *psub1B0 = o->sub1B0;
    register void *fn __asm__("$2") = razzia_lance_aura_task; /* DEBT(REG): pin to match ee-gcc register allocation */

    m[0] = o;
    m[1] = fn;
    m[2] = o;
    EgoTask_init(m);

    m[0] = g_sym_08d0;
    m[1] = o;
    EgoTaskTag_push_back(m);

    m[0] = o->sub180;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);
    o->v1A0[3] = 1.0f;
    o->v1A0[0] = 0.0f;
    o->v1A0[1] = 0.0f;
    o->v1A0[2] = 0.0f;

    m[0] = o->sub1E0;
    m[1] = g_sym_08e8;
    func_01B0BC80(m);
    o->w200 = 0;
    o->w204 = 0;
    o->w208 = 0x4000;

    m[0] = psub1B0;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);

    {
        float scale = (float)a2;
        float alpha = 0.2f;
        void *sub30;
        void **msg;
        void **arg;
        float fade;
        o->v1D0[0] = 1.0f;
        sub30 = o->sub30;
        o->v1D0[1] = 1.0f;
        msg = m + 4;
        __asm__ volatile("" : "+r"(sub30) : "r"(msg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        scale += scale;
        *(float volatile *)&o->v1D0[3] = alpha;
        *(void * volatile *)&m[4] = sub30;
        arg = msg;
        fade = 1.0f - scale;
        msg[1] = g_sym_08e8;
        m[6] = a1;
        m[7] = o->sub180;
        m[8] = o->sub1E0;
        o->v1D0[2] = fade;
        m[9] = psub1B0;
        func_01B0C938(arg);
    }

    o->state = 0;
    o->timer = (1 - a2) * 10;
}
