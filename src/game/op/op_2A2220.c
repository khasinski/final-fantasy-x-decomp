/* tu_320 0x2a2220-0x2a43d8: medium; ~opu_rgba_en (config/tu_map.tsv) */
/* OP character shading, texture transfers and palette animation. */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/opus_operand.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/oef2_range.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"
#include "op_vu0.h"

void opus_chara_rgba_set(Chr *a0, int a1, s32 a2);
void opus_chara_weapon_rgba_set(Chr *a0, int a1, s32 a2);
void opus_chara_status_rgb_set(Chr *, s32);
void Ch_ModelSetAlpha(Chr *, s32, float);

/* out = the four floats at base + off, limited to 0..255, as an RGBA word. tmp is an integer scratch variable, it may be out as well. */
#if VU0_ASM
/* DEBT(REG): out is only a result, but "+r" keeps its register busy from the function start, as in the original. */
#define OPU_CLAMP_RGBA(out, base, off, tmp) \
    { \
        VU0_LQC2(31, off, base); \
        tmp = 0x437F0000U; \
        __asm__ volatile( \
            "ctc2.ni %1, $vi21\n\t" \
            "vsub.xyzw $vf30, $vf0, $vf0\n\t" \
            "vminii.xyzw $vf31, $vf31, I\n\t" \
            "vmax.xyzw $vf31, $vf31, $vf30\n\t" \
            "vftoi0.xyzw $vf31, $vf31\n\t" \
            "qmfc2.ni %0, $vf31\n\t" \
            "ppach %0, $0, %0\n\t" \
            "ppacb %0, $0, %0" \
            : "+r"(out) \
            : "r"(tmp)); \
    }
#else
#define OPU_CLAMP_RGBA(out, base, off, tmp) ((out) = vu0m_pack_rgba((const u8 *)(base) + (off)))
#endif

u16 *opu_rgba_en(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u32 is_hi = (uptr)sub > 0x01AFFFFF;
    /* DEBT(REG): Use a0 for the character table lookup and status entry. */
    register Chr **hd __asm__("$4") = owu_chr_hd;
    Chr *chr = hd[sub->characterId];
    u32 rgba;
    int tmp;
    s32 a1;
    float alpha;

    switch (flags & 0xF000) {
    case 0x0000:
        if ((flags & 0x800) == 0 && !is_hi) {
            goto set_rgb10; /* DEBT(GOTO): structured if/loop likely original */
        }
        OPU_CLAMP_RGBA(rgba, sub, 0x40, tmp);
        pc += 1;
        opus_chara_rgba_set(chr, rgba, th->inBattle);
        break;
    case 0x3000:
        tmp = opus_get_chr_status_index(chr, 0, 0);
        hd = (Chr **)owu_chr_status;
        tmp *= sizeof(OpCharacterStatus);
        hd = (Chr **)((u8 *)hd + tmp);
        OPU_CLAMP_RGBA(tmp, sub, 0x40, tmp);
        ((OpCharacterStatus *)hd)->secondaryRgba = tmp;
        /* DEBT(ORDER): Store the packed color before reloading the thread flag. */
        __asm__("");
        a1 = th->inBattle;
        goto call_rgb_set; /* DEBT(GOTO): preserve ee-gcc CFG */
    set_rgb10:
        tmp = opus_get_chr_status_index(chr, 0, 0);
        hd = (Chr **)owu_chr_status;
        tmp *= sizeof(OpCharacterStatus);
        hd = (Chr **)((u8 *)hd + tmp);
        OPU_CLAMP_RGBA(tmp, sub, 0x40, tmp);
        ((OpCharacterStatus *)hd)->primaryRgba = tmp;
        a1 = th->inBattle;
    call_rgb_set:
        opus_chara_status_rgb_set(chr, a1);
        pc += 1;
        break;
    case 0x5000:
        a1 = (s32)*OPUS_FLOAT_AT(sub, pc[1]);
        alpha = *OPUS_FLOAT_AT(sub, pc[2]);
        goto set_alpha; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1000:
        alpha = (float)pc[2];
        goto read_index; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x2000:
        alpha = *OPUS_FLOAT_AT(sub, pc[2]);
    read_index:
        a1 = pc[1];
    set_alpha:
        alpha *= 0.0078125f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        if (alpha > 1.99f) {
            alpha = 1.99f;
        }
        pc += 3;
        Ch_ModelSetAlpha(chr, a1, alpha);
        break;
    case 0x4000:
        Ch_DrawCalcShade(chr, &th->result.vectors[0].x, &th->result.vectors[0].y, &th->result.vectors[0].z);
        th->result.vectors[0].w = Ch_DrawGetModelAlpha(chr, 0);
        op_xyz_scale(th->result.values[0], th->result.values[0], 256.0f);
        OPU_CLAMP_RGBA(tmp, th, 0, tmp);
        sub->data.draw.color.word = tmp;
        pc += 1;
        break;
    case 0x6000:
        OPU_CLAMP_RGBA(rgba, sub, 0x40, tmp);
        pc += 1;
        opus_chara_weapon_rgba_set(chr, rgba, th->inBattle);
        break;
    }
    return (u16 *)pc;
}

