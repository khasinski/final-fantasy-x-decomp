#ifndef FFX_PPP_BMP_VU0_H
#define FFX_PPP_BMP_VU0_H

/* VU0 blocks of the bump-mapped model drawer (pppMaterial.c): the texture gradients built once per model and the packet
 * builder. Needs vu0.h; C versions for other compilers follow each asm part. */

/* Texture gradient of a triangle. buf holds two edges in texture space (float du, dv) and the three integer vertex
 * positions. The result stays in $vf22: (p2 - p0) + (p1 - p2) * (|edge1| / |edge0|) * cos(edge0, edge1), and MAC flag 0x40
 * (VU0_GET_MAC_FLAGS) is set if edge1.v < edge1.z, the winding value the caller put there. */
#if VU0_ASM
#define PPP_LOAD_GRADIENT_ROW(vf, row, buf) \
    __asm__ volatile("lqc2 $vf" #vf ", " #row "*16(%0)" \
                     : : "r"(buf), "m"(((const u_long128 *)(buf))[row]))
#endif

static inline void pppBuildTextureGradient(const void *buf)
{
#if VU0_ASM
    PPP_LOAD_GRADIENT_ROW(30, 0, buf);
    __asm__ volatile("vmul.xy  $vf28, $vf30, $vf30\n"
                     "vaddy.x  $vf28, $vf28, $vf28y\n"
                     "vsqrt    Q, $vf28x");
    PPP_LOAD_GRADIENT_ROW(31, 1, buf);
    __asm__ volatile("vmul.xy  $vf27, $vf31, $vf31\n"
                     "vaddy.x  $vf27, $vf27, $vf27y\n"
                     "vmove.xyzw $vf11, $vf31\n"
                     "vwaitq\n"
                     "vaddq.x  $vf29, $vf0, Q\n"
                     "vsqrt    Q, $vf27x");
    PPP_LOAD_GRADIENT_ROW(20, 2, buf);
    PPP_LOAD_GRADIENT_ROW(21, 3, buf);
    PPP_LOAD_GRADIENT_ROW(22, 4, buf);
    /* Leave the winding sign in the VU status flags for the caller. */
    __asm__ volatile("vitof0.xyzw $vf20, $vf20\n"
                     "vitof0.xyzw $vf21, $vf21\n"
                     "vitof0.xyzw $vf22, $vf22\n"
                     "vwaitq\n"
                     "vaddq.y  $vf29, $vf0, Q\n"
                     "vdiv     Q, $vf29y, $vf29x\n"
                     "vwaitq\n"
                     "vaddq.z  $vf29, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf29x\n"
                     "vsub.xyz $vf21, $vf21, $vf22\n"
                     "vmulz.xyz $vf21, $vf21, $vf29z\n"
                     "vwaitq\n"
                     "vmulq.xy $vf30, $vf30, Q\n"
                     "vdiv     Q, $vf0w, $vf29y\n"
                     "vwaitq\n"
                     "vmulq.xy $vf31, $vf31, Q\n"
                     "vmul.xy  $vf30, $vf30, $vf31\n"
                     "vaddy.x  $vf30, $vf30, $vf30y\n"
                     "vmulx.xyz $vf21, $vf21, $vf30x\n"
                     "vadd.xyz $vf21, $vf22, $vf21\n"
                     "vsub.xyz $vf22, $vf21, $vf20\n"
                     "vsubz.y  $vf0, $vf11, $vf11z\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop");
#else
    const Vu0Vec *in = buf;
    Vu0Vec e0 = vu0m_load(&in[0]), e1 = vu0m_load(&in[1]);
    Vu0Vec p0 = vu0m_itofv(vu0m_load(&in[2]), 0, 4);
    Vu0Vec p1 = vu0m_itofv(vu0m_load(&in[3]), 0, 4);
    Vu0Vec p2 = vu0m_itofv(vu0m_load(&in[4]), 0, 4);
    float len0 = vu0m_sqrt(e0.f[0] * e0.f[0] + e0.f[1] * e0.f[1]);
    float len1 = vu0m_sqrt(e1.f[0] * e1.f[0] + e1.f[1] * e1.f[1]);
    float inv0 = vu0m_div(1.0f, len0), inv1 = vu0m_div(1.0f, len1);
    float cosine = (e0.f[0] * inv0) * (e1.f[0] * inv1) + (e0.f[1] * inv0) * (e1.f[1] * inv1);
    Vu0Vec edge = vu0m_scalev(vu0m_scalev(vu0m_subv(p1, p2, 3), vu0m_div(len1, len0), 3), cosine, 3);

    vu0_regs.vf[22] = vu0m_subv(vu0m_addv(p2, edge, 3), p0, 3);
    vu0_regs.mac = e1.f[1] - e1.f[2] < 0.0f ? 0x40 : 0;
#endif
}

