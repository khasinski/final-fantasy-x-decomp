/* tu_323 0x2ae5f0-0x2af1d0: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v6.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/g4.h"

#include "opp_anim.h"

typedef struct {
    u16 op;
    u16 lo;
    u16 hi;
} OppCmdRgba;

typedef struct {
    u16 op;
    u8 dst;
    u8 src;
} OppCmdCopy;

typedef struct {
    u8 pad0[0xC0];
    float scale[4];
    u8 padD0[0x140];
    u8 b210;
    u8 pad211[9];
    u16 h21A;
    u8 pad21C[2];
    s8 b21E;
    u8 pad21F;
    OppSubRec *sub;
} OppAnimCtx;

OppCmd16 *opp_anmm_scale(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    u16 v = p->arg;

    *(u16 *)(w + D_00373720[(o->h21A & 0x7000) >> 12]) = v;
    return p + 1;
}

OppCmd16 *func_002AE620(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    register u32 idx __asm__("$9") = o->h21A & 0x7000; /* DEBT(REG): idx in $9 holds the animation channel selector used to index the destination offsets. */
    register s16 *tbl __asm__("$10") = D_00373720; /* DEBT(REG): tbl in $10 holds the animation channel-to-offset table base. */
    register s32 arg __asm__("$11") = p->arg; /* DEBT(REG): arg in $11 holds the animation command scalar passed to the random vector calculation. */
    register u32 c2 __asm__("$3"); /* DEBT(REG): c2 in $3 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c3 __asm__("$4"); /* DEBT(REG): c3 in $4 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c4 __asm__("$5"); /* DEBT(REG): c4 in $5 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register s64 r __asm__("$8"); /* DEBT(REG): r in $8 holds the random vector result transferred into the integer assignment. */
    register s32 rv __asm__("$8"); /* DEBT(REG): rv in $8 holds the random vector result transferred into the integer assignment. */
    u16 *dst;

    __asm__("" : "+r"(idx), "+r"(tbl), "+r"(arg)); /* DEBT(ORDER): Keep idx, tbl, arg live here before VU0_QMTC2_NI. */
    VU0_QMTC2_NI(30, arg);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2)); /* DEBT(ORDER): Keep c2 live here before the update of c3. */
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3)); /* DEBT(ORDER): Keep c3 live here before the update of c4. */
    c4 = 0x3FF19120;
    __asm__ volatile("" : "+r"(c4)); /* DEBT(ORDER): Keep c4 live here before VU0_OP. */
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    __asm__("" : "+r"(idx) : "r"(rv)); /* DEBT(ORDER): Keep idx, rv live here before the update of idx. */
    idx >>= 11;
    rv = (s16)rv;
    {
        register s32 off __asm__("$4"); /* DEBT(REG): off in $4 holds the animation channel selector used to index the destination offsets. */
        register OppCmd16 *p6 __asm__("$6") = p; /* DEBT(REG): p6 in $6 holds the animation output address selected by the command. */
        register OppCmd16 *ret __asm__("$2"); /* DEBT(REG): ret in $2 holds the command-stream address returned to the interpreter. */
        idx += (u32)tbl;
        off = *(s16 *)idx;
        __asm__("" : "+r"(p6) : "r"(off)); /* DEBT(ORDER): Keep p6, off live here before the update of ret. */
        ret = p6 + 1;
        __asm__("" : "+r"(off) : "r"(ret)); /* DEBT(ORDER): Keep off, ret live here before the update of dst. */
        dst = (u16 *)(w + off);
        rv += *dst;
        *dst = rv;
        return ret;
    }
}

OppCmdRgba *opp_anmm_rgba(AnimCtx *o, int b, OppCmdRgba *p, AnimWork *w)
{
    if (o->h21A & 0x1000) {
        w->h2C = p->lo;
        w->h2E = p->hi;
    } else {
        w->h1C = p->lo;
        w->h1E = p->hi;
    }
    return p + 1;
}

