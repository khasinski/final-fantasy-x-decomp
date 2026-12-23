#include "ffx/model_work.h"
#include "mdc_draw.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x104];
    float f104;
} State9319_09319;

typedef struct {
    u8 pad00[0x04];
    s32 w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 pad16[0xAE];
    void *pC4;
} Obj758;

extern float D_01B006D8[];
extern Obj758 D_01B00758;
extern MdcHdr *D_01B056E8;
extern State9319_09319 *D_01B056EC;
extern u8 *D_01B056F0;

extern void *Sg_PacketGetPtr(void);
extern void Ch_SetSysMotion(void *, int, int);
extern void Ch_TextureLoadClut(void *, int);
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
    Obj758 *o = &D_01B00758;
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
    op_mdc_all_make_delhide(D_01B056E8, s1, 1, 0);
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
    op_chara_hsv_make(s1, D_01B056F0);
}

void voodoo_set_clone_scale(void)
{
    State9319_09319 *s0 = D_01B056EC;
    s0->f104 = D_01B006D8[effect_target_get_chr_id(0) - 8];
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

    op_chara_hsv(effect_target_get_handle(1), D_01B056F0, 0, -128, -32, 0);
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
    op1_mdc_draw(D_01B056E8, mdcRequest(&draw), a0, m2, m1);
}
