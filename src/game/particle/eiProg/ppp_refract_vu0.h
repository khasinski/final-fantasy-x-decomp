#ifndef FFX_PPP_REFRACT_VU0_H
#define FFX_PPP_REFRACT_VU0_H

/*
 * Reconstructed VU0 refraction-shader macros for pppRefract_BuildPackets (pppMaterial.c).
 * Raw .word encodings are VU0 instructions ee-as 2.9 cannot encode (vclipw with a partial dest field, vsqrt Q);
 * each carries its mnemonic in a comment.
 */

#if VU0_ASM

/* INLINE_ASM: Load the refraction matrices and colours into VU0. Evidence: COP2 macro-mode instructions, which ee-gcc
 * never emits. */
#define PPP_REFRACT_INIT_VU0(proj_mtx, view_mtx, req, spr, col0, col1) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "vsub.xyzw $vf9, $vf0, $vf0\n\t" \
        "lqc2 $vf31, 0x0(%0)\n\t" \
        "vmove.x $vf1, $vf31\n\t" \
        "lqc2 $vf31, 0x10(%0)\n\t" \
        "vmove.y $vf1, $vf31\n\t" \
        "lqc2 $vf2, 0x20(%0)\n\t" \
        "lqc2 $vf31, 0x30(%0)\n\t" \
        "vmove.zw $vf1, $vf31\n\t" \
        "lqc2 $vf16, 0x0(%1)\n\t" \
        "lqc2 $vf17, 0x10(%1)\n\t" \
        "lqc2 $vf18, 0x20(%1)\n\t" \
        "lqc2 $vf19, 0x30(%1)\n\t" \
        "lqc2 $vf29, 0x20(%2)\n\t" \
        "vmove.x $vf13, $vf1\n\t" \
        "vmove.y $vf13, $vf1\n\t" \
        "vmulx.xy $vf13, $vf13, $vf29x\n\t" \
        "lqc2 $vf5, 0x0(%3)\n\t" \
        "lqc2 $vf6, 0x10(%3)\n\t" \
        "lqc2 $vf8, 0x30(%3)\n\t" \
        "lqc2 $vf10, 0x50(%3)\n\t" \
        "lui $2, 0x3A80\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vaddx.z $vf4, $vf0, $vf31x\n\t" \
        "lqc2 $vf12, 0xC0(%3)\n\t" \
        "vitof4.xyzw $vf12, $vf12\n\t" \
        "lui $2, 0x4580\n\t" \
        "qmtc2.ni $2, $vf31\n\t" \
        "vaddx.xy $vf4, $vf0, $vf31x\n\t" \
        "lqc2 $vf23, 0x0(%4)\n\t" \
        "lqc2 $vf24, 0x0(%5)\n\t" \
        ".set reorder\n\t" \
        : : "r"(proj_mtx), "r"(view_mtx), "r"(req), "r"(spr), "r"(col0), "r"(col1) \
        : "$2", "memory")

/* INLINE_ASM: Project one refraction triangle and emit its GIF packet. Evidence: vnop padding for VU0 pipeline
 * hazards; COP2 macro-mode instructions, which ee-gcc never emits; .set noreorder with hand-filled delay slots;
 * trapping add/addi arithmetic; explicit nop padding. */
