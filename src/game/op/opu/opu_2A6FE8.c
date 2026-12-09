/* tu_322 0x2a6fe8-0x2ac750: low; ~op_mdc_size_get_main (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: script call wrappers (see w10.h). */
#define func_002A74A8 _hdr_func_002A74A8
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "ffx/r6.h"
#include "ffx/s6.h"
#include "ffx/r7.h"
#undef func_002A74A8

int Ch_ModelGetHide(Chr *chr, int i);
int Ch_ModelCalcSizeEffectPacket(Chr *chr, int i);
ResEntry *opus_mimic_check(Chr *key);
int opus_mdc_size_get_mimic(int mode, int flag);

int op_mdc_size_get_main(int a, int mode, int flag, int check_mimic)
{
    Chr *chr = (Chr *)a;
    int total;
    int nb;
    int i;
    int ret;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        total = 0;
        nb = Ch_GetNbModel(chr);
        if (nb == 0) {
            return 0;
        }
        for (i = 0; i < nb; i++) {
            u32 sz;
            u32 extra;

            if (Ch_ModelGetHide(chr, i) == 0 || flag == 0) {
                sz = (Ch_ModelCalcSizeEffectPacket(chr, i) + 0xF) & 0xFFFFFF0;
                extra = 0;
                if (mode == 2) {
                    extra = (sz / 0x1C * 3) << 2;
                    extra = (extra + 0xF) & 0xFFFFFF0;
                }
                total = total + sz + extra;
            }
        }
        ret = total + 0x10;
        return ret + nb * 16;
    } else {
        return opus_mdc_size_get_mimic(mode, flag);
    }
}

int func_002A7120(int a, int b, int c)
{
    return op_mdc_size_get_main(a, b, c, 1);
}

typedef struct MdcModelEntry {
    u8 *pkt;
    void *mat;
    u16 flags;
    u16 model_idx;
    u32 padC;
} MdcModelEntry;

typedef struct MdcHdr {
    Chr *chr;
    u16 count;
    u8 mode;
    u8 pad7[9];
    MdcModelEntry entries[1];
} MdcHdr;

void *Ch_ModelGetBaseMatrix(Chr *chr, int i, int j);
void func_002A7420(int id, int val);
void opus_mdc_make_mimic(MdcHdr *hdr, int mode, int work);
u8 *op_md_vn_index(u8 *pkt, u8 *end, int work);

void func_002A7140(s32 a, s32 b, s32 mode, s32 flag, s32 check_mimic, s32 work)
{
    MdcHdr *hdr = (MdcHdr *)a; /* DEBT(CAST): s32 ptr arg */
    Chr *chr = (Chr *)b; /* DEBT(CAST): s32 ptr arg */
    MdcModelEntry *e;
    u8 *dst;
    int nb;
    int count;
    int i;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        e = &hdr->entries[0];
        nb = Ch_GetNbModel(chr);
        i = 0;
        hdr->chr = chr;
        count = 0;
        dst = (u8 *)hdr + (nb * 16 + 0x10);
        hdr->mode = mode;
        for (; i < nb; i++) {
            u32 sz;
            u8 *next;

            if (Ch_ModelGetHide(chr, i) != 0) {
                if (flag != 0) {
                    continue;
                }
            } else {
                e->flags |= 1;
            }
            e->pkt = dst;
            e->mat = Ch_ModelGetBaseMatrix(chr, i, 0);
            e->model_idx = i;
            sz = Ch_ModelCalcSizeEffectPacket(chr, i);
            Ch_ModelCreateEffectPacket(chr, i, dst);
            next = dst + ((sz + 0xF) & 0xFFFFFF0);
            if (mode == 2) {
                next = op_md_vn_index(dst, next, work);
            }
            dst = next;
            e++;
            count++;
        }
        hdr->count = count;
        func_002A7420((int)chr, (int)hdr);
    } else {
        opus_mdc_make_mimic(hdr, mode, work);
    }
}

void func_002A72F8(s32 a, s32 b, s32 c, s32 d) {
    func_002A7140(a, b, c, 0, 1, d);
}

void func_002A7308(s32 a, s32 b, s32 c, s32 d) {
    func_002A7140(a, b, c, 1, 1, d);
}

s32 func_002A7318(char *a, s32 i) {
    a += i * 16;
    return *(s32 *)(a + 0x10); /* DEBT(CAST): 16-byte entry type unknown, word at +0x10 (i.e. member 0 of the next entry) */
}

void op_free(int addr, void *p);
void op_oef2_a_set(int res, int type, int idx, int val);

void opus_mdc_free(int res, Chr *chr, int addr)
{
    int idx;
    ResEntry *e;
    u8 slot;

    if (chr == 0) {
        return;
    }
    idx = opus_get_chr_status_index(chr, 0, 0);
    if (idx < 0) {
        return;
    }
    e = &owu_chr_status[idx];
    if (addr <= 0x1AFFFFF) {
        slot = e->pad14[0];
        e->pad14[0] = 0xFF;
    } else {
        slot = e->pad14[1];
        e->pad14[1] = 0xFF;
    }
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    if (slot != 0xFF) {
        void *p = op_oef2_a_get(res, 4, slot);

        if (p != 0) {
            op_free(addr, p);
            op_oef2_a_set(res, 4, slot, 0);
        }
    }
}

extern T6_Slot16 _opu_slot16[] __asm__("D_006F37E0");

void func_002A7420(int id, int val)
{
    T6_Slot16 *s;
    int i;

    if (val > 0x1EFFFFF) {
        return;
    }
    s = _opu_slot16;
    for (i = 0; i < 8; i++, s++) {
        if (s->id == id) {
            goto found;
        }
    }
    s = _opu_slot16;
    for (i = 0; i < 8; i++, s++) {
        if (s->id == 0) {
            goto found;
        }
    }
    func_00120108(D_005756A0);
    func_002EA328(1);
found:
    s->id = id;
    s->val = val;
}

s32 _m2c_func_002A74A8_Ch_ModelGetBaseMatrix(s32, u16, s32) __asm__("Ch_ModelGetBaseMatrix");
s32 _m2c_func_002A74A8_func_00110C00(s32, u16) __asm__("func_00110C00");
s32 _m2c_func_002A74A8_func_00110C18(s32, u16) __asm__("func_00110C18");
extern u8 _m2c_func_002A74A8_D_00703FFA __asm__("D_00703FFA");
/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_002A74A8(void) {
    register s32 _cond __asm__("$3");
    Slot16 *var_22;
    Slot16 *var_3;
    s32 temp_18;
    register s32 var_19 __asm__("$19");
    s32 var_20;
    s32 var_4;
    void *temp_16;
    register void * temp_21 __asm__("$21");
    void *var_17;

    if (_m2c_func_002A74A8_D_00703FFA != 0) {
        var_4 = 0;
        var_3 = D_006F37E0;
        do {
            temp_18 = (*(s32 *)((u8 *)(var_3) + (0)));
            var_19 = 0;
            if ((temp_18 != 0) && (temp_21 = (*(void **)((u8 *)(var_3) + (4))), var_17 = temp_21 + 0x10, ((*(u16 *)((u8 *)(temp_21) + (4))) != 0))) {
                var_22 = &var_3[1];
                var_20 = var_4 + 1;
                do {
                    temp_16 = (*(void **)((u8 *)(var_17) + (0)));
                    var_19 += 1;
                    (*(s32 *)((u8 *)(temp_16) + (8))) = (s32) (((s32)((u8 *)(_m2c_func_002A74A8_func_00110C18(temp_18, (*(u16 *)((u8 *)(var_17) + (0xA))))) - (u8 *)temp_16)));
                    (*(s32 *)((u8 *)(temp_16) + (0xC))) = (s32) (((s32)((u8 *)(_m2c_func_002A74A8_func_00110C00(temp_18, (*(u16 *)((u8 *)(var_17) + (0xA))))) - (u8 *)temp_16)));
                    (*(s32 *)((u8 *)(var_17) + (4))) = _m2c_func_002A74A8_Ch_ModelGetBaseMatrix(temp_18, (*(u16 *)((u8 *)(var_17) + (0xA))), 0);
                    var_17 += 0x10;
                } while ((_cond = (var_19 < (s32) (*(u16 *)((u8 *)(temp_21) + (4))))) != 0);
            } else {
                var_22 = &var_3[1];
                var_20 = var_4 + 1;
            }
            var_4 = var_20;
            var_3 = var_22;
        } while (var_4 < 8);
    }
}

void op_mdc_mem_transfer_cue_free_all(void)
{
    Slot16 *s = D_006F37E0;
    int i;

    for (i = 7; i >= 0; i--) {
        s->id = 0;
        s++;
    }
}

void op_mdc_mem_transfer_cue_free(int id)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (D_006F37E0[i].id == id) {
            D_006F37E0[i].id = 0;
            return;
        }
    }
}

extern char D_005756C0[];
extern char D_005756F0[];
extern char D_00575728[];
extern char D_00575760[];
int Ch_SetSequence(Chr *chr, int seq);
int Ch_GetSeqFrame(Chr *chr);

int func_002A7620(int id, int seq, int flag)
{
    int ret;
    Chr *chr = owu_chr_hd[id];

    if (MsBattleChrStart() != 0) {
        if (flag != 0) {
            return;
        }
        if (id < 0x20) {
            func_00120108(D_005756C0, id, seq);
            ret = ((int (*)(int, int))func_001CE050)(id, seq);
            goto out;
        } else if (chr != 0) {
            func_00120108(D_005756F0, chr, seq);
            Ch_ResetMotion(chr);
            Ch_SetSysMotion((int)chr, 1, seq);
            ret = Ch_GetSeqFrame(chr);
            goto out;
        }
    } else {
        if (flag == 0) {
            return;
        }
        if (chr != 0) {
            func_00120108(D_00575728, chr, seq);
            Ch_ResetMotion(chr);
            Ch_SetSequence(chr, seq);
            ret = Ch_GetSeqFrame(chr);
            goto out;
        }
    }
    func_00120108(D_00575760);
out:
    return ret;
}

/* NOTE: needs `-Btools/cc/ee-as-delay-r5900/` for this unit in config/cflags.txt (the period assembler moves the
 * `cvt.s.w` of the int->float conversions into the unfilled `jal` delay slots); the rest of the unit is unchanged by it.
 * DEBT(REG)/DEBT(ORDER): the record loop is written with gotos and pinned registers: in the original the -1 terminator
 * constant was rematerialised by reload at both loop tests. */
void opus_mdc_break_make_VitaSafe(u8 *mdc, u8 *out, s16 *prm, void *m, u_long128 *center, float f)
{
    u8 mtx[0x40];
    u8 *e;
    u8 *ent;
    int i;

    *(float *)(out + 0x20) = f;
    *(s32 *)(out + 4) = 0;
    *(s16 **)(out + 0xC) = prm;
    *(u_long128 *)(out + 0x10) = *center;
    *(u8 **)(out + 8) = mdc;
    VU0_LQC2(12, 0, center);
    e = out + 0x30;
    ent = mdc + 0x10;
    for (i = 0; i < *(u16 *)(mdc + 4); i++, ent += 0x10) {
        u8 *obj;
        s32 w8;
        /* DEBT(REG): record type byte, loaded ahead of the loop branches */
        u8 c;
        u8 *vtx;
        u8 *h;
        u8 *t;

        func_002B56D8(mtx, m, *(void **)(ent + 4));
        VU0_LQC2(16, 0x0, mtx);
        VU0_LQC2(17, 0x10, mtx);
        VU0_LQC2(18, 0x20, mtx);
        VU0_LQC2(19, 0x30, mtx);
        obj = *(u8 **)ent;
        w8 = *(s32 *)(obj + 8);
        h = obj + 0x20;
        {
            s32 b = *(s8 *)(h + 1);
            s32 term;
            vtx = (u8 *)w8 + (s32)obj;
            term = -1;
            c = *(u8 *)(h + 1);
            if (b == term) {
                goto next_ent;
            }
        }
    top: {
            int n;
            int tot;
            int j;
            s32 sc;

            sc = (s8)c;
            if (sc != 0x10) {
                func_002EA328(1);
            }
            n = *(s16 *)(h + 2);
            tot = *(s32 *)(out + 4) + n;
            t = h + 0x20;
            if (tot >= 0x1000) {
                t += n * 0x1C;
            } else {
                *(s32 *)(out + 4) = tot;
                for (j = 0; j < *(s16 *)(h + 2); e += 0xC0) {
                    u32 w0, w1, w2;
                    float a;

                    w0 = *(u32 *)(t + 8);
                    w1 = *(u32 *)(t + 0xC);
                    w2 = *(u32 *)(t + 0x10);
                    __asm__ volatile("" : : "r"(w0), "r"(w1), "r"(w2));
                    MMI_OP2Z("pextlh", w0, w0);
                    MMI_OP2Z("pextlh", w1, w1);
                    MMI_OP2Z("pextlh", w2, w2);
                    VU0_QMTC2_NI(28, w0);
                    VU0_QMTC2_NI(29, w1);
                    VU0_QMTC2_NI(30, w2);
                    VU0_OP("vitof12.xyzw $vf28, $vf28");
                    VU0_OP("vitof12.xyzw $vf29, $vf29");
                    VU0_OP("vitof12.xyzw $vf30, $vf30");
                    VU0_SQC2(28, 0x30, e);
                    VU0_SQC2(29, 0x40, e);
                    VU0_SQC2(30, 0x50, e);
                    {
                        /* DEBT(REG): float registers of the centroid computation */
                        float x0, y0, z0;
                        float x1, y1, z1;
                        float x2, y2, z2;
                        register float cx, cy, cz __asm__("$f2");
                        float *p;
                        register int i0 __asm__("$5");
                        int i1;
                        int i2;

                        i0 = *(s16 *)(t + 0);
                        i1 = *(s16 *)(t + 2);
                        i2 = *(s16 *)(t + 4);
                        p = (float *)(vtx + i0 * 16);
                        x0 = p[0];
                        y0 = p[1];
                        z0 = p[2];
                        p = (float *)(vtx + i1 * 16);
                        x1 = p[0];
                        y1 = p[1];
                        z1 = p[2];
                        cx = x0 + x1;
                        cy = y0 + y1;
                        cz = z0 + z1;
                        p = (float *)(vtx + i2 * 16);
                        x2 = p[0];
                        y2 = p[1];
                        z2 = p[2];
                        cx = (cx + x2) / 3.0f;
                        cy = (cy + y2) / 3.0f;
                        cz = (cz + z2) / 3.0f;
                        *(float *)(e + 0x60) = cx;
                        *(float *)(e + 0x64) = cy;
                        *(float *)(e + 0x68) = cz;
                        x0 -= cx;
                        *(float *)(e + 0x0) = x0;
                        y0 -= cy;
                        *(float *)(e + 0x4) = y0;
                        z0 -= cz;
                        *(float *)(e + 0x8) = z0;
                        x1 -= cx;
                        *(float *)(e + 0x10) = x1;
                        y1 -= cy;
                        *(float *)(e + 0x14) = y1;
                        z1 -= cz;
                        *(float *)(e + 0x18) = z1;
                        x2 -= cx;
                        *(float *)(e + 0x20) = x2;
                        y2 -= cy;
                        *(float *)(e + 0x24) = y2;
                        z2 -= cz;
                        *(float *)(e + 0x28) = z2;
                    }
                    VU0_LQC2(24, 0x60, e);
                    VU0_LQC2(25, 0x0, e);
                    VU0_LQC2(26, 0x10, e);
                    VU0_LQC2(27, 0x20, e);
                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf24x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf24y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf24z");
                    VU0_OP("vmaddw.xyzw $vf28, $vf19, $vf0w");
                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf25x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf25y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf25z");
                    VU0_OP("vmaddw.xyzw $vf29, $vf0, $vf25w");
                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf26x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf26y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf26z");
                    VU0_OP("vmaddw.xyzw $vf30, $vf0, $vf26w");
                    VU0_OP("vmulax.xyzw ACC, $vf16, $vf27x");
                    VU0_OP("vmadday.xyzw ACC, $vf17, $vf27y");
                    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf27z");
                    VU0_OP("vmaddw.xyzw $vf31, $vf0, $vf27w");
                    VU0_SQC2(28, 0x60, e);
                    VU0_SQC2(29, 0x0, e);
                    VU0_SQC2(30, 0x10, e);
                    VU0_SQC2(31, 0x20, e);
                    VU0_OP("vsub.xyz $vf30, $vf28, $vf12");
                    VU0_OP("vmul.xyz $vf31, $vf30, $vf30");
                    VU0_OP("vaddy.x $vf31, $vf31, $vf31y");
                    VU0_OP("vaddz.x $vf31, $vf31, $vf31z");
                    VU0_OP("vsqrt Q, $vf31x");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.w $vf31, $vf0, Q");
                    VU0_OP("vdiv Q, $vf0w, $vf31w");
                    VU0_OP("vwaitq");
                    VU0_OP("vmulq.xyz $vf31, $vf30, Q");
                    VU0_SQC2(31, 0x70, e);
                    MMI_SQ_ZERO(0xB4, e);
                    MMI_SQ_ZERO(0x90, e);
                    j++;
                    t += 0x1C;
                    a = prm[2];
                    *(float *)(e + 0x80) = (a + func_002B3DB0(prm[3])) * 0.00390625f;
                    a = prm[4];
                    *(float *)(e + 0x84) = (a + func_002B3DB0(prm[5])) * 0.00390625f;
                    a = prm[6];
                    *(float *)(e + 0xB8) = (a + func_002B3DB0(prm[7])) * 0.00390625f;
                    a = prm[8];
                    *(float *)(e + 0xBC) = (a + func_002B3DB0(prm[9])) * 0.00390625f;
                    *(float *)(e + 0xA0) = func_002B3DB0(prm[11]);
                    *(float *)(e + 0xA4) = func_002B3DB0(prm[12]);
                    *(float *)(e + 0xA8) = func_002B3DB0(prm[13]);
                    *(s32 *)(e + 0x48) = prm[14] + func_002B3D68(prm[15]) + 0x10;
                    *(s32 *)(e + 0x38) = *(s32 *)(h + 8);
                    *(s32 *)(e + 0x3C) = *(s32 *)(h + 0xC);
                    *(s32 *)(e + 0x58) = *(s32 *)(h + 4);
                }
            }
            h = t;
            {
                s32 term = -1;
                s32 b = *(s8 *)(h + 1);
                c = *(u8 *)(h + 1);
                if (b != term) {
                    goto top;
                }
            }
        }
    next_ent:;
    }
}