u16 *opp_anmm_fin(AnimCtx *o, int b, u16 *p, AnimWork *w)
{
    w->b4E = (s16)o->h21A >> 12;
    if (w->b4E == 2) {
        w->f40 = w->f10;
        w->f44 = w->f14;
        w->f48 = w->f18;
    }
    return p + 1;
}

u16 *func_002AE728(AnimCtx *o, int b, u16 *p, AnimWork *w)
{
    u8 *q = (u8 *)&w->h1C;
    u16 mask = 0x1000;
    int i;

    p++;
    for (i = 0; i < 4; i++) {
        if ((s16)o->h21A & mask) {
            q[i] = *(u8 *)p;
            p++;
        }
        mask <<= 1;
    }
    return p;
}

u8 *func_002AE770(s32 a, s32 b, u8 *p, u8 *q) {
    q[0x4F] = p[2]; /* DEBT(CAST): record types unknown, raw byte offset */
    return p + 4;
}

u8 *opp_anmm_jloop(AnimCtx *o, int b, OppCmd16 *p, AnimWork *w)
{
    if (--w->b4F != 0) {
        return (u8 *)p + p->arg;
    }
    return (u8 *)(p + 1);
}

OppCmd16 *func_002AE7B0(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    register u32 idx __asm__("$9") = o->h21A & 0x7000; /* DEBT(REG): idx in $9 holds the animation channel selector used to index the destination offsets. */
    register s16 *tbl __asm__("$10") = D_00373720; /* DEBT(REG): tbl in $10 holds the animation channel-to-offset table base. */
    register s32 arg __asm__("$11") = p->arg; /* DEBT(REG): arg in $11 holds the animation command scalar passed to the random vector calculation. */
    register u32 c2 __asm__("$3"); /* DEBT(REG): c2 in $3 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c3 __asm__("$4"); /* DEBT(REG): c3 in $4 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c4 __asm__("$5"); /* DEBT(REG): c4 in $5 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register s64 r __asm__("$8"); /* DEBT(REG): r in $8 holds the random vector result transferred into the integer assignment. */
    register s32 rv __asm__("$8"); /* DEBT(REG): rv in $8 holds the random vector result transferred into the integer assignment. */
    u16 *dst;

    __asm__("" : "+r"(idx), "+r"(tbl), "+r"(arg)); /* DEBT(ORDER): Keep idx, tbl, arg live here before VU0_QMTC2_NI. */
    VU0_QMTC2_NI(30, arg);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2)); /* DEBT(ORDER): Keep c2 live here before the update of c3. */
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3)); /* DEBT(ORDER): Keep c3 live here before the update of c4. */
    c4 = 0x3FF19120;
    __asm__ volatile("" : "+r"(c4)); /* DEBT(ORDER): Keep c4 live here before VU0_OP. */
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    __asm__("" : "+r"(idx) : "r"(rv)); /* DEBT(ORDER): Keep idx, rv live here before the update of idx. */
    idx >>= 11;
    rv = (s16)rv;
    {
        register s32 off __asm__("$4"); /* DEBT(REG): off in $4 holds the animation channel selector used to index the destination offsets. */
        register OppCmd16 *p6 __asm__("$6") = p; /* DEBT(REG): p6 in $6 holds the animation output address selected by the command. */
        register OppCmd16 *ret __asm__("$2"); /* DEBT(REG): ret in $2 holds the command-stream address returned to the interpreter. */
        idx += (u32)tbl;
        off = *(s16 *)idx;
        __asm__("" : "+r"(p6) : "r"(off)); /* DEBT(ORDER): Keep p6, off live here before the update of ret. */
        ret = p6 + 1;
        __asm__("" : "+r"(off) : "r"(ret)); /* DEBT(ORDER): Keep off, ret live here before the update of dst. */
        dst = (u16 *)(w + off);
        rv += *dst;
        *dst = rv;
        return ret;
    }
}

#include "vu0.h"

