#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

extern void *effect_target_get_handle(int);
struct Chr;
extern void effect_target_get_root_mtx(int, void *);
extern void effect_target_get_root_light_mtx(int, void *);
extern void effect_get_light_color_mtx(void *);
extern void mesh_draw_height_band(void *, void *, void *, void *, void *, void *, float, float);
extern void effect_target_set_pos(int, void *);
extern float effect_target_get_yaw(int);
extern float bezier_eval_quad(float, float, float, float);
extern void vec3_add_rotated_offset(void *, void *, void *);

void threaten_target_apply_tex_and_mdc(void)
{
    void *s0 = effect_target_get_handle(0);
    Ch_TextureSetImageBase(s0, -1, 0x3C00);
    Ch_TextureSetClutBase(s0, -1, 0x2EE0);
    op_mdc_all_make_delhide(g_target_mdc, s0, 1, 0);
}

void threaten_target_restore_tex(void)
{
    void *s0 = effect_target_get_handle(0);
    Ch_TextureSetImageBase(s0, -1, -1);
    Ch_TextureSetClutBase(s0, -1, -1);
}

void threaten_target_draw_blue_aura(void)
{
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    float col[4];
    float f0;
    float f1;

    effect_target_get_root_mtx(0, a);
    f1 = 1.0f;
    effect_target_get_root_light_mtx(0, b);
    effect_get_light_color_mtx(c);
    col[0] = 80.0f;
    col[1] = 80.0f;
    col[2] = 220.0f;
    col[3] = 128.0f;
    if (g_threaten_frame >= 51) {
        float t = (float)(g_threaten_frame - 50) / 50.0f;
        f0 = 1.0f;
        f1 = (1.0f - t) + t * 0.0f;
    } else {
        f0 = (float)g_threaten_frame / 50.0f;
    }
    mesh_draw_height_band(effect_target_get_handle(0), g_target_mdc, a, b, c, col, f0, f1);
}

void threaten_target_shake_step(void)
{
    float v00[4];
    float v10[4];
    float v20[4];
    int s0 = g_threaten_frame - 15;
    float f;
    float z;

    if (s0 >= 51) {
        effect_target_set_pos(0, g_target_base_pos);
        return;
    }
    effect_target_get_pos(0, v00, 0);
    v20[0] = 0.0f;
    v20[1] = effect_target_get_yaw(0);
    v20[2] = 0.0f;
    z = v20[2];
    f = bezier_eval_quad(z, 0.8f, z, (float)s0 / 50.0f);
    v10[0] = f;
    v10[1] = z;
    v10[2] = z;
    v10[3] = 1.0f;
    if (g_threaten_frame & 1) {
        v10[0] = -f;
    }
    vec3_add_rotated_offset(v20, v00, v10);
    effect_target_set_pos(0, v00);
}
