#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef unsigned long u_long64;

typedef struct S0fb8SubA8 {
    s16 h00;
    s16 h02;
    s16 h04;
} S0fb8SubA8;

typedef struct S0fb8Curve {
    s16 h00;
    u8 pad02[6];
    void *p08;
    void *p0C;
} S0fb8Curve;

typedef struct S0fb8Node {
    u8 pad00[0x1E];
    u8 b1E;
    u8 pad1F[0x1D];
    float f3C;
    float f40;
    u8 pad44[4];
    float f48;
    u8 pad4C[0x44];
    float f90;
    float f94;
    float f98;
    u8 pad9C[0x0C];
    S0fb8SubA8 *pA8;
    u8 padAC[4];
    u16 hB0;
    u8 padB2[6];
    s16 hB8;
    u8 padBA[2];
    S0fb8Curve *pBC;
    u8 padC0[8];
    u32 uC8;
} S0fb8Node;

typedef struct S0fb8Obj {
    u16 h00;
    u16 h02;
    u32 u04;
    u_long64 u08;
    u8 *p10;
    u32 p14;
    u32 u18;
    u8 *p1C;
    u8 pad20[0x20];
    u8 mat40[0x40];
    float mat80[4][4];
    u8 matC0[0x40];
    u8 pad100[0x120];
    S0fb8Node *p220;
    u8 pad224[0x9C];
    u8 mat2C0[0x40];
} S0fb8Obj;

typedef struct S0fb8Ctx {
    u8 pad00[0x20];
    S0fb8Node *p20;
    u8 pad24[4];
    float (*p28)[4];
    u8 pad2C[0x28];
    u32 p54;
    u8 pad58[8];
    void *p60[1];
} S0fb8Ctx;

typedef struct S0fb8Res {
    u8 pad00[0x10];
    s16 h10;
} S0fb8Res;

S0fb8Node *func_002960D0(S0fb8Ctx *ctx, S0fb8Node *node, s32 idx);
void func_002B5FE8(float *dst, void *p08, void *p0C, s32 h00, float t);
void func_002B57D0(void *mat, float s);
void func_002B5348(void *dst, void *src, void *p30, void *p90);
void *func_002A48D8(S0fb8Obj *obj, S0fb8Node *node);
void func_002B5978(void *p40, void *p90, float f);

void func_01B00FB8(S0fb8Obj *obj_arg, S0fb8Ctx *ctx_arg)
{
    register S0fb8Ctx *ctx __asm__("$23") = ctx_arg; /* DEBT(REG): keep ctx in $23 over PRE p40 */
    S0fb8Node *node;
    S0fb8SubA8 *sub;
    S0fb8Curve *curve;
    s32 count;
    float step;
    float t;
    s32 i;
    float (*pts)[4];
    register void *matC0 __asm__("$22"); /* DEBT(REG): keep matC0 in $22 across GCSE barrier */
    register S0fb8Node *node2 __asm__("$17"); /* DEBT(REG): keep obj_arg in $18 after GCSE barrier */
    S0fb8Res *res;
    void *mtx_ret;
    void *res_data;

    node = obj_arg->p220;
    sub = node->pA8;
    if (sub->h00 != 0) {
        node2 = func_002960D0(ctx, node, sub->h00);
    } else {
        node2 = node;
    }

    count = (s32)node->f40;
    step = 1.0f / node->f48;
    curve = node2->pBC;
    t = 0.0f;
    pts = ctx->p28;
    for (i = 0; i < count; i++, pts++, t += step) {
        func_002B5FE8(*pts, curve->p08, curve->p0C, curve->h00, t);
    }

    matC0 = obj_arg->matC0;
    node2 = func_002960D0(ctx, node, node->hB8);
    func_002B57D0(matC0, 1.0f);
    func_002B5348(matC0, matC0, (u8 *)node2 + 0x30, (u8 *)node2 + 0x90);
    node2 = func_002960D0(ctx, node, sub->h04);
    if (node2 == ctx->p20) {
        return;
    }

    i = 0;
    {
        /* DEBT(TYPE): pinned $2 holds scaled index (u32) then ctx+index (u8 *). */
        register union { u8 *p; u32 u; } b1e __asm__("$2"); /* DEBT(REG): keep index in $2 when ctx is pinned */
        b1e.u = node->b1E;
        b1e.u <<= 2;
        b1e.p = (u8 *)ctx + b1e.u;
        res = func_002B49A0(*(void **)(b1e.p + 0x60), 4, sub->h02);
    }
    {
        u8 *m40;
        S0fb8Obj *a0_tmp;
        S0fb8Node *a1_tmp;
        u32 uc8;
        u32 p54;
        res_data = (u8 *)res + res->h10;
        obj_arg->h02 = 128;
        m40 = obj_arg->mat40;
        a1_tmp = node;
        a0_tmp = obj_arg;
        __asm__ volatile("" : "+r"(a1_tmp), "+r"(a0_tmp)); /* DEBT(ORDER): keep res_data/h02/m40/args before u08..p1C */
        uc8 = node->uC8;
        p54 = ctx->p54;
        obj_arg->u08 = 0;
        __asm__(""); /* DEBT(ORDER): keep u08 before u04/p10 */
        obj_arg->u04 = uc8;
        obj_arg->p10 = m40;
        __asm__(""); /* DEBT(ORDER): keep p10 before p14/p1C */
        obj_arg->p14 = p54;
        obj_arg->p1C = m40;
        mtx_ret = func_002A48D8(a0_tmp, a1_tmp);
    }
    __asm__("" : "+r"(obj_arg)); /* DEBT(ORDER): prevent GCSE merging mat40 across loop */

    pts = ctx->p28;
    if (count > 0) {
        do {
            VU0_ABM_APPLY_POINT(obj_arg->mat80[3], matC0, pts);

            if (obj_arg->mat80[3][1] > node->f94) {
                node->hB0 |= 0x1000;
                node2->hB0 |= 0x1000;
                goto after_loop; /* goto: search hit: keep matching point and skip post-loop pts-- */
            }

            {
                float sc = node->f3C * (1.0f / 4096.0f);
                __asm__ volatile("lui      $2, 0x3f80\n"
                                 "sq       $0, 0x00(%0)\n"
                                 "sq       $0, 0x10(%0)\n"
                                 "sq       $0, 0x20(%0)\n"
                                 "sq       $0, 0x30(%0)\n"
                                 "sw       %1, 0x00(%0)\n"
                                 "sw       %1, 0x14(%0)\n"
                                 "sw       %1, 0x28(%0)\n"
                                 "sw       $2, 0x3c(%0)"
                                 :
                                 : "r"(obj_arg->mat80), "r"(sc)
                                 : "$2", "memory");
                VU0_ABM_APPLY_POINT(obj_arg->mat80[3], mtx_ret, pts);
                VU0_ABM_MUL_MATRIX(obj_arg->mat40, obj_arg->mat2C0, obj_arg->mat80);
            }
            obj_arg->p14 = op_shape_draw(res_data, obj_arg);
            i++;
            pts++;
        } while (i < count);
    }
    pts--;

after_loop:
    node2->f90 = (*pts)[0];
    node2->f94 = (*pts)[1];
    node2->f98 = (*pts)[2];
    func_002B5978((u8 *)node2 + 0x40, (u8 *)node2 + 0x90, 16.0f);
    ctx->p54 = obj_arg->p14;
}