u8 *func_002AE840(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    register s32 n256 __asm__("$7") = 0x100; /* DEBT(REG): n256 in $7 holds the 256-valued bound for the randomized command. */
    register u32 c2 __asm__("$3"); /* DEBT(REG): c2 in $3 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c3 __asm__("$4"); /* DEBT(REG): c3 in $4 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register u32 c4 __asm__("$5"); /* DEBT(REG): c4 in $5 holds one of the float bit patterns transferred into the VU random-value calculation. */
    register s64 r __asm__("$6"); /* DEBT(REG): r in $6 holds the random vector result transferred into the integer assignment. */
    register s32 lim __asm__("$8"); /* DEBT(REG): lim in $8 holds the animation command scalar passed to the random vector calculation. */
    s32 rv;
    register int off __asm__("$2"); /* DEBT(REG): off in $2 holds the animation channel selector used to index the destination offsets. */

    VU0_QMTC2_NI(30, n256);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2)); /* DEBT(ORDER): Keep c2 live here before the update of c3. */
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3)); /* DEBT(ORDER): Keep c3 live here before the update of c4. */
    c4 = 0x3FF19120;
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    lim = *(s16 *)(p + 2);
    off = 6;
    if ((s16)rv < lim) {
        off = *(u16 *)(p + 4);
    }
    return p + off;
}

u8 *opp_anmm_rgba3(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    s16 off = *(s16 *)(p + 2);
    u8 target = p[4];
    s8 step = p[5];
    u8 *curp;
    int diff;

    ((s8 *)w)[off + 0x2C] = step;
    if (step == 0) {
        step = 1;
    }
    curp = (u8 *)w + (off + 0x1C);
    if (step < 0) {
        step = -step;
    }
    diff = target - *curp;
    if (diff < 0) {
        diff = -diff;
    }
    *((u8 *)o + 0x210) = diff / (u8)step;
    return p + 6;
}

OppCmdCopy *func_002AE930(AnimCtx *o, AnimRes *r, OppCmdCopy *p, AnimWork *w)
{
    *(float *)((u8 *)w + p->dst) = *(float *)(r->p20 + (w->h4C << 8) + p->src);
    return p + 1;
}

OppCmdCopy *func_002AE960(OppAnimCtx *o, s32 arg1, OppCmdCopy *p, u8 *w) {
    float *dst;
    float scale;
    u8 off = p->dst;

    MsGetChrScale(o->sub->chr_id, o->scale);
    scale = o->scale[1];
    if (scale < 0.0f) {
        scale = -scale;
    }
    dst = (float *)(w + off);
    *dst *= scale;
    return p + 1;
}

