#include "shared/battle/environment/map_texture_vu0.h"
#include "shared/battle/environment/map_texture_thread.h"
#ifdef FFX_EFFECT_DEBUG_COPY
#include "ffx/oef2.h"
#endif

extern int yiRectToOMD(void *, int, void *, int, void *, void *, void *, int);
extern void op_mul_m(void *, const void *, const void *);
int yiDObjToOMD(int a, int b);
extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);
void MsGetMapCenter(float *v);
int opu_code_name_print(void *thread, u16 *b);
void *op_malloc(void *heap, int size);
void op_free(void *heap, void *p);
void op_trans_m(void *dst, void *src, float *v);
void op_rt_m(void *dst, void *src, void *a, void *b);
void op_xyz_scale(float *dst, float *src, float s);
void op_unit_m_scale(void *m, float s);
void op_md_draw_map_test(int model, void *matrix, int packet);
void *opus_local_get(ScriptThread *th, ScriptSub *sub);

s16 *opus_cmd_map_tex_hooked(MapTextureThread *th, s16 *pc)
{
    ScriptSub *prm;
    s16 *src;
    s16 opcode;
#ifndef FFX_EFFECT_DEBUG_COPY
    u64 tex0;
    int tw;
    int th_;
    int tbw;
    OpImageTransfer up;
#endif
    float v10[4];
    float vmin[4];
    float vmax[4];
    float m40[4][4];
    float m80[2][4][4];

    prm = th->thread.sub;
    opcode = th->thread.flags;
    switch (opcode & 0xF000) {
    case 0:
        yiDObjToOMD(0x06800000, 0);
        pc++;
        break;
    case 0x1000:
        pc++;
        op_unit_m_scale(th->thread.modelMatrix, prm->params[0].w * (1.0f / 1024.0f));
        op_rt_m(th->thread.modelMatrix, th->thread.modelMatrix, prm->params[0].xyz, prm->pos);
        op_mul_m(th->thread.modelMatrix, opus_local_get(&th->thread, prm), th->thread.modelMatrix);
        op_mul_m(th->thread.drawMatrix, th->thread.screenMatrix, th->thread.modelMatrix);
        op_md_draw_map_test(0x06800000, th->thread.drawMatrix, 0x01F00000);
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
#ifdef FFX_EFFECT_DEBUG_COPY
        prm->work.ptr = op_malloc(th->thread.pool.heap, 0x80000);
#else
        op_free(th->thread.pool.heap, prm->work.ptr);
        prm->work.ptr = op_malloc(th->thread.pool.heap, 0x40000);
#endif
        src = (s16 *)((u8 *)pc + pc[1]);
        th->half[0] = src[0];
        th->half[1] = src[1];
        th->half[2] = src[2];
        th->half[3] = src[3];
#ifndef FFX_EFFECT_DEBUG_COPY
        tex0 = th->tex0;
        tw = 1 << (int)((tex0 >> 26) & 0xF);
        th_ = 1 << (int)((tex0 >> 30) & 0xF);
#endif
        op_unit_m_scale(m40, prm->params[0].w * (1.0f / 256.0f) / 10.0f);
#ifdef FFX_EFFECT_DEBUG_COPY
        SQ_ZERO(v10);
#else
        MsGetMapCenter(v10);
        op_xyz_scale(v10, v10, 0.1f);
#endif
        op_trans_m(m40, m40, v10);
        VU0_STORE_VF0(vmin);
        VU0_STORE_VF0(vmax);
        pc += 2;
        src = prm->work.ptr;
#ifdef FFX_EFFECT_DEBUG_COPY
        vmin[0] = -prm->params[1].xyz[0] * (1.0f / 256.0f) / 10.0f;
        vmin[2] = -prm->params[1].xyz[2] * (1.0f / 256.0f) / 10.0f;
#else
        vmin[0] = -(prm->params[1].xyz[0] * (1.0f / 256.0f) / 10.0f);
        vmin[2] = -(prm->params[1].xyz[2] * (1.0f / 256.0f) / 10.0f);
#endif
        vmax[0] = prm->params[1].xyz[0] * (1.0f / 256.0f) / 10.0f;
        vmax[2] = prm->params[1].xyz[2] * (1.0f / 256.0f) / 10.0f;
#ifdef FFX_EFFECT_DEBUG_COPY
        yiRectToOMD(src, 0x80000, 0, 0, m40, vmin, vmax, 1);
        func_002B37A0();
        op_oef2_a_set(th->thread.pool.resources[prm->resourceIndex].effect, 4, 1, src);
#else
        yiRectToOMD(src, 0x40000, 0, 0, m40, vmin, vmax, 1);
        tbw = tw / 64;
        yiRectToOMD_maketex(src, vmin, vmax, th_,
                      ((tex0 & 0x3FFF) >> 5) | ((u64)tbw << 16) | (((tex0 >> 20) & 0x3F) << 24),
                      ((u64)(tw - 1) << 16) | ((u64)(th_ - 1) << 48), 1.0f);
        op_free(th->thread.pool.heap, src);
        up.base = tex0 & 0x3FFF;
        up.bufferWidth = tbw;
        up.format = (tex0 >> 20) & 0x3F;
        up.x = 0;
        up.y = 0;
        up.width = 0x100;
        up.height = 0x100;
        op_gs_store(&up, op_malloc(th->thread.pool.heap, 0x40000));
        break;
    case 0x3000:
        opu_code_name_print(th, pc);
        src = (s16 *)((u8 *)pc + pc[1]);
        pc += 2;
        th->half[0] = src[0];
        th->half[1] = src[1];
        th->half[2] = src[2];
        th->half[3] = src[3];
        tex0 = th->tex0;
        tw = 1 << (int)((tex0 >> 26) & 0xF);
        up.base = tex0 & 0x3FFF;
        up.bufferWidth = tw / 64;
        up.format = (tex0 >> 20) & 0x3F;
        up.x = 0;
        up.y = 0;
        up.width = 0x100;
        up.height = 0x100;
        func_002B37A0();
        op_gs_loadImage(&up.base, prm->work.bytes);
        func_002B37A8();
#endif
        break;
    }
    return pc;
}
