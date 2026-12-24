#include "ffx/model_work.h"
#include "mdc_draw.h"
#include "scene.h"

#include "ovl_resident.h"

/* Same layout as P8Targets; typed pC4 avoids pointer-to-sptr cast on handles[0x20]. */
typedef struct {
    u8 pad00[0x04];
    s32 w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 pad16[0xAE];
    void *pC4;
} Obj758;

extern float g_clone_scales[];
extern Obj758 g_targets;
extern MdcHdr *g_clone_mdc;
extern VoodooWork *g_scene_work;
extern u8 *g_clone_hsv_palette;

extern void *Sg_PacketGetPtr(void);
extern void Ch_SetSysMotion(void *, int, int);
extern void Ch_SetMotionSpeed(void *, int);
extern void Ch_MotionSetNextHokan(void *, int);
extern void Ch_ModelSetHide(void *, int, int);
extern void Ch_ClutCreate(void *);
extern void op_chara_hsv_make(void *, void *);
extern void op_chara_hsv(void *, void *, int, int, int, int);
struct Chr;

extern int effect_target_get_chr_id(int);
extern void *effect_target_get_handle(int);
extern void *effect_target_get_model_id(int);
extern void effect_target_set_draw_en_effect(int, int);
extern void *effect_chr_alloc_with_mgrp(void *);
extern void effect_copy_screen_camera_mtx(float (*)[4], float (*)[4]);
extern void effect_target_set_texture_base(int, int, int);

void voodoo_spawn_clone(void)
{
    Obj758 *o = &g_targets;
    void *s1;
    int s0;

    s1 = effect_chr_alloc_with_mgrp(effect_target_get_model_id(0));
    o->b15 = 32;
    o->w04 = 2;
    o->pC4 = s1;
    s0 = effect_target_get_chr_id(0);
    effect_target_set_texture_base(1, 15360, 12000);
    if (s0 == 13) {
        Ch_ModelSetHide(s1, 1, 1);
    }
    op_mdc_all_make_delhide(g_clone_mdc, s1, 1, 0);
    Ch_MotionSetNextHokan(s1, 0);
    if (s0 == 8) {
        Ch_SetSysMotion(s1, 1, 18);
    } else {
        Ch_SetSysMotion(s1, 1, 16);
    }
    Ch_SetMotionSpeed(s1, 0);
    Ch_EnClip(s1, 0);
    effect_target_set_draw_en_effect(1, 1);
    Ch_ClutCreate(s1);
    op_chara_hsv_make(s1, g_clone_hsv_palette);
}

void voodoo_set_clone_scale(void)
{
    VoodooWork *s0 = g_scene_work;
    s0->cloneScale = g_clone_scales[effect_target_get_chr_id(0) - 8];
}

void voodoo_draw_clone(float (*a0)[4], u8 a1)
{
    OverlayDraw draw;
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    float m4[4][4];
    void *s0;

    op_chara_hsv(effect_target_get_handle(1), g_clone_hsv_palette, 0, -128, -32, 0);
    s0 = effect_target_get_handle(1);
    Ch_TextureLoadImage(s0, -1);
    Ch_TextureLoadClut(s0, -1);

    draw.flags = 28;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 68;
    draw.drawIdHi = 128;
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 0;
    draw.green = 0;
    draw.blue = 0;
    draw.alpha = 0;
    draw.x1C = -128;
    draw.x1D = -128;
    draw.x1E = -128;
    draw.x1F = a1;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.x40 = 0;
    draw.x42 = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    draw.baseLevel = 0;
    draw.lightLevel = 0;

    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0MulMatrix(m0, m2, a0);
    sceVu0MulMatrix(m0, m1, m0);
    sceVu0UnitMatrix(m4);
    sceVu0UnitMatrix(m3);
    draw.matrix = m0;
    draw.lightColors = m4;
    draw.lightPositions = m3;
    draw.localMatrix = a0;
    op1_mdc_draw(g_clone_mdc, mdcRequest(&draw), a0, m2, m1);
}