#define PPP_REFRACT_DRAW_TRI(spr, pkt, use_cache, read_cache, refract_mode, cache_ptr, clipped) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf31, 0x60(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf22, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf22x\n\t" \
        "vmulay.y ACC, $vf1, $vf22y\n\t" \
        "vmaddz.xyzw $vf11, $vf2, $vf22z\n\t" \
        "vdiv Q, $vf0w, $vf11w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf22, $vf1, Q\n\t" \
        "vmulq.xyz $vf11, $vf11, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf11, $vf0\n\t" \
        "vsub.xy $vf0, $vf11, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf11\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "lqc2 $vf31, 0x70(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf21, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf21x\n\t" \
        "vmulay.y ACC, $vf1, $vf21y\n\t" \
        "vmaddz.xyzw $vf25, $vf2, $vf21z\n\t" \
        "vdiv Q, $vf0w, $vf25w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf21, $vf1, Q\n\t" \
        "vmulq.xyz $vf25, $vf25, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf25, $vf0\n\t" \
        "vsub.xy $vf0, $vf25, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf25\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "lqc2 $vf31, 0x80(%1)\n\t" \
        "vitof0.xyzw $vf31, $vf31\n\t" \
        "vaddax.xyzw ACC, $vf19, $vf0x\n\t" \
        "vmaddax.xyzw ACC, $vf16, $vf31x\n\t" \
        "vmadday.xyzw ACC, $vf17, $vf31y\n\t" \
        "vmaddz.xyz $vf20, $vf18, $vf31z\n\t" \
        "vaddax.zw ACC, $vf1, $vf0x\n\t" \
        "vmulax.x ACC, $vf1, $vf20x\n\t" \
        "vmulay.y ACC, $vf1, $vf20y\n\t" \
        "vmaddz.xyzw $vf26, $vf2, $vf20z\n\t" \
        "vdiv Q, $vf0w, $vf26w\n\t" \
        "vwaitq\n\t" \
        "vaddq.w $vf20, $vf1, Q\n\t" \
        "vmulq.xyz $vf26, $vf26, Q\n\t" \
        "ctc2.ni $0, $vi16\n\t" \
        "vsub.w $vf0, $vf26, $vf0\n\t" \
        "vsub.xy $vf0, $vf26, $vf0\n\t" \
        "vsub.xy $vf0, $vf4, $vf26\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $2, $vi16\n\t" \
        "andi %0, $2, 0xC0\n\t" \
        "bnez %0, 9f\n\t" \
        "vnop\n\t" \
        "sqc2 $vf5, 0x10(%2)\n\t" \
        "sqc2 $vf6, 0x20(%2)\n\t" \
        "sqc2 $vf8, 0x30(%2)\n\t" \
        "sqc2 $vf10, 0x40(%2)\n\t" \
        "lqc2 $vf3, 0x90(%1)\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf23\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf3, 0x60(%2)\n\t" \
        "vsub.xyz $vf28, $vf22, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.x $vf14, $vf0, $vf11z\n\t" \
        "vftoi4.xyz $vf9, $vf11\n\t" \
        "sqc2 $vf9, 0x70(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 1f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "1:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf22w\n\t" \
        "vadd.xy $vf31, $vf31, $vf11\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 3f\n\t" \
        "nop\n\t" \
        "beqz %4, 2f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x0(%6)\n\t" \
        "j 3f\n\t" \
        "nop\n\t" \
        "2:\n\t" \
        "sqc2 $vf15, 0x0(%6)\n\t" \
        "3:\n\t" \
        "vaddw.z $vf15, $vf0, $vf22w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0x50(%2)\n\t" \
        "lqc2 $vf30, 0xA0(%1)\n\t" \
        "vmul.xyzw $vf30, $vf30, $vf23\n\t" \
        "vftoi0.xyzw $vf30, $vf30\n\t" \
        "sqc2 $vf30, 0x90(%2)\n\t" \
        "vsub.xyz $vf28, $vf21, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.y $vf14, $vf0, $vf25z\n\t" \
        "vftoi4.xyz $vf9, $vf25\n\t" \
        "sqc2 $vf9, 0xA0(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 4f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "4:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf21w\n\t" \
        "vadd.xy $vf31, $vf31, $vf25\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 6f\n\t" \
        "nop\n\t" \
        "beqz %4, 5f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x10(%6)\n\t" \
        "j 6f\n\t" \
        "nop\n\t" \
        "5:\n\t" \
        "sqc2 $vf15, 0x10(%6)\n\t" \
        "6:\n\t" \
        "vaddw.z $vf15, $vf0, $vf21w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0x80(%2)\n\t" \
        "lqc2 $vf30, 0xB0(%1)\n\t" \
        "vmul.xyzw $vf30, $vf30, $vf23\n\t" \
        "vftoi0.xyzw $vf30, $vf30\n\t" \
        "sqc2 $vf30, 0xC0(%2)\n\t" \
        "vsub.xyz $vf28, $vf20, $vf19\n\t" \
        "vmul.xyz $vf31, $vf28, $vf28\n\t" \
        "vaddy.x $vf31, $vf31, $vf31y\n\t" \
        "vaddz.x $vf31, $vf31, $vf31z\n\t" \
        ".word 0x4A1F03BD # vsqrt Q, $vf31x\n\t" \
        "vaddz.z $vf14, $vf0, $vf26z\n\t" \
        "vftoi4.xyz $vf9, $vf26\n\t" \
        "sqc2 $vf9, 0xD0(%2)\n\t" \
        "vaddw.z $vf15, $vf0, $vf0w\n\t" \
        "vwaitq\n\t" \
        "vaddq.z $vf12, $vf0, Q\n\t" \
        "vdiv Q, $vf0w, $vf12z\n\t" \
        "vwaitq\n\t" \
        "vmulq.xyz $vf31, $vf28, Q\n\t" \
        "beqz %5, 7f\n\t" \
        "nop\n\t" \
        "vmulz.xy $vf31, $vf31, $vf31z\n\t" \
        "7:\n\t" \
        "vmul.xy $vf31, $vf31, $vf13\n\t" \
        "vmulw.xyz $vf31, $vf31, $vf20w\n\t" \
        "vadd.xy $vf31, $vf31, $vf26\n\t" \
        "vsub.xy $vf31, $vf31, $vf12\n\t" \
        "vmulz.xy $vf15, $vf31, $vf4z\n\t" \
        "beqz %3, 10f\n\t" \
        "nop\n\t" \
        "beqz %4, 8f\n\t" \
        "nop\n\t" \
        "lqc2 $vf15, 0x20(%6)\n\t" \
        "j 10f\n\t" \
        "nop\n\t" \
        "8:\n\t" \
        "sqc2 $vf15, 0x20(%6)\n\t" \
        "10:\n\t" \
        "vaddw.z $vf15, $vf0, $vf20w\n\t" \
        "vmulz.xy $vf15, $vf15, $vf15z\n\t" \
        "sqc2 $vf15, 0xB0(%2)\n\t" \
        "vminix.y $vf31, $vf14, $vf14x\n\t" \
        "vminiy.z $vf31, $vf14, $vf31y\n\t" \
        "vftoi4.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, 0xC0(%1)\n\t" \
        "add %0, $0, $0\n\t" \
        "9:\n\t" \
        ".set reorder\n\t" \
        : "=&r"(clipped) \
        : "r"(spr), "r"(pkt), "r"(use_cache), "r"(read_cache), "r"(refract_mode), "r"(cache_ptr) \
        : "$2", "memory")

#else /* !VU0_ASM */

/* The same two operations in C. Register use as in the asm: $vf1/$vf2 projection (x, y and w factors / z row),
 * $vf4 = (4096, 4096, 1/1024), $vf5-$vf10 packet constants, $vf12 = texture origin, $vf13 = projection scale * strength,
 * $vf15 = last texture coordinate, $vf16-$vf19 view matrix, $vf23 colour scale. */
static inline void PPP_REFRACT_INIT_VU0(const void *proj_mtx, const void *view_mtx, const void *req, const void *spr,
                                        const void *col0, const void *col1)
{
    const Vu0Vec *proj = proj_mtx, *w = spr;
    Vu0Vec *vf = vu0_regs.vf;
    float strength = vu0m_load((const u8 *)req + 0x20).f[0];

    vf[1] = vu0m_load(&proj[3]);
    vf[1].f[0] = vu0m_load(&proj[0]).f[0];
    vf[1].f[1] = vu0m_load(&proj[1]).f[1];
    vf[2] = vu0m_load(&proj[2]);
    vu0m_load4(&vf[16], view_mtx);
    vf[13].f[0] = vf[1].f[0] * strength;
    vf[13].f[1] = vf[1].f[1] * strength;
    vf[5] = vu0m_load(&w[0]);
    vf[6] = vu0m_load(&w[1]);
    vf[8] = vu0m_load(&w[3]);
    vf[10] = vu0m_load(&w[5]);
    vf[4] = vu0m_vec(4096.0f, 4096.0f, 1.0f / 1024.0f, 1.0f);
    vf[12] = vu0m_itofv(vu0m_load(&w[12]), 4, 4);
    vf[23] = vu0m_load(col0);
    vf[24] = vu0m_load(col1);
}

/* returns 0xC0 (nothing written) if a vertex is off screen, else 0 */
static inline s32 pppRefractDrawTri(u8 *spr, u8 *pkt, int use_cache, int read_cache, int refract_mode, void *cache_ptr)
{
    static const u16 colorAt[3] = { 0x60, 0x90, 0xC0 }, posAt[3] = { 0x70, 0xA0, 0xD0 }, uvAt[3] = { 0x50, 0x80, 0xB0 };
    Vu0Vec *vf = vu0_regs.vf;
    Vu0Vec view[3], screen[3], n, v;
    float z;
    int i;

    for (i = 0; i < 3; i++) {
        v = vu0m_itofv(vu0m_load(spr + 0x60 + i * 0x10), 0, 4);
        n = vu0m_xform(&vf[16], v.f[0], v.f[1], v.f[2], 1.0f);
        v = vu0m_vec(vf[1].f[0] * n.f[0], vf[1].f[1] * n.f[1], vf[1].f[2], vf[1].f[3]);
        v = vu0m_addv(v, vu0m_scalev(vf[2], n.f[2], 4), 4);
        z = vu0m_div(1.0f, v.f[3]);
        n.f[3] = vf[1].f[3] + z;
        view[i] = n;
        screen[i] = vu0m_scalev(v, z, 3);
        if (vu0m_off_screen(screen[i].f[0], screen[i].f[1], v.f[3], &vf[4])) {
            return 0xC0;
        }
    }
    vu0m_store(pkt + 0x10, vf[5]);
    vu0m_store(pkt + 0x20, vf[6]);
    vu0m_store(pkt + 0x30, vf[8]);
    vu0m_store(pkt + 0x40, vf[10]);
    for (i = 0; i < 3; i++) {
        vu0m_store(pkt + colorAt[i], vu0m_ftoiv(vu0m_mulv(vu0m_load(spr + 0x90 + i * 0x10), vf[23], 4), 0, 4));
        v = vu0m_ftoiv(screen[i], 4, 3);
        v.i[3] = 0;
        vu0m_store(pkt + posAt[i], v);

        /* direction from the eye, bent into a texture offset around the screen position */
        n = vu0m_subv(view[i], vf[19], 3);
        n = vu0m_scalev(n, vu0m_div(1.0f, vu0m_len3v(n)), 3);
        if (refract_mode) {
            n = vu0m_scalev(n, n.f[2], 2);
        }
        n = vu0m_scalev(vu0m_mulv(n, vf[13], 2), view[i].f[3], 3);
        n = vu0m_subv(vu0m_addv(n, screen[i], 2), vf[12], 2);
        vf[15].f[0] = n.f[0] * vf[4].f[2];
        vf[15].f[1] = n.f[1] * vf[4].f[2];
        vf[15].f[2] = 1.0f;
        if (use_cache) {
            if (read_cache) {
                vf[15] = vu0m_load((u8 *)cache_ptr + i * 0x10);
            } else {
                vu0m_store((u8 *)cache_ptr + i * 0x10, vf[15]);
            }
        }
        vf[15].f[2] = view[i].f[3];
        vf[15] = vu0m_scalev(vf[15], vf[15].f[2], 2);
        vu0m_store(pkt + uvAt[i], vf[15]);
    }
    /* spr[0xC8] = nearest z in 28.4 fixed point, the sort key */
    n.f[1] = screen[1].f[2] < screen[0].f[2] ? screen[1].f[2] : screen[0].f[2];
    n.f[2] = screen[2].f[2] < n.f[1] ? screen[2].f[2] : n.f[1];
    n.f[3] = (float)vu0m_load(spr + 0x80).i[3];
    vu0m_store(spr + 0xC0, vu0m_ftoiv(n, 4, 4));
    return 0;
}
#define PPP_REFRACT_DRAW_TRI(spr, pkt, use_cache, read_cache, refract_mode, cache_ptr, clipped) \
    ((clipped) = pppRefractDrawTri(spr, pkt, use_cache, read_cache, refract_mode, (void *)(uptr)(cache_ptr)))

#endif /* VU0_ASM */

#endif
