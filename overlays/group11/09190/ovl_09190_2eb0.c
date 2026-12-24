#include "ego.h"
#include "ovl_resident.h"

typedef struct EgoTgtsView EgoTgtsView;
struct EgoTgtsView {
    EgoClass *klass;
    EgoTgtsView *p04;
    EgoTgtsView *p08;
    EgoTgtsView *p0C;
    EgoTgtsView *p10;
    EgoTgtsView *p14;
    u16 h18;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    u8 arr20[8][0xA0];
    void *p520;
    int w524;
    u8 *p528;
    int w52C;
    int w530;
    u8 b534;
};

typedef struct {
    EgoTgtsView *p00;
    EgoTgtsView *p04;
    int w08;
    int w0C;
    u8 b10;
} Ovl2eb0Args;

typedef struct {
    void *p00;
    void *p04;
    int w08;
    u8 b0C;
} Ovl4ab8Args;

extern EgoClass g_ego_tgts_class; /* EgoTgts */
extern u8 *MsGetTargetLinkList(int, int *);
extern void EgoChr_init(Ovl4ab8Args *);

static __inline__ void call_4ab8(void *p00, void *p04, int w08, u8 b0C)
{
    Ovl4ab8Args a;
    a.p00 = p00;
    a.p04 = p04;
    a.w08 = w08;
    a.b0C = b0C;
    EgoChr_init(&a);
}

void EgoTgts_init_link_list(Ovl2eb0Args *args)
{
    EgoTgtsView *node = args->p00;
    EgoTgtsView *parent = args->p04;
    u8 *p;
    int i;

    node->klass = &g_ego_tgts_class;
    node->b1A = 0xFF;
    node->p10 = node;
    node->p0C = node;
    node->p14 = parent;
    node->b1B = 0;
    if (parent != 0) {
        node->p04 = parent;
        node->p08 = parent->p10;
        if (parent->p10 == parent) {
            parent->p0C = node;
        } else {
            parent->p10->p04 = node;
        }
        parent->p10 = node;
        parent->h18++;
    }

    node->w52C = args->w0C;
    {
        int w08 = args->w08;
        node->w530 = w08;
        node->b534 = args->b10;
        p = MsGetTargetList(w08, &node->w524);
    }
    node->p528 = MsGetTargetLinkList(node->w530, &node->w524);

    for (i = 0; i < node->w524; i++) {
        call_4ab8(node->arr20[i], args->p04, node->p528[i], 0);
        if (*p == node->p528[i]) {
            node->p520 = node->arr20[i];
        }
    }
}
