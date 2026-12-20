#include "ovl_resident.h"
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct OvlNode_09190_2eb0 OvlNode_09190_2eb0;
struct OvlNode_09190_2eb0 {
    void *vtbl;
    OvlNode_09190_2eb0 *p04;
    OvlNode_09190_2eb0 *p08;
    OvlNode_09190_2eb0 *p0C;
    OvlNode_09190_2eb0 *p10;
    OvlNode_09190_2eb0 *p14;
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
    OvlNode_09190_2eb0 *p00;
    OvlNode_09190_2eb0 *p04;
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

extern u8 D_01B01838[];
extern u8 *func_001E55F0(int, int *);
extern void func_01B04AB8(Ovl4ab8Args *);

static __inline__ void call_4ab8(void *p00, void *p04, int w08, u8 b0C)
{
    Ovl4ab8Args a;
    a.p00 = p00;
    a.p04 = p04;
    a.w08 = w08;
    a.b0C = b0C;
    func_01B04AB8(&a);
}

void ovl_09190_2eb0(Ovl2eb0Args *args)
{
    OvlNode_09190_2eb0 *node = args->p00;
    OvlNode_09190_2eb0 *parent = args->p04;
    u8 *p;
    int i;

    node->vtbl = D_01B01838;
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
        p = func_001E53D0(w08, &node->w524);
    }
    node->p528 = func_001E55F0(node->w530, &node->w524);

    for (i = 0; i < node->w524; i++) {
        call_4ab8(node->arr20[i], args->p04, node->p528[i], 0);
        if (*p == node->p528[i]) {
            node->p520 = node->arr20[i];
        }
    }
}
