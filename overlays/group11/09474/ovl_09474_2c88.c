#include "mdc_draw.h"

#include "ovl_resident.h"
#include "yojimbo_scene.h"
extern MdcHdr *g_yuna_mdc;

extern void effect_target_set_texture_base(s32, s32, s32);
extern void *effect_target_get_handle(s32);
extern void effect_copy_screen_camera_mtx(void *, void *);

void yojimbo_summon_draw_yuna_mdc_task(void) {
    OverlayDraw draw;
    float m0[16];
    float m1[16];
    float m2[16];
    YojimboWork *w = g_scene;
    void *h;
    float (*mat_ptr)[4];

    effect_target_set_texture_base(0, 0x3C00, 0x2EE0);
    h = effect_target_get_handle(0);
    Ch_TextureLoadImage(h, -1);
    Ch_TextureLoadClut(h, -1);

    if (w->yunaFadeFrames > 0) {
        w->yunaFadeFrames -= 1;
    }

    mat_ptr = &w->yunaMatrix.r[0].f;
    draw.flags = 0x5C;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 0x44;
    draw.drawIdHi = 0x80;
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 0x80;
    draw.green = 0x80;
    draw.blue = 0x80;
    draw.alpha = 0x80;
    draw.x1C = 0;
    draw.x1D = 0;
    draw.x1E = 0;
    draw.x1F = 0;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.x40 = 0;
    draw.x42 = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    {
        int d = 100;
        draw.baseLevel = (w->yunaFadeFrames * 64 + (d - w->yunaFadeFrames) * 128) / d;
        draw.lightLevel = (w->yunaFadeFrames * 64) / 100;
    }

    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0MulMatrix(m0, m2, mat_ptr);
    sceVu0MulMatrix(m0, m1, m0);

    draw.matrix = m0;
    draw.lightColors = w->lightColors;
    draw.lightPositions = w->lightPositions;
    draw.localMatrix = mat_ptr;

    op1_mdc_draw(g_yuna_mdc, mdcRequest(&draw), mat_ptr, m2, m1);
    sceGsSyncPath(0, 0);
    effect_target_set_texture_base(0, -1, -1);
}