/* $vf22.xyz = -$vf22.xyz */
static inline void pppReverseTextureGradient(void)
{
#if VU0_ASM
    __asm__ volatile("vnop\n"
                     "vsubw.x  $vf31, $vf0, $vf0w\n"
                     "vmulx.xyz $vf22, $vf22, $vf31x");
#else
    vu0_regs.vf[22] = vu0m_scalev(vu0_regs.vf[22], -1.0f, 3);
#endif
}

/* buf[2] = $vf22 with xyz normalised */
static inline void pppStoreTextureNormal(void *buf)
{
#if VU0_ASM
    __asm__ volatile("vmul.xyz $vf21, $vf22, $vf22\n"
                     "vaddy.x  $vf21, $vf21, $vf21y\n"
                     "vaddz.x  $vf21, $vf21, $vf21z\n"
                     "vsqrt    Q, $vf21x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf21, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf21x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf22, $vf22, Q");
    __asm__ volatile("sqc2 $vf22, 0x20(%1)" : "=m"(((u_long128 *)buf)[2]) : "r"(buf));
#else
    Vu0Vec v = vu0_regs.vf[22];

    vu0m_store((u8 *)buf + 0x20, vu0m_scalev(v, vu0m_div(1.0f, vu0m_len3v(v)), 3));
#endif
}

typedef struct KeBmpReq_s {
    void *mtx;
    void *proj;
    u8 *out;
    OmdH *mdl;
    OmdH *mdl2;
    u32 pad14;
    void *col;
    void *color2;
    void *light;
    s32 dbg;
} KeBmpReq;

typedef struct {
    u64 tag[22];
    s32 pos[3][4];
    float col[3][4];
    s32 tw[4];
    s32 uv[3][4];
    float fn[4];
    s32 nrm[3][4];
    u64 tail[2];
} KeBmpWork;

/* pppKeMdlBmpDraw: bump-mapped model drawer.  Tier 1.5 (docs/ASM_POLICY.md): the VU0 work is written as named
 * straight-line blocks, one per operation; the clip tests between them are C.  VU0 register state shared by the blocks:
 *   $vf16-$vf19 projection matrix      $vf22 = (4096, 4096, 0.5, -1)     $vf23 colour scale
 *   $vf26 = -light direction           $vf4.xy = 1 / work->col[1].xy     $vf28 face vector
 *   $vf5-$vf15 the GS packet constants built in the work area            $vf25 screen z of the three vertices */

#if VU0_ASM
/* $vf29 = projection * ($vf31.xyz, 1) */
#define KE_BMP_XFORM_INSNS \
    "vmulax.xyzw ACC, $vf16, $vf31x\n\tvmadday.xyzw ACC, $vf17, $vf31y\n\t" \
    "vmaddaz.xyzw ACC, $vf18, $vf31z\n\tvmaddw.xyzw $vf29, $vf19, $vf0w\n\t"
/* $vf30 = $vf29 / $vf29.w, $vf31 = 28.4 fixed point of it */
#define KE_BMP_PERSP_INSNS \
    "vdiv Q, $vf0w, $vf29w\n\tvwaitq\n\tvmulq.xyz $vf30, $vf29, Q\n\tvftoi4.xyzw $vf31, $vf30\n\t"
