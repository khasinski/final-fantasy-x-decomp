#include "mdc_draw.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x980];
    float mtx980[16];       /* 0x980 (2432) */
    u8 pad9C0[0x58E8];
    s32 w62A8;              /* 0x62A8 (25256) */
} Mgr2D20;

extern Mgr2D20 *g_scene_work;
extern MdcHdr *g_shiva_mdc;

struct Chr;
extern void effect_target_set_texture_base(s32 a0, s32 a1, s32 a2);
extern struct Chr *effect_target_get_handle(s32 a0);
extern void Ch_TextureLoadClut(struct Chr *chr, int v);
extern void *Sg_PacketGetPtr(void);
extern void effect_copy_screen_camera_mtx(float *a0, float *a1);
extern void diamond_dust_get_hand_pos(float *out);

static inline s32 lerp_i(s32 a, s32 b, s32 t, s32 max_t)
{
    return (a * t + b * (max_t - t)) / max_t;
}

void diamond_dust_draw_shiva_mdc(void)
{
    OverlayDraw draw;        /* sp+0x00 (0) */
    float mtx70[16];        /* sp+0x70 (112) */
    float mtxB0[16];        /* sp+0xB0 (176) */
    float mtxF0[16];        /* sp+0xF0 (240) */
    float mtx130[16];       /* sp+0x130 (304) */
    float mtx170[16];       /* sp+0x170 (368) */
    float mtx1B0[16];       /* sp+0x1B0 (432) */
    float vec1F0[4];        /* sp+0x1F0 (496) */
    Mgr2D20 *mgr = g_scene_work;
    struct Chr *id;

    if (mgr->w62A8 > 0) {
        mgr->w62A8--;
    }

    effect_target_set_texture_base(-1, 15360, 12000);
    id = effect_target_get_handle(-1);
    Ch_TextureLoadImage(id, -1);
    Ch_TextureLoadClut(id, -1);

    draw.flags = 92;
    draw.packetStart = Sg_PacketGetPtr();
    draw.drawIdLo = 68;
    draw.drawIdHi = 128;
    draw.x0A = 0;
    draw.u = 0;
    draw.v = 0;
    draw.red = 128;
    draw.green = 128;
    draw.blue = 128;
    draw.alpha = 128;
    draw.x1C = 0;
    draw.x1D = 0;
    draw.x1E = 0;
    draw.x1F = 0;
    draw.x0C = 0;
    draw.x0E = 0;
    draw.clearPacket = 0.0f;
    draw.clearPoints = 0.0f;
    draw.clear3C = 0.0f;
    draw.x40 = 0;
    draw.x42 = 0;
    draw.clear44 = 0.0f;
    draw.clear48 = 0.0f;
    draw.baseLevel = lerp_i(128, 64, mgr->w62A8, 20);
    draw.lightLevel = lerp_i(0, 64, mgr->w62A8, 20);

    effect_copy_screen_camera_mtx(mtxF0, mtx130);
    sceVu0CopyMatrix(mtx70, mgr->mtx980);
    sceVu0MulMatrix(mtxB0, mtx130, mtx70);
    sceVu0MulMatrix(mtxB0, mtxF0, mtxB0);

    mtx170[0] = 0.5f;
    mtx170[1] = 0.5f;
    mtx170[2] = 0.5f;
    mtx170[3] = 1.0f;
    mtx170[4] = 0.0f;
    mtx170[5] = 0.0f;
    mtx170[6] = 0.0f;
    mtx170[7] = 1.0f;
    mtx170[8] = 0.0f;
    mtx170[9] = 0.0f;
    mtx170[10] = 0.0f;
    mtx170[11] = 1.0f;
    mtx170[12] = 0.0f;
    mtx170[13] = 0.0f;
    mtx170[14] = 0.0f;
    mtx170[15] = 1.0f;

    diamond_dust_get_hand_pos(vec1F0);

    mtx1B0[0] = vec1F0[0];
    mtx1B0[1] = vec1F0[1];
    mtx1B0[2] = vec1F0[2];
    mtx1B0[3] = 20.0f;
    mtx1B0[4] = 0.0f;
    mtx1B0[5] = 0.0f;
    mtx1B0[6] = 0.0f;
    mtx1B0[7] = 1.0f;
    mtx1B0[8] = 0.0f;
    mtx1B0[9] = 0.0f;
    mtx1B0[10] = 0.0f;
    mtx1B0[11] = 1.0f;
    mtx1B0[12] = 0.0f;
    mtx1B0[13] = 0.0f;
    mtx1B0[14] = 0.0f;
    mtx1B0[15] = 1.0f;

    draw.matrix = mtxB0;
    draw.lightColors = mtx170;
    draw.lightPositions = mtx1B0;
    draw.localMatrix = mtx70;
    op1_mdc_draw(g_shiva_mdc, mdcRequest(&draw), mtx70, mtx130, mtxF0);
    effect_target_set_texture_base(-1, -1, -1);
}
