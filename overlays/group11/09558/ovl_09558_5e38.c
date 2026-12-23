#include "model_node.h"
#include "ovl_resident.h"

extern EgoClass D_01B03670; /* EgoChrOvr */

void EgoChrOvr_init(CharacterInit *arg)
{
    CharacterMessage message;
    CharacterDraw *draw = arg->draw;
    draw->node.klass = &D_01B03670;
    EgoLinkChild(&draw->node, arg->parent);
    sceVu0UnitMatrix(draw->matrix);

    {
        volatile CharacterDraw *ordered = draw; /* DEBT(FAKE): volatile pointer only steers field store order */
        EgoVec *light = arg->light;
        u32 col;
        void *resource;
        EgoStdMat *transform;
        u8 baseLevel;
        float f84;
        u16 flags;
        CharacterNode *source;
        u16 delay;
        CharacterMessage *request;
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        col = 0x80808080;
        resource = arg->resource;
        transform = arg->transform;
        baseLevel = 0x80;
        f84 = 20000.0f;
        flags = 2;
        __asm__("" :  : "r"(resource), "r"(transform), "r"(baseLevel), "f"(f84), "r"(flags)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        source = arg->source;
        delay = 1;
        ordered->baseLevel = baseLevel;
        request = &message;
        __asm__("" : "+r"(request) : "r"(delay)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        ordered->color = col;
        ordered->lightLevel = 0;
        ordered->model = 0;
        ordered->f88 = 0.0f;
        ordered->mode = 0;
        ordered->resource = resource;
        ordered->flags = flags;
        ordered->transform = transform;
        ordered->light = light;
        ordered->delay = delay;
        ordered->f84 = f84;
        message.source = source;
        ordered->source = source;
        message.restore = 0;
        func_01B06FE0(request);
    }

    Ch_SetCalcNorm(draw->source->character, 1);
}
