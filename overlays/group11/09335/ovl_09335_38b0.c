#include "common.h"
#include "p1_overlay.h"

typedef struct S38Sub {
    u8 pad00[0x1E];
    u8 b1E;
    u8 pad1F[0x21];
    float f40;
    float f44;
} S38Sub;

typedef struct S38Th {
    float m00[4][4];
    float m40[4][4];
    u8 pad80[0x19A];
    s16 op;
    u8 pad21C[4];
    S38Sub *sub;
    u8 pad224[0xDC];
    u8 obj300[0x60];
    void *res360[18];
} S38Th;

struct OpD07A0Out;
extern void op_oef2_tex0_get(void *a0, s16 id, struct OpD07A0Out *out);
extern void op_unit_m_scale(void *dst, float scale);
extern void sceVu0ViewScreenMatrix(void *m40, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);
extern void opus_ring_wave_draw(void *obj, S38Sub *sub, S38Sub *other, void *buf, s16 *pc, S38Th *th, void *local, void *m40);

s16 *opus_cmd_ring_wave_custom_proj(S38Th *th, s16 *pc)
{
    u8 buf[0x20];
    S38Sub *sub = th->sub;
    void *res = th->res360[sub->b1E];
    S38Sub *other;
    void *local;
    void *obj;

    if ((th->op & 0xF000) == 0x1000) {
        obj = th->obj300;
        other = opus_no_get(obj, sub, pc[1]);
        op_oef2_tex0_get(res, pc[2], (struct OpD07A0Out *)buf);
        op_unit_m_scale(th, 0.0625f);
        local = opus_local_get(th, sub);
        sceVu0ViewScreenMatrix(th->m40, 512.0f, 0.8f, 0.87285f, sub->f40 + 2048.0f, sub->f44 + 2048.0f, 1.0f, 16777215.0f, 1.0f, 65536.0f);
        opus_ring_wave_draw(obj, sub, other, buf, pc + 3, th, local, th->m40);
        pc += 8;
    }
    return pc;
}
