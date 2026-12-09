/* tu_132 0x180b70-0x184ea0: medium; ~yi (config/tu_map.tsv) */
#define func_001812C0 _hdr_func_001812C0
#define yiPacketConvToOMD _hdr_yiPacketConvToOMD
#include "common.h"
#include "vu0.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/t2.h"
#include "ffx/v2.h"
#undef func_001812C0
#undef yiPacketConvToOMD

void func_00180B70(R2Big4000 *o) {
    int i;
    int *p = &o->q[0].a;
    for (i = 0; i < 0x400; i++) {
        p[0] = p[1] = p[2] = p[3] = 0;
        p += 4;
    }
    o->w4000 = 0;
    o->w4008 = 0;
    o->a4050[0] = o->a4050[1] = o->a4050[2] = o->a4050[3] = 0;
    o->a4060[0] = o->a4060[1] = o->a4060[2] = o->a4060[3] = 0;
    o->w407C = 0;
    o->w4080 = 0;
    o->w4074 = 0;
    o->w4078 = 0;
    o->w4084 = 0;
    o->w4088 = 0;
    o->b408C = 0;
    o->b408D = 0;
}

void func_00180BE8(void *unused) {
    int i;
    int j;

    for (i = 0; i < 0x400; i++) {
        for (j = 0; j < 4; j++) {
        }
        if ((i & 0xF) == 0) {
            func_002DA578(0);
        }
    }
}

typedef union {
    u32 w;
    struct {
        u16 imm;
        u8 num;
        u8 cmd;
    } s;
    struct {
        u8 cl;
        u8 wl;
        u8 num;
        u8 cmd;
    } c;
    struct {
        u16 imm;
        u8 num;
        struct {
            u8 vl : 2;
            u8 vn : 2;
            u8 pad : 4;
        } b;
    } b;
} YiVifCode;

typedef struct {
    u32 w[4];
} YiVuQ;

typedef struct {
    YiVuQ vu[0x400];
    union {
        struct {
            u32 b0 : 7;
            u32 dbf : 1;
        } f;
        u64 q;
    } stat;
    u8 pad4008[0x48];
    u32 row[4];
    u32 col[4];
    u32 mask;
    u32 top;
    u32 tops;
    u32 base;
    u32 offset;
    u32 mode;
    u32 mark;
    u8 wl;
    u8 cl;
} YiVifCtx;

s32 func_00180C58(YiVifCtx *ctx, u32 *packet, YiVifCode *code)
{
    u32 *p = packet;
    u8 cmd = code->s.cmd;
    u32 vl = cmd & 3;
    u64 vn_tmp = cmd;
    u64 vn;
    u32 imm = code->s.imm;
    u32 addr;
    u32 word;
    int i;
    int j;
    int rem;

    vn_tmp >>= 2;
    __asm__("" : "+r"(imm) : "r"(vn_tmp));
    addr = imm & 0x3FF;
    __asm__("" : "+r"(addr), "+r"(vn_tmp));
    vn = vn_tmp & 3;
    if ((imm >> 15) == 1) {
        addr += ctx->tops;
    }

    switch (vl) {
    case 0:
        switch (vn) {
        case 0:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                word = *p++;
                dst[0] = word;
                dst[1] = word;
                dst[2] = word;
                dst[3] = word;
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    word = *p++;
                    ctx->vu[addr].w[j] = word;
                }
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        }
        break;
    case 1:
        rem = 0;
        switch (vn) {
        case 0:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                if (rem == 0) {
                    word = *p++;
                    rem = 16;
                } else {
                    word >>= 16;
                    rem -= 16;
                }
                dst[0] = word & 0xFFFF;
                dst[1] = word & 0xFFFF;
                dst[2] = word & 0xFFFF;
                dst[3] = word & 0xFFFF;
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    if (rem == 0) {
                        word = *p++;
                        rem = 16;
                    } else {
                        word >>= 16;
                        rem -= 16;
                    }
                    ctx->vu[addr].w[j] = word & 0xFFFF;
                }
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        }
        break;
    case 2:
        rem = 0;
        switch (vn) {
        case 0:
            for (i = 0; i < code->s.num; i++) {
                u32 *dst = ctx->vu[addr].w;
                if (rem == 0) {
                    word = *p++;
                    rem = 24;
                } else {
                    word >>= 8;
                    rem -= 8;
                }
                dst[0] = word & 0xFF;
                dst[1] = word & 0xFF;
                dst[2] = word & 0xFF;
                dst[3] = word & 0xFF;
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        case 1:
        case 2:
        case 3:
            for (i = 0; i < code->s.num; i++) {
                for (j = 0; j <= vn; j++) {
                    if (rem == 0) {
                        word = *p++;
                        rem = 24;
                    } else {
                        word >>= 8;
                        rem -= 8;
                    }
                    ctx->vu[addr].w[j] = word & 0xFF;
                }
                addr++;
                if (addr >= 0x400) {
                    BREAK();
                }
            }
            break;
        }
        break;
    case 3:
        rem = 0;
        for (i = 0; i < code->s.num; i++) {
            u32 *dst = ctx->vu[addr].w;
            if (rem == 0) {
                word = *p++;
                rem = 16;
            } else {
                word >>= 16;
                rem -= 16;
            }
            dst[0] = (word & 0x1F) << 3;
            dst[1] = (word >> 2) & 0xF8;
            dst[2] = (word >> 7) & 0xF8;
            dst[3] = (word >> 8) & 0x80;
            addr++;
            if (addr >= 0x400) {
                BREAK();
            }
        }
        break;
    }

    return p - packet;
}

s32 yiExecVIFpacket(YiVifCtx *ctx, u32 *packet, u32 len)
{
    u32 *p = packet;
    YiVifCode code;
    u32 cmd;
    int i;

    while ((u32)(p - packet) < len) {
        code.w = *p++;
        cmd = code.s.cmd;
        cmd &= 0x7F;
        if ((cmd & 0x60) == 0x60) {
            cmd = 0x60;
        }
        switch (cmd) {
        case 0x00:
        case 0x06:
        case 0x10:
        case 0x11:
        case 0x13:
            break;
        case 0x01:
            ctx->wl = code.s.imm >> 8;
            ctx->cl = code.c.cl;
            break;
        case 0x02:
            ctx->offset = code.s.imm & 0x3FF;
            ctx->stat.f.dbf = 0;
            ctx->tops = ctx->base;
            break;
        case 0x03:
            {
                u32 v = code.s.imm & 0x3FF;
                ctx->base = v;
                ctx->stat.f.dbf = 0;
                ctx->tops = v;
            }
            break;
        case 0x04:
            ctx->tops = code.s.imm & 0x3FF;
            break;
        case 0x05:
            ctx->mode = code.s.imm & 3;
            break;
        case 0x07:
            ctx->mark = code.s.imm;
            break;
        case 0x14:
        case 0x15:
        case 0x17:
            ctx->top = ctx->tops;
            if (ctx->stat.f.dbf != 0) {
                ctx->tops = ctx->base;
                ctx->stat.f.dbf = 0;
            } else {
                ctx->tops = ctx->base + ctx->offset;
                ctx->stat.f.dbf = 1;
            }
            goto end;
        case 0x20:
            ctx->mask = *p++;
            break;
        case 0x30:
            for (i = 0; i < 4; i++) {
                ctx->row[i] = *p++;
            }
            break;
        case 0x31:
            for (i = 0; i < 4; i++) {
                ctx->col[i] = *p++;
            }
            break;
        case 0x4A:
            for (i = 0; i < code.s.num; i++) {
                p += 2;
            }
            break;
        case 0x50:
        case 0x51:
            p += code.s.imm * 4;
            break;
        case 0x60:
            p += func_00180C58(ctx, p, &code);
            break;
        default:
            BREAK();
            break;
        }
    }
end:
    return p - packet;
}