/* $vf27 = (normal at off(wk), 4.12 fixed point) * 4096 * 0.5 * 0.5 */
#define KE_BMP_NORMAL_OFS_INSNS(n) \
    "lqc2 $vf27, " #n "(%2)\n\tvitof12.xyzw $vf27, $vf27\n\tvmulx.xyz $vf27, $vf27, $vf22x\n\t" \
    "vmulz.xyz $vf27, $vf27, $vf22z\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\t"

#define KE_BMP_UNIT_ROW_INSNS(vf, off) \
    "lqc2      $vf" #vf ", " #off "(%1)\n\t" \
    "vmul.xyz  $vf31, $vf" #vf ", $vf" #vf "\n\t" \
    "vaddy.x   $vf31, $vf31, $vf31y\n\t" \
    "vaddz.x   $vf31, $vf31, $vf31z\n\t" \
    "vsqrt     Q, $vf31x\n\t" \
    "vwaitq\n\t" \
    "vaddq.x   $vf31, $vf0, Q\n\t" \
    "vdiv      Q, $vf0w, $vf31x\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz $vf" #vf ", $vf" #vf ", Q\n\t"
#endif

static inline void keBmpSetup(const void *wk, const KeBmpReq *req)
{
#if VU0_ASM
    const void *matrix = req->mtx;
    const void *projection = req->proj;
    const void *color = req->col;
    const void *v1c = req->color2;
    const void *light = req->light;

    __asm__ volatile("lui      $2, 0x4580\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vaddx.xy $vf22, $vf0, $vf31x\n\t"
                     "lui      $2, 0x3f00\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vaddx.z  $vf22, $vf0, $vf31x\n\t"
                     "vsubw.x  $vf31, $vf0, $vf0w\n\t"
                     "vmr32.w  $vf22, $vf31\n\t"
                     KE_BMP_UNIT_ROW_INSNS(1, 0x0)
                     KE_BMP_UNIT_ROW_INSNS(2, 0x10)
                     KE_BMP_UNIT_ROW_INSNS(3, 0x20)
                     "lqc2     $vf16, 0x0(%2)\n\t"
                     "lqc2     $vf17, 0x10(%2)\n\t"
                     "lqc2     $vf18, 0x20(%2)\n\t"
                     "lqc2     $vf19, 0x30(%2)\n\t"
                     "lqc2     $vf26, 0x0(%5)\n\t"
                     "vmulw.xyzw $vf26, $vf26, $vf22w\n\t"
                     "lqc2     $vf4, 0xF0(%0)\n\t"
                     "vdiv     Q, $vf0w, $vf4x\n\t"
                     "vwaitq\n\t"
                     "vaddq.x  $vf4, $vf0, Q\n\t"
                     "vdiv     Q, $vf0w, $vf4y\n\t"
                     "vwaitq\n\t"
                     "vaddq.y  $vf4, $vf0, Q\n\t"
                     "lqc2     $vf5, 0x0(%0)\n\t"
                     "lqc2     $vf7, 0x20(%0)\n\t"
                     "lqc2     $vf8, 0x30(%0)\n\t"
                     "lqc2     $vf9, 0x40(%0)\n\t"
                     "lqc2     $vf10, 0x50(%0)\n\t"
                     "lqc2     $vf11, 0x60(%0)\n\t"
                     "lqc2     $vf13, 0x80(%0)\n\t"
                     "lqc2     $vf14, 0x90(%0)\n\t"
                     "lqc2     $vf15, 0xA0(%0)\n\t"
                     "lqc2     $vf23, 0x0(%3)\n\t"
                     "lqc2     $vf24, 0x0(%4)"
                     :
                     : "r"(wk), "r"(matrix), "r"(projection), "r"(color), "r"(v1c), "r"(light)
                     : "$2", "memory");
#else
    const Vu0Vec *w = wk;
    Vu0Vec *vf = vu0_regs.vf;
    int i;

    vf[22] = vu0m_vec(4096.0f, 4096.0f, 0.5f, -1.0f);
    for (i = 0; i < 3; i++) {
        Vu0Vec row = vu0m_load((const Vu0Vec *)req->mtx + i);

        vf[1 + i] = vu0m_scalev(row, vu0m_div(1.0f, vu0m_len3v(row)), 3);
    }
    vu0m_load4(&vf[16], req->proj);
    vf[26] = vu0m_scalev(vu0m_load(req->light), -1.0f, 4);
    vf[4] = vu0m_load(&w[15]);
    vf[4].f[0] = vu0m_div(1.0f, vf[4].f[0]);
    vf[4].f[1] = vu0m_div(1.0f, vf[4].f[1]);
    vf[5] = vu0m_load(&w[0]);
    vu0m_load4(&vf[7], &w[2]);
    vf[11] = vu0m_load(&w[6]);
    vf[13] = vu0m_load(&w[8]);
    vf[14] = vu0m_load(&w[9]);
    vf[15] = vu0m_load(&w[10]);
    vf[23] = vu0m_load(req->col);
    vf[24] = vu0m_load(req->color2);
#endif
}