void opus_chara_rgba_set(Chr *a0, int a1, s32 a2)
{
    float vec[0x100];
    float *vp = vec;
    int idx;
    OpCharacterStatus *st;
    int h0e;

    idx = opus_get_chr_status_index(a0, 0, 0);
    st = &owu_chr_status[idx];
    h0e = st->characterIndex;
    op_rgba_to_shade(vp, a1);
    Ch_SetShadeCol(a0, vec[0], vec[1], vec[2], 0);
    Ch_SetTransparent(a0, vec[3], 0);
    if (a2 != 0 && h0e < 0x20) {
        a0 = MsGetWeaponHandle(h0e, 0);
        if (a0 != 0) {
            Ch_SetShadeCol(a0, vec[0], vec[1], vec[2], 0);
            Ch_SetTransparent(a0, vec[3], 0);
        }
        a0 = MsGetWeaponHandle(h0e, 1);
        if (a0 != 0) {
            Ch_SetShadeCol(a0, vec[0], vec[1], vec[2], 0);
            Ch_SetTransparent(a0, vec[3], 0);
        }
    }
}

void opus_chara_weapon_rgba_set(Chr *a0, int a1, s32 a2)
{
    float vec[0x100];
    float *vp = vec;
    int idx;
    OpCharacterStatus *st;
    int h0e;
    Chr *h;

    idx = opus_get_chr_status_index(a0, 0, 0);
    st = &owu_chr_status[idx];
    h0e = st->characterIndex;
    op_rgba_to_shade(vp, a1);
    if (a2 != 0 && h0e < 0x20) {
        h = MsGetWeaponHandle(h0e, 0);
        if (h != 0) {
            Ch_SetShadeCol(h, vec[0], vec[1], vec[2], 0);
            Ch_SetTransparent(h, vec[3], 0);
        }
        h = MsGetWeaponHandle(h0e, 1);
        if (h != 0) {
            Ch_SetShadeCol(h, vec[0], vec[1], vec[2], 0);
            Ch_SetTransparent(h, vec[3], 0);
        }
    }
}

void opus_chara_status_rgb_set(Chr *a0, s32 a1)
{
    float vec[0x100];
    float *vp = vec;
    int idx;
    OpCharacterStatus *st;
    u16 h0e;

    idx = opus_get_chr_status_index(a0, 0, 0);
    st = &owu_chr_status[idx];
    h0e = st->characterIndex;
    op_status_shade(vp, st);
    Ch_SetShadeColEffect(a0, vec[0], vec[1], vec[2]);
    if (a1 != 0) {
        a0 = MsGetWeaponHandle(h0e, 0);
        if (a0 != 0) {
            Ch_SetShadeColEffect(a0, vec[0], vec[1], vec[2]);
        }
        a0 = MsGetWeaponHandle(h0e, 1);
        if (a0 != 0) {
            Ch_SetShadeColEffect(a0, vec[0], vec[1], vec[2]);
        }
    }
}

void *op_malloc(void *, int);
void Sg_LightSetDir(int, void *);
void Sg_LightSetColor(int, void *);

/* Only the color is saved for the fourth light. */
typedef struct SavedLight {
    V2Vec4 direction;
    V2Vec4 color;
} SavedLight;

