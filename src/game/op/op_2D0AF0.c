/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* Lighting steps of the model renderers in op_2B6B50.c. They turn the light directions into the space of the model
 * and compute the light at each normal, from the four lights of the draw request, taken as directions or as points.
 * The two steps for character models add the current scene lights, one of them with fog. The last function computes
 * the texture coordinates of a reflection map. */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/particle_work_ext.h"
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

/* The lights of the scene: colors, ambient color, and directions seen along the axes of a model. No C code calls it. */
void op_normal_light44_ffx(void *directions, void *colors, void *ambient, void *axes)
{
    op_ffxlight_to_omdlight(colors, directions, ambient);
    op_matrix_light4_vector((Vec4 *)directions, (Vec4 *)directions, (Vec4 *)axes);
}

/* Full light for every normal */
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


/* Lights at the start of the normals in the scratchpad; OP_MD_LIGHT_NORMALS_FFX loads them before it writes there. */
typedef struct ModelLightWork {
    u8 reserved[0x40];
    Vec4 requestDirections[4];
    Vec4 sceneColors[4];
    Vec4 sceneDirections[4];
    u32 sceneAmbient;
} ModelLightWork;

/* Light of each normal from the four lights of the request, taken as directions, and the three of the scene */
void op_md_normal_light4_plus_ffx(OmdH *omd, OpMdDrawReq *request, ModelRenderScratch *scratch)
{
    ModelLightWork *work = (ModelLightWork *)scratch->normals;
    Vec4 *sceneDirections = work->sceneDirections;

    op_ffxlight_to_omdlight((u8 *)work->sceneColors, (u8 *)sceneDirections, &work->sceneAmbient);
    op_matrix_light4_vector(work->requestDirections, request->lightPositions, (Vec4 *)request->localMatrix);
    op_matrix_light4_vector(sceneDirections, sceneDirections, (Vec4 *)request->localMatrix);
    OP_MD_LIGHT_NORMALS_FFX(omd, request, scratch, (u8 *)work);
}



void op_md_vertex_point4_plus_ffx_fog(OmdH *p0, OpMdDrawReq *p1, ModelRenderScratch *p2)
{
    u_long128 unused[16];
    u8 *w = p2->normals;
    u8 *w_c0 = w + 0xC0;
    u8 *vna;

    op_ffxlight_to_omdlight(w + 0x80, w_c0, (u32 *)(w + 0x100));
    op_matrix_light4_vector((Vec4 *)w_c0, (Vec4 *)w_c0, (Vec4 *)p1->localMatrix);
    {
        OpFogParam *env = &g_OpFogParam;
        OP_MD_KEEP_FOG(env, p2);
        OP_MD_KEEP_FOG_FADE(env, p2);
    }
    vna = (u8 *)((sptr)p0->vna + (uptr)p0) + 0x10;
    OP_MD_POINT_LIGHT_FFX_FOG(p0, p1, p2, w, vna);
}



/* Projects the vertices and lights the normals with the four lights of the request, taken as points. The
 * points of the model are s16[3] and its normals 4.12 fixed point. */
void op_md_vertex_point4_s16(OmdH *omd, OpMdDrawReq *request, ModelRenderScratch *scratch)
{
    OP_MD_POINT_LIGHT_LOAD(request);
    OP_MD_POINT_LIGHT_S16(omd, request, scratch);
}



/* The same for points and normals in float */
void op_md_vertex_point4_float(OmdH *omd, OpMdDrawReq *request, ModelRenderScratch *scratch)
{
    OP_MD_POINT_LIGHT_LOAD(request);
    OP_MD_POINT_LIGHT_FLOAT(omd, request, scratch);
}



void sceVu0Normalize(void *a, void *b);
void op_unit_m_scale(void *m, float a);
void op_mul_m(void *a, void *b, void *c);

/* Texture coordinates of a reflection map of width * height texels, one quadword per normal. uv first holds the matrices:
 * 0..2 the axes of the model, 4..7 the same scaled by scale / 4096, with an offset of 2^20 in the last row. */
void op_md_ref_uv_make(OmdH *omd, OpMdDrawReq *request, u8 *unused, Vec4 *uv, int scale, u32 width, u32 height)
{
    /* DEBT(REG): original binary puts &uv[4] and dead 0x70003f00 in $s0 (and preserves the unused parameter in $s6). */
    register Vec4 *positionAxes __asm__("$16");

    {
        void *axis;
        __asm__(""); /* DEBT(ORDER): keeps prologue and first sceVu0Normalize arg setup order */
        axis = request->localMatrix;
        positionAxes = &uv[4];
        sceVu0Normalize(uv, axis);
    }
    sceVu0Normalize(&uv[1], (Vec4 *)request->localMatrix + 1);
    sceVu0Normalize(&uv[2], (Vec4 *)request->localMatrix + 2);
    op_unit_m_scale(positionAxes, (float)scale * (1.0f / 4096.0f));
    op_mul_m(positionAxes, uv, positionAxes);
    __asm__(""); /* DEBT(ORDER): prevents scheduler from hoisting dead 0x70003f00 load into jal delay slot */
    uv[7].x = 1048576.0f;
    uv[7].y = 1048576.0f;
    /* DEBT(FAKE): original binary loads dead 0x70003f00 into $s0 and preserves the unused parameter in $s6 */
    positionAxes = (Vec4 *)0x70003F00;
    __asm__ volatile("" : : "r"(positionAxes)); /* DEBT(FAKE): a use of the dead address */
    OP_MD_REFLECT_UV(omd, request, uv, width, height);
    __asm__ volatile("" : : "r"(unused)); /* DEBT(FAKE): a use of the parameter that nothing else reads */
}