s16 *func_002AE9E0(void *o, void *r, s16 *p, u8 *w)
{
    register s16 *t0 __asm__("$8") = p; /* DEBT(REG): t0 in $8 holds the original command pointer retained for reading operands and returning the next command. */
    register u8 *a3 __asm__("$7") = w; /* DEBT(REG): a3 in $7 holds the animation work record updated by the command. */
    register int cnt __asm__("$6"); /* DEBT(REG): cnt in $6 holds the range used to choose the random index offset. */
    register int base __asm__("$9"); /* DEBT(REG): base in $9 holds the first allowed index from the command. */
    register u8 *p4 __asm__("$3"); /* DEBT(REG): p4 in $3 holds the resource whose entry count supplies the default range. */

    __asm__("" : "+r"(t0)); /* DEBT(ORDER): Keep t0 live here before the update of cnt. */
    cnt = t0[2];
    __asm__("" : "+r"(t0) : "r"(cnt)); /* DEBT(ORDER): Keep t0, cnt live here before the update of base. */
    base = t0[1];
    __asm__("" : "+r"(a3) : "r"(base)); /* DEBT(ORDER): Keep a3, base live here before the update of p4. */
    p4 = *(u8 **)(a3 + 4);
    if (cnt == -1) {
        register int n __asm__("$2") = *(u16 *)(p4 + 4); /* DEBT(REG): n in $2 holds the remaining entry count after subtracting the base index. */
        n -= base;
        cnt = (s16)n;
    }
    if (cnt != 0) {
        register u32 c1 __asm__("$3"); /* DEBT(REG): c1 in $3 holds the constants transferred to VU registers for generating the random offset. */
        register u32 c2 __asm__("$5"); /* DEBT(REG): c2 in $5 holds the constants transferred to VU registers for generating the random offset. */
        register s32 res __asm__("$10"); /* DEBT(REG): res in $10 holds the randomized integer index offset returned by the VU. */
        VU0_QMTC2_NI(30, cnt);
        c1 = 0x3F800000;
        __asm__ volatile("" : "+r"(c1)); /* DEBT(ORDER): Keep c1 live here before the update of c2. */
        c2 = 0x3FF19120;
        __asm__ volatile("" : "+r"(c2)); /* DEBT(ORDER): Keep c2 live here before VU0_OP. */
        VU0_OP("vrnext.xyzw $vf31, R");
        VU0_OP("vitof0.x $vf30, $vf30");
        VU0_QMTC2_NI(29, c1);
        VU0_QMTC2_NI(27, c2);
        VU0_OP("vsub.x $vf31, $vf31, $vf29");
        VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
        VU0_OP("vmul.x $vf30, $vf31, $vf30");
        VU0_OP("vftoi0.x $vf30, $vf30");
        VU0_QMFC2_NI(res, 30);
        VU0_OP("vrinit R, $vf25w");
        cnt = res;
        __asm__("" : "+r"(cnt)); /* DEBT(ORDER): Keep cnt live here before the update of cnt. */
        cnt = (s16)cnt;
    }
    {
        register int one __asm__("$2") = 1; /* DEBT(REG): one in $2 holds the active flag stored at work offset 0xA. */
        register int sum __asm__("$3"); /* DEBT(REG): sum in $3 holds the selected index stored at work offset 0xB. */
        __asm__("" : "+r"(one)); /* DEBT(ORDER): Keep one live here before the update of sum. */
        sum = base + cnt;
        a3[0xA] = one;
        __asm__("" : "+r"(sum) : "r"(one)); /* DEBT(ORDER): Keep sum, one live here before the store to a3[0xB]. */
        {
            register s16 *ret __asm__("$2") = t0 + 3; /* DEBT(REG): ret in $2 holds the command-stream pointer advanced past three halfwords. */
            __asm__("" : "+r"(a3) : "r"(ret)); /* DEBT(ORDER): Keep a3, ret live here before the store to a3[0xB]. */
            a3[0xB] = sum;
            return ret;
        }
    }
}

int _m2c_opp_anmm_fin_en_bone5_func_002B3D68(int n) __asm__("func_002B3D68");
float _m2c_opp_anmm_fin_en_bone5_func_002B3DF8(float range) __asm__("func_002B3DF8");
OppCmd16 *opp_anmm_fin_en_bone5(s32 arg0, AnimRes *r, OppCmd16 *p, AnimWork *w) {
    float parent_f;
    s16 *tbl;
    s16 count;
    s32 parent;
    s16 idx;
    OppSubRec *sub;

    tbl = (s16 *)((u8 *)p + p->arg);
    count = *tbl;
    sub = &((OppSubRec *)r->p20)[w->h4C];
    idx = _m2c_opp_anmm_fin_en_bone5_func_002B3D68(count);
    if (idx >= count) {
        idx = count - 1;
    }
    count = tbl[idx + 1];
    parent = (s16)Ch_ElemGetParent(owu_chr_hd[sub->chr_id], count);
    parent_f = (float)((parent <= -1) ? 0 : parent);
    w->f40 = (float)count;
    w->f44 = parent_f;
    func_002B2298();
    w->f48 = _m2c_opp_anmm_fin_en_bone5_func_002B3DF8(1.0f);
    w->b4E = 4;
    return p + 1;
}

OppCmd16 *opp_anmm_fin_en_bone3x(AnimCtx *o, int b, OppCmd16 *p, AnimWork *w)
{
    w->f40 = p->arg;
    w->b4E = 5;
    return p + 1;
}

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

