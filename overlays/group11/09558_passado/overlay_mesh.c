#include "ffx/model_work.h"
#include "character_overlay.h"
#include "shared/battle/resident_api.h"

void EgoChrOvr_build_mdc(ModelBuild *arg)
{
    CharacterDraw *o = arg->draw;
    struct Chr *character = ((EgoChr *)o->source)->chr;
    int size = op_mdc_size_get(character, arg->mode, arg->hide);

    if (arg->size < size) {
        return;
    }
    arg->size = size;
    o->model = arg->buffer;
    Ch_TextureSetImageBase(character, -1, 0x3C00);
    Ch_TextureSetClutBase(character, -1, 0x2EE0);
    if (arg->hide != 0) {
        op_mdc_all_make_delhide(arg->buffer, character, arg->mode, arg->work);
    } else {
        op_mdc_all_make(arg->buffer, character, arg->mode, arg->work);
    }
}
