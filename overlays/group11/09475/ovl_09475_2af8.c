#include "ffx/model_work.h"
#include "triangle_scene.h"
#include "mdc_draw.h"
#include "ovl_resident.h"

extern void effect_copy_screen_camera_mtx(void *, void *);
extern void effect_get_light_color_mtx(void *);
extern void effect_get_light_dir_mtx(void *);

void kozuka_draw_embedded_knife(Matrix model)
{
    int c28;
    OverlayDraw draw;
    float mat0[4][4];
    float mat1[4][4];
    float mat2[4][4];
    float mat3[4][4];
    float mat4[4][4];
    TriangleScene *s = g_scene;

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
    draw.alpha = (s->fadeFrames * 128) / TRIANGLE_FADE_FRAMES;
    c28 = 128;
    draw.baseLevel = c28;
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
    effect_copy_screen_camera_mtx(mat1, mat2);
    sceVu0MulMatrix(mat0, mat2, model);
    sceVu0MulMatrix(mat0, mat1, mat0);
    effect_get_light_color_mtx(mat3);
    effect_get_light_dir_mtx(mat4);

    draw.matrix = mat0;
    draw.lightColors = mat3;
    draw.lightPositions = mat4;
    draw.localMatrix = model;
    op1_mdc_draw(g_embedded_knife_mdc, mdcRequest(&draw), model, mat2, mat1);
}
