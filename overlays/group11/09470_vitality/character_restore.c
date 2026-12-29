#include "character_overlay.h"

/* The character draws itself again; the overlay removes itself after its next drawing. */
void EgoChrOvr_restore_chr(EgoChrOvr **arg)
{
    EgoChrOvr *ovr = *arg;

    ego_chr_set_draw_en_effect((EgoChr *)ovr->source, 1);
    ovr->flags |= CHR_OVR_DONE;
}