/* The two packet constants that depend on the texture: $vf6 and $vf12 */
static inline void keBmpLoadTextureTags(const void *wk)
{
#if VU0_ASM
    __asm__ volatile("lqc2     $vf6, 0x10(%0)\n"
                     "lqc2     $vf12, 0x70(%0)"
                     :
                     : "r"(wk)
                     : "memory");
#else
    vu0_regs.vf[6] = vu0m_load((const u8 *)wk + 0x10);
    vu0_regs.vf[12] = vu0m_load((const u8 *)wk + 0x70);
#endif
}

#if VU0_ASM
/* Stores the fixed part of the packet (GS setup, primitive tags, constants) at o and loads the face vector. */
#define KE_BMP_HEAD_INSNS \
        "sqc2 $vf5, 0x0(%1)\n\tsqc2 $vf12, 0x10(%1)\n\tsqc2 $vf7, 0x20(%1)\n\tsqc2 $vf8, 0x30(%1)\n\t" \
        "sqc2 $vf9, 0x40(%1)\n\tsqc2 $vf10, 0x50(%1)\n\tsqc2 $vf13, 0xF0(%1)\n\tsqc2 $vf6, 0x100(%1)\n\t" \
        "sqc2 $vf11, 0x110(%1)\n\tsqc2 $vf14, 0x1B0(%1)\n\tsqc2 $vf15, 0x1C0(%1)\n\tsqc2 $vf6, 0x1D0(%1)\n\t" \
        "lqc2 $vf31, 0x0(%3)\n\tsqc2 $vf31, 0x270(%1)\n\tlqc2 $vf28, 0x150(%2)\n\t"

/* Project the vertex position and start its perspective divide. Store the scaled
 * vertex colour at oc1 and oc2, and the colour lit by the vertex normal at ol.
 * Operands 3 through 5 address the work area's position, colour and normal. */
#define KE_BMP_VTX_LIGHT_INSNS(oc1, oc2, ol, op, oc, on) \
        "lqc2 $vf31, " #op "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\tvmulz.xyzw $vf31, $vf31, $vf22z\n\t" \
        KE_BMP_XFORM_INSNS \
        "vdiv Q, $vf0w, $vf29w\n\t" \
        "lqc2 $vf31, " #oc "(%2)\n\tvmul.xyzw $vf31, $vf31, $vf23\n\tvftoi0.xyzw $vf30, $vf31\n\t" \
        "sqc2 $vf30, " #oc1 "(%1)\n\tsqc2 $vf30, " #oc2 "(%1)\n\t" \
        "lqc2 $vf27, " #on "(%2)\n\tvitof12.xyzw $vf27, $vf27\n\tvmul.xyz $vf30, $vf27, $vf26\n\t" \
        "vaddy.x $vf30, $vf30, $vf30y\n\tvaddz.x $vf30, $vf30, $vf30z\n\tvmulz.x $vf30, $vf30, $vf22z\n\t" \
        "vaddz.x $vf30, $vf30, $vf22z\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tvftoi0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, " #ol "(%1)"

