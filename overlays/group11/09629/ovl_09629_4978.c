#include "../09622/ego_chr_ovr.h"

void EgoChrOvr_enable(EgoChrOvr **msg)
{
    EgoChrOvr *overlay = *msg;

    overlay->flags |= 1;
}
