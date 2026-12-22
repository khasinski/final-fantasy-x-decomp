/* Shared 09053-family helper (TU rank 40, 226 containers): init 256-node free ring. */
#include "p7_overlay.h"

typedef struct P7Node {
    struct P7Node *prev;
    /* DEBT(TYPE): union keeps alias set 0 so q->next store stays before D_01B07B18. */
    union {
        struct P7Node *p;
        int i;
    } next;
    int data[5];
} P7Node;

extern P7Node D_01B05F10[256];
extern int D_01B07B10;
extern int D_01B07B14;
extern P7Node *D_01B07B18;
extern int D_01B07B1C;
extern u16 D_01B07B20;

void effect_task_pool_init(void)
{
    P7Node *q;
    P7Node *p;
    int i;
    int n;

    p = D_01B05F10;
    p->prev = p + 255;
    for (i = 0; i < 255; i++) {
        q = p + 1;
        q->prev = p;
        p->next.p = q;
        p = q;
    }
    n = 256;
    D_01B07B20 = n;
    q->next.p = D_01B05F10;
    D_01B07B18 = D_01B05F10;
    D_01B07B10 = 0;
    D_01B07B14 = 0;
    D_01B07B1C = 0;
}

u16 effect_task_pool_free_count(void)
{
    return D_01B07B20;
}
