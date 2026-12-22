#include "p6_attach.h"

extern EgoClass D_01B08BF0; /* EgoTbl */

void func_01B0A340(EgoTblInit *a)
{
    EgoAttachBuffer(a, &D_01B08BF0);
}
