#include "ffx/dma_channel.h"
#include "vu0.h"

#include "ovl_qword.h"
#include "ovl_resident.h"
extern int D_01B000E0;
extern float D_01B000F0[3][4], D_01B00120;
extern void effect_copy_screen_camera_mtx(void *, void *);
extern u8 *func_01B02810(int);
extern int sceVu0ClipScreen3(void *, void *, void *);

/* Transform a homogeneous point and divide xyz by its projected w. */
#define PROJECT_POINT(dst, m, src)                                                                 \
    __asm__ volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\t"                                    \
                     "lqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"             \
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\t"           \
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf6, $vf4, $vf5w\n\t"          \
                     "vdiv Q, $vf0w, $vf6w\n\tvwaitq\n\tvmulq.xyz $vf6, $vf6, Q\n\t"               \
                     "sqc2 $vf6, 0(%0)"                                                            \
                     :                                                                             \
                     : "r"(dst), "r"(m), "r"(src)                                                  \
                     : "memory")

/* Convert projected coordinates to GS XYZ fixed-point representation. */
#define PACK_XYZ(dst, src)                                                                         \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tvftoi4.xy $vf2, $vf1\n\t"                                \
                     "vftoi0.zw $vf2, $vf1\n\tsqc2 $vf2, 0(%0)"                                    \
                     :                                                                             \
                     : "r"(dst), "r"(src)                                                          \
                     : "memory")

void effect_camera_draw_debug_marker(void) {
    float local[4][4], projection[4][4], view[4][4], screen[3][4];
    Qword *p;
    DmaChannel *channel;
    u8 *actor;
    float angle;
    int i;
    if (!D_01B000E0)
        return;
    func_002DA610(0, 0);
    channel = sceDmaGetChan(2);
    effect_copy_screen_camera_mtx(projection, view);
    actor = func_01B02810(-1);
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000009;
    p++;
    p->q = 0;
    p->d[0] = 0x8005c00000008001UL;
    p->d[1] = 0x515151eeUL;
    p++;
    p->d[0] = 0x7000d;
    p->d[1] = 0x47;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 0x4e;
    p++;
    angle = D_01B00120 + 0.1f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    D_01B00120 = angle;
    sceVu0UnitMatrix(local);
    sceVu0RotMatrixY(local, local, D_01B00120);
    MMI_COPY_VEC_A3(local[3], actor + 0xA0);
    if (*(s8 *)(actor + 0x18A) == 1)
        sceVu0ApplyMatrix(local[3], actor, local[3]);
    sceVu0MulMatrix(local, view, local);
    sceVu0MulMatrix(local, projection, local);
    {
        float *p0;
        float *p1;
        float *p2;
        int w;
        int a;
        void *m;
        float (*src)[4];
        p1 = screen[1];
        p2 = screen[2];
        p0 = screen[0];
        src = D_01B000F0;
        w = 192;
        a = 128;
        m = local;

        for (i = 0; i < 3; i++, src++) {
            float *dst = screen[i];
            p->w[2] = p->w[1] = p->w[0] = w;
            p->w[3] = a;
            p++;
            /* DEBT(ORDER): Require src, i at this point to keep the loop up-counting. */
            __asm__("" :  : "r"(src), "r"(i));
            PROJECT_POINT(dst, m, src);
            PACK_XYZ(p, dst);
            p++;
        }
        if (!sceVu0ClipScreen3(p0, p1, p2)) {
            sceDmaSend(channel, (void *)0xF0000000U);
            func_002DA610(0, 0);
        }
    }
}
