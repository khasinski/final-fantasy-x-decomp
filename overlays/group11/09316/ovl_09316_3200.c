/* EE Battle-Effect Overlay: group 0x11, file 09316 (0x01B03200..0x01B03380)
 * Shared across open battle-effect containers (2 functions, 384 bytes)
 */
#include "ego.h"

typedef struct EgoChrs EgoChrs;
struct EgoChrs {
    EgoClass *klass;       /* 0x00 */
    EgoChrs *prev;      /* 0x04 */
    EgoChrs *next;      /* 0x08 */
    EgoChrs *child_h;   /* 0x0C */
    EgoChrs *child_t;   /* 0x10 */
    EgoChrs *parent;    /* 0x14 */
    u16 child_cnt;       /* 0x18 */
    u8 flag1A;           /* 0x1A */
    u8 flag1B;           /* 0x1B */
    u8 pad1C[4];         /* 0x1C */
    u8 items[8][0xA0];   /* 0x20 */
    int count;           /* 0x520 */
    int chr;             /* 0x524 */
    int unk528;          /* 0x528 */
};

typedef struct CtorArg3200 {
    EgoChrs *self;
    EgoChrs *parent;
    int unk08;
    int chr;
} CtorArg3200;

extern EgoClass g_ego_chrs_class; /* EgoChrs */

u8 *MsGetBattleList(int chr, int *out_cnt);
void EgoChr_init(void *m);
void EgoChr_detach_thunk(void *m);
void EgoChr_restore_thunk(void *m);

void EgoChrs_init(CtorArg3200 *a0)
{
    struct {
        u8 *item;
        EgoChrs *parent;
        int idx;
        u8 flag;
    } m;
    EgoChrs *s = a0->self;
    EgoChrs *p = a0->parent;
    u8 *list;
    int i;
    u8 *it;

    s->klass = &g_ego_chrs_class;
    s->flag1A = 0xFF;
    s->child_t = s;
    s->child_h = s;
    s->parent = p;
    s->flag1B = 0;
    if (p != 0) {
        s->prev = p;
        s->next = p->child_t;
        if (p->child_t == p) {
            p->child_h = s;
        } else {
            p->child_t->prev = s;
        }
        p->child_t = s;
        p->child_cnt++;
    }
    s->unk528 = a0->unk08;
    s->chr = a0->chr;
    list = MsGetBattleList(a0->chr, &s->count);
    for (i = 0; i < s->count; i++) {
        int idx = list[i];
        m.item = s->items[i];
        m.parent = a0->parent;
        m.idx = idx;
        m.flag = 0;
        EgoChr_init(&m);
    }
}

void EgoChrs_cleanup(EgoChrs **a0)
{
    u8 *m0;
    u8 *m1;
    EgoChrs *s = *a0;
    u8 *it = s->items[0];
    int i;

    for (i = 0; i < s->count; i++, it += 0xA0) {
        m0 = it;
        EgoChr_detach_thunk(&m0);
        m1 = it;
        EgoChr_restore_thunk(&m1);
    }
}