/* Clip flags become readable five VU cycles after the final subtraction. */
#define KE_BMP_READ_CLIP_INSNS \
    "vmulq.xyz $vf30, $vf29, Q\n\t" \
    "ctc2.ni   $0, $vi16\n\t" \
    "vsub.w    $vf0, $vf29, $vf0\n\t" \
    "vsub.xy   $vf0, $vf30, $vf0\n\t" \
    "vsub.xy   $vf0, $vf22, $vf30\n\t" \
    ".rept 5\n\tvnop\n\t.endr\n\t" \
    "cfc2.ni   %0, $vi16"
/* One vertex, second half (the vertex is on screen): stores the screen position to ox1/ox2/ox3(o), the texture
 * coordinates at u(wk) divided by w to ot1/ot2(o), the bump-shifted ones to otb(o) (z = Z_AXIS: this vertex's field of
 * $vf25), and the three vertices of the normal marker: position + scaled normal to osp(o), the constant (128, 0, 0,
 * 128) to ok1/ok2(o), the position itself to os2(o).  k is the scratch GPR for the 128.0 constant. */
#define KE_BMP_VTX_EMIT_INSNS(z, p, n, u, ox1, ox2, ox3, ot1, ot2, otb, osp, ok1, ok2, os2) \
        "vnop\n\tvaddz." #z " $vf25, $vf0, $vf30z\n\tvftoi4.xyzw $vf31, $vf30\n\t" \
        "sqc2 $vf31, " #ox1 "(%1)\n\tsqc2 $vf31, " #ox2 "(%1)\n\tsqc2 $vf31, " #ox3 "(%1)\n\t" \
        "lqc2 $vf30, " #u "(%2)\n\tvitof12.xyzw $vf30, $vf30\n\tvaddq.z $vf30, $vf0, Q\n\tvmulq.xy $vf30, $vf30, Q\n\t" \
        "sqc2 $vf30, " #ot1 "(%1)\n\tsqc2 $vf30, " #ot2 "(%1)\n\t" \
        "vadd.xyzw $vf21, $vf0, $vf28\n\tvadd.xyzw $vf24, $vf0, $vf27\n\t" \
        "vopmula.xyz ACC, $vf27, $vf28\n\tvopmsub.xyz $vf20, $vf28, $vf27\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf26x\n\tvmadday.xyzw ACC, $vf21, $vf26y\n\tvmaddz.xyzw $vf29, $vf24, $vf26z\n\t" \
        "vmul.xy $vf31, $vf29, $vf4\n\tvmulq.xy $vf31, $vf31, Q\n\tvaddw.w $vf31, $vf0, $vf0w\n\t" \
        "vmulw.xy $vf31, $vf31, $vf31w\n\tvadd.xy $vf30, $vf30, $vf31\n\tsqc2 $vf30, " #otb "(%1)\n\t" \
        "lqc2 $vf31, " #p "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\t" \
        KE_BMP_NORMAL_OFS_INSNS(n) \
        "vadd.xyz $vf31, $vf31, $vf27\n\t" \
        KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
        "sqc2 $vf31, " #osp "(%1)\n\t" \
        "lui %0, 0x4300\n\tqmtc2.ni %0, $vf31\n\tvaddx.xw $vf31, $vf0, $vf31x\n\tvmove.yz $vf31, $vf0\n\t" \
        "vftoi0.xyzw $vf30, $vf31\n\tsqc2 $vf30, " #ok1 "(%1)\n\tsqc2 $vf30, " #ok2 "(%1)\n\t" \
        "lqc2 $vf31, " #p "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\t" \
        KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
        "sqc2 $vf31, " #os2 "(%1)"
/* The triangle is built in four stages with a clip test after each of the first three (the tests are C):
 *   KE_BMP_TRI_BEGIN   packet head, first half of vertex 0
 *   KE_BMP_TRI_NEXT    second half of one vertex, first half of the next (used twice)
 *   The final vertex and face marker are emitted separately.
 * o = packet, wk = work area, tl = the packet's last tag; clip receives the clip flags and is the scratch GPR. */
