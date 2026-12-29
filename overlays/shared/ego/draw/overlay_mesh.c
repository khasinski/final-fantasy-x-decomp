#include "shared/ego/character/power_character_overlay.h"
#include "ffx/model_work.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoChrOvr *overlay;
    float fogBlendHeight, fogEdgeY, fogEdgeYGoal, fogEdgeYStep;
} ChrOvrFadeRange;

/* Arguments of EgoChrOvr_build_mdc, see ego_chr_ovr_build_mdc. */
typedef struct {
    EgoChrOvr *overlay;
    void *buffer;
    int size;                   /* of the buffer, then of the model in it */
    int unk0C, unk10;
    int mode;                   /* 0x14 */
    void *work;                 /* 0x18 */
    int hidden;                 /* 0x1C */
} ChrOvrBuild;

void EgoChrOvr_mark_done(EgoChrOvr **msg)
{
    (*msg)->flags |= 0x10;
}

void EgoChrOvr_set_fade_range(ChrOvrFadeRange *msg)
{
    EgoChrOvr *overlay = msg->overlay;

    overlay->fogBlendHeight = msg->fogBlendHeight;
    overlay->flags |= 4;
    overlay->fogEdgeY = msg->fogEdgeY;
    overlay->fogEdgeYGoal = msg->fogEdgeYGoal;
    overlay->fogEdgeYStep = msg->fogEdgeYStep;
}

/* One half of the GS register TEX0; the base of the texels is in the first one, the base of the CLUT in the second. */
static __inline__ u32 tex0_word(Oef2Texture *texture, int index)
{
    return ((u32 *)&texture->header)[index];
}

/* Builds the model with the base addresses of the overlay's texture; nothing happens when the buffer is too small. */
int EgoChrOvr_build_mdc(ChrOvrBuild *msg)
{
    EgoChrOvr *overlay = msg->overlay;
    struct Chr *chr = overlay->source->chr;
    int size = op_mdc_size_get(chr, msg->mode, 0);

    if (msg->size < size) {
        NO_RESULT;
    }
    msg->size = size;
    overlay->model = msg->buffer;
    Ch_TextureSetImageBase(chr, -1, tex0_word(overlay->texture, 0) & 0x3FFF);
    Ch_TextureSetClutBase(chr, -1, (tex0_word(overlay->texture, 1) >> 5) & 0x3FFF);
    if (msg->hidden) {
        op_mdc_all_make_delhide(msg->buffer, chr, msg->mode, msg->work);
    } else {
        op_mdc_all_make(msg->buffer, chr, msg->mode, msg->work);
    }
    Ch_TextureSetImageBase(chr, -1, -1);
    return Ch_TextureSetClutBase(chr, -1, -1);
}
