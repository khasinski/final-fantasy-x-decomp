/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/model_draw_types.h"
#include "op_md_scratch.h"
#include "op_light_vu0.h"

void op_matrix_light4_vector(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    OP_MD_LIGHT4_MATRIX(output, input, axes);
}

void op_matrix_light4_vector_noneg(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    OP_MD_LIGHT4_MATRIX_NONEG(output, input, axes);
}

void op_normal_light44_ffx(void *arg0, void *arg1, void *arg2, void *arg3)
{
    op_ffxlight_to_omdlight(arg1, arg0, arg2);
    op_matrix_light4_vector((Vec4 *)arg0, (Vec4 *)arg0, (Vec4 *)arg3);
}

void op_md_white_vectors(OmdH *omd, sptr unused, ModelRenderScratch *scratch)
{
    int remaining = omd->nc;
    Vec4 *value = (Vec4 *)scratch->normals;

    if (remaining > 0) {
        do {
            value->w = 1.0f;
            remaining--;
            value->z = 1.0f;
            value->y = 1.0f;
            value->x = 1.0f;
            value++;
        } while (remaining != 0);
    }
}

void func_002D0F50(void) {
}


void op_md_normal_light4_plus_ffx(OmdH *a0, OpMdDrawReq *a1, ModelRenderScratch *a2)
{
    u8 *w = a2->normals;
    u8 *w_c0 = w + 0xC0;

    op_ffxlight_to_omdlight(w + 0x80, w_c0, w + 0x100);
    op_matrix_light4_vector((Vec4 *)(w + 0x40), a1->lightPositions, (Vec4 *)a1->localMatrix);
    op_matrix_light4_vector((Vec4 *)w_c0, (Vec4 *)w_c0, (Vec4 *)a1->localMatrix);
    OP_MD_LIGHT_NORMALS_FFX(a0, a1, a2, w);
}



extern u_long128 _op_md_vertex_point4_plus_ffx_fog_env[] __asm__("g_OpFogParam");

void op_md_vertex_point4_plus_ffx_fog(OmdH *p0, OpMdDrawReq *p1, ModelRenderScratch *p2)
{
    u_long128 unused[16];
    u8 *w = p2->normals;
    u8 *w_c0 = w + 0xC0;
    u8 *vna;

    op_ffxlight_to_omdlight(w + 0x80, w_c0, (u32 *)(w + 0x100));
    op_matrix_light4_vector((Vec4 *)w_c0, (Vec4 *)w_c0, (Vec4 *)p1->localMatrix);
    {
        u_long128 *env = _op_md_vertex_point4_plus_ffx_fog_env;
        OP_MD_KEEP_FOG(env, p2);
        OP_MD_KEEP_FOG_FADE(env, p2);
    }
    vna = (u8 *)((sptr)p0->vna + (uptr)p0) + 0x10;
    OP_MD_POINT_LIGHT_FFX_FOG(p0, p1, p2, w, vna);
}



void op_md_vertex_point4_s16(OmdH *p0, OpMdDrawReq *p1, ModelRenderScratch *p2)
{
    OP_MD_POINT_LIGHT_LOAD(p1);
    OP_MD_POINT_LIGHT_S16(p0, p1, p2);
}



void op_md_vertex_point4_float(OmdH *p0, OpMdDrawReq *p1, ModelRenderScratch *p2)
{
    OP_MD_POINT_LIGHT_LOAD(p1);
    OP_MD_POINT_LIGHT_FLOAT(p0, p1, p2);
}



void sceVu0Normalize(void *a, void *b);
void op_unit_m_scale(void *m, float a);
void op_mul_m(void *a, void *b, void *c);

void op_md_ref_uv_make(OmdH *p0, OpMdDrawReq *p1, u8 *p2, Vec4 *p3, int p4, u32 p5, u32 p6)
{
    /* DEBT(REG): original binary puts &p3[4] and dead 0x70003f00 in $s0 (and preserves unused p2 in $s6). */
    register Vec4 *m4 __asm__("$16");

    {
        void *a1;
        __asm__(""); /* DEBT(ORDER): keeps prologue and first sceVu0Normalize arg setup order */
        a1 = p1->localMatrix;
        m4 = &p3[4];
        sceVu0Normalize(p3, a1);
    }
    sceVu0Normalize(&p3[1], (Vec4 *)p1->localMatrix + 1);
    sceVu0Normalize(&p3[2], (Vec4 *)p1->localMatrix + 2);
    op_unit_m_scale(m4, (float)p4 * 0.000244140625f);
    op_mul_m(m4, p3, m4);
    __asm__(""); /* DEBT(ORDER): prevents scheduler from hoisting dead 0x70003f00 load into jal delay slot */
    p3[7].x = 1048576.0f;
    p3[7].y = 1048576.0f;
    /* DEBT(FAKE): original binary loads dead 0x70003f00 into $s0 and preserves unused p2 in $s6 */
    m4 = (Vec4 *)0x70003F00;
    __asm__ volatile("" : : "r"(m4)); /* DEBT(FAKE): a use of the dead address */
    OP_MD_REFLECT_UV(p0, p1, p3, p5, p6);
    __asm__ volatile("" : : "r"(p2)); /* DEBT(FAKE): a use of p2, which nothing else reads */
}