INCLUDE_ASM("build/ee_asm/game/op/opu/opu_2A6FE8", func_002A7BA8);

void func_002A8460(EntList *l, int n, int c, int d);
void op_2point_shadow(void *a0, void *a1, void *a2);
int MsDetachWeapon(int a, int b);

u16 *func_002A81D0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0: {
        u16 n = (int)*(float *)((u8 *)sub + 0x40);
        int sz;
        void *p;

        sub->bBB = pc[1];
        *(u16 *)((u8 *)sub + 0xD0) = n;
        sz = (n << 9) | 0x120;
        *(u16 *)((u8 *)sub + 0xD2) = pc[2];
        *(u16 *)((u8 *)sub + 0xD4) = pc[3];
        pc += 4;
        __asm__ volatile("" : "+r"(sz) : : "memory");
        p = op_malloc(*(void **)((u8 *)th + 0x3A8), sz);
        *(void **)((u8 *)sub + 0xBC) = p;
        func_002A8460(p, 8, 16, *(u16 *)((u8 *)sub + 0xD0));
        opus_draw_on((IdList *)((u8 *)th + 0x300), th->h214);
        break;
    }
    case 1: {
        if (th->h212 == 0) {
            Chr *c;
            if (sub->b18 < 0x14) {
                c = (Chr *)MsGetWeaponHandle(sub->b18, 0);
            } else {
                c = owu_chr_hd[sub->b18];
            }
            if (c != 0) {
                u8 *m40 = (u8 *)th + 0x40;
                u8 *mA0 = (u8 *)th + 0xA0;
                Ch_GetRootGlobalMatrix(c, th);
                opus_get_bone_matrix(m40, c, *(u16 *)((u8 *)sub + 0xD2));
                opus_get_bone_matrix(mA0, c, *(u16 *)((u8 *)sub + 0xD4));
                func_002B56D8(m40, th, m40);
                func_002B56D8(mA0, th, mA0);
                op_2point_shadow(*(void **)((u8 *)sub + 0xBC), (u8 *)th + 0x70, (u8 *)th + 0xD0);
            }
        }
        pc += 1;
        break;
    }
    case 2: {
        u8 *obj300;
        int r = op_et_weapon_afterimage(owu_chr_hd[sub->b18], 0, 0, 0, 0, 0, 0);
        *(int *)((u8 *)sub + 0xA8) = r;
        obj300 = (u8 *)th + 0x300;
        if (*(void **)(obj300 + 0x24) == *(void **)D_0054D5E8) {
            (*(u16 *)(obj300 + 0x38))++;
            if (*(u16 *)(obj300 + 0x36) < *(u16 *)(obj300 + 0x38)) {
                *(u16 *)(obj300 + 0x36) = *(u16 *)(obj300 + 0x38);
            }
        }
        pc += 9;
        break;
    }
    case 3:
        func_00297CE8(*(Chr **)((u8 *)sub + 0xA8));
        pc += 1;
        break;
    case 4:
        if (sub->b18 < 8) {
            MsDetachWeapon(sub->b18, 0);
        }
        pc += 1;
        break;
    case 5:
        if (sub->b18 < 8) {
            MsDetachWeapon(sub->b18, 1);
        }
        pc += 1;
        break;
    case 6: {
        int flag = 2;
        goto set_shadow;
    case 7:
        flag = 0;
    set_shadow:
        func_002967E8(th, pc);
        pc += 1;
        MsSetChrShadow(sub->b18, flag);
        break;
    }
    }
    return pc;
}

void func_002A8460(EntList *l, int n, int c, int d)
{
    l->h0 = 0;
    l->h2 = n;
    l->h4 = c;
    l->h6 = d;
    l->h8 = 0;
    l->p18 = (Ent20 *)(l + 1);
    l->p1C = l->p18 + n;
}

typedef struct {
    u_long128 a;
    u_long128 b;
} Op2PointEnt;

typedef struct {
    u16 n0;
    u16 n2;
    u16 n4;
    u16 n6;
    s16 n8;
    s16 nA;
    u8 padC[0xC];
    Op2PointEnt *p18;
    u8 *p1C;
    Op2PointEnt ent[1];
} Op2Point;

void _o2p_spline_xyz_table(void *tbl, void *pts, int n) __asm__("op_spline_xyz_table");
void _o2p_spline_xyz(void *out, float t, void *pts, void *tbl, int n) __asm__("op_spline_xyz");

/* DEBT(REG): keeps a pinned temporary in its register without acting as a scheduling barrier */
#define NV(x) __asm__("" : "+r"(x))
#define S0 ((s16)s->n0)
#define S2 ((s16)s->n2)
#define S4 ((s16)s->n4)
#define S6 ((s16)s->n6)

void op_2point_shadow(void *a0, void *a1, void *a2)
{
    Op2Point *s = (Op2Point *)a0;
    u8 *e = (u8 *)s + 0x20;
    s16 n2 = s->n2;
    s16 n0 = s->n0;

    e += (s16)(n0 % n2) << 5;
    MMI_ASM_LQ(2, 0, a1);
    MMI_ASM_SQ(2, 0, e);
    MMI_ASM_LQ(2, 0, a2);
    MMI_ASM_SQ(2, 0x10, e);
    s->n8 = 0;
    ((float *)e)[7] = 1.0f;
    ((float *)e)[3] = 1.0f;
    if (n0 != 0) {
        int size = n2 << 5;
        u_long128 *buf = (u_long128 *)func_002B3888(size);
        int n;
        float *tbl;
        int k;
        int idx;
        u_long128 *dst;
        register int i __asm__("$17");
        float t, dt;
        u8 *out;
        /* DEBT(REG): everything below is pinned to the original registers; volatile empty asm statements fix the
         * statement order where the scheduler would otherwise choose another one */
        u32 u2;
        register u32 u0 __asm__("$9");
        u32 w0;
        u16 u4, u6;
        int c0, c2, c6;

        c0 = S0;
        c2 = S2;
        c6 = S6;
        n = c0 + 1;
        {
            register int sh __asm__("$3") = c2 << 4;
            register int lt2 __asm__("$4") = c0 < c2;
            register int lt6 __asm__("$5");
            __asm__ volatile("" : "+r"(sh), "+r"(lt2));
            u2 = s->n2;
            lt6 = c0 < c6;
            u0 = s->n0;
            __asm__ volatile("" : "+r"(u0), "+r"(sh), "+r"(lt2), "+r"(lt6), "+r"(u2));
            tbl = (float *)((u8 *)buf + sh);
            if (!lt2) {
                n = c2;
            }
            if (!lt6) {
                int r;
                __asm__ volatile("" : "+r"(lt6));
                r = c0 % c6;
                k = r + 1;
            } else {
                k = 1;
            }
        }
        {
            /* DEBT(REG): the count lives in $t0 and is narrowed again at every use (the empty asm statement in the
             * loop keeps the compiler from hoisting the narrowing) */
            u32 cnt = u2;
            register int prod __asm__("$4");
            register int tt __asm__("$2");
            register int pos __asm__("$3");
            register int et __asm__("$5");
            prod = S4;
            tt = u0 - cnt;
            pos = -1;
            __asm__ volatile("" : "+r"(pos), "+r"(prod), "+r"(tt));
            prod = k * prod;
            __asm__ volatile("" : "+r"(prod));
            tt += 1;
            tt <<= 16;
            __asm__ volatile("" : "+r"(tt));
            dst = buf;
            __asm__ volatile("" : "+r"(dst));
            idx = tt >> 16;
            et = cnt << 16;
            pos = pos < idx;
            i = 0;
            __asm__ volatile("" : "+r"(pos), "+r"(i));
            s->nA = prod;
            if (!pos) {
                idx = 0;
            }
            /* DEBT(FAKE): for (i = 0; i < (s16)cnt; i++) with the entry test spelled out */
            if (et > 0) {
                do {
                    register int sc __asm__("$4");
                    __asm__ volatile("" : "+r"(cnt));
                    sc = (s16)cnt;
                    {
                        int t2 = (idx % sc) << 16;
                        idx = t2 >> 16;
                    }
                    {
                        u8 *src = (u8 *)&s->p18[idx];
                        register int nx __asm__("$3");
                        MMI_ASM_LQ_NM(2, 0, src);
                        MMI_ASM_SQ_NM(2, 0, dst);
                        nx = idx + 1;
                        idx = (s16)nx;
                    }
                    i++;
                    sc = i < sc;
                    dst++;
                    if (!sc) {
                        break;
                    }
                } while (1);
            }
        }
        _o2p_spline_xyz_table(tbl, buf, n);
        {
            int d6;
            int d0;
            u8 *base;
            register int rem2 __asm__("$6");
            register int rem __asm__("$4");
            int c4;
            register int pr __asm__("$2");

            d6 = S6;
            d0 = S0;
            rem = d0 % d6;
            t = tbl[n - 2];
            c4 = S4;
            dt = 1.0f - t;
            base = s->p1C;
            w0 = s->n0;
            rem <<= 16;
            rem2 = rem >> 16;
            pr = rem2 * c4;
            pr <<= 5;
            out = base + pr;
            if (dt == 0.0f) {
                dt = 1e-11f;
            }
            i = 1;
            dt /= (float)c4;
            t += dt;
            /* DEBT(FAKE): for (i = 1; i <= s->n4; i++) spelled as if/do-while so that the reload of n0 after the
             * loop stays on the loop path only */
            if (c4 > 0) {
                do {
                    _o2p_spline_xyz(out, t, buf, tbl, n);
                    i++;
                    t += dt;
                    ((float *)out)[3] = 1.0f;
                    out += 0x20;
                } while (i <= S4);
                w0 = s->n0;
            }
        }
        {
            register u32 cnt __asm__("$8") = s->n2;
            int pos;
            int tt;
            int et;
            pos = -1;
            dst = buf;
            i = 0;
            tt = w0 - cnt;
            et = cnt << 16;
            tt += 1;
            tt <<= 16;
            idx = tt >> 16;
            pos = pos < idx;
            if (!pos) {
                idx = 0;
            }
            if (et > 0) {
                do {
                    register int sc __asm__("$4");
                    __asm__ volatile("" : "+r"(cnt));
                    sc = (s16)cnt;
                    {
                        int t2 = (idx % sc) << 16;
                        idx = t2 >> 16;
                    }
                    {
                        u8 *src = (u8 *)&s->p18[idx];
                        register int nx __asm__("$3");
                        MMI_ASM_LQ_NM(2, 0x10, src);
                        MMI_ASM_SQ_NM(2, 0, dst);
                        nx = idx + 1;
                        idx = (s16)nx;
                    }
                    i++;
                    sc = i < sc;
                    dst++;
                    if (!sc) {
                        break;
                    }
                } while (1);
            }
        }
        _o2p_spline_xyz_table(tbl, buf, n);
        {
            int d6;
            int d0;
            u8 *base;
            register int rem2 __asm__("$6");
            register int rem __asm__("$4");
            int c4;
            register int pr __asm__("$2");
            u32 w6;
            u32 w4;
            int more; /* loop exit flag */

            d6 = S6;
            d0 = S0;
            rem = d0 % d6;
            /* DEBT(ORDER): the repeated NV() statements only lengthen the dependency chains of these loads so that the
             * scheduler issues them in the original order (lh n4 before the table load; n0/n6 before the compare) */
            c4 = S4;
            t = tbl[n - 2];
            dt = 1.0f - t;
            base = s->p1C;
            w0 = s->n0;
            w6 = s->n6;
            w4 = s->n4;
            rem <<= 16;
            rem2 = rem >> 16;
            pr = rem2 * c4;
            pr <<= 5;
            out = base + pr;
            out += 0x10;
            if (dt == 0.0f) {
                dt = 1e-11f;
            }
            i = 1;
            dt /= (float)c4;
            t += dt;
            /* DEBT(FAKE): see above */
            if (c4 > 0) {
                do {
                    _o2p_spline_xyz(out, t, buf, tbl, n);
                    i++;
                    t += dt;
                    ((float *)out)[3] = 1.0f;
                    out += 0x20;
                    /* DEBT(FAKE): n4 is read again (unsigned) right before the loop branch */
                    more = S4 < i;
                    w4 = s->n4;
                } while (!more);
                w0 = s->n0;
                w6 = s->n6;
            }
            {
                register int q __asm__("$2");
                int x6;
                register int x0 __asm__("$4");
                int kk;
                q = w0 << 16;
                x6 = w6 << 16;
                x0 = q >> 16;
                x6 >>= 16;
                {
                    int lt = x0 < x6;
                    NV(lt);
                    kk = x0;
                    if (!lt) {
                        kk = x6;
                        /* DEBT(ORDER): keeps the branch form of the minimum */
                        __asm__ volatile("" : "+r"(kk));
                    }
                }
                __asm__ volatile("");
                {
                    register int x4 __asm__("$2") = w4 << 16;
                    x4 >>= 16;
                    x4 = kk * x4;
                    s->n8 = x4;
                }
            }
        }
        func_002B39C0(size);
    }
    s->n0++;
    if (S0 >= 0x1000) {
        s->n0 = s->n2 + S0 % S2;
    }
}


void op_unit_m(void *m);
void func_002B58B0(void *dst, void *mat, void *src);
void func_002B2AD8(void *pkt, s32 qwc, s32 pri, s32 flag);
extern float D_004F3FD0[4][4];
extern float D_004F4010[4][4];
extern s32 D_006F2E60[];

typedef struct {
    u64 q0;
    u64 q8;
    u64 q10;
    u64 q18;
    s16 h20;
    s16 h22;
    u32 w24;
    u64 q28;
    u64 q30;
    u64 q38;
} Shadow2PHdr;

typedef struct {
    u32 rgba0[4];
    u32 xyz0[4];
    u32 rgba1[4];
    u32 xyz1[4];
} Shadow2PPair;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    u32 wC;
    u32 w10;
    u32 w14;
    void *p18;
    void *p1C;
} ShadowEntList;

