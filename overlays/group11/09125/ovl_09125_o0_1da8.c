/* Shared P6 -O0 helper: install the class selected by the layout and attach (76B, -O0). */
#include "p6_overlay.h"

extern EgoClass D_01B00180; /* The layout selects the concrete class. */
extern void func_01B01F60(EgoAttachArg *arg);

void func_01B01DA8(EgoAttachArg *a)
{
    a->node->klass = &D_01B00180;
    func_01B01F60(a);
}