void func_001812C0(void)
{
}

typedef struct {
    u64 nloop : 15;
    u64 pad : 45;
    u64 nreg : 4;
} YiGifTag;

int func_001812C8(void *unused, int *arg1, u32 arg2) {
    int *p = arg1;
    int i;
    int j;
    YiGifTag *tag;

    while ((u32)(p - arg1) < arg2) {
        tag = (YiGifTag *)p;
        p++;
        for (i = 0; i < (int)tag->nloop; i++) {
            for (j = 0; j < (int)tag->nreg; j++) {
            }
        }
    }
}

extern s32 _m2c_func_00181378_D_0030EE00 __asm__("D_0030EE00");
/* DEBT(CAST) */
void func_00181378(void *arg0) {
    u8 sp[0x4090];
    s32 *var_17;
    s32 temp_2_2;
    s32 temp_3;
    s32 var_16;
    void *temp_2;
    void *var_18;

    func_00180B70(sp);
    yiExecVIFpacket(sp, &_m2c_func_00181378_D_0030EE00, 4);
    temp_2 = (*(void **)((u8 *)(arg0) + (0x68868)));
    if (temp_2 != 0) {
        var_18 = temp_2;
        do {
            var_17 = (*(s32 *)((u8 *)(var_18) + (0x44))) + 0x10;
            var_16 = (*(s32 *)((u8 *)(var_18) + (0x48))) * 4;
            if (var_16 != 0) {
                do {
                    temp_2_2 = yiExecVIFpacket(sp, var_17, var_16);
                    temp_3 = temp_2_2 * 4;
                    var_16 -= temp_2_2;
                    var_17 = (s32 *)((u8 *)var_17 + (temp_3));
                } while (var_16 != 0);
            }
            var_18 = (*(void **)((u8 *)(var_18) + (0x4C)));
        } while (var_18 != 0);
    }
    func_00180BE8(sp);
}

typedef struct {
    u8 b00;
    s8 b01;
    u16 h02;
    u32 w04;
    u32 w08;
    u32 w0C;
    u32 w10;
    u32 w14;
} YiOmdSub;

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C;
    u16 h10;
    u16 h12;
    u16 h14;
    u8 b16;
    u8 b17;
    u32 w18;
    u32 w1C;
} YiOmdHdr;

void func_00181428(YiOmdHdr *o) {
    u8 *p;
    YiOmdSub *s;

    p = (u8 *)o + 0x20;
    o->w00 = 0;
    o->w1C = 0;
    o->w04 = p - (u8 *)o;
    o->w08 = 0x100;
    o->w0C = 0x100;
    o->h14 = 0;
    o->h12 = 0;
    o->b16 = 0;
    o->b17 = 0;
    o->h10 = 0;

    s = (YiOmdSub *)p;
    p += 0x20;
    s->b01 = -1;
    s->h02 = 0;
    s->w08 = 0;
    s->w0C = 0;
    s->w10 = 0;
    s->w14 = 0;
    o->h10++;

    s = (YiOmdSub *)p;
    p += 0x40;
    s->b01 = 0x22;
    s->h02 = 0;
    s->w08 = 0;
    s->w0C = 0;
    s->w10 = 0;
    s->w14 = 0;
    o->h10++;
    s->h02++;

    s = (YiOmdSub *)p;
    p += 0x20;
    s->w08 = 0;
    o->h10++;
    s->b01 = -1;
    s->h02 = 0;
    s->w0C = 0;
    s->w10 = 0;
    s->w14 = 0;
}

typedef struct { u8 b00; s8 b01; u16 h02; u32 w04; u32 w08; u32 w0C; u32 w10; u32 w14; u64 q18; } YiOmdSub2;
typedef struct { u8 rgba[3][4]; u16 idx[3]; u16 pad12; u16 uv[3][2]; } YiOmdTexTri;
typedef struct { u8 rgba[3][4]; u16 idx[3]; u16 pad12; } YiOmdColTri;
typedef struct { u8 pad0[0x7B8]; u32 cnt; u8 pad1[0xAC]; u8 *head; } YiConvOff;

