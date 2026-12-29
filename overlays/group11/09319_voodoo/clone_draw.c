#include "ffx/model_work.h"
#include "shared/draw/mdc_draw.h"
#include "scene.h"
#include "shared/target/target_set.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern float g_clone_scales[];
extern MdcHdr *g_clone_mdc;
extern VoodooWork *g_scene_work;
extern u8 *g_clone_hsv_palette;

extern void Ch_SetSysMotion(void *, int, int);
extern void Ch_SetMotionSpeed(void *, int);
extern void Ch_MotionSetNextHokan(void *, int);
extern void Ch_ModelSetHide(void *, int, int);
extern void Ch_ClutCreate(void *);
extern void op_chara_hsv_make(void *, void *);
extern void op_chara_hsv(void *, void *, int, int, int, int);
struct Chr;


/* Number that the second target, the clone, has in the target set. */
enum { CLONE_CHR = 32 };

void voodoo_spawn_clone(void)
{
    P7Targets *targets = &g_targets;
    void *clone;
    int chr;

    clone = effect_chr_alloc_with_mgrp(effect_target_get_model_id(0));
    targets->ids[1] = CLONE_CHR;
    targets->count = 2;
    targets->handles[CLONE_CHR] = (sptr)clone;
    chr = effect_target_get_chr_id(0);
    effect_target_set_texture_base(1, 15360, 12000);
    if (chr == 13) {
        Ch_ModelSetHide(clone, 1, 1);
    }
    op_mdc_all_make_delhide(g_clone_mdc, clone, 1, 0);
    Ch_MotionSetNextHokan(clone, 0);
    if (chr == 8) {
        Ch_SetSysMotion(clone, 1, 18);
    } else {
        Ch_SetSysMotion(clone, 1, 16);
    }
    Ch_SetMotionSpeed(clone, 0);
    Ch_EnClip(clone, 0);
    effect_target_set_draw_en_effect(1, 1);
    Ch_ClutCreate(clone);
    op_chara_hsv_make(clone, g_clone_hsv_palette);
}

void voodoo_set_clone_scale(void)
{
    VoodooWork *work = g_scene_work;
    work->cloneScale = g_clone_scales[effect_target_get_chr_id(0) - 8];
}

void voodoo_draw_clone(float (*world)[4], u8 alpha)
{
    OverlayDraw draw;
    float screen[4][4];
    float screenCamera[4][4];
    float camera[4][4];
    float lightPositions[4][4];
    float lightColors[4][4];
    void *clone;

    op_chara_hsv(effect_target_get_handle(1), g_clone_hsv_palette, 0, -128, -32, 0);
    clone = effect_target_get_handle(1);
    Ch_TextureLoadImage(clone, -1);
    Ch_TextureLoadClut(clone, -1);

    draw.flags = 28;
    draw.packetStart = Sg_PacketGetPtr();
    draw.alphaMode = 68;
    draw.alphaFix = 128;
    draw.unused0A = 0;
    draw.textureOffset = 0;
    draw.paletteOffset = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 0;
    draw.green = 0;
    draw.blue = 0;
    draw.alpha = 0;
    draw.specularRed = -128;
    draw.specularGreen = -128;
    draw.specularBlue = -128;
    draw.specularAlpha = alpha;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.otIndex = 0;
    draw.depthBias = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    draw.baseLevel = 0;
    draw.lightLevel = 0;

    effect_copy_screen_camera_mtx(screenCamera, camera);
    sceVu0MulMatrix(screen, camera, world);
    sceVu0MulMatrix(screen, screenCamera, screen);
    sceVu0UnitMatrix(lightColors);
    sceVu0UnitMatrix(lightPositions);
    draw.matrix = screen;
    draw.lightColors = lightColors;
    draw.lightPositions = lightPositions;
    draw.localMatrix = world;
    op1_mdc_draw(g_clone_mdc, mdcRequest(&draw), world, camera, screenCamera);
}