u8 *func_002A88F8(ShadowEntList *l, s32 prog, u8 *pkt_arg, u32 col0, u32 col1, s16 alpha_mode)
{
    float mat[4][4];
    u8 *pkt = pkt_arg;
    s32 i;
    s32 r, g, a;
    s32 dr, dg, db, da;
    s32 b;
    s32 total;
    s32 off;
    s32 count;
    s32 idx;
    register s32 prev_ok __asm__("$20");
    u8 *cur;

    if (l->h8 == 0) {
        return pkt;
    }
    total = l->h4 * l->h6;
    r = (col1 & 0xFF) << 16;
    g = (col1 & 0xFF00) << 8;
    b = col1 & 0xFF0000;
    a = (col1 & 0xFF000000) >> 8;

    {
        s32 nr = r - (s32)((col0 & 0xFF) << 16);
        s32 ng = g - (s32)((col0 & 0xFF00) << 8);
        s32 nb = b - (s32)(col0 & 0xFF0000);
        s32 na = a - (s32)((col0 & 0xFF000000) >> 8);
        dr = nr / total;
        dg = ng / total;
        db = nb / total;
        da = na / total;
    }

    off = (total * prog) / 256;
    if (off <= -total || off >= total) {
        return pkt;
    }
    if (off < 0) {
        count = l->h8 + off;
        if (count < 2) {
            return pkt;
        }
        idx = l->hA - off;
    } else {
        count = l->h8 - off;
        if (count < 2) {
            return pkt;
        }
        idx = l->hA;
    }

    {
        Shadow2PHdr *hdr;
        u64 tag = (s64)((count * 2) | 0x8000) | 0x2026400000000000ULL;
        cur = pkt;
        hdr = (Shadow2PHdr *)cur;
        hdr->q10 = 0x1000000000000001ULL;
        hdr->q18 = 0xE;
        hdr->h20 = alpha_mode;
        *(s16 *)((u8 *)hdr + 0x34) = alpha_mode >> 8;
        hdr->q28 = 0x42;
        hdr->q30 = tag;
        hdr->q38 = 0x41;
    }
    op_unit_m(mat);
    cur += 0x40;
    func_002DCE38(mat, D_004F3FD0, mat);
    func_002DCE38(mat, D_004F4010, mat);

    prev_ok = 0;
    {
        register s32 h4 __asm__("$3") = l->h4;
        register s32 h6 __asm__("$2") = l->h6;
        register s32 total2 __asm__("$22") = h4 * h6;
        for (i = 0; i < count; i++, cur += 0x40, idx++) {
            Shadow2PPair *pair = (Shadow2PPair *)cur;
            u8 *vsrc = (u8 *)l->p1C + (idx % total2) * 0x20;
        u32 *xyz;

        pair->rgba0[0] = 0;
        pair->rgba0[1] = 0;
        pair->rgba0[2] = 0;
        pair->rgba0[3] = 0;

        pair->rgba1[0] = r >> 16;
        pair->rgba1[1] = g >> 16;
        pair->rgba1[2] = b >> 16;
        pair->rgba1[3] = a >> 16;

        r -= dr;
        g -= dg;
        b -= db;
        a -= da;

        xyz = pair->xyz0;
        func_002B58B0(xyz, mat, vsrc);
        {
            register u32 *p0 __asm__("$4") = xyz;
            __asm__("" : "+r"(p0));
            if ((s32)p0[3] >= 2) {
                u32 x = pair->xyz0[0];
                u32 y = p0[1];
                if ((u32)(x - 0x5000) <= 0x6000 && (u32)(y - 0x5000) <= 0x6000) {
                    if (prev_ok != 0) {
                        p0[3] = 0;
                    } else {
                        p0[3] = 0x8000;
                    }
                    prev_ok = 1;
                } else {
                    prev_ok = 0;
                    xyz[3] = 0x8000;
                }
            } else {
                prev_ok = 0;
                xyz[3] = 0x8000;
            }
        }

        xyz = pair->xyz1;
        func_002B58B0(xyz, mat, vsrc + 0x10);
        if ((s32)xyz[3] >= 2) {
            u32 x = xyz[0];
            u32 y = xyz[1];
            if ((u32)(x - 0x5000) <= 0x6000 && (u32)(y - 0x5000) <= 0x6000) {
                if (prev_ok != 0) {
                    xyz[3] = 0;
                } else {
                    xyz[3] = 0x8000;
                }
                prev_ok = 1;
            } else {
                prev_ok = 0;
                xyz[3] = 0x8000;
            }
        } else {
            prev_ok = 0;
            xyz[3] = 0x8000;
        }
    }
    }

    func_002B2AD8(pkt, (cur - pkt) / 16, 0x3FF, 0);
    D_006F2E60[0] += count;
    D_006F2E60[3] += count;
    return cur;
}

extern void op_oef2_se_on(void *, int, int);
extern void op_oef2_sound_cue_multi(int, int, int, int);
extern void op_oef2_sep_free_all(int);
extern int op_oef2_sound_cue_check(int);
extern void op_oef2_se_3d_on(void *, void *, int);
extern void op_oef2_se_3d_move(void *, void *, int);
extern void op_oef2_stream_cue(void *, int, int);
extern void op_oef2_se_fade_out(void *, int);
extern void _2A8D08_MsChrSEfoot(int, int) __asm__("MsChrSEfoot"); /* DEBT(TYPE): int arg 1 */
extern int SndGetNowPlayMusic(void);

s16 *func_002A8D08(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 b1e = sub->b1E;
    u16 pc1 = (u16)pc[1];
    int res = th->res[b1e];
    int mask = 8;
    int i;

    if (!(th->flags & 0x800)) {
        mask = 0x10000;
        if (b1e != 0) {
            i = b1e;
            do {
                mask <<= 1;
                i--;
            } while (i != 0);
        }
    }

    switch (th->flags & 0xF000) {
        case 0x0000:
            pc += 2;
            op_oef2_se_on(op_oef2_a_get(res, 6, pc1), 0x40, 0x100);
            break;
        case 0x1000:
            op_oef2_sound_cue_multi(res, 0, 0x3E8, mask);
            pc += 1;
            break;
        case 0x2000:
            op_oef2_sep_free_all(mask);
            pc += 1;
            break;
        case 0x3000:
            if (op_oef2_sound_cue_check(mask) == 0) {
                pc += 1;
            } else {
                th->f210 = 1;
            }
            break;
        case 0x4000:
            pc += 3;
            op_oef2_se_3d_on(op_oef2_a_get(res, 6, pc1), &sub->f90, 0x100);
            break;
        case 0x5000:
            pc += 3;
            op_oef2_se_3d_move(op_oef2_a_get(res, 6, pc1), &sub->f90, 0x100);
            break;
        case 0x6000:
            op_oef2_stream_cue(op_oef2_a_get(res, 6, pc1), pc[2], mask);
            pc += 3;
            break;
        case 0x7000:
            MsChrSEfoot(sub->b18, 1);
            pc += 1;
            break;
        case 0x8000:
            MsChrSEfoot(sub->b18, 0);
            pc += 1;
            break;
        case 0x9000:
            for (i = 0; i < 0x20; i++) {
                if (owu_chr_hd[i] != 0) {
                    _2A8D08_MsChrSEfoot(i, 1);
                }
            }
            pc += 1;
            break;
        case 0xA000:
            for (i = 0; i < 0x20; i++) {
                if (owu_chr_hd[i] != 0) {
                    _2A8D08_MsChrSEfoot(i, 0);
                }
            }
            pc += 1;
            break;
        case 0xB000:
            op_oef2_se_fade_out(op_oef2_a_get(res, 6, pc1), pc[2]);
            pc += 3;
            break;
        case 0xC000:
            {
                register int mus __asm__("$16") = SndGetNowPlayMusic(); /* DEBT(REG): pin mus to $s0 */
                if (mus >= 0) {
                    func_002D85F0(mus, pc[1], 0);
                }
                pc += 2;
            }
            break;
    }
    return pc;
}

extern void _opu_func_0014D3F0(int, int, int *) __asm__("func_0014D3F0");

s16 *opu_vibration(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    int *r;

    if (((s16)th->flags & 0xF000) == 0) {
        r = op_oef2_a_get(th->res[sub->b1E], 5, pc[1]);
        func_0014D468(7);
        _opu_func_0014D3F0(7, pc[2], r);
        pc += 3;
    }
    return pc;
}

u16 *opu_et_ovl(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 *dst = SCRIPT_JUMP_AT(pc, 2);
    s16 v = pc[1];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        break;
    case 0x1000:
        sub->a8.h = v;
        sub->pAC = dst;
        sub->bBB = 11;
        opus_draw_on((IdList *)th->obj300, th->h214); /* DEBT(CAST): obj300 is described as bytes */
        break;
    }
    return pc + 3;
}

