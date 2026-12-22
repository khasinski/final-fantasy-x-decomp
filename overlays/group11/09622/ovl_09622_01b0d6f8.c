#include "../../particle_node_init.h"

extern EgoClass g_vtable_d6f8; /* EgoThCst */
extern void func_00282478(void *);

void ovl_09622_d6f8(ParticleNodeInit *args)
{
    ParticleNodeInit *ap = args;
    ParticleNode *node = ap->node;
    ParticleNode *parent = ap->parent;

    node->klass = &g_vtable_d6f8;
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
        void *d30 = &node->pathState;
        {
            void *p4Cr = ap->p4C;
            {
                void *p44r = ap->p44;
                void *p48r = ap->p48;
                float one = 1.0f;
                /* DEBT(ORDER): Keep the message and field values live through the constant load. */
                __asm__("" :  : "r"(p48r), "r"(p44r), "r"(p4Cr));
                {
                    void *p50r = ap->pool;
                    node->p4C = p4Cr;
                    node->p44 = p44r;
                    node->p48 = p48r;
                    node->pool = p50r;
                    node->p40 = p40r;
                    node->f20 = one;
                    node->flag54 = 0;
                    node->f2C = one;
                    node->f28 = one;
                    /* DEBT(ORDER): Store the third component before passing the embedded state. */
                    __asm__("");
                    node->f24 = one;
                }
            }
        }
        func_00282478(d30);
        __asm__(""); /* DEBT(ORDER): keep the normal call and shared epilogue. */
    }
}
