/* Korean two-pass model effect. The second pass offsets the texture at each vertex
 * according to the direction of the fourth point light before attenuation. */
#ifdef FFX_TARGET_INTL
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_packed_resource.h"
#include "ffx/model_draw_types.h"
#include "op_md_scratch.h"
#include "op_light_vu0.h"

#if VU0_ASM
/* Inside the radius the offset grows linearly. On either side it falls to zero
 * at the axis limit. Both outer slopes use (value - radius), even for value < 0. */
#define OP_OVERLAY_OFFSET(value) \
        "abs.s    $f25, " value "\n\t" \
        "c.lt.s   $f25, %5\n\t" \
        "bc1f     3f\n\t" \
        "nop\n\t" \
        "b        5f\n\t" \
        "div.s    " value ", " value ", %5\n" \
        "3:\n\t" \
        "c.lt.s   " value ", $f22\n\t" \
        "bc1t     4f\n\t" \
        "sub.s    $f26, $f23, %5\n\t" \
        "sub.s    " value ", " value ", %5\n\t" \
        "div.s    " value ", " value ", $f26\n\t" \
        "b        5f\n\t" \
        "sub.s    " value ", $f23, " value "\n" \
        "4:\n\t" \
        "sub.s    $f26, $f24, %5\n\t" \
        "sub.s    " value ", " value ", %5\n\t" \
        "div.s    " value ", " value ", $f26\n\t" \
        "sub.s    " value ", $f23, " value "\n\t" \
        "mul.s    " value ", " value ", $f24\n" \
        "5:\n\t"

/* Normalize the light vector saved on the stack. Its x and y become two
 * texture offsets in the extra quadword after the projected position. */
#define OP_OVERLAY_UV \
        "lqc2     $vf11, %1\n\t" \
        "vmul.xyz $vf1, $vf11, $vf11\n\t" \
        "vaddy.x  $vf1, $vf1, $vf1y\n\t" \
        "vaddz.x  $vf1, $vf1, $vf1z\n\t" \
        "vsqrt    Q, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vaddq.x  $vf1, $vf0, Q\n\t" \
        "vdiv     Q, $vf0w, $vf1x\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf1, $vf11, Q\n\t" \
        "qmfc2.ni $2, $vf1\n\t" \
        "dsrl32   $3, $2, 0\n\t" \
        "mtc1     $2, $f20\n\t" \
        "mtc1     $3, $f21\n\t" \
        "mtc1     $0, $f22\n\t" \
        "lui      $2, 0x3f80\n\t" \
        "mtc1     $2, $f23\n\t" \
        "sub.s    $f24, $f22, $f23\n\t" \
        OP_OVERLAY_OFFSET("$f20") \
        OP_OVERLAY_OFFSET("$f21") \
        "mul.s    $f20, $f20, %4\n\t" \
        "mul.s    $f21, $f21, %4\n\t" \
        "swc1     $f20, 16($13)\n\t" \
        "swc1     $f21, 20($13)\n\t"

/* INLINE_ASM: shared .set noreorder lighting loop, trapping addi, manual
 * back-edge delay slot and $f20..$f26 scratch for the two UV calculations. */
#define OP_OVERLAY_POINT_LIGHT(omd, req, scratch, strength, radius) \
    do { \
        u_long128 direction; \
        __asm__ volatile( \
            OP_MD_POINT_LIGHT_S16_LOOP("%3", "%2", "$16", "$15", "$14", "$13", "0x20", \
                                       "sqc2 $vf11, %1\n\t", OP_OVERLAY_UV) \
            : "+r"(scratch), "=m"(direction) \
            : "r"(req), "r"(omd), "f"(strength), "f"(radius) \
            : "$2", "$3", "$4", "$5", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", \
              "$f20", "$f21", "$f22", "$f23", "$f24", "$f25", "$f26", "memory"); \
    } while (0)
#else
static inline float opOverlayOffset(float value, float radius)
{
    if (__builtin_fabsf(value) < radius) {
        return value / radius;
    }
    if (value < 0.0f) {
        return -(1.0f - vu0m_div(value - radius, -1.0f - radius));
    }
    return 1.0f - vu0m_div(value - radius, 1.0f - radius);
}

static inline void OP_OVERLAY_POINT_LIGHT(const OmdH *omd, const OpMdDrawReq *req, ModelRenderScratch *scratch,
                                          float strength, float radius)
{
    const Vu0Vec *light = &vu0_regs.vf[24];
    Vu0Vec *vertex = (Vu0Vec *)scratch->vertices;
    Vu0Vec *out = (Vu0Vec *)scratch->normals;
    Vu0Vec axis[3];
    int i;

    opMdLoadAxes(axis, &vu0_regs.vf[28]);
    for (i = 0; i < (u16)omd->vc; i++) {
        Vu0Vec point = opMdPackedVector((const s16 *)req->geometry.points + i * 3, 0);
        Vu0Vec normal = opMdPackedVector((const s16 *)req->geometry.normals + i * 3, 12);
        Vu0Vec world = opMdPointLightVertex(req, axis, point, normal, &vertex[i * 2], &out[i]);
        Vu0Vec direction = vu0m_normalizev(vu0m_subv(light[3], world, 3));

        vertex[i * 2 + 1].f[0] = opOverlayOffset(direction.f[0], radius) * strength;
        vertex[i * 2 + 1].f[1] = opOverlayOffset(direction.f[1], radius) * strength;
    }
}
#endif

void op_md_vertex_point4_overlay_s16(OmdH *omd, OpMdDrawReq *req, ModelRenderScratch *scratch,
                                     float strength, float radius)
{
    /* DEBT(ORDER): keep the clamp constants after the register saves. */
    EE_ONLY(__asm__("");)
    if (radius < 1.0e-8f) {
        radius = 1.0e-8f;
    }
    if (radius > 1.0f) {
        radius = 1.0f;
    }
    OP_MD_POINT_LIGHT_LOAD(req);
    OP_OVERLAY_POINT_LIGHT(omd, req, scratch, strength, radius);
}
#endif