u16 *opu_et_etc(ScriptThread *th, u16 *pc)
{
    u8 *obj300 = (u8 *)th + 0x300;
    ScriptSub *sub = th->sub;
    u8 chrid = sub->b18;
    Chr *chr = owu_chr_hd[chrid];
    register u16 mask __asm__("$18");

    switch ((s16)(pc[1] - 1)) {
    case 0:
        obj300[0x3A]++;
        if (obj300[0x3A] >= 0xFA) {
            obj300[0x3A] = 0xFA;
        }
        pc += 2;
        break;
    case 1:
        if (obj300[0x3A] != 0) {
            obj300[0x3A]--;
        }
        pc += 2;
        break;
    case 2:
        if (obj300[0x3A] >= 10) {
            pc = (u16 *)((u8 *)pc + (s16)pc[2]);
        } else {
            pc += 3;
        }
        break;
    case 3:
        MMI_SQ_ZERO(0, th);
        *(float *)((u8 *)th + 4) = *(float *)((u8 *)sub + 0x34);
        pc += 2;
        op_et_weapon_effect_on(sub->b18, (u8 *)sub + 0x90, th);
        break;
    case 4:
        func_002992B8(chr, pc[2]);
        pc += 3;
        break;
    case 5:
        func_002994B8(chr);
        pc += 2;
        break;
    case 6:
        func_002994D8(chr);
        pc += 2;
        break;
    case 7:
        op_et_bindeff_off(chr);
        pc += 2;
        break;
    case 8:
        op_et_bindeff(chr);
        pc += 2;
        break;
    case 9:
        func_002985C0(chr);
        pc += 2;
        break;
    case 10:
        func_002985E0(chr);
        pc += 2;
        break;
    case 11:
        sub->bB3 = 0x7F;
        pc += 2;
        break;
    case 12: {
        register int i __asm__("$5") = opus_get_weapon_index_by_chrid(chrid);
        register HandlePool *hp __asm__("$3");
        register u8 *ap __asm__("$2");
        __asm__ volatile("" : "+r"(i));
        hp = &D_00703E20;
        __asm__("sll %0, %2, 2\n\taddu %0, %1, %0" : "=&r"(ap) : "r"(hp), "r"(i));
        chr = *(Chr **)(ap + 0x10);
        if (chr == 0) {
            pc += 3;
        } else {
            if (hp->b6C[i] >= 0x21) {
                pc = (u16 *)((u8 *)pc + (s16)pc[2]);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 13:
        mask = 0x100;
        goto check_status;
    case 14:
        mask = 0x200;
        goto check_status;
    case 15:
        mask = 0x2000;
        goto check_status;
    case 16:
        mask = 0x1000;
        goto check_status;
    case 17:
        mask = 0x800;
check_status:
        if (func_00110758(chr) != 0) {
            pc = (u16 *)((u8 *)pc + (s16)pc[2]);
        } else {
            register int idx __asm__("$5") = opus_get_chr_status_index(chr, 0, 0);
            if (idx < 0) {
                pc = (u16 *)((u8 *)pc + (s16)pc[2]);
            } else {
                register int off __asm__("$3") = idx << 5;
                register u16 gflags __asm__("$5") = D_00704010;
                register int hit __asm__("$2");
                mask |= 0x4020;
                hit = mask & (((ResEntry *)((u8 *)owu_chr_status + off))->flags | gflags);
                if (hit != 0) {
                    pc = (u16 *)((u8 *)pc + (s16)pc[2]);
                } else {
                    pc += 3;
                }
            }
        }
        break;
    case 18:
        if (D_00703FFE & 1) {
            pc = (u16 *)((u8 *)pc + (s16)pc[2]);
        } else {
            pc += 3;
        }
        break;
    case 19:
        if (D_00703FFE & 2) {
            pc = (u16 *)((u8 *)pc + (s16)pc[2]);
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

s16 *opu_bind2(ScriptThread *th, s16 *pc)
{
    Chr *c = owu_chr_hd[th->sub->b18];
    int n;
    s16 *t;

    if (((s16)th->flags & 0xF000) == 0) {
        n = Ch_IdGetEffectTable(c);
        if (n >= 10) {
            func_00120108(D_005757F0, n);
            func_002EA328(1);
        }
        t = (s16 *)((char *)pc + pc[1]) + n;
        pc = (s16 *)(*t + (int)t); /* DEBT(CAST): table entries are byte offsets from themselves */
    }
    return pc;
}

u16 *func_002A9470(ScriptThread *th, u16 *pc)
{
    ResEntry *e = &owu_chr_status[opus_get_chr_status_index(owu_chr_hd[th->sub->b18], 0, 0)];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        e->b17 |= 1;
        pc += 2;
        break;
    case 0x1000:
        e->b17 &= ~1;
        pc += 2;
        break;
    }
    return pc;
}

u16 *opu_mdmap(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        yiDObjToOMD(0x6800000, 0);
        pc += 1;
        break;
    case 0x1000:
        pc += 1;
        op_unit_m_scale(th->m80, sub->f3C * (1.0f / 1024));
        func_002B5348(th->m80, th->m80, sub->v30, &sub->f90);
        func_002B56D8(th->m80, opus_local_get(th, sub), th->m80);
        func_002B56D8(th->mC0, th->m2C0, th->m80);
        op_md_draw_map_test(0x6800000, (int)th->mC0, 0x1F00000); /* DEBT(TYPE): takes the matrix as an int */
        break;
    case 0x2000:
        break;
    }
    return pc;
}

void func_002A9960(void *p);
void func_002A9A70(ScriptThread *th, ScriptSub *sub, void *p);
void op_ota_encount1_draw(void *p);
int func_001AE5D8(void);
int func_002AA6C8(int res, int start, int n);
void opus_encount4_init(void *p, int res, void *p324, ScriptSub *sub, s16 *pc);
int opus_encount4_calc(void *p, ScriptThread *th, void *obj300, ScriptSub *sub, void *no, s16 *pc);
void func_002AAF30(void *p, s16 *pc);
void func_002AB178(void *p, s16 *pc);
void func_002B2E10(void (*fn)(void *), void *arg, int a, int b);
void func_002B2E50(void (*fn)(void *, s16 *), void *arg, s16 *pc, int b);
void func_002AB3F8(u8 *a0, float *a1);
void func_002AB678(ScriptThread *th, ScriptSub *sub, int addr, void *pos, int w328);

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    int wC;
    s16 *p10;
} EncWork;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    void *p8;
} EncWork0;

s16 *opu_encount(ScriptThread *th, s16 *pc_arg)
{
    register ScriptSub *sub __asm__("$18") = th->sub;
    register s16 *pc __asm__("$19") = pc_arg;
    s16 mode = pc[1];
    int res = th->res[sub->b1E];
    u8 stack_pad[0x20];

    switch (mode) {
    case 0: {
        register EncWork0 *p0 __asm__("$2") = op_malloc(*(void **)((u8 *)th + 0x3A8), 0xD830);
        EncWork0 *p = p0;
        register int c12 __asm__("$3") = 12;
        register int a0 __asm__("$4");
        register int a1 __asm__("$5");
        __asm__ volatile("" : "+r"(p0), "+r"(c12));
        *(void **)((u8 *)sub + 0xBC) = p0;
        __asm__ volatile("" : "+r"(res), "+r"(c12) : "r"(p0) : "memory");
        a0 = res;
        __asm__ volatile("" : "+r"(a0), "+r"(c12));
        p->h6 = c12;
        __asm__ volatile("" : "+r"(c12) : "r"(a0) : "memory");
        a1 = 4;
        __asm__ volatile("" : "+r"(a1), "+r"(c12));
        p->h2 = c12;
        __asm__ volatile("" : "+r"(c12));
        p->h4 = c12;
        p->p8 = op_oef2_a_get(a0, a1, pc[2]);
        pc += 3;
        func_002A9960(p);
        break;
    }
    case 1:
        func_002A9A70(th, sub, *(void **)((u8 *)sub + 0xBC));
        pc += 2;
        break;
    case 2: {
        EncWork *p = *(EncWork **)((u8 *)sub + 0xBC);
        void *m;
        if (p == 0) {
            register EncWork *p0 __asm__("$2") = op_malloc(*(void **)((u8 *)th + 0x3A8), 0xE0);
            *(void **)((u8 *)sub + 0xBC) = p0;
            p = p0;
        }
        p->p0 = *(void **)((u8 *)th + 0x324);
        p->p4 = sub;
        p->p8 = opus_no_get((u8 *)th + 0x300, sub, pc[2]);
        p->wC = res;
        p->p10 = pc;
        pc += 9;
        op_unit_m_scale((u8 *)p + 0x20, 0.0625f);
        __asm__("" : "+r"(p));
        m = opus_local_get(th, sub);
        op_m_copy((u8 *)p + 0x60, m);
        func_002DD610((u8 *)p + 0xA0, 512.0f, 0.8f, 0.87285f,
                      *(float *)((u8 *)sub + 0x40) + 2048.0f,
                      *(float *)((u8 *)sub + 0x44) + 2048.0f,
                      1.0f, 16777215.0f, 1.0f, 65536.0f);
        func_002B2E10(op_ota_encount1_draw, p, th->h214, 1);
        break;
    }
    case 4:
        if (func_001AE5D8() != 0) {
            pc += 2;
        } else {
            *((u8 *)th + 0x210) = 1;
        }
        break;
    case 8: {
        void *p = op_malloc(*(void **)((u8 *)th + 0x3A8), func_002AA6C8(res, pc[2], pc[3]));
        register s16 *old_pc __asm__("$8") = pc;
        void *p324;
        __asm__("" : "+r"(old_pc));
        p324 = *(void **)((u8 *)th + 0x324);
        *(void **)((u8 *)sub + 0xBC) = p;
        pc += 5;
        opus_encount4_init(p, res, p324, sub, old_pc);
        break;
    }
    case 9: {
        u8 *obj300 = (u8 *)th + 0x300;
        void *no = opus_no_get(obj300, sub, pc[2]);
        if (opus_encount4_calc(*(void **)((u8 *)sub + 0xBC), th, obj300, sub, no, pc) == 0) {
            *(u16 *)((u8 *)sub + 0xB0) |= 0x8000;
        }
        pc += 3;
        break;
    }
    case 10:
    case 11: {
        void *p = *(void **)((u8 *)sub + 0xBC);
        void *m = opus_local_get(th, sub);
        op_m_copy((u8 *)p + 0x60, m);
        if (mode == 10) {
            func_002B2E50(func_002AAF30, p, pc, 1);
        } else {
            func_002B2E50(func_002AB178, p, pc, 1);
        }
        pc += 5;
        break;
    }
    case 12:
        MMI_SQ_ZERO(0, th);
        ((s32 *)th)[0] = 0;
        ((s32 *)th)[1] = 0;
        func_002AB3F8((u8 *)0x1D00000, (float *)th);
        pc += 1;
        break;
    case 13: {
        float f;
        register ScriptThread *a0 __asm__("$4");
        register ScriptSub *a1 __asm__("$5");
        register int a2 __asm__("$6");
        register u8 *a3 __asm__("$7");
        MMI_SQ_ZERO(0, th);
        f = 2048.0f;
        __asm__ volatile("" : "+f"(f));
        a0 = th;
        __asm__ volatile("" : "+r"(a0));
        a1 = sub;
        a2 = 0x1D00000;
        __asm__ volatile("" : "+r"(a0), "+r"(a1), "+r"(a2), "+f"(f));
        ((float *)th)[1] = f;
        __asm__ volatile("" : "+r"(a1), "+f"(f) : : "memory");
        a3 = (u8 *)a1 + 0x90;
        __asm__ volatile("" : "+r"(a3), "+f"(f));
        ((float *)th)[0] = f;
        __asm__ volatile("" : "+r"(pc) : "r"(a2), "r"(a3) : "memory");
        pc += 1;
        __asm__ volatile("" : "+r"(pc) : : "memory");
        func_002AB678(a0, a1, a2, a3, *(int *)((u8 *)a0 + 0x328));
        break;
    }
    }
    (void)stack_pad;
    return pc;
}

void func_002A9960(void *p_arg)
{
    u8 *arg0 = (u8 *)p_arg;
    int i;
    int j;
    int k;
    float *p;
    register float f6 __asm__("$f6");
    float f7;
    float f4;
    float f3;
    register float f9 __asm__("$f9");
    register float f10 __asm__("$f10");
    float step;

    p = (float *)(arg0 + 0x30);
    *(float *)(arg0 + 0x28) = 0.0f;
    f6 = *(float *)(arg0 + 0x28);
    f9 = f6;
    *(float *)(arg0 + 0x20) = 16.0f;
    f7 = f9;
    f10 = f9;
    *(float *)(arg0 + 0x24) = 32.0f;
    step = 64.0f;
    f6 = 2112.0f;
    for (k = 0; k < *(u16 *)(arg0 + 6); k++) {
        f4 = 0.0f;
        for (j = 0; j < *(u16 *)(arg0 + 4); j++) {
            f3 = 0.0f;
            for (i = 0; i < *(u16 *)(arg0 + 2); i++) {
                p[0] = f3;
                p[1] = f4;
                p[2] = f7;
                p[3] = 1.0f;
                p[4] = f6;
                p[5] = f9;
                p[6] = f10;
                p[7] = 1.0f;
                f3 -= step;
                f6 += 64.0f;
                p += 8;
            }
            f4 -= step;
        }
        f7 -= step;
    }
}

typedef union {
    u32 w;
    u8 b[4];
} Enc4Rgba;

typedef struct {
    u32 w0;
    void *p4;
    u16 h8;
    u16 hA;
    u32 wC;
    union {
        u64 q;
        s32 w[2];
    } u10;
    u32 w18;
    u32 w1C;
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    void *p30;
    void *p34;
    union {
        u64 q;
        struct {
            u32 w38;
            u32 w3C;
        } s;
    } u38;
    u32 w40;
    u32 w44;
    u8 pad48[0x28];
} Enc4DrawCtx;

void *_enc_op1_md_draw_ret(void *, void *) __asm__("op1_md_draw");

typedef struct Sub2A9A70 {
    u8 pad00[0x3C];
    float f3C;
    u8 pad40[0x0C];
    float f4C;
    float rx;
    float ry;
    float rz;
    u8 pad5C[4];
    float dx;
    float dy;
    float dz;
    u8 pad6C[0x54];
    u16 hC0;
    u16 hC2;
    u32 wC4;
    u8 padC8[8];
    u32 wD0;
} Sub2A9A70;

void func_002A9A70(ScriptThread *th_arg, ScriptSub *sub_arg, void *p_arg)
{
    u8 *th = (u8 *)th_arg;
    Sub2A9A70 *sub = (Sub2A9A70 *)sub_arg;
    register u8 *w __asm__("$22") = (u8 *)p_arg;
    u8 *obj300 = th + 0x300;
    u8 *mC0;
    u8 *m40;
    Enc4DrawCtx *ctx = (Enc4DrawCtx *)(th + 0x100);
    float *p = (float *)(w + 0x30);
    float dx = sub->dx;
    float dy = sub->dy;
    float dz = sub->dz;
    register float rx __asm__("$f22") = sub->rx;
    register float ry __asm__("$f21") = sub->ry;
    float rz;
    s32 s1;
    s32 s7;
    s32 i;

    {
        register float k_sc __asm__("$f12") = 1.0f / 2097152.0f;
        register u16 h8 __asm__("$3");
        float sc;
        register u32 p4 __asm__("$3");
        ((Enc4Rgba *)&ctx->w18)->w = 0x80808080;
        mC0 = th + 0xC0;
        m40 = th + 0x40;
        h8 = sub->hC2;
        *(volatile u16 *)&ctx->h8 = h8;
        *(volatile u64 *)&ctx->u10.q = 0;
        sc = *(volatile float *)&sub->f3C * k_sc;
        ctx->w0 = *(volatile u16 *)&sub->hC0;
        rz = *(volatile float *)&sub->rz;
        {
            register u32 wC __asm__("$2") = sub->wD0;
            p4 = *(u32 *)(obj300 + 0x28);
            *(volatile u32 *)&ctx->w1C = 0;
            *(volatile u32 *)&ctx->wC = wC;
        }
        *(volatile u64 *)&ctx->u38.q = 0;
        *(volatile u32 *)&((u32 *)ctx)[17] = 0;
        {
            register u32 w40 __asm__("$2") = sub->wC4;
            __asm__("" : "+r"(w40));
            ctx->w40 = w40;
            ((u32 *)ctx)[8] = (u32)mC0;
            __asm__("" : "+r"(p4) : "r"(w40));
            ((u32 *)ctx)[1] = p4;
        }
        op_unit_m_scale(m40, sc);
    }
    *(volatile float *)(th + 0x54) *= sub->f4C * (1.0f / 256.0f);
    __asm__("" : "+r"(w) : "m"(*(volatile float *)(th + 0x54)));

    s1 = *(u16 *)(w + 2) << 6;
    s7 = (u32)s1 >> 1;
    for (i = 0; i < *(u16 *)(w + 2) * *(u16 *)(w + 4) * *(u16 *)(w + 6); i++, p += 8) {
        s32 t;
        if (*(s16 *)(th + 0x212) == 0) {
            p[0] += dx;
            p[1] += dy;
            p[2] += dz;
            p[4] += rx;
            p[5] += ry;
            p[6] += rz;
        }
        {
            register s32 x __asm__("$9") = (s32)p[0];
            register s32 r __asm__("$2") = x % s1;
            __asm__("" : "+r"(r));
            x = (r >= 0) ? r : r + s1;
            ((float *)th)[0] = (float)(x - s7);
            x = (s32)p[1];
            r = x % s1;
            __asm__("" : "+r"(r));
            x = (r >= 0) ? r : r + s1;
            ((float *)th)[1] = (float)(x - s7);
            x = (s32)p[2];
            r = x % s1;
            __asm__("" : "+r"(r));
            x = (r >= 0) ? r : r + s1;
            ((float *)th)[2] = (float)(x - s7);
            ((float *)th)[3] = 1.0f;
        }

        func_002B5348(th + 0x80, m40, p + 4, th);
        func_002B56D8(th + 0x80, opus_local_get(th_arg, sub_arg), th + 0x80);
        func_002B56D8(mC0, th + 0x2C0, th + 0x80);
        {
            typedef struct { u8 pad[0x28]; void *p28; u8 pad2[0x28]; void *p54; } Obj300;
            typedef struct { u8 pad[8]; void *p8; } Work8;
            void *p54;
            void *mdl;
            ((u32 *)ctx)[12] = (u32)(th + 0x80);
            p54 = *(void *volatile *)&((Obj300 *)obj300)->p54;
            mdl = *(void *volatile *)&((Work8 *)w)->p8;
            ctx->p34 = p54;
            ((Obj300 *)obj300)->p54 = _enc_op1_md_draw_ret(mdl, ctx);
        }
    }
}

void *func_002B3888(int);
void func_002B39C0(int);
void _enc_func_002D07A0(int, int, void *) __asm__("func_002D07A0");
void func_002A9F10(void *, void *, void *, void *, void *);
void _enc_func_002B0178(void *, void *, void *, void *, int) __asm__("func_002B0178");
void _enc_func_002B0400(void *, void *, void *, void *, void *) __asm__("func_002B0400");
void _enc_op_m_copy(void *, void *) __asm__("op_m_copy");
void _enc_func_002B56D8(void *, void *, void *) __asm__("func_002B56D8");
void _enc_func_002B2730(int) __asm__("func_002B2730");
void _enc_op1_md_draw(void *, void *) __asm__("op1_md_draw");

void op_ota_encount1_draw(void *arg0)
{
    EncWork *w = (EncWork *)arg0;
    u8 buf[0x20];
    void *mdl;
    register u8 *mem __asm__("$19") = (u8 *)func_002B3888(0x400);
    register s16 *p10 __asm__("$22") = w->p10;
    u8 *p100 = mem + 0x100;
    register u8 *p4 __asm__("$21") = (u8 *)w->p4;
    register u8 *p80 __asm__("$23") = mem + 0x80;
    register u8 *p0 __asm__("$20") = (u8 *)w->p0;
    u8 *pC0 = mem + 0xC0;
    register void *p8 __asm__("$16") = w->p8;

    _enc_func_002D07A0(w->wC, p10[3], buf);
    mdl = *(void **)(p0 + 0x28);
    {
        register void *_a1 __asm__("$5") = p8;
        register void *_a0 __asm__("$4") = p4;
        register void *_t0 __asm__("$8") = w;
        register void *_a2 __asm__("$6") = buf;
        void *m = mdl;
        __asm__("" : "+r"(_a1) : "r"(mdl), "r"(p8));
        __asm__("" : "+r"(_a0) : "r"(_a1));
        __asm__("" : "+r"(_t0) : "r"(_a0));
        __asm__("" : "+r"(_a2) : "r"(_t0));
        __asm__("" : "+r"(m) : "r"(_a2));
        func_002A9F10(_a0, _a1, _a2, m, _t0);
    }
    {
        register void *_a0 __asm__("$4") = p100;
        register void *_a1 __asm__("$5") = mem;
        register void *_a2 __asm__("$6") = p0;
        register void *_a3 __asm__("$7") = p4;
        __asm__("" : "+r"(_a1) : "r"(_a0));
        __asm__("" : "+r"(_a2) : "r"(_a1));
        __asm__("" : "+r"(_a3) : "r"(_a2));
        _enc_func_002B0178(_a0, _a1, _a2, _a3, -1);
    }
    {
        register u32 c44c __asm__("$3") = 0x44C;
        register u32 c1f8 __asm__("$2") = 0x01F80000;
        __asm__("" : : "r"(p0), "r"(p0), "r"(p0), "r"(p100), "r"(p100), "r"(pC0), "r"(pC0), "r"(pC0));
        *(volatile u32 *)(mem + 0x100) = c44c;
        *(volatile u32 *)(p100 + 0x1C) = 0;
        *(volatile u32 *)(p100 + 0x4) = c1f8;
        __asm__("" : "+r"(mem) : "r"(w), "r"(w), "r"(w), "r"(w), "r"(w), "m"(*(u32 *)(p100 + 4)));
        __asm__("" : "+r"(p4) : "r"(mem));
        _enc_func_002B0400(p100, mem, p0, p4, p10 + 4);
    }
    {
        register s16 c511 __asm__("$3") = 0x1FF;
        register s16 c1 __asm__("$6") = 1;
        float f4C;
        *(volatile u8 *)(p100 + 0x4C) = (s32)(*(float *)(p4 + 0x3C) * 0.5f);
        f4C = *(volatile float *)(p4 + 0x4C);
        *(volatile s16 *)(p100 + 0x52) = c511;
        f4C *= 0.5f;
        __asm__("" : "+r"(c1) : "f"(f4C));
        *(volatile s16 *)(p100 + 0x54) = c1;
        *(volatile s16 *)(p100 + 0x56) = 0x19F;
        *(volatile s16 *)(p100 + 0x50) = c1;
        __asm__("" : "+f"(f4C) : "m"(*(s16 *)(p100 + 0x50)));
        p100[0x4D] = (s32)f4C;
    }
    _enc_op_m_copy(p80, (u8 *)w + 0x20);
    _enc_func_002B56D8(pC0, (u8 *)w + 0x60, p80);
    _enc_func_002B56D8(pC0, (u8 *)w + 0xA0, pC0);
    _enc_func_002B2730(0);
    _enc_op1_md_draw(mdl, p100);
    func_002B39C0(0x400);
}

/* func_002A9F10 (tier-1 VU0: one vsqrt sequence).
 * DEBT(REG): `register ... __asm__("$N")` variables pin temporaries to the registers of the original.
 * DEBT(ORDER): every empty `__asm__ volatile("" ...)` / `__asm__("" ...)` statement is a code-free scheduling
 * barrier or allocation hint; none of them emits an instruction. */
float _a9f_op_deg_get(void *v, float x0, float z0, float x1, float z1) __asm__("op_deg_get");
void _a9f_func_002B56D8(void *dst, void *a, void *b) __asm__("func_002B56D8");
void _a9f_func_002B58B0(void *dst, void *mat, void *src) __asm__("func_002B58B0");
extern float _a9f_sin[] __asm__("eff_sin_t");

typedef struct {
    s32 w0;
    s32 w4;
    s32 offA;
    s32 offB;
    u16 h10;
    u16 h12;
    s16 h14;
} A9fHdr;

typedef struct {
    u64 c0 : 32;
    u64 c1 : 32;
    u64 c2 : 32;
    u64 c3 : 32;
} A9fCol;

void *_def_func_002A9F10(u8 *A, u8 *B, u64 *src, A9fHdr *out, u8 *th) __asm__("func_002A9F10");

void *_def_func_002A9F10(u8 *A, u8 *B, u64 *src, A9fHdr *out, u8 *th)
{
    float mtx[16];
    s32 scr[4];
    float vec[4];
    u8 *m20;
    u8 *m60;
    u8 *mA0;
    u8 *pkt;
    u8 *sub;
    int i;
    int j;
    float *r;
    register s32 offA __asm__("$13"); /* DEBT(REG) */
    float f8, f9;
    float acc;
    float *q;
    float c;
    s32 n;
    float x1;
    u64 q64;

    /* DEBT(REG): constants of the entry block pinned to the temporaries of the original */
    register s32 k1A9 __asm__("$11") = 0x1A9;
    s32 k20 = 0x20;
    register s32 k7 __asm__("$10") = 7;

    pkt = (u8 *)out + 0x30;
    sub = (u8 *)out + 0x20;
    out->h10 = 0x180;
    out->offA = 0x4840;
    out->offB = 0x62D0;
    out->h12 = k1A9;
    out->w0 = 0x10;
    out->h14 = k1A9;
    out->w4 = k20;
    m60 = th + 0x60;
    m20 = th + 0x20;
    mA0 = th + 0xA0;
    sub[1] = k7;
    *(u16 *)(sub + 2) = out->h10;
    /* DEBT(REG): q64 gets a second, code-free definition in the last loop (see there), which makes it a
     * function-wide pseudo: the header copy below is then allocated to $a1 instead of $a0. */
    q64 = *src;
    *(u64 *)(sub + 8) = q64;
    {
    float *pa;
    r = (float *)((u8 *)out + out->offB);
    {
        s32 tA = out->offA;
        pa = (float *)((u8 *)out + tA);
        offA = tA;
    }
    for (i = 0; i < 0x11; i++) {
        /* DEBT(REG)/DEBT(ORDER): table pointers in the temporaries of the original, computed in its order
         * (empty asm statements are scheduling barriers) */
        register s32 a8 __asm__("$3") = i << 8;
        u32 po;
        register u32 t __asm__("$2");
        register u32 a4 __asm__("$4");
        float *ps;
        register float *pc __asm__("$2");
        po = i << 10;
        t = a8 + 0x400;
        __asm__ volatile("" : "+r"(t));
        f9 = 0.0f;
        __asm__ volatile("" : "+f"(f9));
        a4 = t & 0xFFF;
        f8 = *(float *)(A + 0x30);
        a4 <<= 2;
        __asm__ volatile("" : "+r"(a4));
        ps = (float *)((u8 *)_a9f_sin + po);
        pc = (float *)((u8 *)_a9f_sin + a4);
        for (j = 0x18; j >= 0; j--) {
            r[0] = *pc;
            r[1] = *ps;
            r += 4;
            {
                float tc = *pc;
                float ts = *ps;
                tc = tc * f9;
                c = ts * f9;
                pa[0] = tc;
                pa[1] = c;
            }
            pa += 4;
            f8 += *(float *)(A + 0x34);
            f9 += f8;
        }
    }
    }
    {
        float g4;
        register float g3 __asm__("$f3"); /* DEBT(REG) */
        /* DEBT(REG): loop invariants and temporaries in the registers of the original */
        float *sinb;
        u8 *base;
        register u32 hi __asm__("$2");
        /* DEBT(FAKE): the table address is materialised again here (not shared with the first loop) */
        /* DEBT(ORDER): empty asm statements keep the statement order of the original */
        MIPS_LUI_HI(hi, eff_sin_t);
        f9 = *(float *)(B + 0x40);
        f8 = *(float *)(B + 0x44);
        __asm__ volatile("" : "+f"(f8));
        MIPS_ADDIU_LO(sinb, hi, eff_sin_t);
        __asm__ volatile("" : "+r"(sinb));
        g3 = *(float *)(B + 0x30);
        i = 0;
        g4 = *(float *)(B + 0x34);
        __asm__("" : "+r"(offA)); /* DEBT(FAKE): keeps out + offA from being shared across the sections */
        base = (u8 *)out + offA;
        __asm__ volatile("" : "+r"(base));
        for (; i < 0x19; i++) {
            register s32 a __asm__("$6") = (s32)g3 & 0xFFF;
            float y = sinb[a] * f9;
            float c2, one;
            u32 bits;
            {
                u32 o = i << 4;
                q = (float *)(base + o);
            }
            if (a < 0x800) {
                n = a / 2;
            } else {
                n = a - 0x800;
                n = n / 2;
            }
            n += 0x200;
            __asm__("" : "+r"(n)); /* DEBT(REG): as above */
            c = sinb[n];
            c2 = c * c;
            MIPS_MFC1(bits, c2);
            VU0_QMTC2_NI(31, bits);
            VU0_OP("vsqrt Q, $vf31x");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf31, $vf0, Q");
            VU0_QMFC2_NI(bits, 31);
            /* DEBT(FAKE): the square root is moved to $f5 and never read; one instruction, no C equivalent */
            MIPS_MTC1_FREG(5, bits);
            one = 1.0f;
            for (j = 0x10; j >= 0; j--) {
                q[2] = y;
                q[3] = one;
                q += 100;
            }
            f8 += *(float *)(B + 0x48);
            g4 += *(float *)(B + 0x38);
            f9 += f8;
            g3 += g4;
        }
    }
    {
        float deg;
        s32 prev;
        s32 cur;
        register s32 off __asm__("$18"); /* DEBT(REG) */
        __asm__("" : "+r"(offA)); /* DEBT(FAKE): keeps out + offA from being shared across the sections */
        q = (float *)((u8 *)out + offA);
        __asm__ volatile("" : "+r"(q)); /* DEBT(REG) */
        {
            /* DEBT(REG)/DEBT(ORDER): argument registers loaded in the order of the original */
            void *z = 0;
            float a15;
            __asm__ volatile("" : "+r"(z));
            a15 = q[6];
            i = 0;
            {
                float a12 = q[0];
                float a13;
                a13 = q[2];
                deg = _a9f_op_deg_get(z, a12, a13, q[4], a15);
            }
        }
        prev = (s32)deg;
        prev = (prev - 0x400) & 0xFFF;
        for (; i < 0x19; i++) {
            s32 sum;
            /* DEBT(FAKE): one extra (code-free) statement keeps this loop above the loop pass's size threshold, so
             * the constant 0x18 stays inside the loop as in the original */
            __asm__("" : : "r"(i));
            if (i == 0) {
                cur = prev;
                off = 0;
            } else {
                if (i == 0x18) {
                    off = 0x180;
                } else {
                    register u8 *bq __asm__("$2") = (u8 *)out + out->offA; /* DEBT(REG) */
                    off = i << 4;
                    q = (float *)(bq + off);
                    __asm__("" : "+r"(q)); /* DEBT(REG) */
                    deg = _a9f_op_deg_get(0, q[0], q[2], q[4], q[6]);
                }
                cur = (s32)deg;
                cur = (cur - 0x400) & 0xFFF;
            }
            if (!(cur < 0x800)) {
                cur -= 0x1000;
            }
            if (!(prev < 0x800)) {
                prev -= 0x1000;
            }
            sum = cur + prev;
            r = (float *)((u8 *)out + out->offB + off);
            prev = (sum / 2) & 0xFFF;
            x1 = _a9f_sin[prev];
            c = _a9f_sin[(prev + 0x400) & 0xFFF];
            for (j = 0x10; j >= 0; j--) {
                r[0] *= x1;
                r[1] *= x1;
                r[2] = c;
                r += 100;
            }
        }
    }
    acc = 0.0f;
    {
        f8 = *(float *)(A + 0x30);
        for (i = 0x18; i >= 0; i--) {
            f8 += *(float *)(A + 0x34);
            acc += f8;
        }
    }
    _a9f_func_002B56D8(mtx, m60, m20);
    _a9f_func_002B56D8(mtx, mA0, mtx);
    {
        float k;
        float nacc;
        float cx, cy, x2, y1, y2;
        float sy, sx;
        MMI_SQ_ZERO(0, vec);
        k = 0.0001220703125f;
        _a9f_func_002B58B0(scr, mtx, vec);
        nacc = -acc;
        vec[0] = acc;
        cx = (float)(scr[0] - 0x7000) * k;
        cy = (float)(scr[1] - 0x7300) * k;
        _a9f_func_002B58B0(scr, mtx, vec);
        vec[0] = nacc;
        x2 = (float)(scr[0] - 0x7000) * k;
        _a9f_func_002B58B0(scr, mtx, vec);
        x1 = (float)(scr[0] - 0x7000) * k;
        MMI_SQ_ZERO(0, vec);
        vec[1] = acc;
        _a9f_func_002B58B0(scr, mtx, vec);
        x2 = x2 - cx;
        vec[1] = nacc;
        y1 = (float)(scr[1] - 0x7300) * k;
        _a9f_func_002B58B0(scr, mtx, vec);
        y2 = (float)(scr[1] - 0x7300) * k;
        if (x2 < 0.0f) {
            x2 = 0.0f - x2;
        }
        x1 = x1 - cx;
        if (x1 < 0.0f) {
            x1 = 0.0f - x1;
        }
        y1 = y1 - cy;
        if (y1 < 0.0f) {
            y1 = 0.0f - y1;
        }
        y2 = y2 - cy;
        if (y2 < 0.0f) {
            y2 = 0.0f - y2;
        }
        {
            register float ta __asm__("$f1"); /* DEBT(REG) */
            register float tb __asm__("$f2"); /* DEBT(REG) */
            float den;
            ta = y1 + y2;
            den = acc + acc;
            tb = x2 + x1;
            y1 = ta / den;
            x2 = tb / den;
        }
        sy = y1;
        sx = x2;
        {
            float s = *(float *)(A + 0x30);
            float d = *(float *)(A + 0x34);
            u8 *p = pkt;
            register int inext __asm__("$12"); /* DEBT(REG)/DEBT(ORDER): i + 1, computed where the original does */
            for (i = 0; i < 0x10; i = inext) {
                /* DEBT(REG): table indices and pointers in the temporaries of the original */
                s32 a8 = i << 8;
                u32 po;
                register u32 t __asm__("$2");
                u32 ia;
                u32 ib;
                u32 ic;
                float *pc0;
                float *ps0;
                register float *pc1 __asm__("$2");
                float *ps1;
                float c0;
                float s0;
                float c1;
                float s1;
                s32 k25 = 0x19; /* DEBT(FAKE): set early and used late so the loop pass still hoists the constant */
                /* DEBT(ORDER): empty asm statements keep the statement order of the original */
                po = i << 10;
                t = a8 + 0x400;
                __asm__ volatile("" : "+r"(t));
                n = i * k25;
                __asm__ volatile("" : "+r"(n));
                ia = t & 0xFFF;
                ib = a8 + 0x100;
                ic = ia + 0x100;
                ib &= 0xFFF;
                ic &= 0xFFF;
                ib <<= 2;
                __asm__ volatile("" : "+r"(ib));
                ia <<= 2;
                ic <<= 2;
                pc0 = (float *)((u8 *)_a9f_sin + ia);
                ps0 = (float *)((u8 *)_a9f_sin + po);
                pc1 = (float *)((u8 *)_a9f_sin + ic);
                __asm__ volatile("" : "+r"(pc1));
                ps1 = (float *)((u8 *)_a9f_sin + ib);
                c0 = *pc0;
                inext = i + 1;
                __asm__ volatile("" : "+r"(inext));
                s0 = *ps0;
                f8 = s;
                c1 = *pc1;
                j = 0;
                s1 = *ps1;
                f9 = 0.0f;
                for (; j < 0x18; j++) {
                    /* DEBT(REG): temporaries in the registers of the original */
                    s32 sh7;
                    register s32 idx __asm__("$6");
                    s32 i26;
                    s32 i1;
                    s32 i25;
                    u64 col;
                    u64 al;
                    float ax, ay, bx, by, dy;
                    float cx2;
                    float cy2;
                    float dx;
                    float x;
                    float y;
                    idx = n + j;
                    i26 = idx + 0x1A;
                    i1 = idx + 1;
                    i25 = idx + 0x19;
                    *(s16 *)(p + 0x10) = idx;
                    *(s16 *)(p + 0x28) = idx;
                    *(s16 *)(p + 0x2A) = i1;
                    *(s16 *)(p + 0x2C) = i25;
                    *(s16 *)(p + 0x2E) = i26;
                    *(s16 *)(p + 0x12) = i1;
                    *(s16 *)(p + 0x14) = i25;
                    *(s16 *)(p + 0x16) = i26;
                    sh7 = j << 7;
                    sh7 = sh7 / 0x18;
                    {
                        register s32 dd __asm__("$6") = 0x80 - sh7; /* DEBT(REG) */
                        /* DEBT(FAKE): q64 is named as an output of this empty statement (no instruction writes
                         * it, and it is not read afterwards); see the header copy at the top */
                        __asm__ volatile("" : "+r"(dd), "=r"(q64)); /* DEBT(ORDER) */
                        dd &= 0xFF;
                        al = (u64)dd << 24;
                    }
                    __asm__ volatile("" : "+r"(al)); /* DEBT(ORDER) */
                    col = 0x808080;
                    __asm__ volatile("" : "+r"(col)); /* DEBT(ORDER) */
                    col |= al;
                    /* DEBT(FAKE): stored with one-instruction macros: plain C narrows col once (dsll32/dsra32) first */
                    MIPS_ASM_SW(col, 0, p);
                    MIPS_ASM_SW(col, 4, p);
                    MIPS_ASM_SW(col, 8, p);
                    MIPS_ASM_SW(col, 12, p);
                    __asm__ volatile("" : "+f"(f9)); /* DEBT(ORDER): stores before the float block */
                    x = c0 * f9;
                    y = s0 * f9;
                    f8 += d;
                    ax = x * sx;
                    ay = y * sy;
                    x = c1 * f9;
                    y = s1 * f9;
                    f9 += f8;
                    bx = x * sx;
                    by = y * sy;
                    x = c0 * f9;
                    y = s0 * f9;
                    cx2 = x * sx;
                    cy2 = y * sy;
                    x = c1 * f9;
                    y = s1 * f9;
                    dx = x * sx;
                    dy = y * sy;
                    *(s16 *)(p + 0x18) = (s32)((ax + cx) * 4096.0f);
                    *(s16 *)(p + 0x1A) = (s32)((ay + cy) * 4096.0f);
                    *(s16 *)(p + 0x20) = (s32)((bx + cx) * 4096.0f);
                    *(s16 *)(p + 0x22) = (s32)((by + cy) * 4096.0f);
                    *(s16 *)(p + 0x1C) = (s32)((cx2 + cx) * 4096.0f);
                    *(s16 *)(p + 0x1E) = (s32)((cy2 + cy) * 4096.0f);
                    *(s16 *)(p + 0x24) = (s32)((dx + cx) * 4096.0f);
                    *(s16 *)(p + 0x26) = (s32)((dy + cy) * 4096.0f);
                    p += 0x30;
                }
            }
            *(s8 *)(p + 1) = -1;
        }
    }
    return (u8 *)out + out->offB + (out->h14 << 4);
}

int func_002AA6C8(int res, int start, int n)
{
    int total = 0;
    int i;

    for (i = 0; i < n; i++) {
        total += ((s16 *)op_oef2_a_get(res, 4, start++))[9]; /* DEBT(CAST): s16 count at 0x12 of the entry */
    }
    return total * 16 + (0x110 + n * 0x70);
}

float func_002B3E38(float, float);

void opus_encount4_init(void *p_arg, int res, void *p324, ScriptSub *sub, s16 *pc)
{
    u8 *w = (u8 *)p_arg;
    u8 *p = w + 0x110;
    float *vbuf;
    register int i __asm__("$21");
    int idx;

    *(s32 *)(w + 0x0) = pc[4];
    *(u16 *)(w + 0x4) = pc[2];
    *(u16 *)(w + 0x6) = pc[3];
    *(float *)(w + 0xE8) = -65536.0f;
    *(float *)(w + 0xE4) = -65536.0f;
    *(float *)(w + 0xE0) = -65536.0f;
    *(float *)(w + 0xF8) = 65536.0f;
    *(float *)(w + 0xF4) = 65536.0f;
    *(float *)(w + 0xF0) = 65536.0f;
    *(void **)(w + 0x10) = p324;
    *(void **)(w + 0x14) = sub;
    *(float *)(w + 0x100) = 0.0f;

    vbuf = (float *)(p + *(u16 *)(w + 6) * 0x70);
    idx = *(u16 *)(w + 4);
    i = 0;
    if (*(u16 *)(w + 6) != 0) {
        register u32 lim __asm__("$2");
        do {
        register u8 *mdl __asm__("$18");
        register u32 nv1_u __asm__("$8");
        register s16 *vp __asm__("$6");
        register float sx __asm__("$f2");
        register float sy __asm__("$f5");
        register float sz __asm__("$f3");
        float cx, cy, cz;
        register int j __asm__("$7");
        register int i_next __asm__("$23");

        p[0] = 1;
        p[1] = 0;
        *(u16 *)(p + 2) = 0;
        mdl = op_oef2_a_get(res, 4, idx);

        {
            register u32 voff __asm__("$2");
            register s32 nv1_sh __asm__("$3");
            sz = 0.0f;
            nv1_u = *(u16 *)(mdl + 0x12);
            j = 0;
            voff = *(u32 *)(mdl + 8);
            sy = sz;
            __asm__("" : "+r"(voff));
            nv1_sh = (s32)nv1_u << 16;
            __asm__("" : "+r"(nv1_sh), "+r"(voff));
            *(u8 **)(p + 4) = mdl;
            vp = (s16 *)(mdl + voff);
            __asm__("" : "+r"(vp), "+r"(nv1_sh), "+f"(sz));
            sx = sz;
            if (nv1_sh > 0) {
                i_next = i + 1;
                do {
                    register s32 tmp __asm__("$5");
                    register float f0 __asm__("$f0");
                    register float f1 __asm__("$f1");
                    register s32 lim __asm__("$2");
                    register s32 cond __asm__("$2");
                    tmp = vp[0];
                    __asm__("" : "+r"(tmp), "+r"(j));
                    j++;
                    __asm__("" : "+r"(j), "+r"(nv1_sh));
                    lim = nv1_sh >> 16;
                    __asm__("" : "+r"(lim), "+r"(tmp));
                    f0 = (float)tmp;
                    __asm__("" : "+f"(f0), "+r"(j));
                    cond = (j < lim);
                    __asm__("" : "+r"(cond), "+r"(vp));
                    tmp = vp[1];
                    __asm__("" : "+r"(tmp));
                    f1 = (float)tmp;
                    __asm__("" : "+f"(f1), "+f"(f0));
                    tmp = vp[2];
                    __asm__("" : "+r"(tmp), "+f"(f0));
                    sx += f0;
                    __asm__("" : "+f"(sx), "+f"(sy), "+r"(vp));
                    vp += 3;
                    __asm__("" : "+r"(vp), "+r"(tmp));
                    f0 = (float)tmp;
                    __asm__("" : "+f"(f0), "+f"(f1));
                    sy += f1;
                    sz += f0;
                    if (!cond) {
                        break;
                    }
                } while (1);
                __asm__("" : "+r"(nv1_u));
            } else {
                i_next = i + 1;
                __asm__("" : "+r"(nv1_u));
            }
        }
        {
            register s32 nv1_s __asm__("$2");
            nv1_s = (s16)nv1_u;
            __asm__("" : "+r"(nv1_s));
            cx = sx / (float)nv1_s;
            cy = sy / (float)nv1_s;
            cz = sz / (float)nv1_s;
        }
        *(float *)(p + 0x10) = cx;
        *(float *)(p + 0x68) = cy;
        *(float *)(p + 0x18) = cz;
        *(float *)(p + 0x14) = cy;

        if (*(float *)(w + 0xE0) < cx) {
            *(float *)(w + 0xE0) = cx;
        }
        if (*(float *)(w + 0xE0) < cy) {
            *(float *)(w + 0xE4) = cy;
        }
        if (*(float *)(w + 0xE0) < cz) {
            *(float *)(w + 0xE8) = cz;
        }
        if (*(float *)(w + 0xF0) > cx) {
            *(float *)(w + 0xF0) = cx;
        }
        if (*(float *)(w + 0xF0) > cy) {
            *(float *)(w + 0xF4) = cy;
        }
        if (*(float *)(w + 0xF0) > cz) {
            *(float *)(w + 0xF8) = cz;
        }

        *(float *)(p + 0x64) = op_deg_get((float *)(p + 0x60), 0.0f, 0.0f, cx, cz);
        if (*(float *)(w + 0x100) < *(float *)(p + 0x60)) {
            *(float *)(w + 0x100) = *(float *)(p + 0x60);
        }

        {
            register u32 voff2 __asm__("$2") = *(u32 *)(mdl + 8);
            register s32 nv2_sh __asm__("$3") = *(u16 *)(mdl + 0x12);
            register u32 noff __asm__("$8");
            register u32 nn_raw __asm__("$4");
            __asm__("" : "+r"(voff2));
            vp = (s16 *)(mdl + voff2);
            nv2_sh <<= 16;
            j = 0;
            *(void **)(p + 8) = vbuf;
            if (nv2_sh > 0) {
                noff = *(u32 *)(mdl + 0xC);
                __asm__("" : "+r"(noff));
                nn_raw = *(u16 *)(mdl + 0x14);
                do {
                    register s32 tmp __asm__("$5");
                    register float fx __asm__("$f2");
                    register float fy __asm__("$f5");
                    register float fz __asm__("$f3");
                    register float f1 __asm__("$f1");
                    register float f0 __asm__("$f0");
                    register s32 lim __asm__("$2");
                    register s32 cond __asm__("$2");
                    tmp = vp[0];
                    __asm__("" : "+r"(tmp), "+r"(j));
                    j++;
                    __asm__ volatile("" : "+r"(j));
                    f0 = 1.0f;
                    __asm__("" : "+f"(f0), "+r"(j), "+r"(nv2_sh));
                    lim = nv2_sh >> 16;
                    __asm__("" : "+r"(lim), "+r"(tmp));
                    fx = (float)tmp;
                    __asm__("" : "+f"(fx), "+r"(j));
                    cond = (j < lim);
                    __asm__("" : "+r"(cond), "+r"(vp));
                    tmp = vp[1];
                    __asm__("" : "+r"(tmp));
                    fy = (float)tmp;
                    __asm__("" : "+f"(fy), "+f"(fx));
                    tmp = vp[2];
                    __asm__("" : "+r"(tmp), "+f"(fx));
                    fx = fx - cx;
                    __asm__ volatile("" : "+f"(fx));
                    *(volatile float *)(vbuf + 3) = f0;
                    __asm__ volatile("" : "+r"(vp));
                    vp += 3;
                    __asm__("" : "+r"(vp), "+r"(tmp));
                    fz = (float)tmp;
                    __asm__("" : "+f"(fz), "+f"(fy), "+f"(fx));
                    f1 = fy - cy;
                    __asm__("" : "+f"(f1), "+f"(fx));
                    *(volatile float *)(vbuf + 0) = fx;
                    __asm__ volatile("" : "+f"(fz));
                    f0 = fz - cz;
                    __asm__("" : "+f"(f0), "+f"(f1));
                    vbuf[1] = f1;
                    vbuf[2] = f0;
                    vbuf += 4;
                    if (!cond) {
                        break;
                    }
                } while (1);
                __asm__("" : "+r"(nn_raw));
            } else {
                noff = *(u32 *)(mdl + 0xC);
                __asm__("" : "+r"(noff));
                nn_raw = *(u16 *)(mdl + 0x14);
                __asm__("" : "+r"(nn_raw));
            }

            {
                register s32 nn_sh __asm__("$2");
                register float *dst __asm__("$3");
                register s32 nn_s __asm__("$4");
                nn_sh = (s32)(nn_raw << 16);
                dst = vbuf;
                nn_s = nn_sh >> 16;
                __asm__("" : "+r"(dst), "+r"(nn_s));
                *(void **)(p + 0xC) = dst;
                __asm__("" : "+r"(nn_s) : : "memory");
                if (nn_s > 0) {
                    register s16 *vp3 __asm__("$2") = (s16 *)(mdl + noff);
                    register float scale __asm__("$f4") = 1.0f / 4096.0f;
                    register s32 cnt __asm__("$7");
                    register float one __asm__("$f6");
                    __asm__("" : "+r"(vp3), "+f"(scale), "+r"(nn_s));
                    cnt = nn_s;
                    __asm__ volatile("" : "+r"(cnt), "+f"(scale));
                    one = 1.0f;
                    __asm__("" : "+r"(cnt), "+f"(one));
                    do {
                        register s32 tmp __asm__("$5");
                        register float fx __asm__("$f2");
                        register float fy __asm__("$f5");
                        register float fz __asm__("$f3");
                        register float f1 __asm__("$f1");
                        register float f0 __asm__("$f0");
                        tmp = vp3[0];
                        __asm__("" : "+r"(tmp), "+r"(cnt));
                        cnt--;
                        __asm__("" : "+r"(cnt), "+r"(tmp));
                        fx = (float)tmp;
                        tmp = vp3[1];
                        __asm__("" : "+r"(tmp));
                        fy = (float)tmp;
                        tmp = vp3[2];
                        __asm__("" : "+r"(tmp));
                        fx = fx * scale;
                        __asm__ volatile("" : "+f"(fx));
                        *(volatile float *)(dst + 3) = one;
                        __asm__ volatile("" : "+r"(vp3));
                        vp3 += 3;
                        __asm__("" : "+r"(vp3), "+r"(tmp), "+r"(dst));
                        fz = (float)tmp;
                        __asm__("" : "+f"(fz), "+f"(fy), "+f"(fx));
                        f1 = fy * scale;
                        __asm__("" : "+f"(f1), "+f"(fx));
                        *(volatile float *)(dst + 0) = fx;
                        __asm__ volatile("" : "+f"(fz));
                        f0 = fz * scale;
                        __asm__("" : "+f"(f0), "+f"(f1));
                        dst[1] = f1;
                        dst[2] = f0;
                        dst += 4;
                    } while (cnt != 0);
                }
                vbuf = dst;
            }
        }

        MMI_SQ_ZERO(0, p + 0x20);
        MMI_SQ_ZERO(0, p + 0x30);
        MMI_SQ_ZERO(0, p + 0x40);
        *(float *)(p + 0x50) = func_002B3E38(16.0f, 0.5f);
        i = i_next;
        *(float *)(p + 0x54) = func_002B3E38(16.0f, 0.5f);
        *(float *)(p + 0x58) = func_002B3E38(16.0f, 0.5f);
        p += 0x70;
        idx++;
        lim = *(u16 *)(w + 6);
        } while (i < (int)lim);
    }
}

extern float func_002B3DB0(float);
extern float eff_sin_t[];

int opus_encount4_calc(void *p_arg, ScriptThread *th, void *obj300, ScriptSub *sub, void *no_arg, s16 *pc)
{
    u8 unused_mat[0x40];
    u8 *a0 = (u8 *)p_arg;
    u8 *no = (u8 *)no_arg;
    u8 *p;
    int i;
    int ret;
    int n;

    (void)unused_mat;
    if ((*(u16 *)((u8 *)sub + 0xB0) & 1) != 0 && *(s16 *)((u8 *)th + 0x212) == 0) {
        float f21 = *(float *)(a0 + 0xF0) * 1.2f;
        float f20 = *(float *)(a0 + 0xE0) * 1.2f;
        register float diff __asm__("$f9") = f20 - f21;
        u32 mode = *(u32 *)(a0 + 0);

        if (mode < 2) {
            register float c256 __asm__("$f1") = 0.00390625f;
            register float t0 __asm__("$f0") = *(float *)(no + 0x40);
            t0 = diff * t0;
            t0 = t0 * c256;
            f20 = f21 + t0;
        }
        if (mode - 2 < 2) {
            register float c256 __asm__("$f1") = 0.00390625f;
            register float t0 __asm__("$f0") = *(float *)(no + 0x40);
            t0 = diff * t0;
            t0 = t0 * c256;
            f21 = f20 - t0;
        }
        p = a0 + 0x110;
        for (i = 0; i < *(u16 *)(a0 + 6); i++, p += 0x70) {
            if (*p != 0) {
                if ((p[1] & 1) == 0) {
                    float x = *(float *)(p + 0x10);
                    if (x >= f21 && x <= f20) {
                        switch (*(s32 *)(a0 + 0)) {
                        case 0:
                        case 2:
                            p[1] |= 1;
                            *(float *)(p + 0x40) = -48.0f;
                            *(float *)(p + 0x40) += func_002B3DB0(16.0f);
                            *(float *)(p + 0x34) = -512.0f;
                            *(float *)(p + 0x34) += func_002B3DB0(128.0f);
                            *(float *)(p + 0x38) = func_002B3DB0(64.0f);
                            break;
                        case 1:
                        case 3:
                            p[1] |= 1;
                            *(float *)(p + 0x40) = 48.0f;
                            *(float *)(p + 0x40) += func_002B3DB0(16.0f);
                            *(float *)(p + 0x34) = -512.0f;
                            *(float *)(p + 0x34) += func_002B3DB0(128.0f);
                            *(float *)(p + 0x38) = func_002B3DB0(64.0f);
                            break;
                        }
                    }
                }
                if ((p[1] & 1) != 0) {
                    *(float *)(p + 0x30) += *(float *)(p + 0x40);
                    *(float *)(p + 0x34) += *(float *)(p + 0x44);
                    *(float *)(p + 0x38) += *(float *)(p + 0x48);
                    *(float *)(p + 0x20) += *(float *)(p + 0x30);
                    *(float *)(p + 0x24) += *(float *)(p + 0x34);
                    *(float *)(p + 0x28) += *(float *)(p + 0x38);
                    *(u16 *)(p + 2) += 1;
                }
            }
        }
    }
    p = a0 + 0x110;
    for (i = 0; i < *(u16 *)(a0 + 6); i++, p += 0x70) {
        int ang = (int)*(float *)(p + 0x64) & 0x3FFF;
        register float r __asm__("$f7") = *(float *)(p + 0x60);
        register float f2 __asm__("$f2") = *(float *)(no + 0x3C);
        register float sc __asm__("$f8") = 0.000244140625f;
        register float f1 __asm__("$f1") = *(float *)(p + 0x24);
        register float f3 __asm__("$f3") = *(float *)(p + 0x68);
        register float f6 __asm__("$f6") = *(float *)(p + 0x20);
        register float f5 __asm__("$f5") = *(float *)(p + 0x28);
        register float f9 __asm__("$f9");

        {
            register float s0 __asm__("$f0") = eff_sin_t[ang];
            register float c20000 __asm__("$f4");
            f3 += f1;
            f9 = s0 * r;
            c20000 = 20000.0f;
            f2 = f9 * f2;
            f2 = f2 * sc;
            *(volatile float *)(p + 0x10) = f2;
            f6 = f2 + f6;
            {
                register float c1 __asm__("$f1") = eff_sin_t[(ang + 0x400) & 0xFFF];
                register float f0 __asm__("$f0") = *(float *)(no + 0x3C);
                f9 = c1 * r;
                *(float *)(p + 0x14) = f3;
                *(float *)(p + 0x10) = f6;
                f0 = f9 * f0;
                f0 = f0 * sc;
                f0 = f0 + f5;
                *(float *)(p + 0x18) = f0;
            }
            if (f6 > c20000 || f6 < -20000.0f) {
                *p = 0;
            }
        }
    }
    p = a0 + 0x110;
    n = *(u16 *)(a0 + 6);
    ret = 0;
    for (i = 0; i < n; i++, p += 0x70) {
        ret |= *p;
    }
    return ret;
}

void func_002A4A38(void *);
void op_unit_m_scale2(void *, void *);

void func_002AAF30(void *p_arg, s16 *pc)
{
    float scale[4];
    u8 mat_cam[0x40];
    u8 mat_50[0x40];
    u8 mat_90[0x40];
    u8 mat_d0[0x40];
    u8 mat_110[0x40];
    Enc4DrawCtx draw_ctx;
    float vec_rot[4];
    float vec_pos[4];
    u8 *a0 = (u8 *)p_arg;
    u8 *p = a0 + 0x110;
    u8 *s1 = *(u8 **)(a0 + 0x10);
    u8 *s2 = *(u8 **)(a0 + 0x14);
    u8 *no;
    int i = 0;
    float sc = 1.0f / 512.0f;
    Enc4DrawCtx *ctx;
    u8 *m_110;
    u8 *m_d0;
    s16 *pc_arg4;

    __asm__("" : "+r"(i));
    no = (u8 *)opus_no_get(s1, (ScriptSub *)s2, pc[2]);
    func_002A4A38(mat_cam);

    draw_ctx.w0 = 0x45C;
    ctx = &draw_ctx;
    ctx->p4 = *(void **)(s1 + 0x28);
    ctx->h8 = *(u16 *)(no + 0xC2);
    ctx->wC = 0;
    ctx->u10.q = 0;
    ctx->w18 = 0x80808080;
    ctx->w1C = ((Enc4Rgba *)(no + 0xC8))->w;
    m_d0 = mat_d0;
    m_110 = mat_110;
    ctx->p24 = mat_50;
    ctx->p28 = mat_90;
    ctx->p20 = m_110;
    ctx->p2C = m_d0;
    ctx->w44 = 0;
    pc_arg4 = (s16 *)((u8 *)pc + pc[3]) - 1;
    _enc_func_002B0400(ctx, 0, s1, s2, pc_arg4);

    {
        register u32 n __asm__("$3") = *(u16 *)(a0 + 6);
        if (n != 0) {
            do {
                if (*p != 0) {
                    u32 w8;
                    u32 wC;
                    func_002B5978(vec_pos, (float *)(p + 0x10), 1.0f / 512.0f);
                    func_002B5978(vec_rot, (float *)(p + 0x50),
                                  (*(float *)(no + 0x3C) - 4096.0f) * (1.0f / 64.0f) + (float)*(u16 *)(p + 2) * 4.0f);
                    scale[0] = sc;
                    scale[1] = sc * 0.5f;
                    scale[2] = sc;
                    op_unit_m_scale2(m_d0, scale);
                    func_002B5348(m_d0, m_d0, vec_rot, vec_pos);
                    _enc_func_002B56D8(m_110, mat_cam, a0 + 0x60);
                    _enc_func_002B56D8(m_110, m_110, m_d0);
                    w8 = *(u32 *)(p + 0x8);
                    wC = *(u32 *)(p + 0xC);
                    ctx->u38.s.w38 = w8;
                    ctx->u38.s.w3C = wC;
                    _enc_op1_md_draw(*(void **)(p + 0x4), ctx);
                    n = *(u16 *)(a0 + 6);
                }
                i++;
                p += 0x70;
            } while (i < (s32)n);
        }
    }
}

void func_002CA930(void *, void *, void *, float);

void func_002AB178(void *p_arg, s16 *pc)
{
    float scale[4];
    u8 mat_cam[0x40];
    u8 mat_50[0x40];
    u8 mat_90[0x40];
    u8 mat_d0[0x40];
    u8 mat_110[0x40];
    Enc4DrawCtx draw_ctx;
    float vec_rot[4];
    float vec_pos[4];
    u8 *a0 = (u8 *)p_arg;
    u8 *p = a0 + 0x110;
    u8 *s1 = *(u8 **)(a0 + 0x10);
    u8 *s2 = *(u8 **)(a0 + 0x14);
    u8 *no;
    void *tex;
    int i = 0;
    float sc = 1.0f / 512.0f;
    Enc4DrawCtx *ctx;
    u8 *m_110;
    u8 *m_d0;
    s16 *pc_arg4;

    no = (u8 *)opus_no_get(s1, (ScriptSub *)s2, pc[2]);
    func_002A4A38(mat_cam);

    {
        draw_ctx.w0 = 0x45C;
        ctx = &draw_ctx;
        ctx->p4 = *(void **)(s1 + 0x28);
        ctx->h8 = *(u16 *)(no + 0xC2);
        ctx->wC = 0;
        ((s32 *)ctx)[4] = (s32)(*(float *)(no + 0x30) * 65536.0f);
        ((s32 *)ctx)[5] = (s32)(*(float *)(no + 0x34) * 65536.0f);
        ctx->w18 = ((Enc4Rgba *)(no + 0xC8))->w;
        ctx->w1C = 0;
        m_d0 = mat_d0;
        m_110 = mat_110;
        ctx->p24 = mat_50;
        ctx->p28 = mat_90;
        ctx->p20 = m_110;
        ctx->p2C = m_d0;
        ctx->w44 = 0;
    }
    pc_arg4 = (s16 *)((u8 *)pc + pc[3]) - 1;
    _enc_func_002B0400(ctx, 0, s1, s2, pc_arg4);

    {
        register u32 idx __asm__("$3") = *(u8 *)(s2 + 0x1E);
        s1 += idx * 4;
        tex = op_oef2_a_get(*(int *)(s1 + 0x60), 2, 1);
    }

    {
        register u32 n __asm__("$3") = *(u16 *)(a0 + 6);
        if (n != 0) {
            do {
                if (*p != 0) {
                    u32 w8;
                    u32 wC;
                    func_002B5978(vec_pos, (float *)(p + 0x10), 1.0f / 512.0f);
                    func_002B5978(vec_rot, (float *)(p + 0x50),
                                  (*(float *)(no + 0x3C) - 4096.0f) * (1.0f / 64.0f) + (float)*(u16 *)(p + 2) * 4.0f);
                    scale[0] = sc;
                    scale[1] = sc * 0.5f;
                    scale[2] = sc;
                    op_unit_m_scale2(m_d0, scale);
                    func_002B5348(m_d0, m_d0, vec_rot, vec_pos);
                    _enc_func_002B56D8(m_110, mat_cam, a0 + 0x60);
                    _enc_func_002B56D8(m_110, m_110, m_d0);
                    {
                        float f = *(float *)(no + 0x4C) * 16.0f;
                        ctx->u38.s.w38 = *(u32 *)(p + 0x8);
                        ctx->u38.s.w3C = *(u32 *)(p + 0xC);
                        func_002CA930(*(void **)(p + 0x4), ctx, tex, f);
                    }
                    n = *(u16 *)(a0 + 6);
                }
                i++;
                p += 0x70;
            } while (i < (s32)n);
        }
    }
}

float func_002B3DF8(float a);

void func_002AB3F8(u8 *a0, float *a1)
{
    u8 *v1 = a0 + 0x20;
    u8 *s0 = v1;
    float f20 = a1[0] + 2048.0f;
    float f21 = a1[1] + 2048.0f;
    int i;

    *(int *)(a0 + 0) = 0;
    for (i = 0; i < 0x200; i++, s0 += 0x58) {
        *(float *)(s0 + 0x10) = (f20 - 256.0f) + (float)i;
        *(float *)(s0 + 0x14) = f21 - 208.0f;
        *(float *)(s0 + 0x18) = 0.0f;
        *(float *)(s0 + 0x38) = (float)i * 0.001953125f;
        *(float *)(s0 + 0x3C) = 0.0f;
    }
    for (i = 0; i < 0x1A0; i++, s0 += 0x58) {
        *(float *)(s0 + 0x10) = f20 + 256.0f;
        *(float *)(s0 + 0x14) = (f21 - 208.0f) + (float)i;
        *(float *)(s0 + 0x18) = 0.0f;
        *(float *)(s0 + 0x38) = 1.0f;
        *(float *)(s0 + 0x3C) = (float)i * 0.001953125f;
    }
    for (i = 0x1FF; i >= 0; i--, s0 += 0x58) {
        *(float *)(s0 + 0x10) = (f20 - 256.0f) + (float)i;
        *(float *)(s0 + 0x14) = f21 + 208.0f;
        *(float *)(s0 + 0x18) = 0.0f;
        *(float *)(s0 + 0x38) = (float)i * 0.001953125f;
        *(float *)(s0 + 0x3C) = 0.8125f;
    }
    for (i = 0x19F; i >= 0; i--) {
        *(float *)(s0 + 0x10) = f20 - 256.0f;
        *(float *)(s0 + 0x18) = 0.0f;
        *(float *)(s0 + 0x14) = (f21 - 208.0f) + (float)i;
        s0 += 0x58;
        *(float *)(s0 + 0x3C) = (float)i * 0.001953125f;
        *(float *)(s0 + 0x38) = 0.0f;
    }
    s0 = v1;
    for (i = 0; i < 0x740; i++, s0 += 0x58) {
        *(float *)(s0 + 0x0) = f20;
        *(float *)(s0 + 0x4) = f21;
        *(float *)(s0 + 0x8) = 0.0f;
        *(float *)(s0 + 0x30) = (f20 - 1792.0f) * 0.001953125f;
        *(float *)(s0 + 0x34) = (f21 - 1840.0f) * 0.001953125f;
        *(u32 *)(s0 + 0x20) = 0x80808080;
        *(u32 *)(s0 + 0x24) = 0x80808080;
        *(float *)(s0 + 0x40) = 0.0f;
        *(float *)(s0 + 0x44) = 0.0f;
        *(float *)(s0 + 0x48) = 0.0f;
        *(float *)(s0 + 0x4C) = 0.0f;
        *(float *)(s0 + 0x50) = 0.0f;
        *(float *)(s0 + 0x54) = func_002B3DF8(0.001f) + 0.002f;
    }
}

extern s32 D_003F395C;
void func_002F8660(int);

void func_002AB678(ScriptThread *th_arg, ScriptSub *sub, int addr, void *pos_arg, int w328)
{
    u8 *th = (u8 *)th_arg;
    u8 *pkt = (u8 *)w328;
    u8 *p = (u8 *)addr + 0x20;
    u8 *out = pkt + 0x80;
    u8 *s_sub = (u8 *)sub;
    s8 *col = (s8 *)s_sub + 0xC8;
    float *pos = (float *)pos_arg;
    float px = pos[0];
    float py = pos[1];
    s32 a0_alpha;
    s32 a1_alpha;
    s32 i;

    *(u64 *)(pkt + 0x10) = 0x5000000000000001ULL;
    *(u64 *)(pkt + 0x18) = 0xEEEEEULL;
    *(u64 *)(pkt + 0x30) = *(u8 *)(s_sub + 0xCB);
    *(u64 *)(pkt + 0x38) = 0x3BULL;
    *(u64 *)(pkt + 0x40) = 0x5ULL;
    *(u64 *)(pkt + 0x48) = 0x8ULL;
    *(u64 *)(pkt + 0x20) = 0x7000DULL;
    *(u64 *)(pkt + 0x28) = 0x47ULL;
    *(u32 *)(pkt + 0x60) = *(u8 *)(s_sub + 0xC2);
    *(u32 *)(pkt + 0x64) = *(u8 *)(s_sub + 0xC3);
    *(u32 *)(pkt + 0x68) = 0x42;
    *(u64 *)(pkt + 0x50) = 0x264A21A00ULL;
    *(u64 *)(pkt + 0x58) = 0x6ULL;

    a0_alpha = (s32)*(float *)(s_sub + 0x48);
    a1_alpha = (s32)*(float *)(s_sub + 0x4C);

    for (i = 0; i < 0x740; i++, p += 0x58, out += 0x60) {
        if (*(s16 *)(th + 0x212) == 0) {
            *(float *)(p + 0x48) += *(float *)(p + 0x4C);
            if (*(float *)(p + 0x48) >= 1.0f) {
                *(float *)(p + 0x48) = 1.0f;
            }
            *(float *)(p + 0x50) += *(float *)(p + 0x54);
        }
        if (*(float *)(p + 0x50) >= 0.3f) {
            s32 v = (s32)((*(float *)(p + 0x50) - 0.3f) / *(float *)(p + 0x54));
            if (v >= 0x10) {
                *(float *)(p + 0x50) = 0.0f;
                p[0x2F] = 0;
            } else {
                p[0x2F] = 0x80 - v * 8;
            }
        } else {
            s32 v = (s32)(*(float *)(p + 0x50) / *(float *)(p + 0x54));
            if (v >= 0x10) {
                p[0x2F] = 0x80;
            } else {
                p[0x2F] = v * 8;
            }
        }

        *(float *)(out + 0x00) = (*(float *)(p + 0x38) - *(float *)(p + 0x30)) * *(float *)(p + 0x48) + *(float *)(p + 0x30);
        *(float *)(out + 0x04) = (*(float *)(p + 0x3C) - *(float *)(p + 0x34)) * *(float *)(p + 0x48) + *(float *)(p + 0x34);
        *(float *)(out + 0x08) = 1.0f;
        *(s32 *)(out + 0x20) = (s32)(*(float *)(p + 0x00) + px) << 4;
        *(s32 *)(out + 0x24) = (s32)(*(float *)(p + 0x04) + py) << 4;
        *(u32 *)(out + 0x28) = 0xFFFFFF;
        *(u32 *)(out + 0x2C) = 0;
        *(s32 *)(out + 0x10) = ((s8 *)s_sub)[0xC8];
        *(s32 *)(out + 0x14) = col[1];
        *(s32 *)(out + 0x18) = col[2];
        *(s32 *)(out + 0x1C) = (a0_alpha * (s32)p[0x2F]) / 128;

        *(float *)(out + 0x30) = *(float *)(p + 0x38) - (*(float *)(p + 0x38) - *(float *)(p + 0x30)) * *(float *)(p + 0x50);
        *(float *)(out + 0x34) = *(float *)(p + 0x3C) - (*(float *)(p + 0x3C) - *(float *)(p + 0x34)) * *(float *)(p + 0x50);
        *(float *)(out + 0x38) = 1.0f;
        *(s32 *)(out + 0x50) = (s32)*(float *)(p + 0x10) << 4;
        {
            register s32 y1 __asm__("$3") = (s32)*(float *)(p + 0x14);
            *(s32 *)(out + 0x54) = y1 << 4;
        }
        *(u32 *)(out + 0x58) = 0xFFFFFF;
        *(u32 *)(out + 0x5C) = 0;
        *(s32 *)(out + 0x40) = ((s8 *)s_sub)[0xC8];
        *(s32 *)(out + 0x44) = col[1];
        *(s32 *)(out + 0x48) = col[2];
        *(s32 *)(out + 0x4C) = (a1_alpha * (s32)p[0x2F]) / 128;
    }

    {
        register s32 qwc __asm__("$7") = out - pkt;
        register s32 n __asm__("$3");
        qwc = (qwc >> 4) + 0x6FFFFFFF;
        *(s64 *)(pkt + 0x00) = qwc;
        qwc &= 0xFFFF;
        qwc -= 7;
        n = 6;
        n = qwc / n;
        __asm__("" : "+r"(n));
        *(u64 *)(pkt + 0x70) = (u64)(n | 0x8000) | 0x602CC00000000000ULL;
        *(u64 *)(pkt + 0x78) = 0x412412ULL;
    }
    func_002DA610(0, 0);
    func_002F8660(0);
    func_002DBA28((void *)D_003F395C, (int)pkt);
    func_002DA610(0, 0);
}

s16 *opu_dvd(ScriptThread *th, s16 *pc)
{
    int id;
    int i;

    switch (pc[1]) {
    case 0:
        Ch_DataRead(pc[2]);
        pc += 3;
        break;
    case 1:
        if (Ch_DataReadSync(pc[2]) == 1) {
            th->f210 = 1;
            break;
        }
        pc += 3;
        break;
    case 2:
        ChN_ReadSystemMGRPstart(pc[2], pc[3]);
        pc += 4;
        break;
    case 3:
        if (ChN_ReadSystemMGRPsync(pc[2], pc[3]) == 1) {
            th->f210 = 1;
            break;
        }
        ChN_ReadSystemMGRP(pc[2], pc[3]);
        pc += 4;
        break;
    case 4:
        id = pc[2];
        pc += 3;
        func_00102B98(id);
        opus_get_chr_status_index_by_chrno(id);
        break;
    case 5:
        id = pc[2];
        i = opus_get_chr_status_index_by_chrno(id);
        if (i >= 0) {
            if (owu_chr_status[i].chr == 0) {
                pc += 4;
                break;
            }
            Ch_Dispose((int)owu_chr_status[i].chr); /* DEBT(TYPE): prototype takes an int */
            ChN_DataDispose(id, 1);
            ChN_DisposeSystemMGRP(id, pc[3]);
        }
        pc += 4;
        break;
    }
    return pc;
}

extern char D_00575878[];
extern char D_005758B8[];
extern char D_005758E0[];
extern char D_00575900[];
extern char D_00575930[];
extern char D_00575960[];
extern char D_00575988[];
extern char D_005759A0[];
extern char D_005759C8[];
int Ch_TextureGetNbImage(Chr *chr);
void *Ch_TextureGetImagePtr(Chr *chr, int i, int *w, int *h);
int func_00117580(Chr *chr);
void *func_001175D8(Chr *chr, int i, int *nb);

s16 *opu_file(void *a0, s16 *p)
{
    char path[0x200];
    int w;
    int h;
    int nb;
    int chrno;
    int idx;
    Chr *chr;
    int n_img;
    int n_clut;
    int cnt;
    int i;
    void *ptr;
    int fd;

    if (p[1] == 0) {
        chrno = p[2];
        i = opus_get_chr_status_index_by_chrno(chrno);
        if (i >= 0) {
            chr = owu_chr_status[i].chr;
            if (chr != 0) {
                n_img = p[3];
                n_clut = p[4];
                func_00120108(D_00575878, chrno);
                cnt = Ch_TextureGetNbImage(chr);
                if (cnt != n_img) {
                    func_00120108(D_005758B8, cnt);
                } else {
                    func_00120108(D_005758E0, cnt);
                }
                for (i = 0; i < cnt; i++) {
                    ptr = Ch_TextureGetImagePtr(chr, i, &w, &h);
                    func_00120108(D_00575900, i, w * h);
                    func_002F0008(path, D_00575930, chrno, i);
                    fd = func_002FC4E0(path, 0x602);
                    if (fd >= 0) {
                        func_002FCD90(fd, ptr, w * h);
                        func_002FC768(fd);
                    }
                }
                cnt = func_00117580(chr);
                if (cnt != n_clut) {
                    func_00120108(D_00575960, cnt);
                } else {
                    func_00120108(D_00575988, cnt);
                }
                for (i = 0; i < cnt; i++) {
                    ptr = func_001175D8(chr, i, &nb);
                    func_00120108(D_005759A0, i, nb);
                    func_002F0008(path, D_005759C8, chrno, i);
                    fd = func_002FC4E0(path, 0x602);
                    if (fd >= 0) {
                        func_002FCD90(fd, ptr, nb * 4);
                        func_002FC768(fd);
                    }
                }
            }
        }
        p += 5;
    }
    return p;
}

typedef struct MimicPart {
    ScriptSub *sub;
    s16 modelIdx;
    s16 boneIdx;
    u8 pad8[8];
    float pos[3];
    s32 posW;
    u8 mat[0x40];
} MimicPart;

typedef struct OpuMimicWork {
    ResEntry *srcEntry;
    ResEntry *dstEntry;
    s32 mdcBuf;
    s16 maxParts;
    u16 numParts;
    s8 state;
    u8 pad11[0xF];
    s32 texBases[32];
    s32 clutBases[32];
    MimicPart parts[1];
} OpuMimicWork;

typedef struct OpuMimicThread {
    u8 pad00[0x214];
    s16 drawId;
    u8 pad216[4];
    s16 flags;
    u8 pad21C[4];
    ScriptSub *sub;
    u8 pad224[0xDC];
    u8 obj300[0x28];
    s32 vnWork;
    u8 pad32C[0x7C];
    s32 heapAddr;
} OpuMimicThread;

void *_opu_op_malloc(s32, s32) __asm__("op_malloc");
s32 _opu_opus_get_chr_status_index_by_chrno(s32) __asm__("opus_get_chr_status_index_by_chrno");
void _opu_opus_draw_on(void *, s32) __asm__("opus_draw_on");
ScriptSub *_opu_opus_no_get(void *, void *, s32) __asm__("opus_no_get");
ScriptSub *_opu_opus_get_osu_by_draw(s32, s32, s32, s32) __asm__("opus_get_osu_by_draw");
void _opu_Ch_TextureSetImageBase(Chr *, s32, s32) __asm__("Ch_TextureSetImageBase");
void _opu_Ch_TextureSetClutBase(Chr *, s32, s32) __asm__("Ch_TextureSetClutBase");
void *_opu_func_001E4F20(s32) __asm__("func_001E4F20");
void _opu_op_mdc_mem_transfer_cue_free(Chr *) __asm__("op_mdc_mem_transfer_cue_free");
s32 _opu_func_00110C18(Chr *, s32) __asm__("func_00110C18");
s32 _opu_func_00110C00(Chr *, s32) __asm__("func_00110C00");
extern s8 D_007649A0;
extern char D_005759F8[];
extern char D_00575A28[];

s16 *opu_mimic(OpuMimicThread *th, s16 *p)
{
    ScriptSub *t = th->sub;
    OpuMimicWork *m;
    s32 i;

    switch (th->flags & 0xF000) {
    case 0: {
        i = p[1];
        t->pBC = _opu_op_malloc(th->heapAddr, i * 0x60 + 0x120);
        m = (OpuMimicWork *)t->pBC;
        m->maxParts = i;
        m->numParts = 0;
        m->state = 0;
        m->srcEntry = &owu_chr_status[_opu_opus_get_chr_status_index_by_chrno(p[2])];
        m->dstEntry = &owu_chr_status[_opu_opus_get_chr_status_index_by_chrno(p[3])];
        p += 4;
        t->bBB = 0x12;
        _opu_opus_draw_on(th->obj300, th->drawId);
        break;
    }
    case 0x1000: {
        MimicPart *parts;
        s32 idx;
        u_long128 q;

        m = (OpuMimicWork *)_opu_opus_no_get(th->obj300, t, p[1])->pBC;
        parts = m->parts;
        idx = m->numParts;
        parts[idx].modelIdx = (s32)t->v40[0];
        parts[idx].boneIdx = (s32)t->f4C;
        parts[idx].sub = t;
        __asm__ volatile("lq %0, 0x30(%1)" : "=r"(q) : "r"(t));
        __asm__ volatile("sq %0, 0x10(%1)" : : "r"(q), "r"(&parts[idx]) : "memory");
        parts[idx].posW = 0;
        m->numParts++;
        p += 2;
        break;
    }
    case 0x2000: {
        s32 buf;
        s32 nb;
        Chr *chr;

        m = (OpuMimicWork *)_opu_opus_get_osu_by_draw(0, 0, 0x12, 1)->pBC;
        chr = m->dstEntry->chr;
        _opu_Ch_TextureSetImageBase(chr, -1, 0x3C00);
        _opu_Ch_TextureSetClutBase(chr, -1, 0x2EE0);
        if (op_mdc_size_get_main((int)chr, 2, 1, 0) == 0) {
            return p + 3;
        }
        buf = (s32)_opu_func_001E4F20(0);
        if (buf == 0) {
            if (D_007649A0 == 0) {
                func_00120108(D_005759F8);
                func_002EA328(1);
            }
            func_00120108(D_00575A28);
            buf = 0x01E80000;
        }
        m->mdcBuf = buf;
        func_002A7140(buf, (s32)chr, 2, 0, 0, th->vnWork);
        _opu_op_mdc_mem_transfer_cue_free(chr);
        nb = Ch_GetNbModel(chr);
        for (i = 0; i < nb; i++) {
            m->texBases[i] = _opu_func_00110C18(chr, i);
            m->clutBases[i] = _opu_func_00110C00(chr, i);
        }
        p += 1;
        break;
    }
    }
    return p;
}

int _mm_Ch_GetMotionSpeed(void *chr) __asm__("Ch_GetMotionSpeed");
void _mm_opus_get_bone_matrix(void *m, void *chr, int bone) __asm__("opus_get_bone_matrix");
void _mm_op_unit_m(void *m) __asm__("op_unit_m");
void _mm_func_002B5978(void *dst, void *src, float s) __asm__("func_002B5978");
void _mm_op_unit_m_scale(void *m, float s) __asm__("op_unit_m_scale");
void _mm_func_002B5348(void *dst, void *m, void *rot, void *pos) __asm__("func_002B5348");
void _mm_func_002B56D8(void *dst, void *a, void *b) __asm__("func_002B56D8");
int _mm_func_00110758(void *chr) __asm__("func_00110758");
float _mm_Ch_DrawGetModelAlpha(void *chr, int n) __asm__("Ch_DrawGetModelAlpha");
void _mm_Ch_TextureSetImageBase(void *chr, int n, int v) __asm__("Ch_TextureSetImageBase");
void _mm_Ch_TextureSetClutBase(void *chr, int n, int v) __asm__("Ch_TextureSetClutBase");
void _mm_Ch_TextureLoadImage(void *chr, int n) __asm__("Ch_TextureLoadImage");
void _mm_func_0010D4D8(void *chr, int n) __asm__("func_0010D4D8");
void _mm_Ch_DrawCalcShade(void *chr, void *r, void *g, void *b) __asm__("Ch_DrawCalcShade");
void _mm_func_002B59A0(void *dst, void *src, float s) __asm__("func_002B59A0");
int _mm_Ch_GetNbModel(void *chr) __asm__("Ch_GetNbModel");
s32 _mm_func_00110C18(void *chr, int i) __asm__("func_00110C18");
s32 _mm_func_00110C00(void *chr, int i) __asm__("func_00110C00");
void _mm_opus_chara_root_m_get(void *m, void *chr) __asm__("opus_chara_root_m_get");
void _mm_opps_mdc_init_notc(void *req, void *th, void *o300, void *e, int n) __asm__("opps_mdc_init_notc");
void _mm_func_002B0DC8(void *req, void *th, void *o300, void *e, void *buf) __asm__("func_002B0DC8");
void _mm_func_002C9B78(void *md, void *req) __asm__("func_002C9B78");

#define M80 m80
/* DEBT(FAKE): plain (non-volatile) access to one of the stack-slot pointers, so the load can sit in a delay slot */
#define OPP_MIMIC_NV(x) (*(void **)&(x))

void opp_mimic(u8 *th_)
{
    /* DEBT(REG): every long-lived value is pinned to the register the original uses */
    u8 *th = th_;
    s16 buf[16];
    float pad[4];
    u8 root[0x40];
    /* DEBT(FAKE): these nine pointers live in stack slots in the original and are reloaded at every
       use; volatile reproduces the slots, their order and the reloads */
    u8 *volatile o300;
    u8 *volatile sub;
    u8 *volatile m80;
    void *volatile chr;
    void *volatile chr2;
    u8 *volatile rootp;
    u8 *volatile mdc;
    u8 *volatile p0;
    u8 *volatile t280;
    register u8 *mC0 __asm__("$23");
    register u8 *req __asm__("$22");
    u8 *w;
    register u8 *e __asm__("$16");
    u8 *p;
    register int k __asm__("$17");
    u8 *m40;
    u8 **slot;
    int i;
    int nb;
    u8 *v50;
    u8 *t2C0;
    int spd;

    {
        u8 *a;
        u8 *b;
        u8 *s0;
        a = th + 0x300;
        b = th + 0x80;
        mC0 = th + 0xC0;
        req = th + 0x100;
        s0 = *(u8 **)(th + 0x220);
        OPP_MIMIC_NV(m80) = b; /* DEBT(ORDER): plain store, lets the scheduler emit th + 0x300 first */
        sub = s0;
        o300 = a;
        w = *(u8 **)(s0 + 0xBC);
    }
    {
        register void **h0 __asm__("$2") = *(void ***)(w + 0);
        register void **h1 __asm__("$3") = *(void ***)(w + 4);
        register void *c0 __asm__("$2");
        register void *c1 __asm__("$3");
        register void *a0v __asm__("$4");
        c0 = *h0;
        chr = c0;
        a0v = c0;
        c1 = *h1;
        __asm__ volatile("" : "+r"(c1));
        chr2 = c1;
        spd = _mm_Ch_GetMotionSpeed(a0v);
    }
    if (spd != 0) {
        w[0x10] = 0;
    } else {
        w[0x10] = 1;
    }
    p = w + 0x120;
    p0 = p;
    i = 0;
    if (*(u16 *)(w + 0xE) != 0) {
        m40 = th + 0x40;
        v50 = th + 0x50;
        do {
            e = *(u8 **)p;
            if (w[0x10] != 0) {
                *(float *)(e + 0x34) = *(float *)(p + 0x1C);
            } else {
                *(float *)(p + 0x1C) = *(float *)(e + 0x34);
            }
            {
                void **h = *(void ***)w;
                u8 *a0v;
                void *a1v;
                int a2v;
                a0v = M80;
                a2v = *(u16 *)(p + 6);
                __asm__ volatile("" : "+r"(a0v), "+r"(a2v));
                a1v = *h;
                _mm_opus_get_bone_matrix(a0v, a1v, a2v);
            }
            *(volatile u_long128 *)(th + 0x70) = *(u_long128 *)(th + 0xB0);
            _mm_op_unit_m(M80);
            *(volatile u_long128 *)(th + 0xB0) = *(u_long128 *)(th + 0x70);
            __asm__ volatile("");
            _mm_func_002B5978(m40, p + 0x10, *(float *)(p + 0x1C));
            MMI_SQ_ZERO(0x50, th);
            __asm__ volatile("" : : "r"(i));
            i++;
            {
                register float c256 __asm__("$f12") = 0.00390625f;
                _mm_op_unit_m_scale(th, *(float *)(e + 0x3C) * c256);
            }
            _mm_func_002B5348(mC0, th, m40, v50);
            {
                u8 *q = p + 0x20;
                p += 0x60;
                _mm_func_002B56D8(q, M80, mC0);
            }
            {
                int c = *(u16 *)(w + 0xE);
                c = i < c;
                if (!c) break;
            }
        } while (1);
    }
    if (_mm_func_00110758(**(void ***)w) != 0) {
        return;
    }
    if (_mm_Ch_DrawGetModelAlpha(chr, -1) <= 0.0f) {
        return;
    }
    _mm_Ch_TextureSetImageBase(**(void ***)w, -1, 0x3C00);
    {
        register void **h __asm__("$3") = *(void ***)w;
        _mm_Ch_TextureSetClutBase(*h, -1, 0x2EE0);
    }
    {
        register void **h __asm__("$3") = *(void ***)w;
        _mm_Ch_TextureLoadImage(*h, -1);
    }
    _mm_func_0010D4D8(**(void ***)w, -1);
    _mm_Ch_DrawCalcShade(chr, th, th + 4, th + 8);
    *(float *)(th + 0xC) = _mm_Ch_DrawGetModelAlpha(chr, -1);
    _mm_func_002B59A0(th, th, 128.0f);
    {
        register u8 *s __asm__("$7") = sub;
        u32 v;
        VU0_LQC2_IN3(31, 1, s, th, s);
        v = 0x437F0000;
        VU0_CTC2_NI(21, v);
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
        VU0_OP("vminii.xyzw $vf31, $vf31, I");
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v, 31);
        MMI_OP2Z("ppach", v, v);
        MMI_OP2Z("ppacb", v, v);
        *(u32 *)(s + 0xC8) = v;
    }
    {
        u8 *md = *(u8 **)(w + 8);
        register u8 *r __asm__("$3");
        __asm__ volatile("" : "+r"(md));
        r = root;
        __asm__ volatile("" : "+r"(r));
        rootp = r;
        k = 15;
        mdc = md;
    }
    {
        s16 *b = &buf[15];
        for (; k >= 0; k--) {
            *b-- = 0;
        }
    }
    {
        register u8 *md __asm__("$7") = mdc;
        k = 0;
        slot = (u8 **)(md + 0x10);
        nb = _mm_Ch_GetNbModel(chr2);
    }
    for (; k < nb;) {
        e = *slot;
        slot += 4;
        {
            s32 d = _mm_func_00110C18(chr2, k) - (s32)e;
            int kk;
            __asm__ volatile("" : "+r"(d));
            kk = k;
            *(s32 *)(e + 8) = d;
            k++;
            __asm__ volatile("");
            *(s32 *)(e + 0xC) = _mm_func_00110C00(chr2, kk) - (s32)e;
        }
    }
    {
        register void *c __asm__("$5") = OPP_MIMIC_NV(chr);
        i = 0;
        _mm_opus_chara_root_m_get(rootp, c);
    }
    p = OPP_MIMIC_NV(p0);
    if (*(u16 *)(w + 0xE) != 0) {
        t280 = th + 0x280;
        t2C0 = th + 0x2C0;
        do {
            e = *(u8 **)p;
            _mm_opps_mdc_init_notc(req, th, o300, e, -1);
            i++;
            _mm_func_002B0DC8(req, th, o300, e, buf);
            {
                s32 c0 = 0x21C;
                register s32 c1 __asm__("$2") = 0x80;
                u8 *q;
                u8 *rp;
                register u8 *a0v __asm__("$4");
                *(s32 *)req = c0;
                __asm__ volatile("");
                q = p + 0x20;
                a0v = mC0;
                {
                    u8 *s = sub;
                    register s32 col __asm__("$3");
                    __asm__ volatile("");
                    rp = rootp;
                    __asm__ volatile("");
                    col = *(s32 *)(s + 0xC8);
                    req[0x4C] = c1;
                    req[0x4D] = 0;
                    *(s32 *)(req + 0x1C) = 0;
                    *(u8 **)(req + 0x20) = mC0;
                    __asm__ volatile("");
                    {
                        register u32 n __asm__("$2") = *(u16 *)(p + 4);
                        u8 *m = M80;
                        register u8 **sl __asm__("$18");
                        p += 0x60;
                        __asm__ volatile("");
                        *(s32 *)(req + 0x18) = col;
                        __asm__ volatile("");
                        n <<= 4;
                        __asm__ volatile("");
                        *(u8 **)(req + 0x2C) = m;
                        n += 0x10;
                        {
                            register u8 *md __asm__("$3") = mdc;
                            sl = (u8 **)(md + n);
                            __asm__ volatile("" : "+r"(sl));
                        }
                        _mm_func_002B56D8(a0v, rp, q);
                        _mm_func_002B56D8(mC0, t280, mC0);
                        _mm_func_002B56D8(mC0, t2C0, mC0);
                        _mm_func_002C9B78(*sl, req);
                    }
                }
            }
            {
                register int c __asm__("$3") = *(u16 *)(w + 0xE);
                c = i < c;
                if (!c) break;
            }
        } while (1);
    }
}


ResEntry *opus_mimic_check(Chr *key)
{
    ResEntry *e = &owu_chr_status[opus_get_chr_status_index(key, 0, 0)];

    if (e->key == 0x10FB) {
        return e;
    }
    if (e->key == 0x10FC) {
        return e;
    }
    if (e->key == 0x10FD) {
        return e;
    }
    if (e->key == 0x1100) {
        return e;
    }
    return 0;
}

typedef struct MimicEntry {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x1A];
    u8 mat20[0x40];
} MimicEntry;

