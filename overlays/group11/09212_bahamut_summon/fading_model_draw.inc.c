#include "ffx/model_work.h"
#include "shared/draw/mdc_draw.h"
#include "shared/particle/trail/model_trail.h"

extern SCENE_TYPE *SCENE;
extern MdcHdr *MODEL;

void yiSetBackColor(void *rgba);
struct Chr *GET_CHARACTER(int idx);
void SET_RANGE(int idx, int imageBase, int clutBase);
void *Sg_PacketGetPtr(void);
void Ch_TextureLoadImage(struct Chr *chr, int index);
void Ch_TextureLoadClut(void *chr, int index);
void GET_MATRICES(void *screen, void *camera);
void sceVu0MulMatrix(void *dst, void *lhs, void *rhs);
int sceGsSyncPath(int mode, int timeout);
void op_oef2_tex_clut_ovl_trans(u32 mask);
void INIT_RESOURCE(ModelTrail *, TrailRes *);

void UPDATE_COLOR(ModelColorFade *fade)
{
    s32 remaining, duration, elapsed;

    if (fade->remaining > 0) {
        fade->remaining--;
    }
    remaining = fade->remaining;
    duration = fade->duration;
    elapsed = duration - remaining;
    fade->current[0] = (fade->start[0] * remaining + fade->end[0] * elapsed) / duration;
    fade->current[1] = (fade->start[1] * remaining + fade->end[1] * elapsed) / duration;
    fade->current[2] = (fade->start[2] * remaining + fade->end[2] * elapsed) / duration;
    fade->current[3] = 0x80;
    yiSetBackColor(fade->current);
}

void BUILD_MODEL(void)
{
    struct Chr *character = GET_CHARACTER(-1);

    SET_RANGE(-1, 0x3C00, 0x2EE0);
    op_mdc_all_make_delhide(MODEL, character, 2, Sg_PacketGetPtr());
    SET_RANGE(-1, -1, -1);
}

void DRAW_MODEL(void)
{
    OverlayDraw draw;
    float transform[4][4];
    float camera[4][4];
    float local[4][4];
    SCENE_TYPE *scene = SCENE;
    void *model = scene->model;
    struct Chr *character;

    SET_RANGE(-1, 0x3C00, 0x2EE0);
    character = GET_CHARACTER(-1);
    Ch_TextureLoadImage(character, -1);
    Ch_TextureLoadClut(character, -1);
    draw.flags = 0x5C;
    draw.packetStart = Sg_PacketGetPtr();
    draw.alphaMode = 0x44;
    draw.alphaFix = 0x80;
    draw.unused0A = 0;
    draw.textureOffset = 0;
    draw.paletteOffset = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 0x80;
    draw.green = 0x80;
    draw.blue = 0x80;
    draw.alpha = 0x80;
    draw.specularRed = 0;
    draw.specularGreen = 0;
    draw.specularBlue = 0;
    draw.specularAlpha = 0;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.otIndex = 0;
    draw.depthBias = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    {
        int d = 100;
        draw.baseLevel = ((d - scene->set.fadeFrames) * 64) / d;
        draw.lightLevel = (scene->set.fadeFrames * 128 + (100 - scene->set.fadeFrames) * 64) / 100;
    }
    GET_MATRICES(camera, local);
    sceVu0MulMatrix(transform, local, model);
    sceVu0MulMatrix(transform, camera, transform);
    draw.matrix = transform;
    draw.lightColors = scene->lightColors;
    draw.lightPositions = scene->lightPositions;
    draw.localMatrix = model;
    op1_mdc_draw(MODEL, mdcRequest(&draw), model, local, camera);
    sceGsSyncPath(0, 0);
    SET_RANGE(-1, -1, -1);
    op_oef2_tex_clut_ovl_trans(0xFFFFFFFFU);
}

void INIT_TRAIL(ModelTrail *trail, TrailRes *resource)
{
    u8 *valid;
    int i;

    INIT_RESOURCE(trail, resource);
    trail->endColor.word = 0;
    trail->startColor.word = 0x80808080U;
    trail->head = 0;
    trail->startScale = 1.0f;
    trail->endScale = 1.0f;
    valid = &trail->valid[127];
    for (i = 127; i >= 0; i--) {
        *valid-- = 0;
    }
}
