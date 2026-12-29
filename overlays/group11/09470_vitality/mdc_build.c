#include "character_overlay.h"
#include "shared/battle/resident_api.h"
#include "ffx/model_work.h"

typedef struct {
    EgoChrOvr *ovr;
    s32 mode;
    u32 *tex0;
} EgoChrOvrTexMode;

/* Copies the model of the character to the buffer and moves its textures to their own place in video memory. */
void EgoChrOvr_build_mdc(EgoChrOvrBuild *arg)
{
    EgoChrOvr *ovr = arg->ovr;
    Chr *chr = ((EgoChr *)ovr->source)->chr;
    s32 size = op_mdc_size_get(chr, arg->mode, arg->deleteHidden);

    if (arg->size < size) {
        return;
    }
    ovr->model = arg->buffer;
    arg->size = size;
    Ch_TextureSetImageBase(chr, -1, arg->imageBase >> 6);
    Ch_TextureSetClutBase(chr, -1, arg->clutBase >> 6);
    if (arg->deleteHidden != 0) {
        op_mdc_all_make_delhide(arg->buffer, chr, arg->mode, 0);
    } else {
        op_mdc_all_make(arg->buffer, chr, arg->mode, 0);
    }
}

void EgoChrOvr_set_tex_mode(EgoChrOvrTexMode *arg)
{
    EgoChrOvr *ovr = arg->ovr;

    ovr->flags &= ~CHR_OVR_LOAD_TEXTURE;
    switch (arg->mode) {
    case 0:
        ovr->flags |= CHR_OVR_LOAD_TEXTURE;
        break;
    case 2:
        ovr->flags |= CHR_OVR_LOAD_TEXTURE;
    case 1:
        ovr->tex0[0] = arg->tex0[0];
        ovr->tex0[1] = arg->tex0[1];
        break;
    }
    ovr->mode = arg->mode;
}
