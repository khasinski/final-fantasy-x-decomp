#include "ffx/model_work.h"
#include "ego.h"

struct Chr;

typedef struct SubAd28 {
    u8 pad0[0x54];
    void *f54;
    struct Chr *f58;
} SubAd28;

typedef struct EgoLzrMv {
    EgoClass *klass;
    struct EgoLzrMv *prev;
    struct EgoLzrMv *next;
    struct EgoLzrMv *tail;
    struct EgoLzrMv *head;
    struct EgoLzrMv *parent;
    u16 child_count;
    u8 flag_1a;
    u8 flag_1b;
    void *f1C;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0xB6];
    void *fE0;
    void *fE4;
    s32 fE8;
    s32 fEC;
    u16 fF0;
    u16 fF2;
    SubAd28 *fF4;
    u32 fF8;
    u32 padFC;
    void *f100;
} EgoLzrMv;

typedef struct {
    EgoLzrMv *obj;
    EgoLzrMv *parent;
    void *f08;
    u16 f0C;
    u16 f0E;
    void *f10;
    void *f14;
    SubAd28 *f18;
    void *f1C;
} ArgAd28;

extern EgoClass g_ego_lzr_mv_class; /* EgoLzrMv */
extern u32 MsGetChrModelID(void *);
struct Chr;

void EgoLzrMv_init_with_mdc(ArgAd28 *a0) {
    EgoLzrMv *n = a0->obj;
    EgoLzrMv *p = a0->parent;
    EgoLzrMv *cur;
    u32 id;

    n->flag_1a = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag_1b = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->child_count++;
    }

    {
        u16 c = a0->f0C;
        u16 one = 1;
        EgoLzrMv *v0 = a0->obj;
        register void *v1 __asm__("$3") = a0->f10; /* DEBT(REG): pin to match ee-gcc register allocation */
        v0->f20 = c;
        {
            void *f8 = a0->f08;
            u16 e;
            SubAd28 *a2;
            e = a0->f0E;
            n->fE0 = v1;
            a2 = a0->f18;
            __asm__("" :  : "r"(e), "r"(v1), "r"(f8), "r"(a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v0->f1C = f8;
            v0->f22 = e;
            v0->f28 = 0;
            v0->f26 = 0;
            v0->f24 = 0;
            {
                void *arg0;
                v1 = a0->f14;
                arg0 = a2->f54;
                n->fE8 = 0;
                n->f28 = 0;
                n->f26 = 0;
                n->fF0 = 0;
                n->fEC = 0;
                n->fE4 = v1;
                n->fF2 = one;
                n->fF4 = a2;
                id = MsGetChrModelID(arg0);
            }
        }
    }
    n->fF8 = id;
    n->f100 = a0->f1C;

    switch (id) {
    case 0x1071:
    case 0x1088:
    case 0x1089:
    case 0x108C:
        op_mdc_all_make_delhide(n->f100, n->fF4->f58, 0, 0);
        break;
    default:
        n->f100 = 0;
        break;
    }

    a0->obj->klass = &g_ego_lzr_mv_class;
}
