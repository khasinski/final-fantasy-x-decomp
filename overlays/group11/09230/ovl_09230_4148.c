#include "ego.h"

#include "ovl_resident.h"
typedef struct Node_09230 {
    EgoClass *klass;
    struct Node_09230 *prev;
    struct Node_09230 *next;
    struct Node_09230 *head;
    struct Node_09230 *tail;
    struct Node_09230 *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0xF4];
    int w110;
    int w114;
    int w118;
    float f11C;
    u8 pad120[0x20];
    int w140;
    int w144;
    int w148;
    int w14C;
    u8 f150[0x10];
    u8 f160[0x10];
    u8 f170[0x10];
    u8 f180[0x50];
    u8 f1D0[0x10];
    float f1E0;
    float f1E4;
    float f1E8;
    int w1EC;
    int w1F0;
    int w1F4;
    int w1F8;
    int w1FC;
    int w200;
    int w204;
} Node_09230;

typedef struct {
    Node_09230 *n;
    float f04;
    int w08;
} Arg4148;

struct Chr;

static inline void init_node(Node_09230 *n, Node_09230 *p, EgoClass *klass)
{
#include "shared/init_node_09230_body.inc.c"
}

void EgoOvrMat_start_lerp(Arg4148 *a)
{
    Node_09230 *n = a->n;
    n->w1FC = 1;
    n->w200 = 0;
    n->f1E4 = a->f04 - n->f1E8;
    n->f1E0 = n->f1E8;
    n->w204 = a->w08;
}
