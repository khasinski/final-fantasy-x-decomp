#include "ego.h"

typedef struct EgoChrMat2 EgoChrMat2;
struct EgoChrMat2 {
    EgoClass *klass;
    EgoChrMat2 *prev;
    EgoChrMat2 *next;
    EgoChrMat2 *tail;
    EgoChrMat2 *head;
    EgoChrMat2 *parent;
    u16 h18;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x110];
    void *p12C;
    u8 pad130[0x10];
    void *w140;
    float w144;
    void *w148;
    u8 b14C;
    u8 pad14D[3];
    void *p150;
};

typedef struct {
    EgoChrMat2 *obj;
    EgoChrMat2 *parent;
    void *p08;
} Arg2580;

extern u32 g_root_mat;
extern EgoClass g_ego_chr_mat2_class; /* EgoChrMat2 */

void EgoChrMat2_init(Arg2580 *a)
{
    EgoChrMat2 *a2 = a->obj;
    EgoChrMat2 *v1 = a->parent;

    a2->b1A = 0xFF;
    a2->head = a2;
    a2->tail = a2;
    a2->parent = v1;
    a2->b1B = 0;
    if (v1 != 0) {
        a2->prev = v1;
        a2->next = v1->head;
        if (v1->head == v1) {
            v1->tail = a2;
        } else {
            v1->head->prev = a2;
        }
        v1->head = a2;
        v1->h18++;
    }
    {
        void *p08 = a->p08;
        u32 *r790 = &g_root_mat;
        EgoClass *r1490 = &g_ego_chr_mat2_class;
        a2->b14C = 0;
        __asm__("" : "+r"(r1490)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a2->p12C = r790;
        /* DEBT(ORDER): A direct assignment lets EE GCC reorder the p12C and p150 stores. */
        __builtin_memcpy(&a->obj->klass, &r1490, sizeof(r1490));
        a2->w140 = 0;
        a2->w148 = 0;
        a2->w144 = 0.0f;
        a2->p150 = p08;
    }
}