u16 *opu_ffxlight(ScriptThread *o, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    OpusPool *pool = &o->pool;
    ScriptSub *t = o->sub;
    SavedLight *buf;

    switch (o->flags & 0xF000) {
    case 0x0000: {
        SavedLight *m = op_malloc(o->pool.heap, 4 * sizeof(*m));
        t->work.lights = m;
        buf = m;
        Sg_LightGetDir(0, &buf[0].direction);
        Sg_LightGetDir(1, &buf[1].direction);
        Sg_LightGetDir(2, &buf[2].direction);
        Sg_LightGetColor(0, &buf[0].color);
        Sg_LightGetColor(1, &buf[1].color);
        Sg_LightGetColor(2, &buf[2].color);
        Sg_LightGetColor(3, &buf[3].color);
        p += 1;
        break;
    }
    case 0x1000:
        buf = t->work.lights;
        Sg_LightSetDir(0, &buf[0].direction);
        Sg_LightSetDir(1, &buf[1].direction);
        Sg_LightSetDir(2, &buf[2].direction);
        Sg_LightSetColor(0, &buf[0].color);
        Sg_LightSetColor(1, &buf[1].color);
        Sg_LightSetColor(2, &buf[2].color);
        Sg_LightSetColor(3, &buf[3].color);
        op_free(o->pool.heap, t->work.ptr);
        t->work.ptr = 0;
        p += 1;
        break;
    case 0x2000:
        buf = t->work.lights;
        if (buf != 0) {
            u8 *lp[6];
            u8 *dst = (u8 *)o;
            s16 *sp = p;
            u8 *src;
            int i;

            {
                u8 *v;
                v = (u8 *)o + 0x10; lp[5] = v;
                v = (u8 *)o + 0x20; lp[0] = v;
                v = (u8 *)o + 0x30; lp[2] = v;
                v = (u8 *)o + 0x40; lp[3] = v;
                v = (u8 *)o + 0x50; lp[4] = v;
                v = (u8 *)o + 0x70; lp[1] = v;
            }
            for (i = 0; i < 4; i++) {
                if (sp[1] != 0) {
                    src = (u8 *)opus_no_get(pool, t, sp[1]);
                    op_light_from_slot(dst, t, (ScriptSub *)src);
                } else {
                    SavedLight *dst_light = (SavedLight *)sp;
                    u_long128 qv;
                    qv = buf->direction.q;
                    dst_light->direction.q = qv;
                    qv = buf->color.q;
                    dst_light->color.q = qv;
                }
                sceVu0Normalize(dst, dst);
                {
                    float f = *(float *)(src + 0x4C);
                    u32 sc1 = 0x3B800000U;
                    u32 c1;
                    op_light_blend_direction(dst, buf, f, sc1);
                    c1 = 0x3F800000U;
                    op_light_blend_color(dst, buf, c1);
                }
                sp += 1;
                dst += 0x20;
                buf++;
            }
            Sg_LightSetDir(0, (u8 *)o + 0x00);
            Sg_LightSetColor(0, lp[5]);
            Sg_LightSetDir(1, lp[0]);
            Sg_LightSetColor(1, lp[2]);
            Sg_LightSetDir(2, lp[3]);
            Sg_LightSetColor(2, lp[4]);
            Sg_LightSetColor(3, lp[1]);
        }
        p += 5;
        break;
    case 0x3000:
        opus_ffxfocus_off();
        p += 1;
        break;
    case 0x4000:
        opus_ffxfocus_free();
        p += 1;
        break;
    }
    return (u16 *)p;
}

void opus_ffxfocus_free(void) {
    if (g_OpSysFlags.hasSavedFocus) {
        Sg_EnFocus(g_OpSysFlags.savedFocus);
        g_OpSysFlags.hasSavedFocus = 0;
    }
}

void opus_ffxfocus_off(void) {
    s32 v = Sg_EnFocus(0);

    if (!g_OpSysFlags.hasSavedFocus) {
        g_OpSysFlags.savedFocus = v;
        g_OpSysFlags.hasSavedFocus = 1;
    }
}

extern s8 g_OpuTcLoadSlotMaskTable[];
extern char g_OpuTcNoBlockMonsterDebugMsg[];
extern char g_OpuTcNoBlockMonsterMsg[];

int opus_get_monster_gstex(int idx);
int opus_get_monster_gsclut(int idx);
struct Oef2Hdr;
void op_oef2_tex0_remap(struct Oef2Hdr *base, int a1, int a2, int a3, int a4);
void func_002EA328(int code);
void op_oef2_tex_clut_ovl_clear(u32 mask);

