#include "common.h"

#include "ovl_resident.h"
/* The literal "%s %f %f %f %f" of this file. As a literal in the last branch too, it is loaded differently. */
extern char g_msg_named_vec4[];
extern u8 g_debug_line_screen_mtx[];

extern void sceVu0DivVectorXYZ(float *, float *, float);
extern void sceVu0FTOI4Vector(s32 *, float *);
extern int effect_debug_screen_print(char *, ...);
extern void effect_debug_emit_line_xyz(u32, u32, u32, u32, u32, u32, unsigned long);

#define print_vec(fmt, name, v) effect_debug_screen_print((fmt), (name), (v)[0], (v)[1], (v)[2], (v)[3])

s32 effect_debug_line_draw_clip_log(float *from, float *to, unsigned long color)
{
    register struct vector_frame *vectors __asm__("$29"); /* DEBT(REG): pin to match ee-gcc register allocation */
    struct vector_frame {
        float p0[4];
        float p1[4];
        float c0[4];
        float c1[4];
    } frame;
    float n0[4];
    float n1[4];
    s32 i0[4];
    s32 i1[4];
    s32 flag0 = 0;
    s32 flag1 = 0;
    float *pc0;
    float *pc1;
    float *pn0;
    float t;
    float b;

    sceVu0CopyVector(frame.p0, from);
    sceVu0CopyVector(frame.p1, to);
    {
        vectors = &frame;

        vectors->p0[3] = 1.0f;
        vectors->p1[3] = 1.0f;
        pc0 = frame.c0;
        sceVu0ApplyMatrix(pc0, g_debug_line_screen_mtx, frame.p0);
    }
    pc1 = frame.c1;
    sceVu0ApplyMatrix(pc1, g_debug_line_screen_mtx, frame.p1);

    print_vec("%s %f %f %f %f", "b", pc0);

    pn0 = n0;
    sceVu0DivVectorXYZ(pn0, pc0, frame.c0[3]);
    sceVu0DivVectorXYZ(n1, pc1, frame.c1[3]);

    if (n0[2] > 1048562.5f) {
        flag0 = 1;
    }
    if (n1[2] > 1048562.5f) {
        flag1 = 1;
    }
    if (n0[3] < 0.0f) {
        flag0 = 1;
    }
    if (n1[3] < 0.0f) {
        flag1 = 1;
    }

    print_vec("%s %f %f %f %f", "b", pn0);

    if (flag0 == 0 && flag1 == 0) {
        effect_debug_screen_print("ok");
    } else if (flag0 != 0 && flag1 != 0) {
        effect_debug_screen_print("out0");
        effect_debug_screen_print("out1");
        return 0;
    } else if (flag1 != 0) {
        float tmp;
        double d;
        float d0[4];

        effect_debug_screen_print("out1");
        {
            float t1 = pc1[2] - pc1[3];
            tmp = pc0[2] - pc0[3];
            b = t1 - tmp;
        }
        d = (double)(tmp / b);
        if (d < 0.0) {
            d = -d;
        }
        t = (float)d;
        sceVu0SubVector(d0, pc1, pc0);
        sceVu0ScaleVector(d0, d0, t);
        sceVu0AddVector(pc1, d0, pc0);
    } else {
        float a;
        double d;
        float d1[4];
        register const char *fmt __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
        const char *out;

        out = "out0";
        fmt = g_msg_named_vec4;
        effect_debug_screen_print(out);
        print_vec(fmt, "in", pc1);
        print_vec(fmt, "b", pc0);
        {
            float t0 = pc0[2] - pc0[3];
            a = pc1[2] - pc1[3];
            b = t0 - a;
        }
        d = (double)(a / b);
        if (d < 0.0) {
            d = -d;
        }
        t = (float)d;
        {
            vectors = &frame;

            __asm__("" : "+r"(vectors)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sceVu0SubVector(d1, vectors->c0, vectors->c1);
        }
        sceVu0ScaleVector(d1, d1, t);
        sceVu0AddVector(pc0, d1, pc1);
        print_vec("%s %f %f %f %f", "a", pc0);
        effect_debug_screen_print("%f %f %f", b, a, t);
    }

    sceVu0DivVectorXYZ(pn0, pc0, frame.c0[3]);
    sceVu0DivVectorXYZ(n1, pc1, frame.c1[3]);
    sceVu0FTOI4Vector(i0, pn0);
    sceVu0FTOI4Vector(i1, n1);
    effect_debug_emit_line_xyz(i1[0], i1[1], i1[2], i0[0], i0[1], i0[2], color);
    return 1;
}
