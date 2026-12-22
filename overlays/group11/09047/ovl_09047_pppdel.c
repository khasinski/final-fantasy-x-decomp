#include "p6_overlay.h"

/* F2 TU rank 180: destroy a EgoNdPart. Compiled with -O0. */

void func_01B0AA50(EgoPartRef *a);

void func_01B0B5E0(register EgoNdPart *obj)
{
    EgoPartRef ref;

    ref.obj = obj;
    func_01B0AA50(&ref);
}
