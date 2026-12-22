#include "mdc_draw.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern MdcHdr *D_01B0DCAC;

extern void *Sg_PacketGetPtr(void);
extern void *effect_caster_weapon_get_handle(void);
extern float Ch_GetDataScale(void *a0);
extern float Ch_GetScaleX(void *a0);
extern float Ch_GetScaleY(void *a0);
extern float Ch_GetScaleZ(void *a0);
extern void mtx_rot_zxy(float (*m)[4], void *a1);
extern void effect_copy_screen_camera_mtx(float (*m1)[4], float (*m2)[4]);
extern void effect_get_light_color_mtx(float (*m)[4]);
extern void effect_get_light_dir_mtx(float (*m)[4]);
extern s32 Ch_TextureSetImageBase(void *a0, s32 a1, s32 a2);
extern s32 Ch_TextureSetClutBase(void *a0, s32 a1, s32 a2);
extern void Ch_TextureLoadClut(void *a0, s32 a1);

void blitz_weapon_draw_mdc_underwater(void *a0, float *a1, s32 a2)
{
    OverlayDraw draw;
    float m70[4][4];
    float mB0[4][4];
    float mF0[4][4];
    float m130[4][4];
    float m170[4][4];
    float m1B0[4][4];
    void *chr;
    float sc;

    draw.flags = 0x21C;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 0x44;
    draw.alpha = a2;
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
    sceVu0UnitMatrix(m70);
    sc = Ch_GetDataScale(chr) * 0.001f;
    m70[2][2] = sc;
    m70[1][1] = sc;
    m70[0][0] = sc;
    m70[0][0] *= Ch_GetScaleX(chr);
    m70[1][1] *= Ch_GetScaleY(chr);
    m70[2][2] *= Ch_GetScaleZ(chr);
    mtx_rot_zxy(m70, a0);
    copy_vec(m70[3], a1);
    effect_copy_screen_camera_mtx(mF0, m130);
    sceVu0MulMatrix(mB0, m130, m70);
    sceVu0MulMatrix(mB0, mF0, mB0);
    effect_get_light_color_mtx(m170);
    effect_get_light_dir_mtx(m1B0);
    draw.matrix = mB0;
    draw.lightColors = m170;
    draw.lightPositions = m1B0;
    draw.localMatrix = m70;
    Ch_TextureSetImageBase(chr, -1, 0x3C00);
    Ch_TextureSetClutBase(chr, -1, 0x2EE0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
    op1_mdc_draw(D_01B0DCAC, mdcRequest(&draw), m70, m130, mF0);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
}
