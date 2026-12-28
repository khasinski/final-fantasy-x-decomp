/* tu_320 0x2a2220-0x2a43d8: medium; ~opu_rgba_en (config/tu_map.tsv) */
/* Commands of the effect script interpreter (Opus) for color, light, textures and the screen. They set the shade
 * color and alpha of a character and its weapons, change and restore the scene lights, load textures and palettes,
 * start a blur, copy the frame buffer and fill the Z buffer. The HSV functions shift the hue, saturation and value of
 * a character's palettes; yi_18B680.c uses them for map palettes too. */
#include "ffx/gs_regs.h"
#include "common.h"
#include "ffx/op_debug.h"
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
#include "opp_vu0.h"
#include "opu/opu_vu0.h"

void opus_chara_weapon_rgba_set(Chr *chr, int rgba, s32 inBattle);
void Ch_ModelSetAlpha(Chr *chr, s32 index, float alpha);

u16 *opu_rgba_en(ScriptThread *th, u16 *instruction)
{
#ifdef FFX_OP_PRE_US
    /* DEBT(REG): The shorter switch keeps pc in s1, including the alpha operands. */
    register s16 *pc __asm__("$17") = (s16 *)instruction;
#else
    s16 *pc = (s16 *)instruction;
#endif
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u32 inOverlay = (uptr)sub > 0x01AFFFFF;
    /* DEBT(REG): Use a0 for the character table lookup and status entry. */
    register Chr **hd __asm__("$4") = owu_chr_hd;
    Chr *chr = hd[sub->characterId];
    u32 rgba;
    int tmp;
    s32 a1;
    float alpha;

    switch (flags & 0xF000) {
    case 0x0000:
        if ((flags & 0x800) == 0 && !inOverlay) {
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
#ifdef FFX_OP_PRE_US
        __asm__("" : "+r"(pc));
#endif
        a1 = (s32)*OPUS_FLOAT_AT(sub, pc[1]);
        alpha = *OPUS_FLOAT_AT(sub, pc[2]);
        goto set_alpha; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x1000:
#ifdef FFX_OP_PRE_US
        __asm__("" : "+r"(pc));
#endif
        alpha = (float)pc[2];
        goto read_index; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x2000:
#ifdef FFX_OP_PRE_US
        __asm__("" : "+r"(pc));
#endif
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
#ifndef FFX_OP_PRE_US
    case 0x6000:
        OPU_CLAMP_RGBA(rgba, sub, 0x40, tmp);
        pc += 1;
        opus_chara_weapon_rgba_set(chr, rgba, th->inBattle);
        break;
#endif
    }
    return (u16 *)pc;
}

void opus_chara_rgba_set(Chr *chr, int rgba, s32 inBattle)
{
    float shade[0x100];
    float *shadeOut = shade;
    int index;
    OpCharacterStatus *status;
    int characterIndex;

    index = opus_get_chr_status_index(chr, 0, 0);
    status = &owu_chr_status[index];
    characterIndex = status->characterIndex;
    op_rgba_to_shade(shadeOut, rgba);
    Ch_SetShadeCol(chr, shade[0], shade[1], shade[2], 0);
    Ch_SetTransparent(chr, shade[3], 0);
    if (inBattle != 0 && characterIndex < OP_BATTLE_HANDLES) {
        chr = MsGetWeaponHandle(characterIndex, 0);
        if (chr != 0) {
            Ch_SetShadeCol(chr, shade[0], shade[1], shade[2], 0);
            Ch_SetTransparent(chr, shade[3], 0);
        }
        chr = MsGetWeaponHandle(characterIndex, 1);
        if (chr != 0) {
            Ch_SetShadeCol(chr, shade[0], shade[1], shade[2], 0);
            Ch_SetTransparent(chr, shade[3], 0);
        }
    }
}

#ifndef FFX_OP_PRE_US
void opus_chara_weapon_rgba_set(Chr *chr, int rgba, s32 inBattle)
{
    float shade[0x100];
    float *shadeOut = shade;
    int index;
    OpCharacterStatus *status;
    int characterIndex;
    Chr *weapon;

    index = opus_get_chr_status_index(chr, 0, 0);
    status = &owu_chr_status[index];
    characterIndex = status->characterIndex;
    op_rgba_to_shade(shadeOut, rgba);
    if (inBattle != 0 && characterIndex < OP_BATTLE_HANDLES) {
        weapon = MsGetWeaponHandle(characterIndex, 0);
        if (weapon != 0) {
            Ch_SetShadeCol(weapon, shade[0], shade[1], shade[2], 0);
            Ch_SetTransparent(weapon, shade[3], 0);
        }
        weapon = MsGetWeaponHandle(characterIndex, 1);
        if (weapon != 0) {
            Ch_SetShadeCol(weapon, shade[0], shade[1], shade[2], 0);
            Ch_SetTransparent(weapon, shade[3], 0);
        }
    }
}
#endif

void opus_chara_status_rgb_set(Chr *chr, s32 inBattle)
{
    float shade[0x100];
    float *shadeOut = shade;
    int index;
    OpCharacterStatus *status;
    u16 characterIndex;

    index = opus_get_chr_status_index(chr, 0, 0);
    status = &owu_chr_status[index];
    characterIndex = status->characterIndex;
    op_status_shade(shadeOut, status);
    Ch_SetShadeColEffect(chr, shade[0], shade[1], shade[2]);
    if (inBattle != 0) {
        chr = MsGetWeaponHandle(characterIndex, 0);
        if (chr != 0) {
            Ch_SetShadeColEffect(chr, shade[0], shade[1], shade[2]);
        }
        chr = MsGetWeaponHandle(characterIndex, 1);
        if (chr != 0) {
            Ch_SetShadeColEffect(chr, shade[0], shade[1], shade[2]);
        }
    }
}

void *op_malloc(void *heap, int size);
void Sg_LightSetDir(int index, void *direction);
void Sg_LightSetColor(int index, void *color);

/* Only the color is saved for the fourth light. */
typedef struct SavedLight {
    V2Vec4 direction;
    V2Vec4 color;
} SavedLight;

u16 *opu_ffxlight(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    SavedLight *saved;

    switch (th->flags & 0xF000) {
    case 0x0000: {
        SavedLight *lights = op_malloc(th->pool.heap, 4 * sizeof(*lights));
        sub->work.lights = lights;
        saved = lights;
        Sg_LightGetDir(0, &saved[0].direction);
        Sg_LightGetDir(1, &saved[1].direction);
        Sg_LightGetDir(2, &saved[2].direction);
        Sg_LightGetColor(0, &saved[0].color);
        Sg_LightGetColor(1, &saved[1].color);
        Sg_LightGetColor(2, &saved[2].color);
        Sg_LightGetColor(3, &saved[3].color);
        pc += 1;
        break;
    }
    case 0x1000:
        saved = sub->work.lights;
        Sg_LightSetDir(0, &saved[0].direction);
        Sg_LightSetDir(1, &saved[1].direction);
        Sg_LightSetDir(2, &saved[2].direction);
        Sg_LightSetColor(0, &saved[0].color);
        Sg_LightSetColor(1, &saved[1].color);
        Sg_LightSetColor(2, &saved[2].color);
        Sg_LightSetColor(3, &saved[3].color);
        op_free(th->pool.heap, sub->work.ptr);
        sub->work.ptr = 0;
        pc += 1;
        break;
    case 0x2000:
        saved = sub->work.lights;
        if (saved != 0) {
            /* The four current lights are built over the start of the thread. */
            SavedLight *current = (SavedLight *)th;
            V2Vec4 *parts[6];
            SavedLight *dst = current;
            s16 *operand = pc;
            ScriptSub *src;
            int i;

            {
                V2Vec4 *part;
                part = &current[0].color; parts[5] = part;
                part = &current[1].direction; parts[0] = part;
                part = &current[1].color; parts[2] = part;
                part = &current[2].direction; parts[3] = part;
                part = &current[2].color; parts[4] = part;
                part = &current[3].color; parts[1] = part;
            }
            for (i = 0; i < 4; i++) {
                if (operand[1] != 0) {
                    src = opus_no_get(pool, sub, operand[1]);
                    op_light_from_slot(dst, sub, src);
                } else {
                    SavedLight *dst_light = (SavedLight *)operand;
                    u_long128 qv;
                    qv = saved->direction.q;
                    dst_light->direction.q = qv;
                    qv = saved->color.q;
                    dst_light->color.q = qv;
                }
                sceVu0Normalize(dst->direction.f, dst->direction.f);
                {
                    float blend = src->params[1].w;
                    u32 scale = 0x3B800000U; /* 1.0f / 256.0f */
                    u32 limit;
                    op_light_blend_direction(dst, saved, blend, scale);
                    limit = 0x3F800000U; /* 1.0f */
                    op_light_blend_color(dst, saved, limit);
                }
                operand += 1;
                dst++;
                saved++;
            }
            Sg_LightSetDir(0, &current[0].direction);
            Sg_LightSetColor(0, parts[5]);
            Sg_LightSetDir(1, parts[0]);
            Sg_LightSetColor(1, parts[2]);
            Sg_LightSetDir(2, parts[3]);
            Sg_LightSetColor(2, parts[4]);
            Sg_LightSetColor(3, parts[1]);
        }
        pc += 5;
        break;
    case 0x3000:
        opus_ffxfocus_off();
        pc += 1;
        break;
    case 0x4000:
        opus_ffxfocus_free();
        pc += 1;
        break;
    }
    return (u16 *)pc;
}

void opus_ffxfocus_free(void) {
    if (g_OpSysFlags.hasSavedFocus) {
        Sg_EnFocus(g_OpSysFlags.savedFocus);
        g_OpSysFlags.hasSavedFocus = 0;
    }
}

void opus_ffxfocus_off(void) {
    s32 previous = Sg_EnFocus(0);

    if (!g_OpSysFlags.hasSavedFocus) {
        g_OpSysFlags.savedFocus = previous;
        g_OpSysFlags.hasSavedFocus = 1;
    }
}

extern s8 g_OpuTcLoadSlotMaskTable[];
extern char g_OpuTcNoBlockMonsterDebugMsg[];
extern char g_OpuTcNoBlockMonsterMsg[];

int opus_get_monster_gstex(int idx);
int opus_get_monster_gsclut(int idx);
struct Oef2Hdr;
void op_oef2_tex0_remap(struct Oef2Hdr *base, u16 oldTexture, u16 oldClut, u16 newTexture, u16 newClut);
void func_002EA328(int code);
void op_oef2_tex_clut_ovl_clear(u32 mask);

u16 *opu_tc_load(ScriptThread *th, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    int arg = p[1];
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u32 mask = 0x80000000U;
    Oef2Hdr *effect = th->pool.resources[sub->resourceIndex].effect;
    int idx;

    if (flags & 0x800) {
        mask = 8;
    }

    switch (flags & 0xF000) {
    case 0x0000:
        op_oef2_tex_clut_cue_multi(effect, (u16)arg, (u16)arg, mask);
        p += 2;
        break;
    case 0x1000:
        if (g_OpRuntimeState.mirror == 0 || !(g_OpDebugControls.resourceMask & OP_TEST_MONSTER) || (uptr)p > 0x01FFFFFFU) {
            idx = opus_get_monster_index(effect);
            if (idx < 0) {
                goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (g_OpusHandlePool.textureMask.used[idx] == 0) {
                s8 usedSlots = 0;
                s8 bit;
                int taken;
                int i;

                for (i = 0; i < 8; i++) {
                    usedSlots |= g_OpusHandlePool.textureMask.used[i];
                }
                bit = g_OpuTcLoadSlotMaskTable[arg];
                i = 0;
                do {
                    taken = usedSlots & bit;
                    if (taken == 0) {
                        break;
                    }
                    bit <<= 1;
                    i++;
                } while (i < 2);
                if (taken != 0) {
                    goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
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
        if (g_OpRuntimeState.mirror == 0 || !(g_OpDebugControls.resourceMask & OP_TEST_MONSTER) || (uptr)p > 0x01FFFFFFU) {
            idx = opus_get_monster_index(effect);
            if (idx < 0) {
                goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if ((g_OpusHandlePool.textureMask.used[idx] & 0x80) == 0) {
                int texturePage = opus_get_monster_gstex(idx);
                int clutPage;
                Oef2Texture *tex;
                Oef2Clut *clut;
                int i;

                if (texturePage == 0) {
                    goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                clutPage = opus_get_monster_gsclut(idx);
                if (clutPage == 0) {
                    goto err; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                tex = op_oef2_a_get(effect, 2, arg);
                clut = op_oef2_a_get(effect, 3, arg);
                if (tex->relocated == 0) {
                    u16 oldTexture = tex->header.halfwords[0] & 0x3FFF;
                    u16 newTexture = op_oef2_tex_pos_set(tex, texturePage);
                    u16 oldClut = clut->address;
                    u16 newClut = op_oef2_clut_change_monster(clut, clutPage);
                    op_oef2_tex0_remap(effect, oldTexture, oldClut, newTexture, newClut);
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
            OpDebugPrintf(g_OpuTcNoBlockMonsterDebugMsg);
            goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        OpDebugPrintf(g_OpuTcNoBlockMonsterMsg);
        func_002EA328(1);
    case 0x3000:
        if (op_oef2_tex_clut_cue_check(mask) != 0) {
            th->yieldTicks = 1;
        } else {
            p += 1;
        }
        break;
    case 0x4000:
        op_oef2_tex_clut_cue_multi(effect, (u16)arg, (u16)p[2], mask);
        p += 3;
        break;
    case 0x5000:
        p += 2;
        op_oef2_texture_load(op_oef2_a_get(effect, 2, arg), 1);
        op_oef2_clut_load(op_oef2_a_get(effect, 3, arg), 1);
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

u16 *opu_clut_load(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    Chr *chr = owu_chr_hd[sub->characterId];
    Oef2Hdr *effect = th->pool.resources[sub->resourceIndex].effect;
    int size;
    u8 *pixels;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        op_oef2_clut_load(op_oef2_a_get(effect, 3, pc[1]), 1);
        pc += 2;
        break;
    case 0x1000:
        Ch_ClutCreate(chr);
        size = op_chara_hsv_size_get(chr);
        if (size != 0) {
            op_free(th->pool.heap, sub->work.ptr);
            sub->work.palette = op_malloc(th->pool.heap, size);
            op_chara_hsv_make(chr, sub->work.palette);
        } else {
            sub->work.palette = 0;
        }
        pc += 1;
        break;
    case 0x2000:
        if (sub->work.palette != 0) {
            op_chara_hsv(chr, sub->work.palette, (int)sub->params[1].xyz[0], (int)sub->params[1].xyz[1],
                         (int)sub->params[1].xyz[2], (int)sub->params[0].w);
        }
        pc += 1;
        break;
    case 0x5000:
        if (sub->work.palette != 0) {
            OpCharacterStatus *status = &owu_chr_status[opus_get_chr_status_index(chr, 0, 0)];
            int value = status->statusFlags;

            status->statusFlags = value & ~OP_STATUS_STONE;
            op_chara_hsv(chr, sub->work.palette, (int)sub->params[1].xyz[0], (int)sub->params[1].xyz[1],
                         (int)sub->params[1].xyz[2], (int)sub->params[0].w);
            status->statusFlags = value;
        }
        pc += 1;
        break;
    case 0x3000:
        if (sub->work.palette != 0) {
            op_free(th->pool.heap, sub->work.ptr);
            sub->work.ptr = 0;
        }
        Ch_ClutDispose(chr);
        pc += 1;
        break;
    case 0x4000: {
        u8 *source = (u8 *)op_oef2_a_get(effect, 9, pc[2]);
        int i;

        pixels = Ch_TextureGetClutPtr(chr, pc[1], &size);
        for (i = 0; i < size; i += 16) {
            *(u_long128 *)(pixels + i) = *(u_long128 *)(source + i);
        }
        pc += 3;
        break;
    }
#ifndef FFX_OP_EARLY
    case 0x6000: {
        int value = pc[1];
        Oef2Clut *source;
        OpPaletteScratch *buffers;
        OpPaletteScratch *slot;
        void *cursor;
        Oef2Clut *clut;

        pc += 2;
        source = op_oef2_a_get(effect, 3, value);
        buffers = op_malloc(th->pool.heap, 8 * sizeof(*buffers));
        cursor = &buffers[value & 7];
        slot = cursor;
        *(u_long128 *)((u8 *)cursor + offsetof(OpPaletteScratch, descriptor)) = *(u_long128 *)source;
        op_rgb_to_hsv(slot->hsv, DISC_PTR(void, source->data), opClutColorCount(source));
        pixels = slot->rgba;
        op_hsv_to_rgba(pixels, slot->hsv, opClutColorCount(source), (int)sub->params[1].xyz[0], (int)sub->params[1].xyz[1],
                       (int)sub->params[1].xyz[2], (int)sub->params[0].w);
        cursor = (u8 *)cursor + offsetof(OpPaletteScratch, descriptor);
        clut = cursor;
        clut->data = DISC_ADDR(pixels);
        op_oef2_clut_load(clut, 1);
        op_free(th->pool.heap, buffers);
        break;
    }
#endif
    }
    return (u16 *)pc;
}


u16 *opu_texture_load(ScriptThread *th, u16 *instruction)
{
    s16 *pc = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    Oef2Hdr *effect = th->pool.resources[sub->resourceIndex].effect;
    Chr *chr = owu_chr_hd[sub->characterId];
    int *source;
    u_long128 *image;
    int extent[2];
    int size;
    int i;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        op_oef2_texture_load(op_oef2_a_get(effect, 2, pc[1]), 1);
        pc += 2;
        break;
    case 0x1000:
        op_et_tex_load_triger(1);
        pc += 1;
        break;
    case 0x2000:
        op_et_tex_load_triger(0);
        pc += 1;
        break;
    case 0x4000:
        source = op_oef2_a_get(effect, 9, pc[2]);
        image = Ch_TextureGetImagePtr(chr, pc[1], &extent[0], &extent[1]);
        size = extent[0] * extent[1];
        for (i = 0; i < size; i += 16) {
            *(u_long128 *)((u8 *)image + i) = *(u_long128 *)((u8 *)source + i);
        }
        pc += 3;
        break;
    case 0x5000:
        Ch_TextureAnimSetEnable(chr, 0);
        pc += 1;
        break;
    }
    return (u16 *)pc;
}

u16 *ope_blur(ScriptThread *th, u16 *pc) {
    ScriptSub *sub;

    sub = th->sub;
    switch ((s16)th->flags & 0xF000) {
    case 0:
        sub->a8.h = 0;
        sub->drawSelector = 7;
        pc++;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    case 0x1000:
        pc++;
        opus_blur_path3(sub);
        break;
    }
    return pc;
}

extern u8 *op_tex_draw_to_frame_packet(u8 *pkt, Oef2Texture *tex, int base, int test, int prio, int texelX, int texelY, int color,
                                       u8 alphaLow, u8 alphaHigh);
extern void opus_frame_grab_path3(ScriptThread *, u8 *, int);

#ifdef FFX_TARGET_INTL
void op_filter_frame(void *arg, void *unused);
#endif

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
        /* The handler takes only the first of the two arguments that op_func_final_set passes on, as an integer: depth 0. */
        op_func_final_set((OpTimedHandler)op_zbuf_fill, 0, 0, 1);
        p += 1;
        break;
    case 0x7000:
        op_zbuf_fill((int)*OPUS_FLOAT_AT(t, p[1]) << 8);
        p += 2;
        break;
    case 0x4000:
        op_gs_loadImage(&p[2], (u8 *)((uptr)p[1] << 16));
        p += 9;
        break;
    case 0x5000:
        op_gs_store((const OpImageTransfer *)&p[2], (u_long128 *)((uptr)p[1] << 16));
        p += 9;
        break;
#ifdef FFX_TARGET_INTL
    case 0x8000:
        op_func_final_set(op_filter_frame, t, 0, 1);
        p += 1;
        break;
#endif
    }
    return (u16 *)p;
}


#ifdef FFX_TARGET_INTL
extern u64 g_GsEnvFrameEntry;
extern void *g_SgPacketPtr;
s32 g_OpFilterTileX[] = {0, 256, 0, 256};
s32 g_OpFilterTileY[] = {0, 0, 208, 208};
void op_filter_color(void *dst, void *src, int count, u32 color, float a, float b);

/* Read the four quarters of the screen through the GS, filter in place, then restore each tile. */
void op_filter_frame(void *arg, void *unused)
{
    ScriptSub *t = arg;
    OpImageTransfer image;
    u_long128 *pixels;
    int i;
    register u32 color __asm__("$21");
    register u32 tmp __asm__("$2");

    image.base = (g_GsEnvFrameEntry & 0x1FF) << 5;
    image.bufferWidth = 8;
    image.format = 0;
    image.x = 0;
    image.y = 0;
    image.width = 256;
    image.height = 208;
    pixels = g_SgPacketPtr;
    for (i = 0; i < 4; i++) {
        image.x = g_OpFilterTileX[i];
        image.y = g_OpFilterTileY[i];
        op_gs_store(&image, pixels);
        OPU_CLAMP_RGBA(color, t, 0x40, tmp);
        op_filter_color(pixels, pixels, 256 * 208, color, t->params[0].w * (1.0f / 256.0f),
                        t->params[1].w * (1.0f / 256.0f));
        op_gs_loadImage(&image.base, (u8 *)pixels);
    }
}
#endif

/* The packet of opus_frame_grab_path3, built over the script thread it gets (scratchpad): one frame buffer goes as a tinted
 * sprite to block 0x1A00 (FBP 0xD0), then the drawing environment is put back. */
typedef struct {
    struct { u64 ul64[2]; } dma;
    struct { u64 ul64[2]; } setupTag;   /* 0x10 */
    GsAdPacket texflush;
    GsAdPacket clamp;                   /* 0x30 */
    GsAdPacket test;
    GsAdPacket frame;                   /* 0x50 */
    GsAdPacket tex0;
    GsAdPacket texa;                    /* 0x70 */
    struct { u32 abcd, fix, reg, pad; } alpha;
    GsAdPacket tex1;                    /* 0x90 */
    GsAdPacket scissor;
    struct { u64 ul64[2]; } spriteTag;  /* 0xB0 */
    struct { float s, t, q, pad; } st0;
    struct { u_long128 ul128; } rgbaq;  /* 0xD0 */
    struct { s32 x, y; u32 z, f; } xyz0;
    struct { float s, t, q, pad; } st1; /* 0xF0 */
    struct { s32 x, y; u32 z, f; } xyz1;
    struct { u64 ul64[2]; } restoreTag; /* 0x110 */
    struct { u_long128 ul128; } restoreTest, restoreFrame, restoreTex1, restoreScissor, restoreTexa;
} OpFrameGrabPacket;
VU0_CHECK_OFFSET(OpFrameGrabPacket, rgbaq, 0xD0);

void opus_frame_grab_path3(ScriptThread *th, u8 *t, int flag)
{
    OpFrameGrabPacket *p;
    ScriptSub *sub;
    GsEnvPacket *g = &g_GsEnvInitPacket;
    u16 fba = g->frame.ad.data & 0x1FF;
    int x, y, w, h;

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
    p = (OpFrameGrabPacket *)th;
    sub = (ScriptSub *)t;
    OPP_LOAD_FTOI0(h, sub, params[0].xyz[1]);
    h *= 13;
    p->setupTag.ul64[0] = 0x9000000000000001UL;
    p->texflush.data = 0;
    p->texflush.reg = GS_REG_TEXFLUSH;
    p->setupTag.ul64[1] = 0xEEEEEEEEEEUL;
    p->clamp.data = 5;
    p->clamp.reg = GS_REG_CLAMP_1;
    p->test.data = 0x30003;
    p->test.reg = GS_REG_TEST_1;
    p->frame.data = 0xA0800D0;
    p->frame.reg = GS_REG_FRAME_1;
    p->tex0.data = 0x264020000UL | fba;
    p->tex0.reg = GS_REG_TEX0_1;
    p->texa.data = sub->data.draw.color.channel[3];
    p->texa.reg = GS_REG_TEXA;
    p->alpha.abcd = sub->data.draw.mode.alpha.low;
    p->alpha.fix = sub->data.draw.mode.alpha.high;
    p->alpha.reg = GS_REG_ALPHA_1;
    p->tex1.data = 1;
    p->tex1.reg = GS_REG_TEX1_1;
    p->scissor.data = 0x019F000001FF0000UL;
    p->scissor.reg = 0x40;
    p->spriteTag.ul64[0] = 0x502B400000000001UL;
    p->spriteTag.ul64[1] = 0x42412;
    p->st0.s = 0.0f;
    p->st0.t = 0.0f;
    p->st0.q = 1.0f;
    p->st1.s = 1.0f;
    p->st1.t = 0.8125f;
    p->st1.q = 1.0f;
    OPP_LOAD_FTOI0(x, sub, pos[0]);
    x += 0x8000;
    OPP_LOAD_FTOI0(y, sub, pos[1]);
    y += 0x8000;
    OPP_LOAD_FTOI0(w, sub, params[0].xyz[0]);
    w <<= 4;
    p->xyz0.x = x - w;
    p->xyz0.y = y - h;
    p->xyz1.x = x + w;
    p->xyz1.y = y + h;
    p->xyz0.z = 1;
    p->xyz1.z = 1;
    p->xyz0.f = 0;
    p->xyz1.f = 0;
    op_store_rgba_words(&p->rgbaq.ul128, sub->data.draw.color.word);
    p->restoreFrame.ul128 = g->frame.quad;
    p->restoreTag.ul64[0] = 0x5000000000008001UL;
    p->dma.ul64[1] = 0;
    p->restoreTest.ul128 = g->test.quad;
    p->restoreTag.ul64[1] = 0xEEEEEEEEEEUL;
    p->dma.ul64[0] = 0x70000016;
    p->restoreTex1.ul128 = g->tex1.quad;
    p->restoreScissor.ul128 = g->scissor.quad;
    p->restoreTexa.ul128 = g->texa.quad;
    sceGsSyncPath(0, 0);
    sceDmaSend(g_OpDmaGif, (void *)((uptr)p + 0x80000000U));
    sceGsSyncPath(0, 0);
}


void op_frame_clear(void) {
    op_frame_fill_rgb(0, 0);
}

s32 op_chara_hsv_size_get(Chr *chr) {
    s32 total = 0;
    s32 paletteCount = Ch_ClutGetNb(chr);
    s32 i;

    if (paletteCount == 0) {
        return 0;
    }
    for (i = 0; i < paletteCount; i++) {
        total += Ch_ClutGetSize(chr, i) * sizeof(OpHsv);
    }
    total = (total + 0xF) & 0xFFFFFFF0;
    if (total != 0) {
        return total + sizeof(OpPaletteSnapshot);
    }
    return 0;
}

void op_chara_hsv_make(Chr *chr, OpPaletteSnapshot *snapshot)
{
    int paletteTotal;
    OpHsv *dst;
    int i;
    int colors;

    if (op_get_chr_status_stone(chr) == 0) {
        dst = snapshot->colors;
        snapshot->paletteCount = paletteTotal = Ch_ClutGetNb(chr);
        for (i = 0; i < paletteTotal; i++) {
            snapshot->colorCount[i] = colors = Ch_ClutGetSize(chr, i);
            if (colors != 0) {
                dst = op_rgb_to_hsv(dst, Ch_ClutGetOrgPtr(chr, i), colors);
            }
        }
    }
}

void op_chara_hsv(Chr *chr, OpPaletteSnapshot *snapshot, int hue, int saturation, int value, int blend)
{
    OpHsv *src;
    int paletteTotal;
    int i;
    int colors;

    if (op_get_chr_status_stone(chr) == 0) {
        paletteTotal = snapshot->paletteCount;
        src = snapshot->colors;
        for (i = 0; i < paletteTotal; i++) {
            colors = snapshot->colorCount[i];
            if (colors != 0) {
                src = op_hsv_to_rgba(Ch_ClutGetPtr(chr, i), src, colors, hue, saturation, value, blend);
            }
        }
    }
}

void op_map_hsv(u32 *dst, const u32 *src, int count, int hue, int saturation, int value, int blend)
{
    enum { blockColors = 256 };
    u32 *out;
    const u32 *in;
    OpHsv *buf;
    int blocks;

    buf = op_spr_alloc(blockColors * sizeof(*buf));
    out = dst;
    in = src;
    blocks = count / blockColors;
    while (blocks > 0) {
        op_rgb_to_hsv(buf, in, blockColors);
        in += blockColors;
        op_hsv_to_rgba(out, buf, blockColors, hue, saturation, value, blend);
        out += blockColors;
        blocks--;
    }
    blocks = count / blockColors;
    if (count == blocks * blockColors) {
        op_rgb_to_hsv(buf, in, 0);
        op_hsv_to_rgba(out, buf, 0, hue, saturation, value, blend);
    }
    op_spr_free(blockColors * sizeof(*buf));
}

OpHsv *op_rgb_to_hsv(OpHsv *out, const void *src, long n)
{
    const u8 *in = src;
    int r, g, b;
    int max, min, range;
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
            range = max - min;
            if (range == 0) {
                s = 0;
                h = 0;
            } else {
                if (max == 0) {
                    s = 0;
                } else {
                    s = (range << 8) / max;
                }
                if (r == max) {
                    h = ((g - b) << 7) / range;
                } else if (g == max) {
                    h = ((b - r) << 7) / range + 0x100;
                } else {
                    h = ((r - g) << 7) / range + 0x200;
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

void op_oef2_tex0_get_thunk(Oef2Hdr *resource, s16 id, Oef2TextureCopy *out) {
    op_oef2_tex0_get(resource, id, out);
}

void opus_all_clut_dispose(void) {
    s32 i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_status[i].chr != 0) {
            Ch_ClutDispose(owu_chr_status[i].chr);
        }
    }
}

u16 *opu_local_link(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 flags = th->flags;

    switch (flags & 0xF000) {
    case 0:
        sub->control.local.id = pc[1];
        sub->matrixFlags &= ~OPUS_ALT_MATRIX;
        break;
    case 0x1000:
        sub->control.local.id = pc[1];
        sub->matrixFlags |= OPUS_ALT_MATRIX;
        break;
    }
    return pc + 2;
}

#ifndef FFX_PARTIAL_EE
/* Texture loads reserve up to four slots. An operand of zero selects all. */
s8 g_OpuTcLoadSlotMaskTable[4] PAL_DATA("op_texture_masks") = { 0xF, 1, 3, 7 };
#endif
