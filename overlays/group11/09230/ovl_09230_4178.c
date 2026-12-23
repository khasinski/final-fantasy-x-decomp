#include "ego.h"

#include "ovl_resident.h"
struct Chr;

typedef struct EgoOvrMat {
    EgoClass *klass;
    struct EgoOvrMat *prev;
    struct EgoOvrMat *next;
    struct EgoOvrMat *tail;
    struct EgoOvrMat *head;
    struct EgoOvrMat *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[0xF4];
    int f110;
    int f114;
    int f118;
    float f11C;
    u8 pad120[0x20];
    int f140;
    int f144;
    int f148;
    int f14C;
    u8 sub150[0x10];
    u8 sub160[0x10];
    u8 sub170[0x10];
    u8 sub180[0x50];
    u8 sub1D0[0x18];
    float f1E8;
    /* DEBT(TYPE): union keeps alias set 0 so f1EC store stays ordered with int loads/stores. */
    union {
        struct Chr *p;
        int i;
    } f1EC;
    int f1F0;
    int f1F4;
    int f1F8;
    int f1FC;
} EgoOvrMat;

typedef struct Arg4178_09230 {
    EgoOvrMat *node;
    EgoOvrMat *parent;
    int f8;
    int fC;
    int f10;
    /* DEBT(TYPE): union keeps alias set 0 with sibling int fields. */
    union {
        struct Chr *p;
        int i;
    } f14;
    int f18;
    int f1C;
} Arg4178_09230;

extern EgoClass D_01B020E0; /* EgoOvrMat */

static inline float load_1e6(void)
{
    float f = 1000000.0f;
    __asm__("" : "+f"(f)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return f;
}

void EgoOvrMat_init(Arg4178_09230 *a0)
{
    Arg4178_09230 *arg = a0;
    EgoOvrMat *n = arg->node;
    EgoOvrMat *p = arg->parent;

    n->klass = &D_01B020E0;
    n->flag1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count += 1;
    }

    {
        struct Chr *x = arg->f14.p;
        void *s0 = n->sub150;
        int f8 = arg->f8;
        void *a2 = s0;
        int y;
        n->f1EC.p = x;
        n->f140 = f8;
        y = arg->f18;
        n->f1FC = 0;
        n->f1F0 = y;
        n->f1F4 = 0;
        __asm__ volatile("" : "+r"(a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            float one = 1.0f;
            int z;
            int fC;
            int f10;
            z = arg->f1C;
            fC = arg->fC;
            __asm__("" :  : "r"(z), "r"(fC)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f10 = arg->f10;
            n->f1E8 = one;
            n->f148 = fC;
            n->f144 = f10;
            n->f1F8 = z;
            Ch_ElemGetMatrix(x, y, a2);
            sceVu0ScaleVector(s0, s0, load_1e6());
            sceVu0ScaleVector(n->sub160, n->sub160, load_1e6());
            sceVu0ScaleVector(n->sub170, n->sub170, load_1e6());
            sceVu0CopyVector(n->sub1D0, n->sub180);
            n->f11C = one;
        }
    }
    n->f114 = 0;
    n->f110 = 0;
    n->f118 = 0;
}