typedef struct MimicWork {
    Chr **pp0;
    Chr **pp4;
    u8 pad8[6];
    u16 hE;
    u8 pad10[0x110];
    MimicEntry entries[1];
} MimicWork;

typedef struct MimicOsu {
    u8 pad0[0xBC];
    MimicWork *w;
} MimicOsu;

MimicOsu *opus_get_osu_by_draw(int a, int b, int c, int d);

int opus_mdc_size_get_mimic(int mode, int flag)
{
    MimicOsu *osu = opus_get_osu_by_draw(0, 0, 0x12, 1);
    MimicWork *w;
    int i;
    int total;
    Chr *chr;
    MimicEntry *e;

    if (osu == 0) {
        return 0;
    }
    w = osu->w;
    chr = *w->pp4;
    e = &w->entries[0];
    total = 0;
    for (i = 0; i < w->hE; i++, e++) {
        u32 sz = (Ch_ModelCalcSizeEffectPacket(chr, e->h4) + 0xF) & 0xFFFFFF0;
        u32 extra = 0;

        if (mode == 2) {
            extra = sz / 0x1C * 3;
            extra <<= 2;
            extra = (extra + 0xF) & 0xFFFFFF0;
        }
        total = total + sz + extra;
    }
    return total;
}

void opus_mdc_make_mimic(MdcHdr *hdr, int mode, int work)
{
    u8 *fp = (u8 *)hdr;
    MimicOsu *osu = opus_get_osu_by_draw(0, 0, 0x12, 1);
    u8 *s3;
    MimicWork *s5;
    MimicEntry *s2;
    Chr *s4;
    u8 *s1;
    int s7;
    int i;

    if (osu == 0) {
        return;
    }
    s3 = fp + 0x10;
    s5 = osu->w;
    s7 = 0;
    s2 = &s5->entries[0];
    {
        Chr *c0 = *s5->pp0;
        s4 = *s5->pp4;
        fp[6] = mode;
        *(Chr **)fp = c0;
    }
    s1 = s3 + (s5->hE << 4);
    for (i = 0; i < s5->hE; i++, s2++, s3 += 0x10, s7++) {
        u32 sz;
        u8 *next;
        if (Ch_ModelGetHide(s4, s2->h4) != 0) {
            *(u16 *)(s3 + 8) |= 1;
        }
        *(u8 **)s3 = s1;
        *(u8 **)(s3 + 4) = s2->mat20;
        sz = Ch_ModelCalcSizeEffectPacket(s4, s2->h4);
        Ch_ModelCreateEffectPacket(s4, s2->h4, s1);
        next = s1 + ((sz + 0xF) & 0xFFFFFF0);
        if (mode == 2) {
            next = op_md_vn_index(s1, next, work);
        }
        s1 = next;
    }
    *(s16 *)(fp + 4) = s7;
}