u16 *opu_tc_load(ScriptThread *o, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    int arg = p[1];
    ScriptSub *t = o->sub;
    u16 flags = o->flags;
    u32 mask = 0x80000000U;
    Oef2Hdr *src = o->pool.resources[t->resourceIndex].effect;
    int idx;

    if (flags & 0x800) {
        mask = 8;
    }

    switch (flags & 0xF000) {
    case 0x0000:
        op_oef2_tex_clut_cue_multi(src, (u16)arg, (u16)arg, mask);
        p += 2;
        break;
    case 0x1000:
        if (g_OpRuntimeState.mirror == 0 || !(g_OpDebugControls.h40 & OP_TEST_MONSTER) || (uptr)p > 0x01FFFFFFU) {
            idx = opus_get_monster_index(src);
            if (idx < 0) {
                goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (g_OpusHandlePool.textureMask.used[idx] == 0) {
                s8 used_mask = 0;
                s8 bit;
                int i;

                for (i = 0; i < 8; i++) {
                    used_mask |= g_OpusHandlePool.textureMask.used[i];
                }
                bit = g_OpuTcLoadSlotMaskTable[arg];
                for (i = 0; i < 2; i++) {
                    if ((used_mask & bit) == 0) {
                        goto found_slot; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    bit <<= 1;
                }
                goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
            found_slot:
                g_OpusHandlePool.textureMask.used[idx] = bit;
                /* the two slots of idx, addressed as entries of one flat array */
                g_OpusHandlePool.tex[0][idx * 2] = 0;
                g_OpusHandlePool.clut[0][idx * 2] = 0;
                g_OpusHandlePool.tex[0][idx * 2 + 1] = 0;
                g_OpusHandlePool.clut[0][idx * 2 + 1] = 0;
            }
        }
        p += 2;
        break;
    case 0x2000:
        if (g_OpRuntimeState.mirror == 0 || !(g_OpDebugControls.h40 & OP_TEST_MONSTER) || (uptr)p > 0x01FFFFFFU) {
            idx = opus_get_monster_index(src);
            if (idx < 0) {
                goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if ((g_OpusHandlePool.textureMask.used[idx] & 0x80) == 0) {
                int t0 = opus_get_monster_gstex(idx);
                int t1;
                Oef2Texture *tex;
                Oef2Clut *clut;
                int i;

                if (t0 == 0) {
                    goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                t1 = opus_get_monster_gsclut(idx);
                if (t1 == 0) {
                    goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                tex = op_oef2_a_get(src, 2, arg);
                clut = op_oef2_a_get(src, 3, arg);
                if (tex->relocated == 0) {
                    u32 tex_id = tex->header.halfwords[0] & 0x3FFF;
                    int a = op_oef2_tex_pos_set(tex, t0);
                    u32 clut_id = clut->address;
                    int b = op_oef2_clut_change_monster(clut, t1);
                    op_oef2_tex0_remap(src, tex_id, clut_id, a, b);
                }
                for (i = 0; i < 2; i++) {
                    if (g_OpusHandlePool.tex[idx][i] == 0) {
                        g_OpusHandlePool.tex[idx][i] = tex;
                        g_OpusHandlePool.clut[idx][i] = clut;
                        break;
                    }
                }
            }
        }
    next:
        p += 2;
        break;
    err:
        if (g_OpRuntimeState.mirror != 0) {
            DebugPrintf(g_OpuTcNoBlockMonsterDebugMsg);
            goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        DebugPrintf(g_OpuTcNoBlockMonsterMsg);
        func_002EA328(1);
    case 0x3000:
        if (op_oef2_tex_clut_cue_check(mask) != 0) {
            o->yieldTicks = 1;
        } else {
            p += 1;
        }
        break;
    case 0x4000:
        op_oef2_tex_clut_cue_multi(src, (u16)arg, (u16)p[2], mask);
        p += 3;
        break;
    case 0x5000:
        p += 2;
        op_oef2_texture_load(op_oef2_a_get(src, 2, arg), 1);
        op_oef2_clut_load(op_oef2_a_get(src, 3, arg), 1);
        break;
    case 0x6000:
        op_oef2_tex_clut_ovl_clear(mask);
        p += 1;
        break;
    }
    return (u16 *)p;
}

/* The CLUT opcode selects one of eight 16 KiB slots by palette index. */
typedef struct OpPaletteScratch {
    OpHsv hsv[512];
    u8 rgba[0x1000];
    union { Oef2Clut clut; u_long128 q; } descriptor;
    u8 pad2010[0x1FF0];
} OpPaletteScratch;

/* The byte length is u16, so a four-byte color count fits in 14 bits. */
static inline s16 opClutColorCount(const Oef2Clut *clut)
{
    return clut->size16 / sizeof(u32);
}

u16 *opu_clut_load(ScriptThread *o, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    ScriptSub *t = o->sub;
    Chr *chr = owu_chr_hd[t->characterId];
    Oef2Hdr *src = o->pool.resources[t->resourceIndex].effect;
    int n;
    u8 *x;

    switch ((s16)o->flags & 0xF000) {
    case 0:
        op_oef2_clut_load(op_oef2_a_get(src, 3, p[1]), 1);
        p += 2;
        break;
    case 0x1000:
        Ch_ClutCreate(chr);
        n = op_chara_hsv_size_get(chr);
        if (n != 0) {
            op_free(o->pool.heap, t->work.ptr);
            t->work.palette = op_malloc(o->pool.heap, n);
            op_chara_hsv_make(chr, t->work.palette);
        } else {
            t->work.palette = 0;
        }
        p += 1;
        break;
    case 0x2000:
        if (t->work.palette != 0) {
            op_chara_hsv(chr, t->work.palette, (int)t->params[1].xyz[0], (int)t->params[1].xyz[1],
                         (int)t->params[1].xyz[2], (int)t->params[0].w);
        }
        p += 1;
        break;
    case 0x5000:
        if (t->work.palette != 0) {
            OpCharacterStatus *e = &owu_chr_status[opus_get_chr_status_index(chr, 0, 0)];
            int v = e->statusFlags;

            e->statusFlags = v & ~OP_STATUS_STONE;
            op_chara_hsv(chr, t->work.palette, (int)t->params[1].xyz[0], (int)t->params[1].xyz[1],
                         (int)t->params[1].xyz[2], (int)t->params[0].w);
            e->statusFlags = v;
        }
        p += 1;
        break;
    case 0x3000:
        if (t->work.palette != 0) {
            op_free(o->pool.heap, t->work.ptr);
            t->work.ptr = 0;
        }
        Ch_ClutDispose(chr);
        p += 1;
        break;
    case 0x4000: {
        u8 *s = (u8 *)op_oef2_a_get(src, 9, p[2]);
        int i;

        x = Ch_TextureGetClutPtr(chr, p[1], &n);
        for (i = 0; i < n; i += 16) {
            *(u_long128 *)(x + i) = *(u_long128 *)(s + i);
        }
        p += 3;
        break;
    }
    case 0x6000: {
        int v = p[1];
        Oef2Clut *s;
        OpPaletteScratch *big;
        OpPaletteScratch *slot;
        void *cursor;
        Oef2Clut *clut;

        p += 2;
        s = op_oef2_a_get(src, 3, v);
        big = op_malloc(o->pool.heap, 8 * sizeof(*big));
        cursor = &big[v & 7];
        slot = cursor;
        *(u_long128 *)((u8 *)cursor + offsetof(OpPaletteScratch, descriptor)) = *(u_long128 *)s;
        op_rgb_to_hsv(slot->hsv, DISC_PTR(void, s->data), opClutColorCount(s));
        x = slot->rgba;
        op_hsv_to_rgba(x, slot->hsv, opClutColorCount(s), (int)t->params[1].xyz[0], (int)t->params[1].xyz[1],
                       (int)t->params[1].xyz[2], (int)t->params[0].w);
        cursor = (u8 *)cursor + offsetof(OpPaletteScratch, descriptor);
        clut = cursor;
        clut->data = DISC_ADDR(x);
        op_oef2_clut_load(clut, 1);
        op_free(o->pool.heap, big);
        break;
    }
    }
    return (u16 *)p;
}


u16 *opu_texture_load(ScriptThread *o, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    ScriptSub *t = o->sub;
    Oef2Hdr *src = o->pool.resources[t->resourceIndex].effect;
    Chr *chr = owu_chr_hd[t->characterId];
    int *s;
    u_long128 *d;
    int w[2];
    int n;
    int i;

    switch ((s16)o->flags & 0xF000) {
    case 0:
        op_oef2_texture_load(op_oef2_a_get(src, 2, p[1]), 1);
        p += 2;
        break;
    case 0x1000:
        op_et_tex_load_triger(1);
        p += 1;
        break;
    case 0x2000:
        op_et_tex_load_triger(0);
        p += 1;
        break;
    case 0x4000:
        s = op_oef2_a_get(src, 9, p[2]);
        d = Ch_TextureGetImagePtr(chr, p[1], &w[0], &w[1]);
        n = w[0] * w[1];
        for (i = 0; i < n; i += 16) {
            *(u_long128 *)((u8 *)d + i) = *(u_long128 *)((u8 *)s + i);
        }
        p += 3;
        break;
    case 0x5000:
        Ch_TextureAnimSetEnable(chr, 0);
        p += 1;
        break;
    }
    return (u16 *)p;
}

u16 *ope_blur(ScriptThread *c, u16 *pc) {
    ScriptSub *a;

    a = c->sub;
    switch ((s16)c->flags & 0xF000) {
    case 0:
        a->a8.h = 0;
        a->drawSelector = 7;
        pc++;
        opus_draw_on(&c->pool.slots, c->slotIndex);
        break;
    case 0x1000:
        pc++;
        opus_blur_path3(a);
        break;
    }
    return pc;
}

extern u8 *op_tex_draw_to_frame_packet(u8 *pkt, Oef2Texture *tex, int base, int test, int prio, int texelX, int texelY, int color,
                                       u8 alphaLow, u8 alphaHigh);
extern void opus_frame_grab_path3(ScriptThread *, u8 *, int);

u16 *opu_gs_etc(ScriptThread *o, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    ScriptSub *t = o->sub;

    switch ((s16)o->flags & 0xF000) {
    case 0: {
        u32 v = ((u16 *)p)[2];
        void *tex;
        u16 *q;
        u16 lo;
        u16 hi;

        if (v & 0x8000) {
            v = (v & 0x3FFF) + 0x1A00;
        }
        tex = op_oef2_a_get(o->pool.resources[t->resourceIndex].effect, 2, p[1]);
        q = (u16 *)((u8 *)p + ((u16 *)p)[3]);
        lo = q[0];
        hi = q[1];
        o->pool.packetCursor = op_tex_draw_to_frame_packet(o->pool.packetCursor, tex, v, (hi << 16) | lo, p[4],
                                                  (int)t->params[1].xyz[0], (int)t->params[1].xyz[1],
                                                  t->data.draw.color.word, t->data.draw.mode.alpha.low, t->data.draw.mode.alpha.high);
        p += 5;
        break;
    }
    case 0x1000:
        opus_frame_grab_path3(o, (u8 *)t, p[1]);
        p += 2;
        break;
    case 0x2000:
        op_frame_clear();
        p += 1;
        break;
    case 0x3000:
        op_zbuf_fill(0);
        opus_ffxfocus_off();
        p += 1;
        break;
    case 0x6000:
        /* DEBT(CAST): The direct entry takes only arg0 and ignores the extra EE argument register. */
        op_func_final_set((OpTimedHandler)op_zbuf_fill, 0, 0, 1);
        p += 1;
        break;
    case 0x7000:
        op_zbuf_fill((int)*OPUS_FLOAT_AT(t, p[1]) << 8);
        p += 2;
        break;
    case 0x4000:
        op_gs_loadImage((const OpImageTransfer *)&p[2], (u8 *)((uptr)p[1] << 16));
        p += 9;
        break;
    case 0x5000:
        op_gs_store((const OpImageTransfer *)&p[2], (u_long128 *)((uptr)p[1] << 16));
        p += 9;
        break;
    }
    return (u16 *)p;
}


/* DEBT(ORDER)/DEBT(REG): the original builds this GS packet with every value in a fixed register and the stores
 * interleaved by hand-scheduled constants; B() pins a value and keeps the statement order (it emits nothing). */
#define A38_B(x) __asm__ volatile("" : "+r"(x))
#define A38_S() __asm__("")
#define A38_FTOI(r, off) \
    r = *(u32 *)(t + off); \
    VU0_FTOI0_INPLACE(r)
#define A38_Q(off) (*(u64 *)((u8 *)p + (off)))
#define A38_W(off) (*(u32 *)((u8 *)p + (off)))
#define A38_F(off) (*(float *)((u8 *)p + (off)))
#define A38_T(off) (*(u_long128 *)((u8 *)p + (off)))

void opus_frame_grab_path3(ScriptThread *p, u8 *t, int flag)
{
    GsEnvPacket *g = &g_GsEnvInitPacket;
    u16 fba;
    u64 q2;
    s32 r2;
    s32 r3;
    /* DEBT(REG): Keep q4 in $4 through the GS packet stores. */
    register u64 q4 __asm__("$4");
    /* DEBT(REG): Keep r4 in $4 through the GS packet stores. */
    register s32 r4 __asm__("$4");
    /* DEBT(REG): Keep r5 in $5 through the GS packet stores. */
    register s32 r5 __asm__("$5");
    s32 r6;
    u64 q7;
    /* DEBT(REG): Keep r8 in $8 through the GS packet stores. */
    register s32 r8 __asm__("$8");
    s32 r9;
    u64 q10;
    s32 r11;
    s32 r12;
    /* DEBT(REG): Keep r13 in $13 through the GS packet stores. */
    register s32 r13 __asm__("$13");
    /* DEBT(REG): Keep r14 in $14 through the GS packet stores. */
    register s32 r14 __asm__("$14");
    /* DEBT(REG): Keep r15 in $15 through the GS packet stores. */
    register s32 r15 __asm__("$15");
    /* DEBT(REG): Keep e in $16 through the GS packet stores. */
    register u64 e __asm__("$16");
    float f0;
    float f1;
    u_long128 t2;
    /* DEBT(REG): Keep t3 in $3 through the GS packet stores. */
    register u_long128 t3 __asm__("$3");

    fba = g->frame.ad.data & 0x1FF;
    if (flag == 0) {
        if (fba != 0) {
            fba = 0xD00;
        }
    } else {
        if (fba != 0) {
            fba = 0;
        } else {
            fba = 0xD00;
        }
    }
    q2 = 0x9000000000000001UL;
    q4 = 0x264020000UL;
    A38_Q(0x10) = q2;
    q4 = fba | q4;
    A38_B(q4);
    r5 = 5;
    A38_B(r5);
    r2 = 0xD;
    A38_FTOI(r6, 0x34);
    A38_Q(0x30) = r5;
    A38_Q(0x60) = q4;
    A38_S();
    r6 = r6 * r2;
    r3 = 0x3F;
    A38_B(r3);
    q7 = 8;
    A38_B(q7);
    r8 = 0x30003;
    A38_B(r8);
    r9 = 0x47;
    A38_B(r9);
    q10 = 0xA0800D0;
    A38_B(q10);
    r11 = 0x4C;
    A38_B(r11);
    r12 = 6;
    A38_B(r12);
    e = 0xEEEEEEEEEEUL;
    A38_B(e);
    A38_Q(0x28) = r3;
    r2 = 0x8000;
    A38_Q(0x38) = q7;
    A38_FTOI(r5, 0x90);
    A38_Q(0x40) = r8;
    A38_S();
    A38_FTOI(r4, 0x94);
    A38_Q(0x48) = r9;
    r5 += r2;
    A38_B(r5);
    A38_Q(0x50) = q10;
    r4 += r2;
    A38_B(r4);
    A38_Q(0x58) = r11;
    r14 = 0x3B;
    A38_B(r14);
    A38_Q(0x68) = r12;
    A38_FTOI(r3, 0x30);
    A38_Q(0x18) = e;
    A38_S();
    r3 <<= 4;
    A38_Q(0x20) = 0;
    r15 = r5 - r3;
    f0 = 1.0f;
    /* DEBT(ORDER): Keep f0 live here to preserve instruction scheduling. */
    __asm__("" :  : "f"(f0));
    r12 = 0x42;
    A38_B(r12);
    r2 = t[0xCB];
    r13 = 1;
    A38_B(r13);
    A38_Q(0x78) = r14;
    r11 = 0x14;
    A38_B(r11);
    A38_Q(0x70) = r2;
    q10 = 0x019F000001FF0000UL;
    A38_B(q10);
    f1 = 0.8125f;
    r9 = 0x40;
    A38_B(r9);
    r2 = t[0xC2];
    q7 = 0x502B400000000001UL;
    A38_B(q7);
    r8 = 0x42412;
    A38_B(r8);
    r14 = r4 - r6;
    A38_W(0x80) = r2;
    r5 += r3;
    A38_B(r5);
    r4 += r6;
    r3 = 1;
    A38_B(r3);
    r2 = t[0xC3];
    A38_W(0x88) = r12;
    A38_W(0x84) = r2;
    A38_Q(0x90) = r13;
    A38_S();
    A38_Q(0x98) = r11;
    A38_Q(0xA0) = q10;
    A38_Q(0xA8) = r9;
    A38_Q(0xB0) = q7;
    A38_Q(0xB8) = r8;
    A38_S();
    A38_F(0xF4) = f1;
    A38_F(0xF8) = f0;
    A38_W(0xE0) = r15;
    A38_S();
    A38_F(0xC8) = f0;
    A38_S();
    A38_F(0xF0) = f0;
    A38_W(0xC0) = 0;
    A38_W(0xC4) = 0;
    A38_S();
    A38_W(0xE4) = r14;
    A38_W(0x100) = r5;
    A38_W(0x104) = r4;
    A38_S();
    A38_W(0x108) = r3;
    A38_S();
    A38_W(0xE8) = r3;
    A38_W(0xEC) = 0;
    A38_W(0x10C) = 0;
    r2 = *(u32 *)(t + 0xC8);
    MMI_EXPAND_U8X4_SQ(p, 0xD0, r2);
    t3 = g->frame.quad;
    q2 = 0x5000000000008001UL;
    A38_Q(0x110) = q2;
    A38_S();
    r6 = 0x70000016;
    A38_B(r6);
    A38_T(0x130) = t3;
    {
        int z0;
        int z1;
        z0 = 0;
        A38_B(z0);
        A38_Q(8) = 0;
        z1 = 0;
        A38_B(z1);
        t2 = g->test.quad;
        A38_Q(0x118) = e;
        A38_T(0x120) = t2;
        A38_S();
        A38_Q(0) = r6;
        t2 = g->tex1.quad;
        A38_T(0x140) = t2;
        t3 = g->scissor.quad;
        A38_T(0x150) = t3;
        t2 = g->texa.quad;
        A38_T(0x160) = t2;
        sceGsSyncPath(z0, z1);
    }
    sceDmaSend(g_OpDmaGif, (void *)((sptr)p - (s32)0x80000000));
    sceGsSyncPath(0, 0);
}


void op_frame_clear(void) {
    op_frame_fill_rgb(0, 0);
}

s32 op_chara_hsv_size_get(Chr *a) {
    s32 total = 0;
    s32 n = Ch_ClutGetNb(a);
    s32 i;

    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        total += Ch_ClutGetSize(a, i) * sizeof(OpHsv);
    }
    total = (total + 0xF) & 0xFFFFFFF0;
    if (total != 0) {
        return total + sizeof(OpPaletteSnapshot);
    }
    return 0;
}

void op_chara_hsv_make(Chr *chr, OpPaletteSnapshot *buf)
{
    int n;
    OpHsv *dst;
    int i;
    int len;

    if (op_get_chr_status_stone(chr) == 0) {
        dst = buf->colors;
        buf->paletteCount = n = Ch_ClutGetNb(chr);
        for (i = 0; i < n; i++) {
            buf->colorCount[i] = len = Ch_ClutGetSize(chr, i);
            if (len != 0) {
                dst = op_rgb_to_hsv(dst, Ch_ClutGetOrgPtr(chr, i), len);
            }
        }
    }
}

void op_chara_hsv(Chr *chr, OpPaletteSnapshot *buf, int a, int b, int c, int d)
{
    OpHsv *src;
    int n;
    int i;
    int len;

    if (op_get_chr_status_stone(chr) == 0) {
        n = buf->paletteCount;
        src = buf->colors;
        for (i = 0; i < n; i++) {
            len = buf->colorCount[i];
            if (len != 0) {
                src = op_hsv_to_rgba(Ch_ClutGetPtr(chr, i), src, len, a, b, c, d);
            }
        }
    }
}

void op_map_hsv(u32 *dst, const u32 *src, int count, int hue, int saturation, int value, int blend)
{
    enum { blockColors = 256 };
    u32 *d;
    const u32 *s;
    OpHsv *buf;
    int n;

    buf = op_spr_alloc(blockColors * sizeof(*buf));
    d = dst;
    s = src;
    n = count / blockColors;
    while (n > 0) {
        op_rgb_to_hsv(buf, s, blockColors);
        s += blockColors;
        op_hsv_to_rgba(d, buf, blockColors, hue, saturation, value, blend);
        d += blockColors;
        n--;
    }
    n = count / blockColors;
    if (count == n * blockColors) {
        op_rgb_to_hsv(buf, s, 0);
        op_hsv_to_rgba(d, buf, 0, hue, saturation, value, blend);
    }
    op_spr_free(blockColors * sizeof(*buf));
}

OpHsv *op_rgb_to_hsv(OpHsv *out, const void *src, long n)
{
    const u8 *in = src;
    int r, g, b;
    int max, min, d;
    int h, s;

    for (; n > 0; n--) {
        if (*(const u32 *)in == 0) {
            *(u64 *)out = 0;
        } else {
            r = in[0];
            g = in[1];
            b = in[2];
            if (r >= g) {
                max = r;
            } else {
                max = g;
            }
            if (r <= g) {
                min = r;
            } else {
                min = g;
            }
            if (max < b) {
                max = b;
            }
            if (b < min) {
                min = b;
            }
            d = max - min;
            if (d == 0) {
                s = 0;
                h = 0;
            } else {
                if (max == 0) {
                    s = 0;
                } else {
                    s = (d << 8) / max;
                }
                if (r == max) {
                    h = ((g - b) << 7) / d;
                } else if (g == max) {
                    h = ((b - r) << 7) / d + 0x100;
                } else {
                    h = ((r - g) << 7) / d + 0x200;
                }
            }
            out->h = h;
            out->s = s;
            out->v = max;
            out->a = in[3];
        }
        in += 4;
        out++;
    }
    return out;
}

OpHsv *op_hsv_to_rgba(void *rgba, OpHsv *src, long n, int hue_deg, int saturation, int value, int blendAmount)
{
    u8 *dst = rgba;
    long r, g, b;
    long s_ofs = saturation;
    long v_ofs = value;
    long blend = blendAmount;
    long target_h = (int)((float)hue_deg / (16.0f / 3.0f)) % 0x300;

    if (blend > 0x100) {
        blend = 0x100;
    } else if (blend < 0) {
        blend = 0;
    }

    for (; n > 0; n--, dst += 4, src++) {
        if (*(u64 *)src == 0) {
            *(u32 *)dst = 0;
        } else {
            long h = src->h;
            long s;
            long v;
            long hi;
            long f;
            long p;
            long q;
            long t;

            if (h < target_h) {
                p = target_h - h;
                if (p >= 0x180) {
                    h += 0x300;
                }
            } else {
                p = h - target_h;
                if (p >= 0x180) {
                    target_h += 0x300;
                }
            }

            h += ((target_h - h) * blend) / 256;
            if (h >= 0x300) {
                h -= 0x300;
            } else if (h < 0) {
                h += 0x300;
            }

            s = src->s + s_ofs;
            if (s > 0x100) {
                s = 0x100;
            } else if (s < 0) {
                s = 0;
            }

            v = src->v + v_ofs;
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }

            hi = h / 128;
            f = h - (hi << 7);
            p = (v * (0x100 - s)) / 256;
            q = (v * (0x8000 - s * f)) / 32768;
            t = (v * (0x8000 - s * (0x80 - f))) / 32768;

            if (hi == 0) {
                r = v;
                g = t;
                b = p;
            } else if (hi == 1) {
                r = q;
                g = v;
                b = p;
            } else if (hi == 2) {
                r = p;
                g = v;
                b = t;
            } else if (hi == 3) {
                r = p;
                g = q;
                b = v;
            } else if (hi == 4) {
                r = t;
                g = p;
                b = v;
            } else if (hi == 5) {
                r = v;
                g = p;
                b = q;
            }

            dst[0] = r;
            dst[1] = g;
            dst[2] = b;
            dst[3] = src->a;
        }
    }
    return src;
}

void op_oef2_tex0_get_thunk(Oef2Hdr *a, s16 b, Oef2TextureCopy *out) {
    op_oef2_tex0_get(a, b, out);
}

void opus_all_clut_dispose(void) {
    s32 i;

    for (i = 0; i < 0xD0; i++) {
        if (owu_chr_status[i].chr != 0) {
            Ch_ClutDispose(owu_chr_status[i].chr);
        }
    }
}

u16 *opu_local_link(ScriptThread *o, u16 *p)
{
    ScriptSub *t = o->sub;

    switch ((s16)o->flags & 0xF000) { /* DEBT(TYPE): preserve the signed halfword load for this opcode. */
    case 0:
        t->control.local.id = p[1];
        t->matrixFlags &= ~OPUS_ALT_MATRIX;
        break;
    case 0x1000:
        t->control.local.id = p[1];
        t->matrixFlags |= OPUS_ALT_MATRIX;
        break;
    }
    return p + 2;
}
