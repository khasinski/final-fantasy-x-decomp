#include "ego.h"

typedef struct EgoThCst EgoThCst;

struct EgoThCst {
    EgoClass *klass;
    EgoThCst *prev;
    EgoThCst *next;
    EgoThCst *tail;
    EgoThCst *head;
    EgoThCst *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    u8 data30[0x10];
    void *p40;
    void *p44;
    void *p48;
    void *p4C;
    void *p50;
    u8 flag54;
};

typedef struct {
    EgoThCst *node;
    EgoThCst *parent;
    void *p4C;
    void *p44;
    void *p50;
    void *p40;
    void *p48;
} InitArgsB;

extern EgoClass OVL_NODE_INIT_B_VTABLE; /* EgoThCst */
extern void func_00282478(void *);

void OVL_NODE_INIT_B_FUNC(InitArgsB *args)
{
    InitArgsB *ap = args;
    EgoThCst *node = ap->node;
    EgoThCst *parent = ap->parent;

    node->klass = &OVL_NODE_INIT_B_VTABLE;
    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;

    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->child_count++;
    }

    {
        void *p40r = ap->p40;
        void *d30 = node->data30;
        void *p4Cr = ap->p4C;
        void *p44r = ap->p44;
        void *p48r = ap->p48;
        float one = 1.0f;
        void *p50r;

        __asm__("" : "+r"(ap), "+r"(p4Cr), "+r"(p44r), "+r"(p48r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p50r = ap->p50;
        node->p4C = p4Cr;
        node->p44 = p44r;
        node->p48 = p48r;
        node->p50 = p50r;
        node->p40 = p40r;
        node->flag54 = 0;
        node->f2C = one;
        node->f28 = one;
        node->f24 = one;
        node->f20 = one;
        func_00282478(d30);
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    }
}