s16 *opp_anmm_scale_cscale(OppAnimCtx *o, AnimRes *r, s16 *p, AnimWork *w)
{
    OppSubRec *sub = &((OppSubRec *)r->p20)[w->h4C];
    int mode = o->h21A & 0xE00;
    s16 *dst = (s16 *)((u8 *)w + D_00373720[(o->h21A & 0x7000) >> 12]);
    s16 v = *dst;
    float f = v;

    switch (mode) {
    case 0:
        f *= opus_cscale_get(sub->chr_id, o->b21E);
        break;
    case 0x400:
        f *= opus_cwidth_scale_get(sub->chr_id, o->b21E);
        break;
    case 0x800:
        MsGetChrScale(sub->chr_id, o->scale);
        f *= o->scale[1];
        if (f < 0.0f) {
            f = -f;
        }
        break;
    }
    v = f;
    if (v < p[1]) {
        v = p[1];
    }
    if (p[2] < v) {
        v = p[2];
    }
    *dst = v;
    return p + 3;
}

u8 *func_002AECB8(AnimCtx *o, R6Obj *r, u8 *p, AnimWork *w)
{
    int i = opus_get_weapon_index_by_chrid(((ScriptSub *)((u8 *)r->p20 + (w->h4C << 8)))->b18); /* DEBT(CAST): 0x100-byte sub records */
    int v;

    if (!(o->h21A & 0x1000)) {
        v = D_00703E20.b6C[i] + 1;
        if (v >= 0x7F) {
            v = 0x7F;
        }
    } else {
        v = D_00703E20.b6C[i] - 1;
        if (v <= 0) {
            v = 0;
        }
    }
    D_00703E20.b6C[i] = v;
    return p + 2;
}

float opus_cwidth_scale_get(int id, int v);

u8 *opp_anmm_gw_wscale(ScriptThread *o, AnimRes *r, u8 *p, AnimWork *w)
{
    u8 ofs = p[2];

    *(float *)((u8 *)w + ofs) *= opus_cwidth_scale_get(((ScriptSub *)(r->p20 + (w->h4C << 8)))->b18, o->b21E);
    return p + 4;
}

extern u8 _opp_gsenv2[] __asm__("D_006F2CE0");
void _opp_func_002B2A80(u8 *p, int n, int a, int b) __asm__("func_002B2A80");

/* DEBT(ORDER) */
#define OPP2_SEQ() __asm__ volatile("") /* DEBT(ORDER): Separate GS packet stores from adjacent field calculations. */
#define OPP2_KEEP(x) __asm__ volatile("" : "+r"(x)) /* DEBT(ORDER): Materialize the operand before subsequent packet fields are computed. */

