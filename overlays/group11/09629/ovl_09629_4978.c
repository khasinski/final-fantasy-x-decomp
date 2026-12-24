#include "../09622/ego_chr_ovr.h"

void EgoChrOvr_enable(EgoChrOvr **arg)
{
    EgoChrOvr *overlay = *arg;

    overlay->flags |= 1;
}