#define KE_BMP_LIGHT_INPUTS(i) \
    "i"(offsetof(KeBmpWork, pos[i])), "i"(offsetof(KeBmpWork, col[i])), "i"(offsetof(KeBmpWork, nrm[i]))
#define KE_BMP_TRI_BEGIN(clip, o, wk, tl) \
    __asm__ volatile(KE_BMP_HEAD_INSNS \
                     KE_BMP_VTX_LIGHT_INSNS(0x130, 0x1F0, 0x70, %4, %5, %6) "\n\t" \
                     KE_BMP_READ_CLIP_INSNS \
                     : "=r"(clip) \
                     : "r"(o), "r"(wk), "r"(tl), KE_BMP_LIGHT_INPUTS(0) \
                     : "memory")
#define KE_BMP_TRI_NEXT(clip, o, wk, emit, light, vertex) \
    __asm__ volatile(emit "\n\t" \
                     light "\n\t" \
                     KE_BMP_READ_CLIP_INSNS \
                     : "=&r"(clip) \
                     : "r"(o), "r"(wk), KE_BMP_LIGHT_INPUTS(vertex) \
                     : "memory")
#define KE_BMP_EMIT0 \
    KE_BMP_VTX_EMIT_INSNS(x, 0xB0, 0x160, 0x120, 0x80, 0x140, 0x200, 0x60, 0x120, 0x1E0, 0x2B0, 0x280, 0x2A0, 0x290)
#define KE_BMP_EMIT1 \
    KE_BMP_VTX_EMIT_INSNS(y, 0xC0, 0x170, 0x130, 0xB0, 0x170, 0x230, 0x90, 0x150, 0x210, 0x2F0, 0x2C0, 0x2E0, 0x2D0)
#define KE_BMP_EMIT2 \
    KE_BMP_VTX_EMIT_INSNS(z, 0xD0, 0x180, 0x140, 0xE0, 0x1A0, 0x260, 0xC0, 0x180, 0x240, 0x330, 0x300, 0x320, 0x310)
#define KE_BMP_LIGHT1 KE_BMP_VTX_LIGHT_INSNS(0x160, 0x220, 0xA0, %3, %4, %5)
#define KE_BMP_LIGHT2 KE_BMP_VTX_LIGHT_INSNS(0x190, 0x250, 0xD0, %3, %4, %5)

/* End of the packet: vertex 2 emission, face-vector marker (last vertex, (0, 128, 0, 128) constant,
 * vertex + scaled face vector) and wk->tw[1..2] = nearest of the three screen z values (28.4 fixed point). */
#define KE_BMP_FACE_MARK_INSNS \
    "sqc2 $vf31, 0x350(%1)\n\t" \
    "lui %0, 0x4300\n\tqmtc2.ni %0, $vf31\n\tvaddx.yw $vf31, $vf0, $vf31x\n\tvmove.xz $vf31, $vf0\n\t" \
    "vftoi0.xyzw $vf30, $vf31\n\tsqc2 $vf30, 0x340(%1)\n\tsqc2 $vf30, 0x360(%1)\n\t" \
    "lqc2 $vf31, 0xD0(%2)\n\tvitof0.xyzw $vf31, $vf31\n\tlqc2 $vf27, 0x150(%2)\n\t" \
    "vmulx.xyz $vf27, $vf27, $vf22x\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\t" \
    "vadd.xyz $vf31, $vf31, $vf27\n\t" \
    KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
    "sqc2 $vf31, 0x370(%1)\n\t" \
    "vminix.y $vf31, $vf25, $vf25x\n\tvminiy.z $vf31, $vf25, $vf31y\n\tvftoi4.xyzw $vf31, $vf31\n\t" \
    "sqc2 $vf31, 0x110(%2)"
#define KE_BMP_TRI_FINISH(scratch, o, wk) \
    __asm__ volatile(KE_BMP_EMIT2 "\n\t" \
                     KE_BMP_FACE_MARK_INSNS \
                     : "=&r"(scratch) \
                     : "r"(o), "r"(wk) \
                     : "memory")