void func_002AEDC0(AnimCtx *o, void *b)
{
    /* DEBT(REG): the packet is built with every temporary in the register the original code used */
    u8 *t;
    u8 *g = (u8 *)&_opp_gsenv2;
    u8 *p;
    u64 fl;
    u64 v0;
    register u64 v1 __asm__("$3"); /* DEBT(REG): Keep v1 in $3 for the store to *(u64 *)(p + 0x18). */
    register u64 a0 __asm__("$4"); /* DEBT(REG): Keep a0 in $4 for the store to *(u64 *)(p + 0x40). */
    register u64 a1 __asm__("$5"); /* DEBT(REG): Keep a1 in $5 for the store to *(u64 *)(p + 0x48). */
    u64 a2;
    register s32 a3 __asm__("$7"); /* DEBT(REG): a3 in $7 holds the scalar bits transferred into the packet's VU calculation. */
    register u64 t0 __asm__("$8"); /* DEBT(REG): Keep t0 in $8 for the store to *(u64 *)(p + 0x28). */
    register u64 t1 __asm__("$9"); /* DEBT(REG): Keep t1 in $9 for the store to *(u64 *)(p + 0x38). */
    u32 t2;
    s32 k13;
    u32 w0;
    register u32 k42 __asm__("$4"); /* DEBT(REG): k42 in $4 holds the packet field constant retained across GS stores. */
    u32 t3;
    float f0;
    float f1;
    register float f2 __asm__("$f2"); /* DEBT(REG): f2 in $f2 holds the floating-point intermediate used to derive the packet field. */

    v0 = *(u64 *)(g + 0x20) & 0x1FF;
    OPP2_KEEP(v0); /* DEBT(ORDER): Materialize v0 before computing p. */
    p = *(u8 **)((u8 *)b + 0x54);
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of extracting the GS mode field. */
    fl = v0 & 0xFFFF;
    t = (u8 *)o->p220;
    if (fl == 0) {
        fl = 0xD00;
    } else {
        fl = 0;
    }
    v0 = 0x5000000000000001ULL;
    v1 = 0xEEEEEEEEEEULL;
    *(u64 *)(p + 0x10) = v0;
    a0 = 5;
    a1 = 8;
    a2 = 0x3000D;
    t0 = 0x47;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x18. */
    *(u64 *)(p + 0x18) = v1;
    *(u64 *)(p + 0x40) = a0;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing k13. */
    k13 = 0xD;
    *(u64 *)(p + 0x48) = a1;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing a3. */
    a3 = *(s32 *)(t + 0x34);
    VU0_QMTC2_NI(31, a3);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(a3, 31);
    *(u64 *)(p + 0x20) = a2;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing a3. */
    a3 = a3 * k13;
    *(u64 *)(p + 0x28) = t0;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing t1. */
    t1 = 0x3B;
    f0 = 1.0f;
    v1 = 0x264120000ULL;
    OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing v0. */
    v0 = t[0xCB];
    v1 = fl | v1;
    *(u64 *)(p + 0x38) = t1;
    k42 = 0x42;
    OPP2_KEEP(k42); /* DEBT(ORDER): Materialize k42 before writing packet offset 0x30. */
    *(u64 *)(p + 0x30) = v0;
    t3 = 0x8000;
    f1 = 0.8125f;
    {
        register s32 w __asm__("$6"); /* DEBT(REG): w in $6 holds the scalar bits transferred into the packet's VU calculation. */
        s32 x;
        s32 y;
        s32 xr;
        s32 yb;
        u32 c;
        u_long128 q;
        u_long128 e;

        w = *(s32 *)(t + 0x30);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(w, 31);
        w0 = t[0xC2];
        a1 = 6;
        f2 = 16.0f;
        w <<= 4;
        *(u32 *)(p + 0x60) = w0;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing t2. */
        t2 = 0xF;
        t0 = 0x602B400000008001ULL;
        t1 = 0xE42412;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing w0. */
        w0 = t[0xC3];
        *(float *)(p + 0xB4) = f1;
        *(float *)(p + 0xB8) = f0;
        *(float *)(p + 0x88) = f0;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xB0. */
        *(float *)(p + 0xB0) = f0;
        *(u32 *)(p + 0x80) = 0;
        *(u32 *)(p + 0x84) = 0;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x64. */
        *(u32 *)(p + 0x64) = w0;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing f0. */
        f0 = *(float *)(t + 0x90);
        f1 = *(float *)(t + 0x94);
        f0 = f0 * f2;
        *(u64 *)(p + 0x50) = v1;
        f1 = f1 * f2;
        *(u32 *)(p + 0x68) = k42;
        *(u64 *)(p + 0x58) = a1;
        x = (s32)f0;
        *(u64 *)(p + 0x70) = t0;
        y = (s32)f1;
        *(u64 *)(p + 0x78) = t1;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xC8. */
        *(u32 *)(p + 0xC8) = t2;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing x. */
        x += t3;
        *(u32 *)(p + 0xA8) = t2;
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
        y += t3;
        xr = x + w;
        yb = y + a3;
        x -= w;
        y -= a3;
        *(s32 *)(p + 0xA0) = x;
        *(s32 *)(p + 0xA4) = y;
        *(s32 *)(p + 0xC0) = xr;
        *(s32 *)(p + 0xC4) = yb;
        *(u32 *)(p + 0xAC) = 0;
        *(u32 *)(p + 0xCC) = 0;
        c = *(u32 *)(t + 0xC8);
        MMI_OP2Z("pextlb", q, c);
        MMI_OP2Z("pextlh", q, q);
        *(u_long128 *)(p + 0x90) = q;
        e = *(u_long128 *)(g + 0x60);
        OPP2_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing pa. */
        {
            u8 *pa = p;
            int n;
            int z;
            OPP2_KEEP(pa); /* DEBT(ORDER): Materialize pa before computing n. */
            n = 0xE;
            OPP2_KEEP(n); /* DEBT(ORDER): Materialize n before computing z. */
            z = 0;
            OPP2_KEEP(z); /* DEBT(ORDER): Materialize z before writing packet offset 0xD0. */
            *(u_long128 *)(p + 0xD0) = e;
            _opp_func_002B2A80(pa, n, z, 0);
        }
    }
    p += 0xE0;
    *(u8 **)((u8 *)b + 0x54) = p;
}


