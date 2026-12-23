#include "ego.h"

typedef struct EgoChrOvr EgoChrOvr;
struct EgoChrOvr {
    EgoClass *klass;
    EgoChrOvr *prev;
    EgoChrOvr *next;
    EgoChrOvr *tail;
    EgoChrOvr *head;
    EgoChrOvr *parent;
    u16 h18;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x6C];
    void *p88;
    u32 p8C;
    u32 w90;
    float f94;
    float f98;
    u8 pad9C[0x18];
    u16 hB4;
    u16 hB6;
    u16 hB8;
    u16 hBA;
};

typedef struct {
    EgoChrOvr *obj;
    EgoChrOvr *parent;
    void *p08;
    u32 p0C;
} Arg4AA8;

typedef struct {
    void *p00;
    s32 w04;
} Call5C58_09470_4aa8;

extern EgoClass D_01B02E00; /* EgoChrOvr */
extern void func_1B05C58(Call5C58_09470_4aa8 *);

void EgoChrOvr_init(Arg4AA8 *a)
{
    EgoChrOvr *a3 = a->obj;
    EgoChrOvr *a1 = a->parent;
    void *p08;
    u32 p0C;
    Call5C58_09470_4aa8 c;

    a3->klass = &D_01B02E00;
    a3->b1A = 0xFF;
    a3->head = a3;
    a3->tail = a3;
    a3->parent = a1;
    a3->b1B = 0;
    if (a1 != 0) {
        a3->prev = a1;
        a3->next = a1->head;
        if (a1->head == a1) {
            a1->tail = a3;
        } else {
            a1->head->prev = a3;
        }
        a1->head = a3;
        a1->h18++;
    }
    {
        u32 r5 = a->p0C;
        u16 r2 = 2;
        float f0 = 20000.0f;
        register u16 r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *r6;
        Call5C58_09470_4aa8 *ca0;
        r3 = 1;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r6 = a->p08;
        a3->hB4 = r2;
        ca0 = &c;
        __asm__ volatile("" : "+r"(ca0) : "r"(r2), "r"(r5), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a3->p8C = r5;
        a3->hBA = r3;
        a3->f94 = f0;
        a3->hB6 = 0;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        c.p00 = r6;
        a3->w90 = 0;
        a3->p88 = r6;
        a3->f98 = 0.0f;
        c.w04 = 0;
        func_1B05C58(ca0);
    }
}
