#include "p8_overlay.h"

/* File 09053, 0x01B03E28..0x01B03F6C. The registered implementation for this
 * placement and its siblings is group11/09076/ovl_09076_3480.c. */

extern P8Task *D_01B07B10; /* active list head */
extern P8Task *D_01B07B14; /* active list tail */
extern P8Task *D_01B07B18; /* free ring */
extern P8Task *D_01B07B1C; /* iteration cursor */
extern u16 D_01B07B20;     /* free count */

void func_01B03FF0(P8Task *t);

void func_01B03E28(P8Task *t)
{
    while (t->top->link != 0) {
        func_01B03FF0(t);
    }
    if (t->prev != 0) {
        t->prev->next = t->next;
    }
    if (t->next != 0) {
        t->next->prev = t->prev;
    }
    if (D_01B07B10 == t) {
        D_01B07B10 = t->next;
    }
    if (D_01B07B14 == t) {
        D_01B07B14 = t->prev;
    }
    if (D_01B07B1C == t) {
        D_01B07B1C = t->next;
    }
    if (D_01B07B18 != 0) {
        t->next = D_01B07B18;
        t->prev = D_01B07B18->prev;
        D_01B07B18->prev = t;
    } else {
        t->next = t;
        t->prev = t;
    }
    D_01B07B18 = t;
    if (++D_01B07B20 == 256) {
        D_01B07B10 = 0;
    }
}

