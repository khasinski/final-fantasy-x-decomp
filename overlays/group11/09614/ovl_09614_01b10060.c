#include "ego.h"

extern EgoClass g_egd_blur_class; /* EgdBlur */

typedef struct EgdBlur {
    EgoClass *klass;
    struct EgdBlur *prev;
    struct EgdBlur *next;
    struct EgdBlur *tail;
    struct EgdBlur *head;
    struct EgdBlur *parent;
    u16 child_count;
    u8 flag_1a;
    u8 flag_1b;
    u8 pad1C[8];
    int f24;
} EgdBlur;

typedef struct {
    EgdBlur *obj;
    EgdBlur *parent;
} Arg10060;

void EgdBlur_init_zero_flag(Arg10060 *a0)
{
    EgdBlur *a1 = a0->obj;
    EgdBlur *a2 = a0->parent;

    a1->klass = &g_egd_blur_class;
    a1->flag_1a = 0xFF;
    a1->head = a1;
    a1->tail = a1;
    a1->parent = a2;
    a1->flag_1b = 0;

    if (a2 != 0) {
        a1->prev = a2;
        a1->next = a2->head;
        if (a2->head == a2) {
            a2->tail = a1;
        } else {
            a2->head->prev = a1;
        }
        a2->head = a1;
        a2->child_count += 1;
    }

    a0->obj->f24 = 0;
}
