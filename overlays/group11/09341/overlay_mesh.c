#include "ffx/model_work.h"
#include "shared/ego/draw/smoke_character_overlay.h"
#include "shared/battle/resident_api.h"

static __inline__ void *make_mdc_delhide(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make_delhide(buf, chr, mode, work);
    return buf;
}

static __inline__ void *make_mdc(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make(buf, chr, mode, work);
    return buf;
}

void EgoChrOvr_build_mdc(EgoChrOvrBuildUnchecked *args)
{
    EgoChrOvr *overlay = args->overlay;
    void *buffer = args->buffer;
    EgoChr *character = overlay->chr;
    struct Chr *chr;

    overlay->mdc = buffer;
    chr = (struct Chr *)character->chr;
    args->size = op_mdc_size_get(chr, args->mode, args->hide);
    Ch_TextureSetImageBase(chr, -1, args->texBase >> 6);
    Ch_TextureSetClutBase(chr, -1, args->clutBase >> 6);
    if (args->hide != 0) {
        make_mdc_delhide(args->buffer, chr, args->mode, 0);
    } else {
        make_mdc(args->buffer, chr, args->mode, 0);
    }
}

void EgoChrOvr_set_tex_mode(EgoChrOvrTexMode *args)
{
    EgoChrOvr *overlay = args->overlay;

    overlay->flags &= ~EGO_CHR_OVR_LOAD_TEXTURE;
    switch (args->mode) {
    case 2:
        overlay->flags |= EGO_CHR_OVR_LOAD_TEXTURE;
    case 1:
        ((u32 *)&overlay->tex0)[0] = args->tex0[0];
        ((u32 *)&overlay->tex0)[1] = args->tex0[1];
        break;
    }
    overlay->texMode = args->mode;
}