u32 yiPacketConvToOMD(u8 *arg0, YiOmdHdr *dst, u32 idx)
{
    YiVifCtx *ctx; u32 *vptr; int has_tex; u8 *vbuf; u8 *node; register u32 total_qwc __asm__("$3");
    u8 *p; YiOmdSub2 *sub; u8 *vout; u32 i; int j; u32 rem;
    YiConvOff *ent;

    if (idx >= ((YiConvOff *)(arg0 + 0x68000))->cnt) return 0;
    ent = (YiConvOff *)((arg0 + idx * 0xC0) + 0x68000);
    if (ent->head == 0) return 0;
    __asm__("" :: "r"(ent), "r"(ent), "r"(ent), "r"(ent));

    ctx = (YiVifCtx *)func_0017DBA0(0x4090);
    func_00180B70((R2Big4000 *)ctx);

    total_qwc = 0;
    for (node = ent->head; node != 0; node = *(u8 **)(node + 0x4C))
        total_qwc += *(u32 *)(node + 0x48);

    __asm__("" : "+r"(dst), "+r"(idx));
    {
        register u32 c192 __asm__("$2") = 0xC0;
        register u32 off __asm__("$5");
        register u32 c68 __asm__("$4");
        register u32 c32 __asm__("$6");
        register u8 *ep __asm__("$2");
        total_qwc <<= 4;
        __asm__("" : "+r"(total_qwc), "+r"(c192));
        off = idx * c192;
        vout = (u8 *)dst + total_qwc;
        __asm__("" : "+r"(off), "+r"(vout));
        c68 = 0x68000;
        __asm__("" : "+r"(c68));
        c32 = 0x20;
        ep = (u8 *)(off + (u32)arg0);
        __asm__("" : "+r"(ep), "+r"(c32));
        {
            register u32 c1024 __asm__("$5") = 0x400;
            ep += c68;
            __asm__("" : "+r"(ep), "+r"(c1024));
            dst->w00 = c1024;
            __asm__("" : "+r"(dst), "+r"(vout) : "m"(dst->w00));
            p = (u8 *)dst + 0x20;
            vbuf = vout;
            __asm__("" : "+r"(c32) : "r"(p), "g"(vbuf));
            dst->w04 = c32;
            __asm__("" : "+r"(ep) : "m"(dst->w04));
            node = ((YiConvOff *)ep)->head;
            __asm__("" : "+r"(dst) : "r"(node));
            dst->w0C = 0; dst->w08 = 0;
            dst->h14 = 0; dst->h12 = 0; dst->h10 = 0; dst->w1C = 0;
        }
    }

    for (; node != 0; node = *(u8 **)(node + 0x4C)) {
        u32 n;
        vptr = (u32 *)(*(u8 **)(node + 0x44) + 0x10);
        rem = *(u32 *)(node + 0x48) * 4;
        sub = (YiOmdSub2 *)p;
        n = yiExecVIFpacket((YiVifCtx *)&ctx, (u32 *)&_m2c_func_00181378_D_0030EE00, 4);
        p += 0x20; vptr += n; dst->h10++; rem -= n;
        sub->b01 = 0x20; has_tex = 0; sub->b00 = 0; sub->h02 = 0;
        sub->w08 = 0; sub->w0C = 0; sub->w10 = 0; sub->w14 = 0;

        while (rem != 0) {
            YiVuQ *vu; u32 col_idx; u32 uv_idx; u32 pos_idx;
            n = yiExecVIFpacket((YiVifCtx *)&ctx, vptr, rem);
            rem -= n; vptr += n;
            vu = &ctx->vu[ctx->top];
            if (vu[2].w[0] != 0) {
                dst->h10++; sub = (YiOmdSub2 *)p;
                p += 0x20;
                sub->b01 = 0x22; sub->b00 = 0; sub->h02 = 0;
                sub->w08 = vu[3].w[0]; sub->w0C = vu[3].w[1];
                if (vu[4].w[2] == 0) { sub->w10 = vu[3].w[0]; sub->w14 = vu[3].w[1]; }
                else { sub->w10 = vu[4].w[0]; sub->w14 = vu[4].w[1]; }
                has_tex = 1;
                sub->q18 = vu[5].w[0] | ((u64)vu[5].w[1] << 32);
            }
            col_idx = 0xA; uv_idx = vu[0].w[0] * 3 + 0xA; pos_idx = vu[0].w[0] * 6 + 0xA;
            if (vu[0].w[0] >= 0x16) BREAK();
            if (has_tex != 0) {
                for (i = 0; i < vu[0].w[0]; i++) {
                    YiOmdTexTri *tri = (YiOmdTexTri *)p; p += 0x20;
                    dst->h10++; sub->h02++; tri->pad12 = 0;
                    tri->rgba[0][0] = vu[col_idx].w[0]; tri->rgba[0][1] = vu[col_idx].w[1]; tri->rgba[0][2] = vu[col_idx].w[2]; tri->rgba[0][3] = vu[col_idx].w[3]; col_idx++;
                    tri->rgba[1][0] = vu[col_idx].w[0]; tri->rgba[1][1] = vu[col_idx].w[1]; tri->rgba[1][2] = vu[col_idx].w[2]; tri->rgba[1][3] = vu[col_idx].w[3]; col_idx++;
                    tri->rgba[2][0] = vu[col_idx].w[0]; tri->rgba[2][1] = vu[col_idx].w[1]; tri->rgba[2][2] = vu[col_idx].w[2]; tri->rgba[2][3] = vu[col_idx].w[3]; col_idx++;
                    tri->uv[0][0] = vu[uv_idx].w[0]; tri->uv[0][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->uv[1][0] = vu[uv_idx].w[0]; tri->uv[1][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->uv[2][0] = vu[uv_idx].w[0]; tri->uv[2][1] = vu[uv_idx].w[1]; uv_idx++;
                    tri->idx[0] = dst->h12++; tri->idx[1] = dst->h12++; tri->idx[2] = dst->h12++;
                    for (j = 0; j < 3; j++) {
                        ((u32 *)vout)[0] = vu[pos_idx].w[0]; ((u32 *)vout)[1] = vu[pos_idx].w[1]; ((u32 *)vout)[2] = vu[pos_idx].w[2];
                        pos_idx++; vout += 0x10;
                    }
                }
            } else {
                for (i = 0; i < vu[0].w[0]; i++) {
                    YiOmdColTri *tri = (YiOmdColTri *)p; p += 0x14;
                    dst->h10++; sub->h02++; tri->pad12 = 0;
                    tri->rgba[0][0] = vu[col_idx].w[0]; tri->rgba[0][1] = vu[col_idx].w[1]; tri->rgba[0][2] = vu[col_idx].w[2]; tri->rgba[0][3] = vu[col_idx].w[3]; col_idx++;
                    tri->rgba[1][0] = vu[col_idx].w[0]; tri->rgba[1][1] = vu[col_idx].w[1]; tri->rgba[1][2] = vu[col_idx].w[2]; tri->rgba[1][3] = vu[col_idx].w[3]; col_idx++;
                    tri->rgba[2][0] = vu[col_idx].w[0]; tri->rgba[2][1] = vu[col_idx].w[1]; tri->rgba[2][2] = vu[col_idx].w[2]; tri->rgba[2][3] = vu[col_idx].w[3]; col_idx++;
                    tri->idx[0] = dst->h12++; tri->idx[1] = dst->h12++; tri->idx[2] = dst->h12++;
                    for (j = 0; j < 3; j++) {
                        ((u32 *)vout)[0] = vu[pos_idx].w[0]; ((u32 *)vout)[1] = vu[pos_idx].w[1]; ((u32 *)vout)[2] = vu[pos_idx].w[2];
                        pos_idx++; vout += 0x10;
                    }
                }
            }
        }
        __asm__("" :: "r"(sub), "r"(sub), "r"(sub), "r"(sub), "r"(sub), "r"(sub), "r"(sub), "r"(sub));
    }
    sub = (YiOmdSub2 *)p; p += 0x20;
    sub->b01 = -1; sub->h02 = 0; sub->w08 = 0; sub->w0C = 0; sub->w10 = 0; sub->w14 = 0;
    dst->h10++; dst->w08 = (((s32)(p - (u8 *)dst)) >> 2) << 2; vout = p;
    for (i = 0; (int)i < (s16)dst->h12; i++) {
        ((u32 *)vout)[0] = ((u32 *)vbuf)[0]; ((u32 *)vout)[1] = ((u32 *)vbuf)[1]; ((u32 *)vout)[2] = ((u32 *)vbuf)[2]; ((u32 *)vout)[3] = 0x3F800000;
        vbuf += 0x10; vout += 0x10;
    }
    rem = (u32)(vout - (u8 *)dst); func_0017DC70(ctx); return rem;
}

void func_00181B48(float *p, int n)
{
    if (n > 0) do {
        VU0_LQC2(5, 0x0, p);
        VU0_LQC2(6, 0x10, p);
        VU0_LQC2(7, 0x20, p);
        VU0_OP("vaddx.w $vf5, $vf0, $vf0x");
        VU0_OP("vaddx.w $vf6, $vf0, $vf0x");
        VU0_OP("vaddx.w $vf7, $vf0, $vf0x");
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf5x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf5y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf5z");
        VU0_OP("vmaddw.xyzw $vf5, $vf4, $vf5w");
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf6x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf6y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf6z");
        VU0_OP("vmaddw.xyzw $vf6, $vf4, $vf6w");
        VU0_OP("vmulax.xyzw ACC, $vf1, $vf7x");
        VU0_OP("vmadday.xyzw ACC, $vf2, $vf7y");
        VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf7z");
        VU0_OP("vmaddw.xyzw $vf7, $vf4, $vf7w");
        VU0_SQC2(5, 0x0, p);
        VU0_SQC2(6, 0x10, p);
        VU0_SQC2(7, 0x20, p);
        p += 12;
        n--;
        VU0_OP("nop");
        VU0_OP("nop");
        VU0_OP("nop");
    } while (n != 0);
}

void func_00181BC8(float *m, float *v, int cnt)
{
    int n;

    VU0_LQC2(26, 0x0, m);
    VU0_LQC2(27, 0x10, m);
    VU0_LQC2(28, 0x20, m);
    VU0_LQC2(29, 0x30, m);
    n = cnt * 3;
    if (n > 0) do {
        VU0_LQC2(30, 0x0, v);
        VU0_OP("vaddx.w $vf30, $vf0, $vf0x");
        VU0_OP("vmulax.xyzw ACC, $vf26, $vf30x");
        VU0_OP("vmadday.xyzw ACC, $vf27, $vf30y");
        VU0_OP("vmaddaz.xyzw ACC, $vf28, $vf30z");
        VU0_OP("vmaddw.xyzw $vf30, $vf29, $vf30w");
        VU0_SQC2(30, 0x0, v);
        v += 4;
        n--;
        VU0_OP("nop");
        VU0_OP("nop");
        VU0_OP("nop");
    } while (n != 0);
}

extern YiVifCtx yiSplit_ctx __asm__("D_0030EE10");
/* DEBT(FAKE): the original translation unit defined this object itself, so the assembler knew it was not small
 * data when func_00181C28 was assembled.  Here it is an undefined external, and for those the assembler emits `la`
 * as a relaxable frag; a backward branch to a label right in front of such a frag is then mistaken for an R5900
 * short loop and padded with four nops.  Announcing the symbol with its size (what gcc itself prints at the end of
 * the file) before the function avoids that; it emits no code or data. */
__asm__(".extern D_0030EE10, 0x4090");
extern u32 yiSplit_pkt __asm__("D_0030EE00");
void *yiSplit_alloc(int) __asm__("func_0017DC30");
void yiSplit_free(void *) __asm__("func_0017DC70");
void yiSplit_func_002DCE08(void *, void *, void *) __asm__("func_002DCE08");

static inline int yiSplit_in_tri(float *a, float *b, float *c, float *p)
{
    float bx = b[0] - a[0];
    float cz = c[2] - a[2];
    float bz = b[2] - a[2];
    float cx = c[0] - a[0];
    float det = bx * cz - bz * cx;
    float px = p[0] - a[0];
    float pz = p[2] - a[2];
    float u = cz * px - cx * pz;
    float v = -bz * px + bx * pz;

    if (u > 0.0f && v > 0.0f && u + v < det) {
        return 1;
    }
    if (u < 0.0f && v < 0.0f && det < u + v) {
        return 1;
    }
    return 0;
}

static inline void yiSplit_rect(float (*r)[4], float *min, float *max)
{
    r[0][0] = min[0]; r[0][2] = min[2];
    r[1][0] = max[0]; r[1][2] = min[2];
    r[2][0] = max[0]; r[2][2] = max[2];
    r[3][0] = min[0]; r[3][2] = max[2];
    r[4][0] = min[0]; r[4][2] = min[2];
}

typedef struct { float x, y, z, w; } YiSplitVec;

static inline int yiSplit_clip(float (*pts)[4], float *min, float *max, float *mtx, YiVuQ *v, int colour)
{
    int i;
    YiSplitVec *tri = (YiSplitVec *)&pts[5];

    yiSplit_rect(pts, min, max);
    if (mtx != 0) {
        for (i = 0; i < 3; i++) {
            v[i].w[3] = 0x3F800000;
            yiSplit_func_002DCE08(&tri[i], mtx, &v[i]);
        }
    } else {
        YiSplitVec *d = tri;

        if (colour) {
            /* DEBT(FAKE): in the untextured path the original keeps a block-local copy of the destination pointer
             * (lw v0; move a0,v0) that copy propagation removes here; the empty asm keeps the copy alive. */
            __asm__("" : "=r"(d) : "0"(tri));
        }
        for (i = 0; i < 3; i++) {
            d[i].x = v[i].w[0];
            d[i].y = v[i].w[1];
            d[i].z = v[i].w[2];
            d[i].w = v[i].w[3];
        }
    }
    for (i = 0; i < 3; i++) {
        if (yiSplit_in_tri(pts[0], pts[1], pts[2], pts[5 + i])) {
            return 1;
        }
        if (yiSplit_in_tri(pts[2], pts[3], pts[4], pts[5 + i])) {
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (yiSplit_in_tri(pts[5], pts[6], pts[7], pts[i])) {
            return 1;
        }
    }
    return 0;
}

int func_00181C28(void *a0, u8 *node, YiOmdHdr *dst1, YiOmdHdr *dst2, u32 *size1, u32 *size2, float *mtx, float *min, float *max, int flag)
{
    YiOmdHdr hdr;
    YiOmdSub2 sub;
    YiOmdColTri ct;
    YiOmdTexTri tt;
    u8 pad80[0x20]; /* unused 0x20 bytes of the original frame */
    float pts[8][4];
    YiOmdSub2 *subp2;
    YiOmdSub2 *subp1;
    u8 *vbase2;
    u8 *vout2;
    u8 *p2;
    int started2;
    u8 *vbase1;
    u8 *vout1;
    u8 *p1;
    int started1;
    u32 *vptr;
    int rem;
    u32 col_idx;
    u32 uv_idx;
    int has_tex;
    YiVuQ *vu;
    u32 pos_idx;
    u32 k;
    u32 i;
    int j;
    int n;
    int total;
    u32 t;
    u8 *q;
    YiVifCtx *ctx;

    if (mtx != 0) {
        VU0_LOAD_MATRIX_ROWS(mtx);
    }
    p1 = (u8 *)dst1;
    p2 = (u8 *)dst2;
    total = 0;
    for (t = (u32)node; t != 0; t = *(u32 *)(t + 0x54)) {
        total += *(u32 *)(t + 0x48);
    }
    vbase2 = yiSplit_alloc(total << 4);
    vout2 = vbase2;
    if (vbase2 == 0) {
        hdr.w00 = 0x400;
        hdr.w0C = 0;
        hdr.w08 = 0;
        hdr.w04 = 0;
        hdr.h14 = 0;
        hdr.h12 = 0;
        hdr.h10 = 0;
        hdr.w1C = 0;
        if (*size1 < 0x20) {
            BREAK();
        }
        memcpy(p1, &hdr, 0x20);
        if (*size2 < 0x20) {
            BREAK();
        }
        memcpy(p2, &hdr, 0x20);
        return 0;
    }
    vbase1 = yiSplit_alloc(total << 4);
    vout1 = vbase1;
    if (vbase1 == 0) {
        hdr.w00 = 0x400;
        hdr.w0C = 0;
        hdr.w08 = 0;
        hdr.w04 = 0;
        hdr.h14 = 0;
        hdr.h12 = 0;
        hdr.h10 = 0;
        hdr.w1C = 0;
        if (*size1 < 0x20) {
            BREAK();
        }
        memcpy(p1, &hdr, 0x20);
        if (*size2 < 0x20) {
            BREAK();
        }
        memcpy(p2, &hdr, 0x20);
        return 0;
    }
    func_00180B70((R2Big4000 *)&yiSplit_ctx);
    ctx = &yiSplit_ctx;
    hdr.w00 = 0x400;
    hdr.w04 = 0x20;
    hdr.w0C = 0;
    hdr.w08 = 0;
    hdr.h14 = 0;
    hdr.h12 = 0;
    hdr.h10 = 0;
    hdr.w1C = 0;
    if (*size1 < 0x20) {
        BREAK();
    }
    memcpy(dst1, &hdr, 0x20);
    p1 = (u8 *)dst1 + 0x20;
    if (*size2 < 0x20) {
        BREAK();
    }
    memcpy(dst2, &hdr, 0x20);
    p2 = (u8 *)dst2 + 0x20;
    if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
        BREAK();
    }
    if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
        BREAK();
    }
    for (; node != 0; node = *(u8 **)(node + 0x54)) {
        vptr = *(u32 **)(node + 0x44);
        rem = *(u32 *)(node + 0x48) * 4;
        n = yiExecVIFpacket(ctx, &yiSplit_pkt, 4);
        subp1 = (YiOmdSub2 *)p1;
        rem -= n;
        vptr += n;
        sub.b01 = 0x20;
        sub.b00 = 0;
        sub.h02 = 0;
        sub.w08 = 0;
        sub.w0C = 0;
        sub.w10 = 0;
        sub.w14 = 0;
        if (*size1 < (u32)((p1 - (u8 *)dst1) + 0x20)) {
            BREAK();
        }
        dst1->h10++;
        memcpy(p1, &sub, 0x20);
        p1 += 0x20;
        subp2 = (YiOmdSub2 *)p2;
        if (*size2 < (u32)((p2 - (u8 *)dst2) + 0x20)) {
            BREAK();
        }
        dst2->h10++;
        memcpy(p2, &sub, 0x20);
        p2 += 0x20;
        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
            BREAK();
        }
        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
            BREAK();
        }
        started1 = 0;
        started2 = 0;
        has_tex = 0;
        while (rem > 0) {
            if (flag == 0) {
                t = (u32)(((p1 - (u8 *)dst1) >> 2) * 4 + (s16)dst1->h12 * 16 + 0x6B0) >> 2;
                if (*size1 <= t) {
                    break;
                }
                t = (u32)(((p2 - (u8 *)dst2) >> 2) * 4 + (s16)dst2->h12 * 16 + 0x6B0) >> 2;
                if (*size2 <= t) {
                    break;
                }
            }
            n = yiExecVIFpacket(ctx, vptr, rem);
            rem -= n;
            vptr += n;
            vu = &ctx->vu[ctx->top];
            if (vu[2].w[0] != 0) {
                sub.b01 = 0x22;
                sub.b00 = 0;
                sub.h02 = 0;
                sub.w08 = vu[3].w[0];
                sub.w0C = vu[3].w[1];
                if (vu[4].w[2] == 0) {
                    sub.w10 = vu[3].w[0];
                    sub.w14 = vu[3].w[1];
                } else {
                    sub.w10 = vu[4].w[0];
                    sub.w14 = vu[4].w[1];
                }
                has_tex = 1;
                started1 = 0;
                started2 = 0;
                sub.q18 = vu[5].w[0] | ((u64)vu[5].w[1] << 32);
            }
            col_idx = 0xA;
            uv_idx = vu[0].w[0] * 3 + 0xA;
            pos_idx = vu[0].w[0] * 6 + 0xA;
            if (vu[0].w[0] >= 0x16 || vu[0].w[0] == 0) {
                BREAK();
            }
            if (has_tex != 0) {
                for (i = 0; i < vu[0].w[0]; i++) {
                    YiVuQ *pc;
                    YiVuQ *pv;

                    tt.pad12 = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x7F;
                    }
                    pc = (YiVuQ *)(col_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[col_idx], operand order of the addu */
                    tt.rgba[0][0] = pc[0].w[0]; tt.rgba[0][1] = pc[0].w[1]; tt.rgba[0][2] = pc[0].w[2]; tt.rgba[0][3] = pc[0].w[3];
                    tt.rgba[1][0] = pc[1].w[0]; tt.rgba[1][1] = pc[1].w[1]; tt.rgba[1][2] = pc[1].w[2]; tt.rgba[1][3] = pc[1].w[3];
                    tt.rgba[2][0] = pc[2].w[0]; tt.rgba[2][1] = pc[2].w[1]; tt.rgba[2][2] = pc[2].w[2]; tt.rgba[2][3] = pc[2].w[3];
                    col_idx += 3;
                    tt.uv[0][0] = vu[uv_idx].w[0]; tt.uv[0][1] = vu[uv_idx].w[1];
                    tt.uv[1][0] = vu[uv_idx + 1].w[0]; tt.uv[1][1] = vu[uv_idx + 1].w[1];
                    tt.uv[2][0] = vu[uv_idx + 2].w[0]; tt.uv[2][1] = vu[uv_idx + 2].w[1];
                    uv_idx += 3;
                    pv = (YiVuQ *)(pos_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[pos_idx] */
                    if (yiSplit_clip(pts, min, max, mtx, pv, 0)) {
                        tt.idx[0] = dst1->h12++;
                        tt.idx[1] = dst1->h12++;
                        tt.idx[2] = dst1->h12++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout1)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout1)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout1)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout1 += 0x10;
                        }
                        if (started1 == 0) {
                            subp1 = (YiOmdSub2 *)p1;
                            if (*size1 < (u32)((p1 - (u8 *)dst1) + 0x20)) {
                                BREAK();
                            }
                            started1 = 1;
                            dst1->h10++;
                            memcpy(p1, &sub, 0x20);
                            p1 += 0x20;
                        }
                        if (*size1 < (u32)((p1 - (u8 *)dst1) + 0x20)) {
                            BREAK();
                        }
                        dst1->h10++;
                        subp1->h02++;
                        memcpy(p1, &tt, 0x20);
                        p1 += 0x20;
                        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
                            BREAK();
                        }
                    } else {
                        /* DEBT(ORDER): the pointer behind the next record is kept in its own variable so that it is
                         * advanced right after p2 (addiu before the p2 - dst2 subtraction); plain `p2 += 0x20`
                         * twice gives the same values with the two instructions swapped. */
                        u8 *e2 = p2 + 0x20;

                        tt.idx[0] = dst2->h12++;
                        tt.idx[1] = dst2->h12++;
                        tt.idx[2] = dst2->h12++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout2)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout2)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout2)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout2 += 0x10;
                        }
                        if (started2 == 0) {
                            subp2 = (YiOmdSub2 *)p2;
                            if (*size2 < (u32)((p2 - (u8 *)dst2) + 0x20)) {
                                BREAK();
                            }
                            started2 = 1;
                            dst2->h10++;
                            memcpy(p2, &sub, 0x20);
                            p2 = e2;
                            e2 += 0x20;
                        }
                        if (*size2 < (u32)((p2 - (u8 *)dst2) + 0x20)) {
                            BREAK();
                        }
                        dst2->h10++;
                        subp2->h02++;
                        memcpy(p2, &tt, 0x20);
                        p2 = e2;
                        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
                            BREAK();
                        }
                    }
                }
            } else {
                for (i = 0; i < vu[0].w[0]; i++) {
                    YiVuQ *pc;
                    YiVuQ *pv;

                    ct.pad12 = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x80;
                    }
                    pc = (YiVuQ *)(col_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[col_idx], operand order of the addu */
                    ct.rgba[0][0] = pc[0].w[0]; ct.rgba[0][1] = pc[0].w[1]; ct.rgba[0][2] = pc[0].w[2]; ct.rgba[0][3] = pc[0].w[3];
                    ct.rgba[1][0] = pc[1].w[0]; ct.rgba[1][1] = pc[1].w[1]; ct.rgba[1][2] = pc[1].w[2]; ct.rgba[1][3] = pc[1].w[3];
                    ct.rgba[2][0] = pc[2].w[0]; ct.rgba[2][1] = pc[2].w[1]; ct.rgba[2][2] = pc[2].w[2]; ct.rgba[2][3] = pc[2].w[3];
                    col_idx += 3;
                    pv = (YiVuQ *)(pos_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[pos_idx] */
                    if (yiSplit_clip(pts, min, max, mtx, pv, 1)) {
                        ct.idx[0] = dst1->h12++;
                        ct.idx[1] = dst1->h12++;
                        ct.idx[2] = dst1->h12++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout1)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout1)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout1)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout1 += 0x10;
                        }
                        if (*size1 < (u32)((p1 - (u8 *)dst1) + 0x14)) {
                            BREAK();
                        }
                        dst1->h10++;
                        subp1->h02++;
                        memcpy(p1, &ct, 0x14);
                        p1 += 0x14;
                        if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
                            BREAK();
                        }
                    } else {
                        ct.idx[0] = dst2->h12++;
                        ct.idx[1] = dst2->h12++;
                        ct.idx[2] = dst2->h12++;
                        for (j = 0; j < 3; j++) {
                            ((u32 *)vout2)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout2)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout2)[2] = vu[pos_idx].w[2];
                            pos_idx++;
                            vout2 += 0x10;
                        }
                        if (*size2 < (u32)((p2 - (u8 *)dst2) + 0x14)) {
                            BREAK();
                        }
                        dst2->h10++;
                        subp2->h02++;
                        memcpy(p2, &ct, 0x14);
                        p2 += 0x14;
                        if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
                            BREAK();
                        }
                    }
                }
            }
        }
    }
    sub.b01 = -1;
    sub.h02 = 0;
    sub.w08 = 0;
    sub.w0C = 0;
    sub.w10 = 0;
    sub.w14 = 0;
    if (*size1 < (u32)((p1 - (u8 *)dst1) + 0x20)) {
        BREAK();
    }
    dst1->h10++;
    memcpy(p1, &sub, 0x20);
    p1 += 0x20;
    if (*size2 < (u32)((p2 - (u8 *)dst2) + 0x20)) {
        BREAK();
    }
    dst2->h10++;
    memcpy(p2, &sub, 0x20);
    p2 += 0x20;
    if (*size1 < (u32)((u32 *)p1 - (u32 *)dst1)) {
        BREAK();
    }
    if (*size1 < (u32)((u32 *)p2 - (u32 *)dst2)) {
        BREAK();
    }
    if (*size1 < (u32)(((u32 *)p1 - (u32 *)dst1) + (s16)dst1->h12 * 4)) {
        BREAK();
    }
    dst1->w08 = ((u32 *)p1 - (u32 *)dst1) << 2;
    q = p1;
    vout1 = vbase1;
    for (i = 0; (int)i < (s16)dst1->h12; i++) {
        ((u32 *)q)[0] = ((u32 *)vout1)[0];
        ((u32 *)q)[1] = ((u32 *)vout1)[1];
        ((u32 *)q)[2] = ((u32 *)vout1)[2];
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            yiSplit_func_002DCE08(q, mtx, q);
        }
        vout1 += 0x10;
        q += 0x10;
    }
    *size1 = ((u32 *)p1 - (u32 *)dst1) + (s16)dst1->h12 * 4;
    if (*size2 < (u32)(((u32 *)p2 - (u32 *)dst2) + (s16)dst2->h12 * 4)) {
        BREAK();
    }
    dst2->w08 = ((u32 *)p2 - (u32 *)dst2) << 2;
    q = p2;
    vout2 = vbase2;
    for (i = 0; (int)i < (s16)dst2->h12; i++) {
        ((u32 *)q)[0] = ((u32 *)vout2)[0];
        ((u32 *)q)[1] = ((u32 *)vout2)[1];
        ((u32 *)q)[2] = ((u32 *)vout2)[2];
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            yiSplit_func_002DCE08(q, mtx, q);
        }
        vout2 += 0x10;
        q += 0x10;
    }
    *size2 = ((u32 *)p2 - (u32 *)dst2) + (s16)dst2->h12 * 4;
    yiSplit_free(vbase2);
    yiSplit_free(vbase1);
    return 0;
}

