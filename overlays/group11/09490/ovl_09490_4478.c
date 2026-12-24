#include "ffx/model_work.h"
#include "trail_scene.h"
#include "mdc_draw.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "p1_overlay.h"
extern float Ch_GetDataScale(void *);
typedef float Mtx4[4][4];

extern float Ch_GetScaleX(void *);
extern float Ch_GetScaleY(void *);
extern float Ch_GetScaleZ(void *);
extern void mtx_rot_zxy(Mtx4, void *);
extern void effect_copy_screen_camera_mtx(Mtx4, Mtx4);
extern void effect_get_light_color_mtx(Mtx4);
extern void effect_get_light_dir_mtx(Mtx4);

void blitz_weapon_draw_mdc(float *angles, float *position, s32 alpha) {
    OverlayDraw draw;
    Mtx4 mtx0;
    Mtx4 mtx1;
    Mtx4 mtx2;
    Mtx4 mtx3;
    Mtx4 mtx4;
    Mtx4 mtx5;
    struct Chr *ch;
    float s;

    draw.flags = 0x1C;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 0x44;
    draw.alpha = alpha;
    draw.drawIdHi = 0x80;
    draw.red = 0x80;
    draw.green = 0x80;
    draw.blue = 0x80;
    draw.baseLevel = 0x80;
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.u = 0;
    draw.v = 0;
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
    draw.lightLevel = 0;

    ch = effect_caster_weapon_get_handle();
    sceVu0UnitMatrix(mtx0);
    s = Ch_GetDataScale(ch) * 0.001f;
    mtx0[0][0] = mtx0[1][1] = mtx0[2][2] = s;
    mtx0[0][0] *= Ch_GetScaleX(ch);
    mtx0[1][1] *= Ch_GetScaleY(ch);
    mtx0[2][2] *= Ch_GetScaleZ(ch);

    mtx_rot_zxy(mtx0, angles);
    MMI_COPY_VEC_A3(mtx0[3], position);

    effect_copy_screen_camera_mtx(mtx2, mtx3);
    sceVu0MulMatrix(mtx1, mtx3, mtx0);
    sceVu0MulMatrix(mtx1, mtx2, mtx1);
    effect_get_light_color_mtx(mtx4);
    effect_get_light_dir_mtx(mtx5);

    draw.matrix = mtx1;
    draw.lightColors = mtx4;
    draw.lightPositions = mtx5;
    draw.localMatrix = mtx0;

    Ch_TextureSetImageBase(ch, -1, 0x3C00);
    Ch_TextureSetClutBase(ch, -1, 0x2EE0);
    Ch_TextureLoadImage(ch, -1);
    Ch_TextureLoadClut(ch, -1);
    op1_mdc_draw(g_weapon_mdc, mdcRequest(&draw), mtx0, mtx3, mtx2);
    Ch_TextureSetImageBase(ch, -1, -1);
    Ch_TextureSetClutBase(ch, -1, -1);
}
