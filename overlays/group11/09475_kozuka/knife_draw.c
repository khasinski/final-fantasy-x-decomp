#include "ffx/model_work.h"
#include "knife_attachment.h"
#include "shared/draw/mdc_draw.h"
#include "shared/battle/resident_api.h"

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void effect_get_light_color_mtx(void *);
extern void effect_get_light_dir_mtx(void *);

void kozuka_draw_embedded_knife(Matrix model)
{
    int opaque;
    OverlayDraw draw;
    float model_screen_mtx[4][4];
    float screen_mtx[4][4];
    float camera_mtx[4][4];
    float lightColors[4][4];
    float lightDirections[4][4];
    TriangleScene *scene = g_scene;

    draw.flags = 28;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 68;
    draw.drawIdHi = 128;
    draw.x0A = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 128;
    draw.green = 128;
    draw.blue = 128;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.alpha = (scene->fadeFrames * 128) / TRIANGLE_FADE_FRAMES;
    opaque = 128;
    draw.baseLevel = opaque;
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
    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0MulMatrix(model_screen_mtx, camera_mtx, model);
    sceVu0MulMatrix(model_screen_mtx, screen_mtx, model_screen_mtx);
    effect_get_light_color_mtx(lightColors);
    effect_get_light_dir_mtx(lightDirections);

    draw.matrix = model_screen_mtx;
    draw.lightColors = lightColors;
    draw.lightPositions = lightDirections;
    draw.localMatrix = model;
    op1_mdc_draw(g_embedded_knife_mdc, mdcRequest(&draw), model, camera_mtx, screen_mtx);
}
