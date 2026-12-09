#include "../../particle_node_init.h"

extern u8 g_vtable_d6f8[];
extern int func_00282478(void *);

void ovl_09622_d6f8(ParticleNodeInit *args)
{
    /* DEBT(REG): Keep the incoming message in a2 until its final field load. */
    register ParticleNodeInit *ap __asm__("$6") = args;
    /* DEBT(REG): Hold the node in t0 while setting its links and particle fields. */
    register ParticleNode *node __asm__("$8") = ap->node;
    ParticleNode *parent = ap->parent;
    int r;

    node->vtable = g_vtable_d6f8;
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
        /* DEBT(REG): Carry the configuration pointer in a3 until the store at offset 0x40. */
        register void *p40r __asm__("$7") = ap->p40;
        /* DEBT(REG): Pass the embedded particle state in a0 to its initializer. */
        register void *d30 __asm__("$4") = &node->pathState;
        /* DEBT(ORDER): Materialize the configuration and initializer argument before loading the remaining fields. */
        __asm__("" : "+r"(p40r), "+r"(d30));
        {
            /* DEBT(REG): Load the offset-0x4C field into v0 before the other message fields. */
            register void *p4Cr __asm__("$2") = ap->p4C;
            /* DEBT(ORDER): Load the offset-0x4C source before the following pair. */
            __asm__("" : "+r"(p4Cr));
            {
                /* DEBT(REG): Keep the offset-0x44 source in v1 across the float constant load. */
                register void *p44r __asm__("$3") = ap->p44;
                /* DEBT(REG): Keep the offset-0x48 source in a1 until it is stored. */
                register void *p48r __asm__("$5") = ap->p48;
                /* DEBT(REG): Reuse f0 for all four initial component values. */
                register float one __asm__("$f0") = 1.0f;
                /* DEBT(ORDER): Keep the message and both field values live through the constant load. */
                __asm__("" : "+r"(ap), "+r"(p44r), "+r"(p48r), "+f"(one));
                {
                    /* DEBT(REG): Reuse a2 for the pool once the message has been consumed. */
                    register void *p50r __asm__("$6") = ap->pool;
                    /* DEBT(ORDER): Load the pool before storing the other fields. */
                    __asm__("" : "+r"(p50r));
                    node->p4C = p4Cr;
                    /* DEBT(ORDER): Store the offset-0x4C field before the adjacent pointers. */
                    __asm__("" : : "m"(node->p4C));
                    node->p44 = p44r;
                    node->p48 = p48r;
                    node->pool = p50r;
                    node->p40 = p40r;
                    node->f20 = one;
                    node->flag54 = 0;
                    /* DEBT(ORDER): Clear the node flag before the final component stores. */
                    __asm__("" : : "m"(node->flag54));
                    node->f2C = one;
                    node->f28 = one;
                    /* DEBT(ORDER): Store the third component before passing the embedded state. */
                    __asm__("" : : "m"(node->f28));
                    node->f24 = one;
                }
            }
        }
        r = func_00282478(d30);
        /* DEBT(ORDER): Keep the initializer call and its result live through the end of the function. */
        __asm__("" : : "r"(r));
    }
}
