#include "mdc_draw.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0xAD0];
    float model[4][4];
    u8 padB10[0xC0];
    float lightPositions[4][4], lightColors[4][4];
    u8 padC50[0x288];
    s32 fadeFrames;
} FadeWork;

extern FadeWork *D_01B0A480;
extern MdcHdr *D_01B0A488;

extern void effect_target_set_texture_base(s32, s32, s32);
extern void *effect_target_get_handle(s32);
extern void effect_copy_screen_camera_mtx(void *, void *);

void yojimbo_summon_draw_yuna_mdc_task(void) {
    OverlayDraw draw;
    float m0[16];
    float m1[16];
    float m2[16];
    FadeWork *ctx = D_01B0A480;
    void *h;
    float (*mat_ptr)[4];

    effect_target_set_texture_base(0, 0x3C00, 0x2EE0);
    h = effect_target_get_handle(0);
    Ch_TextureLoadImage(h, -1);
    Ch_TextureLoadClut(h, -1);

    if (ctx->fadeFrames > 0) {
        ctx->fadeFrames -= 1;
    }

    mat_ptr = ctx->model;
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
        draw.baseLevel = (ctx->fadeFrames * 64 + (d - ctx->fadeFrames) * 128) / d;
        draw.lightLevel = (ctx->fadeFrames * 64) / 100;
    }

    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0MulMatrix(m0, m2, mat_ptr);
    sceVu0MulMatrix(m0, m1, m0);

    draw.matrix = m0;
    draw.lightColors = ctx->lightColors;
    draw.lightPositions = ctx->lightPositions;
    draw.localMatrix = mat_ptr;

    op1_mdc_draw(D_01B0A488, mdcRequest(&draw), mat_ptr, m2, m1);
    func_002DA610(0, 0);
    effect_target_set_texture_base(0, -1, -1);
}