void *yiSplit_getptr(void) __asm__("Sg_PacketGetPtr");

int func_001836E0(void *a0, u8 *node, YiOmdHdr *dst, u32 *size, float *mtx, float *min, float *max, int flag)
{
    YiOmdHdr hdr;
    YiOmdSub2 sub;
    YiOmdColTri ct;
    YiOmdTexTri tt;
    float pts[8][4];
    u8 *p;
    YiOmdSub2 *subp;
    u8 *vbase;
    int started;
    u32 *vptr;
    int rem;
    u32 uv_idx;
    int has_tex;
    int cnt;
    u8 *first;
    u8 *q;
    u8 *vout;
    YiVuQ *vu;
    u32 col_idx;
    u32 pos_idx;
    u32 k;
    int i;
    int j;
    int n;
    int est;
    u8 *t;
    YiVifCtx *ctx;

    p = (u8 *)dst;
    for (t = node; t != 0; t = *(u8 **)(t + 0x54)) {
    }
    first = p + 0x20;
    func_00180B70((R2Big4000 *)&yiSplit_ctx);
    ctx = &yiSplit_ctx;
    vout = yiSplit_getptr();
    vbase = vout;
    hdr.w00 = 0x400;
    hdr.w04 = 0x20;
    hdr.w0C = 0;
    hdr.w08 = 0;
    hdr.h14 = 0;
    hdr.h12 = 0;
    hdr.h10 = 0;
    hdr.w1C = 0;
    if (*size < 0x20) {
        BREAK();
    }
    memcpy(dst, &hdr, 0x20);
    p = first;
    if (*size < (u32)((u32 *)p - (u32 *)dst)) {
        BREAK();
    }
    /* DEBT(FAKE): dead initialisation.  With two assignments the compiler does not know which object `vu` points
     * into until this one has been removed as dead, so the early passes re-read vu[3] after the stores to `sub`
     * (as the original does) instead of reusing the values. */
    vu = 0;
    for (; node != 0; node = *(u8 **)(node + 0x54)) {
        vptr = *(u32 **)(node + 0x44);
        rem = *(u32 *)(node + 0x48) * 4;
        n = yiExecVIFpacket(ctx, &yiSplit_pkt, 4);
        subp = (YiOmdSub2 *)p;
        rem -= n;
        vptr += n;
        sub.b01 = 0x20;
        sub.b00 = 0;
        sub.h02 = 0;
        sub.w08 = 0;
        sub.w0C = 0;
        sub.w10 = 0;
        sub.w14 = 0;
        if (*size < (u32)((p - (u8 *)dst) + 0x20)) {
            BREAK();
        }
        dst->h10++;
        memcpy(p, &sub, 0x20);
        p += 0x20;
        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
            BREAK();
        }
        started = 0;
        has_tex = 0;
        while (rem > 0) {
            if (flag == 0) {
                /* Worst case for one more packet: a sub-header, 0x15 triangle records and their 3 * 0x15 vertices.
                 * DEBT(FAKE): the constants are added one by one (they fold back into single additions).  Written
                 * as one expression the second test is close enough to the loop top to be moved to the loop end
                 * together with the first one; the original keeps it at the top. */
                est = (p - (u8 *)dst) >> 2;
                est *= 4;
                est += (s16)dst->h12 * 16;
                est += 0x20;
                est += 0x15 * 0x20;
                est += 0x15 * 0x10;
                est += 0x15 * 0x10;
                est += 0x15 * 0x10;
                est = (u32)est >> 2;
                if (*size <= (u32)est) {
                    break;
                }
                est = (vout - vbase) >> 4;
                est += 0x15 * 0x10;
                est += 0x15 * 0x10;
                est += 0x15 * 0x10;
                if (est > 0xFFFF) {
                    break;
                }
            }
            n = yiExecVIFpacket(ctx, vptr, rem);
            rem -= n;
            vptr += n;
            vu = &ctx->vu[ctx->top];
            cnt = vu[0].w[0];
            if (vu[2].w[0] != 0) {
                /* DEBT(FAKE): empty asm statements in this block only stop delay-slot filling from taking the
                 * instruction next to them (the original fills these two slots from the branch targets). */
                __asm__("");
                sub.b01 = 0x22;
                sub.w08 = vu[3].w[0];
                sub.w0C = vu[3].w[1];
                sub.b00 = 0;
                sub.h02 = 0;
                if (vu[4].w[2] == 0) {
                    u32 x = vu[3].w[0];
                    u32 y = vu[3].w[1];

                    __asm__("");
                    sub.w10 = x;
                    sub.w14 = y;
                } else {
                    sub.w10 = vu[4].w[0];
                    sub.w14 = vu[4].w[1];
                }
                has_tex = 1;
                started = 0;
                /* DEBT(FAKE): volatile reads keep the loads apart from the 64-bit extension (lw + dsll32/dsrl32 as
                 * in the original; a plain read is folded into lwu). */
                sub.q18 = *(volatile u32 *)&vu[5].w[0] | ((u64)*(volatile u32 *)&vu[5].w[1] << 32);
            }
            col_idx = vu[0].w[1];
            uv_idx = col_idx + cnt * 3;
            pos_idx = uv_idx + cnt * 3;
            if (cnt >= 0x16 || cnt == 0) {
                BREAK();
            }
            if (has_tex != 0) {
                for (i = 0; i < cnt; i++) {
                    YiVuQ *pc;
                    YiVuQ *pv;

                    tt.pad12 = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x7F;
                    }
                    pc = (YiVuQ *)(col_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[col_idx], operand order of the addu */
                    tt.rgba[0][0] = pc[0].w[0]; tt.rgba[0][1] = pc[0].w[1]; tt.rgba[0][2] = pc[0].w[2]; tt.rgba[0][3] = pc[0].w[3];
                    tt.rgba[1][0] = pc[1].w[0]; tt.rgba[1][1] = pc[1].w[1]; tt.rgba[1][2] = pc[1].w[2]; tt.rgba[1][3] = pc[1].w[3];
                    tt.rgba[2][0] = pc[2].w[0]; tt.rgba[2][1] = pc[2].w[1]; tt.rgba[2][2] = pc[2].w[2]; tt.rgba[2][3] = pc[2].w[3];
                    col_idx += 3;
                    tt.uv[0][0] = vu[uv_idx + 0].w[0]; tt.uv[0][1] = vu[uv_idx + 0].w[1];
                    tt.uv[1][0] = vu[uv_idx + 1].w[0]; tt.uv[1][1] = vu[uv_idx + 1].w[1];
                    tt.uv[2][0] = vu[uv_idx + 2].w[0]; tt.uv[2][1] = vu[uv_idx + 2].w[1];
                    uv_idx += 3;
                    pv = (YiVuQ *)(pos_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[pos_idx] */
                    if (yiSplit_clip(pts, min, max, mtx, pv, 0)) {
                        u8 *e;

                        tt.idx[0] = dst->h12++;
                        tt.idx[1] = dst->h12++;
                        tt.idx[2] = dst->h12++;
                        for (j = 0, e = p + 0x20; j < 3; j++) {
                            if (((vout - vbase) >> 4) > 0xFFFF) {
                                BREAK();
                            }
                            ((u32 *)vout)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout)[2] = vu[pos_idx].w[2];
                            ((u32 *)vout)[3] = vu[pos_idx].w[3];
                            pos_idx++;
                            vout += 0x10;
                        }
                        /* DEBT(REG): emits nothing; marking t0-t7 as clobbered here makes the allocator keep `e` in
                         * s0 as the original does (it would otherwise pick t0). */
                        __asm__("" : : : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
                        if (started == 0) {
                            subp = (YiOmdSub2 *)p;
                            if (*size < (u32)((p - (u8 *)dst) + 0x20)) {
                                BREAK();
                            }
                            dst->h10++;
                            memcpy(p, &sub, 0x20);
                            p = e;
                            if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                                BREAK();
                            }
                            started = 1;
                            e = p + 0x20;
                        }
                        if (*size < (u32)((p - (u8 *)dst) + 0x20)) {
                            BREAK();
                        }
                        dst->h10++;
                        subp->h02++;
                        memcpy(p, &tt, 0x20);
                        p = e;
                        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                            BREAK();
                        }
                    } else {
                        pos_idx += 3;
                    }
                }
            } else {
                for (i = 0; i < cnt; i++) {
                    YiVuQ *pc;
                    YiVuQ *pv;

                    ct.pad12 = 0;
                    for (k = col_idx; k < col_idx + 3; k++) {
                        vu[k].w[3] = 0x80;
                    }
                    pc = (YiVuQ *)(col_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[col_idx], operand order of the addu */
                    ct.rgba[0][0] = pc[0].w[0]; ct.rgba[0][1] = pc[0].w[1]; ct.rgba[0][2] = pc[0].w[2]; ct.rgba[0][3] = pc[0].w[3];
                    ct.rgba[1][0] = pc[1].w[0]; ct.rgba[1][1] = pc[1].w[1]; ct.rgba[1][2] = pc[1].w[2]; ct.rgba[1][3] = pc[1].w[3];
                    ct.rgba[2][0] = pc[2].w[0]; ct.rgba[2][1] = pc[2].w[1]; ct.rgba[2][2] = pc[2].w[2]; ct.rgba[2][3] = pc[2].w[3];
                    col_idx += 3;
                    pv = (YiVuQ *)(pos_idx * 0x10 + (u32)vu); /* DEBT(ORDER): &vu[pos_idx] */
                    if (yiSplit_clip(pts, min, max, mtx, pv, 1)) {
                        u8 *e;

                        ct.idx[0] = dst->h12++;
                        ct.idx[1] = dst->h12++;
                        ct.idx[2] = dst->h12++;
                        for (j = 0, e = p + 0x14; j < 3; j++) {
                            if (((vout - vbase) >> 4) > 0xFFFF) {
                                BREAK();
                            }
                            ((u32 *)vout)[0] = vu[pos_idx].w[0];
                            ((u32 *)vout)[1] = vu[pos_idx].w[1];
                            ((u32 *)vout)[2] = vu[pos_idx].w[2];
                            ((u32 *)vout)[3] = vu[pos_idx].w[3];
                            pos_idx++;
                            vout += 0x10;
                        }
                        if (*size < (u32)((p - (u8 *)dst) + 0x14)) {
                            BREAK();
                        }
                        dst->h10++;
                        subp->h02++;
                        memcpy(p, &ct, 0x14);
                        p = e;
                        if (*size < (u32)((u32 *)p - (u32 *)dst)) {
                            BREAK();
                        }
                    } else {
                        pos_idx += 3;
                    }
                }
            }
        }
    }
    sub.b01 = -1;
    sub.h02 = 0;
    sub.w08 = 0;
    sub.w0C = 0;
    sub.w10 = 0;
    sub.w14 = 0;
    if (*size < (u32)((p - (u8 *)dst) + 0x20)) {
        BREAK();
    }
    dst->h10++;
    memcpy(p, &sub, 0x20);
    p += 0x20;
    if (*size < (u32)((u32 *)p - (u32 *)dst)) {
        BREAK();
    }
    if (*size < (u32)(((u32 *)p - (u32 *)dst) + (s16)dst->h12 * 4)) {
        BREAK();
    }
    dst->w08 = ((u32 *)p - (u32 *)dst) << 2;
    q = p;
    vout = vbase;
    for (i = 0; i < (s16)dst->h12; i++) {
        ((u32 *)q)[0] = ((u32 *)vout)[0];
        ((u32 *)q)[1] = ((u32 *)vout)[1];
        ((u32 *)q)[2] = ((u32 *)vout)[2];
        __asm__(""); /* DEBT(ORDER): keeps the constant store behind the three copies */
        ((u32 *)q)[3] = 0x3F800000;
        if (mtx != 0) {
            yiSplit_func_002DCE08(q, mtx, q);
        }
        vout += 0x10;
        q += 0x10;
    }
    *size = ((u32 *)p - (u32 *)dst) + (s16)dst->h12 * 4;
    return 0;
}

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C;
    u16 h10;
    u16 h12;
    u16 h14;
    u16 pad16;
    u32 pad18;
    void *w1C;
} YiEmptyOmd;

