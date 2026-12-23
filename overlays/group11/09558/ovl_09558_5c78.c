#include "ffx/model_work.h"
#include "model_node.h"
#include "ovl_resident.h"


void EgoChrOvr_build_mdc(ModelBuild *arg)
{
    CharacterDraw *o = arg->draw;
    struct Chr *character = o->source->character;
    int sz;
    int flag;

    sz = op_mdc_size_get(character, arg->mode, arg->flags);
    if (arg->size < sz) {
        return;
    }
    arg->size = sz;
    o->model = arg->buffer;
    Ch_TextureSetImageBase(character, -1, 0x3C00);
    Ch_TextureSetClutBase(character, -1, 0x2EE0);
    flag = arg->flags;
    if (flag != 0) {
        op_mdc_all_make_delhide(arg->buffer, character, arg->mode, arg->work);
    } else {
        op_mdc_all_make(arg->buffer, character, arg->mode, arg->work);
    }
}
