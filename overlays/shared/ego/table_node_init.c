#include "shared/ego/node/attach.h"

extern EgoClass g_ego_tbl_class; /* EgoTbl */

void EgoTbl_init(EgoTblInit *msg)
{
    EgoAttachBuffer(msg, &g_ego_tbl_class);
}