#else

/* The same four stages in C. The offsets of the asm arguments are in the tables below, one row per vertex. */
typedef struct KeBmpVertexOut {
    u16 light[3];    /* scaled colour twice, lit colour */
    u16 screen[3];   /* screen position */
    u16 uv[2];       /* texture coordinates / w */
    u16 bump;        /* shifted by the bump direction */
    u16 marker[4];   /* normal marker: end point, constant twice, start point */
} KeBmpVertexOut;

static const KeBmpVertexOut keBmpVertexOut[3] = {
    { { 0x130, 0x1F0, 0x70 }, { 0x80, 0x140, 0x200 }, { 0x60, 0x120 }, 0x1E0, { 0x2B0, 0x280, 0x2A0, 0x290 } },
    { { 0x160, 0x220, 0xA0 }, { 0xB0, 0x170, 0x230 }, { 0x90, 0x150 }, 0x210, { 0x2F0, 0x2C0, 0x2E0, 0x2D0 } },
    { { 0x190, 0x250, 0xD0 }, { 0xE0, 0x1A0, 0x260 }, { 0xC0, 0x180 }, 0x240, { 0x330, 0x300, 0x320, 0x310 } }
};

/* $vf30 = projected ($vf30.w is kept), returns the same in 28.4 fixed point */
static inline Vu0Vec keBmpProject(Vu0Vec p)
{
    Vu0Vec *vf = vu0_regs.vf;
    float w = vf[30].f[3];

    vf[29] = vu0m_xform(&vf[16], p.f[0], p.f[1], p.f[2], 1.0f);
    vu0_regs.q = vu0m_div(1.0f, vf[29].f[3]);
    vf[30] = vu0m_scalev(vf[29], vu0_regs.q, 3);
    vf[30].f[3] = w;
    return vu0m_ftoiv(vf[30], 4, 4);
}

/* a direction in 4.12 fixed point, scaled for the marker lines */
static inline Vu0Vec keBmpMarkerOffset(Vu0Vec v)
{
    return vu0m_scalev(v, 4096.0f * 0.5f * 0.5f, 3);
}

/* first half of vertex i; returns the clip flags (0xC0 = off screen) */
static inline s32 keBmpLight(u8 *o, const KeBmpWork *wk, int i)
{
    const KeBmpVertexOut *out = &keBmpVertexOut[i];
    Vu0Vec *vf = vu0_regs.vf;
    Vu0Vec color = vu0m_mulv(vu0m_load(wk->col[i]), vf[23], 4);
    Vu0Vec fixed = vu0m_ftoiv(color, 0, 4);
    float light;

    vu0m_store(o + out->light[0], fixed);
    vu0m_store(o + out->light[1], fixed);
    vf[27] = vu0m_itofv(vu0m_load(wk->nrm[i]), 12, 4);
    light = vu0m_dot3v(vf[27], vf[26]) * 0.5f + 0.5f;
    vu0m_store(o + out->light[2], vu0m_ftoiv(vu0m_scalev(color, light, 4), 0, 4));
    vf[30] = fixed;
    keBmpProject(vu0m_scalev(vu0m_itofv(vu0m_load(wk->pos[i]), 0, 4), 0.5f, 4));
    return vu0m_off_screen(vf[30].f[0], vf[30].f[1], vf[29].f[3], &vf[22]) ? 0xC0 : 0;
}

