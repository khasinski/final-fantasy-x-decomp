#include "shared/draw/mdc_draw.h"

#include "shared/battle/resident_api.h"
#include "yojimbo_scene.h"
extern MdcHdr *g_yuna_mdc;

extern void effect_target_set_texture_base(s32, s32, s32);
extern void *effect_target_get_handle(s32);
extern void effect_copy_screen_camera_mtx(void *, void *);

void yojimbo_summon_draw_yuna_mdc_task(P8Task *task) {
    OverlayDraw draw;
    float model_screen_mtx[16];
    float screen_mtx[16];
    float camera_mtx[16];
    YojimboWork *w = g_scene;
    void *chr;
    float (*model)[4];

    effect_target_set_texture_base(0, 0x3C00, 0x2EE0);
    chr = effect_target_get_handle(0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);

    if (w->yunaFadeFrames > 0) {
        w->yunaFadeFrames -= 1;
    }

    model = &w->yunaMatrix.r[0].f;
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
        int duration = 100;
        draw.baseLevel = (w->yunaFadeFrames * 64 + (duration - w->yunaFadeFrames) * 128) / duration;
        draw.lightLevel = (w->yunaFadeFrames * 64) / 100;
    }

    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0MulMatrix(model_screen_mtx, camera_mtx, model);
    sceVu0MulMatrix(model_screen_mtx, screen_mtx, model_screen_mtx);

    draw.matrix = model_screen_mtx;
    draw.lightColors = w->lightColors;
    draw.lightPositions = w->lightPositions;
    draw.localMatrix = model;

    op1_mdc_draw(g_yuna_mdc, mdcRequest(&draw), model, camera_mtx, screen_mtx);
    sceGsSyncPath(0, 0);
    effect_target_set_texture_base(0, -1, -1);
}
