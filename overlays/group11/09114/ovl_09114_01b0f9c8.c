#include "p6_attach.h"

extern EgoClass g_vt_f9c8; /* EgoTbl */

void func_01B0F9C8(EgoTblInit *a)
{
    EgoAttachBuffer(a, &g_vt_f9c8);
}