/* second half of vertex i; returns the last screen position */
static inline Vu0Vec keBmpEmit(u8 *o, const KeBmpWork *wk, int i)
{
    const KeBmpVertexOut *out = &keBmpVertexOut[i];
    Vu0Vec *vf = vu0_regs.vf;
    Vu0Vec v = vu0m_ftoiv(vf[30], 4, 4), axis[4], bump, pos;
    float q = vu0_regs.q;

    vf[25].f[i] = vf[30].f[2];
    vu0m_store(o + out->screen[0], v);
    vu0m_store(o + out->screen[1], v);
    vu0m_store(o + out->screen[2], v);

    v = vu0m_scalev(vu0m_itofv(vu0m_load(wk->uv[i]), 12, 4), q, 2);
    v.f[2] = q;
    vu0m_store(o + out->uv[0], v);
    vu0m_store(o + out->uv[1], v);

    /* light direction in the frame (normal x face, face, normal) */
    axis[0] = vu0m_crossv(vf[27], vf[28]);
    axis[1] = vf[28];
    axis[2] = vf[27];
    axis[3] = vu0m_vec(0.0f, 0.0f, 0.0f, 0.0f);
    bump = vu0m_xform(axis, vf[26].f[0], vf[26].f[1], vf[26].f[2], 0.0f);
    v.f[0] += bump.f[0] * vf[4].f[0] * q * 2.0f;
    v.f[1] += bump.f[1] * vf[4].f[1] * q * 2.0f;
    vu0m_store(o + out->bump, v);

    pos = vu0m_itofv(vu0m_load(wk->pos[i]), 0, 4);
    vf[30] = v;
    v = vu0m_addv(pos, keBmpMarkerOffset(vu0m_itofv(vu0m_load(wk->nrm[i]), 12, 4)), 3);
    vu0m_store(o + out->marker[0], keBmpProject(v));
    vf[30] = vu0m_ftoiv(vu0m_vec(128.0f, 0.0f, 0.0f, 128.0f), 0, 4);
    vu0m_store(o + out->marker[1], vf[30]);
    vu0m_store(o + out->marker[2], vf[30]);
    v = keBmpProject(pos);
    vu0m_store(o + out->marker[3], v);
    return v;
}

static inline s32 keBmpTriBegin(u8 *o, const KeBmpWork *wk, const void *tail)
{
    static const u16 tag[12][2] = { { 5, 0x0 }, { 12, 0x10 }, { 7, 0x20 }, { 8, 0x30 }, { 9, 0x40 }, { 10, 0x50 }, { 13, 0xF0 },
                                    { 6, 0x100 }, { 11, 0x110 }, { 14, 0x1B0 }, { 15, 0x1C0 }, { 6, 0x1D0 } };
    int i;

    for (i = 0; i < 12; i++) {
        vu0m_store(o + tag[i][1], vu0_regs.vf[tag[i][0]]);
    }
    vu0m_copy(o + 0x270, tail);
    vu0_regs.vf[28] = vu0m_load(wk->fn);
    return keBmpLight(o, wk, 0);
}

static inline void keBmpTriFinish(u8 *o, KeBmpWork *wk)
{
    Vu0Vec *vf = vu0_regs.vf, v;
    float z;

    vu0m_store(o + 0x350, keBmpEmit(o, wk, 2));
    vf[30] = vu0m_ftoiv(vu0m_vec(0.0f, 128.0f, 0.0f, 128.0f), 0, 4);
    vu0m_store(o + 0x340, vf[30]);
    vu0m_store(o + 0x360, vf[30]);
    v = vu0m_itofv(vu0m_load(wk->pos[2]), 0, 4);
    v = keBmpProject(vu0m_addv(v, keBmpMarkerOffset(vu0m_load(wk->fn)), 3));
    vu0m_store(o + 0x370, v);
    z = vf[25].f[1] < vf[25].f[0] ? vf[25].f[1] : vf[25].f[0];
    wk->tw[1] = vu0m_ftoi(z * 16.0f);
    z = vf[25].f[2] < z ? vf[25].f[2] : z;
    wk->tw[2] = vu0m_ftoi(z * 16.0f); /* the asm also overwrites tw[0] and tw[3] with left-over values */
}
#define KE_BMP_TRI_BEGIN(clip, o, wk, tl) ((clip) = keBmpTriBegin(o, wk, tl))
#define KE_BMP_TRI_NEXT(clip, o, wk, emit, light, vertex) \
    (keBmpEmit(o, wk, (vertex) - 1), (clip) = keBmpLight(o, wk, vertex))
#define KE_BMP_TRI_FINISH(scratch, o, wk) keBmpTriFinish(o, wk)
#endif

#endif /* FFX_PPP_BMP_VU0_H */