void func_002DD068(float *dst, float *src, float s);

int func_00184AA8(u8 *a0, YiEmptyOmd *a1, u32 a2, YiEmptyOmd *a3, u32 t0, void *t1, float *t2, float *t3, int sp140) {
    float min[4];
    float max[4];
    float pad30[4];
    float bmin[4];
    float bmax[4];
    float pt[4];
    u32 sz1;
    u32 sz2;
    u8 *head;
    u8 *tail;
    int cnt;
    u32 i;
    int j;

    if (t1 != 0) {
        for (i = 0; (int)i < 4; i++) {
            for (j = 0; j < 4; j++) {
            }
        }
    }

    func_002DD068(min, t2, 1.0f);
    func_002DD068(max, t3, 1.0f);

    for (i = 0; (int)i < 4; i++) {
        if (min[i] > max[i]) {
            float tmp = min[i];
            min[i] = max[i];
            max[i] = tmp;
        }
    }

    head = 0;
    cnt = 0;
    for (i = 0; i < *(u32 *)(a0 + 0x687B8); i++) {
        u8 *ent = (a0 + i * 0xC0) + 0x68000;
        u8 *node;
        if (*(u16 *)(ent + 0x842) == 1) {
            continue;
        }
        if (*(u16 *)(ent + 0x844) == 3) {
            continue;
        }
        for (node = *(u8 **)(ent + 0x868); node != 0; node = *(u8 **)(node + 0x4C)) {
            if (t1 != 0) {
                pt[0] = ((float *)node)[0];
                pt[1] = ((float *)node)[1];
                pt[2] = ((float *)node)[2];
                pt[3] = 1.0f;
                func_002DCE08(pt, t1, pt);
                bmin[0] = pt[0] - ((float *)node)[11];
                bmax[0] = pt[0] + ((float *)node)[11];
                bmin[2] = pt[2] - ((float *)node)[11];
                bmax[2] = pt[2] + ((float *)node)[11];
            } else {
                bmin[0] = ((float *)node)[0] - ((float *)node)[11];
                bmax[0] = ((float *)node)[0] + ((float *)node)[11];
                bmin[2] = ((float *)node)[2] - ((float *)node)[11];
                bmax[2] = ((float *)node)[2] + ((float *)node)[11];
            }
            if (bmin[0] <= max[0] && bmax[0] >= min[0] && bmin[2] <= max[2] && bmax[2] >= min[2]) {
                if (head == 0) {
                    head = node;
                } else {
                    *(u8 **)(tail + 0x54) = node;
                }
                *(u8 **)(node + 0x54) = 0;
                cnt++;
                tail = node;
            }
        }
    }

    if (head == 0) {
        if (a1 != 0) {
            a1->w00 = 0x400;
            a1->w0C = 0;
            a1->w08 = 0;
            a1->w04 = 0;
            a1->h14 = 0;
            a1->h12 = 0;
            a1->h10 = 0;
            a1->w1C = 0;
        }
        if (a3 != 0) {
            a3->w00 = 0x400;
            a3->w0C = 0;
            a3->w08 = 0;
            a3->w04 = 0;
            a3->h14 = 0;
            a3->h12 = 0;
            a3->h10 = 0;
            a3->w1C = 0;
        }
        return 0;
    }

    if (a3 == 0) {
        sz1 = a2 >> 2;
        func_001836E0(a0, head, (YiOmdHdr *)a1, &sz1, t1, min, max, sp140);
    } else {
        sz1 = a2 >> 2;
        sz2 = t0 >> 2;
        func_00181C28(a0, head, (YiOmdHdr *)a1, (YiOmdHdr *)a3, &sz1, &sz2, t1, min, max, sp140);
    }
    return cnt;
}
