#include "shared/ego/node/attach.h"

extern EgoClass g_ego_tbl_class; /* EgoTbl */

void EgoTbl_init(EgoTblInit *a)
{
    EgoAttachBuffer(a, &g_ego_tbl_class);
}