extern void *_opp_D_003F395C __asm__("D_003F395C");
u8 *_opp_func_002B3888(int n) __asm__("func_002B3888");
int _opp_func_002DA610(int a, int b) __asm__("func_002DA610");
void _opp_func_002DBA28(void *a, int b) __asm__("func_002DBA28");
void _opp_func_002B39C0(int n) __asm__("func_002B39C0");

/* DEBT(ORDER): empty asm statement, a scheduling barrier that keeps the statement order of the original code */
#define OPP_SEQ() __asm__ volatile("") /* DEBT(ORDER): Separate GS packet stores from adjacent field calculations. */
/* DEBT(ORDER): same, and keeps the value x in its register (no constant propagation) */
#define OPP_KEEP(x) __asm__ volatile("" : "+r"(x)) /* DEBT(ORDER): Materialize the operand before subsequent packet fields are computed. */

void func_002AEFB8(W10Actor *a)
{
    /* DEBT(REG): the packet is built with every temporary in the register the original code used */
    u8 *t = (u8 *)a;
    u8 *r = _opp_func_002B3888(0xE0);
    register u8 *gh __asm__("$3"); /* DEBT(REG): gh in $3 holds the address used to look up GS environment state. */
    u8 *g;
    u8 *p;
    u64 fl;
    u64 v0;
    register u64 v1 __asm__("$3"); /* DEBT(REG): Keep v1 in $3 for the store to *(u64 *)(p + 0x18). */
    register u64 a0 __asm__("$4"); /* DEBT(REG): Keep a0 in $4 for the store to *(u64 *)(p + 0x40). */
    register u64 a1 __asm__("$5"); /* DEBT(REG): Keep a1 in $5 for the store to *(u64 *)(p + 0x48). */
    u64 a2;
    register s32 a3 __asm__("$7"); /* DEBT(REG): a3 in $7 holds the scalar bits transferred into the packet's VU calculation. */
    register u64 t0 __asm__("$8"); /* DEBT(REG): Keep t0 in $8 for the store to *(u64 *)(p + 0x28). */
    register u64 t1 __asm__("$9"); /* DEBT(REG): Keep t1 in $9 for the store to *(u64 *)(p + 0x38). */
    u32 t2;
    s32 k13;
    u32 w0;
    register u32 k42 __asm__("$4"); /* DEBT(REG): k42 in $4 holds the packet field constant retained across GS stores. */
    u32 t3;
    float f0;
    float f1;
    register float f2 __asm__("$f2"); /* DEBT(REG): f2 in $f2 holds the floating-point intermediate used to derive the packet field. */

    MIPS_LUI_HI(gh, D_006F2CE0);
    p = r;
    MIPS_ADDIU_LO(g, gh, D_006F2CE0);
    v0 = *(u64 *)(g + 0x20) & 0x1FF;
    OPP_KEEP(v0); /* DEBT(ORDER): Materialize v0 before extracting the GS mode field. */
    fl = v0 & 0xFFFF;
    if (fl != 0) {
        fl = 0;
    } else {
        fl = 0xD00;
    }
    v0 = 0x5000000000000001ULL;
    v1 = 0xEEEEEEEEEEULL;
    *(u64 *)(p + 0x10) = v0;
    a0 = 5;
    a1 = 8;
    a2 = 0x3000D;
    t0 = 0x47;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x18. */
    *(u64 *)(p + 0x18) = v1;
    *(u64 *)(p + 0x40) = a0;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing k13. */
    k13 = 0xD;
    *(u64 *)(p + 0x48) = a1;
    a3 = *(s32 *)(t + 0x34);
    VU0_QMTC2_NI(31, a3);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(a3, 31);
    *(u64 *)(p + 0x20) = a2;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing a3. */
    a3 = a3 * k13;
    *(u64 *)(p + 0x28) = t0;
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing t1. */
    t1 = 0x3B;
    f0 = 1.0f;
    v1 = 0x264120000ULL;
    v0 = t[0xCB];
    OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing v1. */
    v1 = fl | v1;
    *(u64 *)(p + 0x38) = t1;
    k42 = 0x42;
    OPP_KEEP(k42); /* DEBT(ORDER): Materialize k42 before writing packet offset 0x30. */
    *(u64 *)(p + 0x30) = v0;
    t3 = 0x8000;
    f1 = 0.8125f;
    a1 = 6;
    w0 = t[0xC2];
    {
        register s32 w __asm__("$6"); /* DEBT(REG): w in $6 holds the scalar bits transferred into the packet's VU calculation. */
        s32 x;
        s32 y;
        s32 xr;
        s32 yb;
        u32 c;
        u_long128 q;
        u_long128 e;

        w = *(s32 *)(t + 0x30);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(w, 31);
        f2 = 16.0f;
        w <<= 4;
        *(u32 *)(p + 0x60) = w0;
        t2 = 0xF;
        t0 = 0x602B400000008001ULL;
        t1 = 0xE42412;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing w0. */
        w0 = t[0xC3];
        *(float *)(p + 0xB4) = f1;
        *(float *)(p + 0xB8) = f0;
        *(float *)(p + 0x88) = f0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xB0. */
        *(float *)(p + 0xB0) = f0;
        *(u32 *)(p + 0x80) = 0;
        *(u32 *)(p + 0x84) = 0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0x64. */
        *(u32 *)(p + 0x64) = w0;
        f0 = *(float *)(t + 0x90);
        f1 = *(float *)(t + 0x94);
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing f0. */
        f0 = f0 * f2;
        *(u64 *)(p + 0x50) = v1;
        f1 = f1 * f2;
        *(u32 *)(p + 0x68) = k42;
        *(u64 *)(p + 0x58) = a1;
        x = (s32)f0;
        *(u64 *)(p + 0x70) = t0;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
        y = (s32)f1;
        *(u64 *)(p + 0x78) = t1;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of writing packet offset 0xC8. */
        *(u32 *)(p + 0xC8) = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing x. */
        x += t3;
        *(u32 *)(p + 0xA8) = t2;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing y. */
        y += t3;
        xr = x + w;
        yb = y + a3;
        x -= w;
        y -= a3;
        *(s32 *)(p + 0xA0) = x;
        *(s32 *)(p + 0xA4) = y;
        *(s32 *)(p + 0xC0) = xr;
        *(s32 *)(p + 0xC4) = yb;
        *(u32 *)(p + 0xAC) = 0;
        *(u32 *)(p + 0xCC) = 0;
        c = *(u32 *)(t + 0xC8);
        MMI_OP2Z("pextlb", q, c);
        MMI_OP2Z("pextlh", q, q);
        *(u_long128 *)(p + 0x90) = q;
        e = *(u_long128 *)(g + 0x60);
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing p. */
        *(u64 *)p = 0x7000000D;
        OPP_SEQ(); /* DEBT(ORDER): Keep the preceding packet operations ahead of computing z. */
        {
            int z = 0;
            OPP_KEEP(z); /* DEBT(ORDER): Materialize z before writing packet offset 0xD0. */
            *(u_long128 *)(p + 0xD0) = e;
            _opp_func_002DA610(z, 0);
        }
    }
    _opp_func_002DBA28(_opp_D_003F395C, (u32)p | 0x80000000);
    _opp_func_002DA610(0, 0);
    _opp_func_002B39C0(0xE0);
}
