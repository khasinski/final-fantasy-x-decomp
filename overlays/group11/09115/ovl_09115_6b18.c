#include "p6_attach.h"

extern EgoClass D_01B08BF0; /* EgoTbl */

void EgoTbl_init(EgoTblInit *a)
{
    EgoAttachBuffer(a, &D_01B08BF0);
}
