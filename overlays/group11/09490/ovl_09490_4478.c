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
    Mtx4 world;
    Mtx4 screenWorld;
    Mtx4 screen;
    Mtx4 camera;
    Mtx4 lightColors;
    Mtx4 lightDirections;
    struct Chr *chr;
    float scale;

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

    chr = effect_caster_weapon_get_handle();
    sceVu0UnitMatrix(world);
    scale = Ch_GetDataScale(chr) * 0.001f;
    world[0][0] = world[1][1] = world[2][2] = scale;
    world[0][0] *= Ch_GetScaleX(chr);
    world[1][1] *= Ch_GetScaleY(chr);
    world[2][2] *= Ch_GetScaleZ(chr);

    mtx_rot_zxy(world, angles);
    MMI_COPY_VEC_A3(world[3], position);

    effect_copy_screen_camera_mtx(screen, camera);
    sceVu0MulMatrix(screenWorld, camera, world);
    sceVu0MulMatrix(screenWorld, screen, screenWorld);
    effect_get_light_color_mtx(lightColors);
    effect_get_light_dir_mtx(lightDirections);

    draw.matrix = screenWorld;
    draw.lightColors = lightColors;
    draw.lightPositions = lightDirections;
    draw.localMatrix = world;

    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
    op1_mdc_draw(g_weapon_mdc, mdcRequest(&draw), world, camera, screen);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
