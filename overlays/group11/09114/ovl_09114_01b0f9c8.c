#include "p6_attach.h"

extern EgoClass g_vt_f9c8; /* EgoTbl */

void EgoTbl_init(EgoTblInit *a)
{
    EgoAttachBuffer(a, &g_vt_f9c8);
}
