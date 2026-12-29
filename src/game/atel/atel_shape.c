/* tu_082 0x14c3a8-0x14ce18: low; ~Atel (config/tu_map.tsv) */
/* Draws and animates the 128 sprites (shapes) of the event scripts. The sprite natives set the animation, position,
 * scale, color and alpha of a slot; the event frame steps the animations, and the draw step builds the packets in a
 * buffer that the script supplies. Nothing is stepped or drawn during a battle. The end of the file has text helpers:
 * numbers to digits, removing or replacing leading characters, and reading a hex number. */
#include "common.h"
#include "ffx/gs_env.h"
#include "ffx/gs_values.h"
#include "ffx/chr_motion_names.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"

enum {
    SPRITE_LOOP = 0x80,
    SPRITE_UNIT = 256, /* scale and elapsed time have eight fractional bits */
    SPRITE_TEXTURE = 0x1A00,
    SPRITE_PALETTE = 0x1B00,
    SPRITE_UPLOAD_PRIORITY = 8,
    SPRITE_OT = 0x1030,
    SPRITE_PACKET_RESERVE = 0xA0,
    SPRITE_NEAREST = 0,
    SPRITE_DEFAULT = 1
};

/* A finished clip loops only if the last frame requests it. */
void Atel_StepSprites(void) {
    AtelShapeSlot *slot = atelShapeSlots;
    ShapeAnimation *anim;
    ShapeFrame *current;
    int i;
    int frame;
    int elapsed;

    if (g_AtelShapeBuffer != 0 && MsBattleCheck_thunk() == 0 && g_AtelShapeEnable != 0) {
        for (i = ATEL_SHAPE_SLOTS - 1; i >= 0; i--, slot++) {
            if (slot->active != 0) {
                frame = slot->frame;
                anim = slot->animation;
                current = &anim->frames[frame];
                elapsed = slot->elapsed + SPRITE_UNIT;
                if (elapsed >= current->duration) {
                    frame++;
                    elapsed = 0;
                    if (frame >= anim->frameCount) {
                        frame = 0;
                        if (!(current->flags & SPRITE_LOOP)) {
                            slot->active = 0;
                        }
                    }
                    slot->frame = frame;
                }
                slot->elapsed = elapsed;
            }
        }
    }
}


/* One OT link, one packed GIF tag and one A+D write to TEX1. */
u64 *AtelAddShapeTex1Nearest(int otIndex, u64 *p)
{
    u64 *next;

    p[2] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    p[3] = GIF_REG_AD;
    next = p + 6;
    p[4] = SCE_GS_SET_TEX1(1, 0, 0, 0, 0, 0, 0);
    p[5] = g_GsEnvInitPacket.tex1.ad.reg;
    op_packet_add_ot_main(p, 3, otIndex, 0);
    return next;
}

u64 *AtelAddShapeTex1Default(int otIndex, u64 *p)
{
    u64 *next;

    p[2] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    p[3] = GIF_REG_AD;
    next = p + 6;
    p[4] = g_GsEnvInitPacket.tex1.ad.data;
    p[5] = g_GsEnvInitPacket.tex1.ad.reg;
    op_packet_add_ot_main(p, 3, otIndex, 0);
    return next;
}

typedef struct {
    float m[4][4];
} __attribute__((aligned(8))) ShapeMat;


extern ShapeMat g_AtelShapeBaseMatrix;
struct OpTim2;
void *op_tim2_upload_packet(u8 *packet, int priority, struct OpTim2 *tim2, s16 tbp, s16 cbp);

#ifdef FFX_TARGET_SEP28
extern const char g_AtelTracePacketOver[];
#endif

/* Change the filter only between runs of different modes. Restore the
 * environment's TEX1 at the end if the final run used nearest sampling. */
void AtelExecDrawShape(void) {
    ShapeMat mat;
    ShapeDrawWork shapeWork;
    u64 *ptr;
    AtelShapeSlot *e;
    int mode;
    int i;

    if (g_AtelShapeBuffer == 0) {
        return;
    }
    if (MsBattleCheck_thunk() != 0) {
        return;
    }
    if (g_AtelShapeEnable == 0) {
        return;
    }
    e = atelShapeSlots;
    ptr = g_AtelShapeBuffer;
    shapeWork.draw.flags = 0x70; /* alpha test and main OT, bit 6 has no known reader here */
    mode = SPRITE_DEFAULT;
    shapeWork.draw.field00 = 0;
    shapeWork.draw.matrix = &mat;
    shapeWork.draw.secondMatrix = 0;
    shapeWork.draw.params.p0 = 0;
    shapeWork.draw.params.p1 = 0;
    shapeWork.draw.field18 = 0;
    shapeWork.draw.params.depthBias = 0;
    if (g_AtelShapeTexture != 0) {
        ptr = op_tim2_upload_packet((u8 *)ptr, SPRITE_UPLOAD_PRIORITY, g_AtelShapeTexture, SPRITE_TEXTURE, SPRITE_PALETTE);
    }
    for (i = 0; i < ATEL_SHAPE_SLOTS; i++, e++) {
        if (e->active != 0 && e->animation != 0) {
            ShapeAnimation *base = e->animation;
            OpShapePacket *shape;
            mat = g_AtelShapeBaseMatrix;
            mat.m[0][0] = e->scaleX * (1.0f / SPRITE_UNIT);
            mat.m[1][1] = e->scaleY * (1.0f / SPRITE_UNIT);
            mat.m[3][0] += e->x;
            mat.m[3][1] += e->y;
            /* Array indexing reverses the two operands of addu. */
            shape = shapePacketAt(base, (e->frame + base->frames)->offset);
            SHAPE_RGBA(shapeWork.draw)[0] = (u32)(e->brightness * e->red) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[1] = (u32)(e->brightness * e->green) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[2] = (u32)(e->brightness * e->blue) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[3] = e->alpha;
            shapeWork.draw.params.otIndex = SPRITE_OT;
            if (e->drawMode != mode) {
                if (e->drawMode != SPRITE_NEAREST) {
                    ptr = AtelAddShapeTex1Default(SPRITE_OT, ptr);
                } else {
                    ptr = AtelAddShapeTex1Nearest(SPRITE_OT, ptr);
                }
                mode = e->drawMode;
            }
            shapeWork.draw.packet = ptr;
            if (g_AtelShapeBufferLimit > (u8 *)ptr + op_shape_packet_size(shape)) {
                ptr = op_shape_draw(shape, &shapeWork.draw);
            } else {
#ifdef FFX_TARGET_SEP28
                printf(g_AtelTracePacketOver);
#endif
                break;
            }
        }
    }
    if (mode == SPRITE_NEAREST) {
        AtelAddShapeTex1Default(shapeWork.draw.params.otIndex, ptr);
    }
}

void AtelSetupShape(u64 *buffer, s32 size, struct OpTim2 *texture)
{
    g_AtelShapeBuffer = buffer;
    g_AtelShapeBufferLimit = (u8 *)buffer + size - SPRITE_PACKET_RESERVE;
    g_AtelShapeTexture = texture;
    g_AtelShapeEnable = 1;
}

void AtelSetShapeEnable(s32 v)
{
    g_AtelShapeEnable = v;
}

void AtelRegistShape(int i, ShapeAnimation *animation)
{
    AtelShapeSlot *e;

    i = AtelShapeIndex(i);
    op_shape_tex0_set_uv(animation, SPRITE_TEXTURE, SPRITE_PALETTE);
    e = &atelShapeSlots[i];
    e->animation = animation;
    e->active = 1;
    e->brightness = 0xFF;
    e->red = 0x80;
    e->green = 0x80;
    e->blue = 0x80;
    e->alpha = 0x80;
    e->drawMode = SPRITE_DEFAULT;
    e->elapsed = 0;
    e->frame = 0;
}

static inline int ClampU8(int i)
{
    if (i >= 0) {
        if (i >= 0x100) {
            return 0xFF;
        }
        return i;
    }
    return 0;
}

void AtelSetShapeBrightness(int i, int v)
{
    i = AtelShapeIndex(i);
    v = ClampU8(v);
    atelShapeSlots[i].brightness = v;
}

void Atel_SetSpriteColor(int index, int red, int green, int blue)
{
    AtelShapeSlot *slot;
    int max;
    index = AtelShapeIndex(index);
    /* Clamping all three through ClampU8 moves red and green out of
     * a1 and a2. Only blue uses a fresh result register. */
    if (red >= 0) {
        max = 255;
        if (red > 255) {
            red = max;
        }
    } else {
        red = 0;
    }
    if (green >= 0) {
        max = 255;
        if (green > 255) {
            green = max;
        }
    } else {
        green = 0;
    }
    blue = ClampU8(blue);
    slot = &atelShapeSlots[index];
    slot->red = red;
    slot->green = green;
    slot->blue = blue;
}

void Atel_SetSpriteAlpha(int index, int alpha)
{
    ATEL_SHAPE(index)->alpha = alpha;
}

void Atel_SetSpritePos(int index, int x, int y)
{
    AtelShapeSlot *slot = ATEL_SHAPE(index);

    slot->x = x;
    slot->y = y;
}

void Atel_SetSpriteScale(s32 index, float x, float y)
{
    int slot = AtelShapeIndex(index);
    atelShapeSlots[slot].scaleX = x * SPRITE_UNIT;
    atelShapeSlots[slot].scaleY = y * SPRITE_UNIT;
}

void Atel_SetSpriteFlag(s32 index, s32 useDefault)
{
    int slot = AtelShapeIndex(index);
    /* A ternary expression emits sltu in place of movn. */
    if (useDefault) {
        useDefault = SPRITE_DEFAULT;
    }
    atelShapeSlots[slot].drawMode = useDefault;
}

void Atel_ClearSprite(int i)
{
    ATEL_SHAPE(i)->active = 0;
}

AtelShapeSlot *Atel_GetSprite(int i)
{
    return ATEL_SHAPE(i);
}

void AtelClearShape(void)
{
    AtelShapeSlot *e = atelShapeSlots;
    int i;

    for (i = 0; i < ATEL_SHAPE_SLOTS; i++, e++) {
        e->active = 0;
        e->b2 = 0;
        e->brightness = 0x80;
        e->x = 0;
        e->y = 0;
        e->scaleX = SPRITE_UNIT;
        e->scaleY = SPRITE_UNIT;
        e->alpha = 0x80;
        e->red = 0x80;
        e->green = 0x80;
        e->blue = 0x80;
        e->animation = 0;
    }
    AtelSetupShape(0, 0, 0);
}

void AtelClearShape_thunk(void)
{
    AtelClearShape();
}

extern u32 g_AtelDigitDivisors[];

void Atel_PutDigits(u32 val, char *dst, int base_char)
{
    u32 *tbl = g_AtelDigitDivisors;
    u32 d = *tbl++;

    while (d != 0) {
        s32 digit = 0;

        while (val >= d) {
            val -= d;
            digit++;
        }
        digit += base_char;
        *dst++ = digit;
        d = *tbl++;
    }
    *dst = 0;
}

extern u32 g_AtelDigitDivisors64[];

void AtelPutDigits64(s64 val, char *dst, int base_char)
{
    u32 *tbl = g_AtelDigitDivisors64;
    u32 d = *tbl++;

    while (d != 0) {
        s32 digit = 0;
        while (val >= (s64)d) {
            val -= d;
            digit++;
        }
        digit += base_char;
        *dst++ = digit;
        d = *tbl++;
    }
    *dst = 0;
}

void AtelReplaceLeadingChars(char *p, int n, int from, int to)
{
    int i = 0;

    if (n > 0) {
        do {
            if (*p != from) {
                break;
            }
            i++;
            *p = to;
            p++;
        } while (i < n);
    }
}

/* If every tested character matches, preserve the last one inspected. */
void Atel_StrTrimLeading(char *str, int max, int ch)
{
    char *p = str;
    char *q = str;
    int i;

    for (i = 0; i < max; i++) {
        p = q;
        if (*q++ != ch) {
            break;
        }
    }
    while (*p != 0) {
        *str++ = *p++;
    }
    *str = 0;
}

int Atel_ParseHex(char *s)
{
    int v = 0;
    int more;
    u8 c;

    if (*s == '0' && s[1] == 'x') {
        s += 2;
    } else if (*s == '$') {
        s++;
    }
    more = 1;
    do {
        c = *s;
        switch ((char)c) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            v <<= 4;
            v += (char)c - '0';
            s++;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            v <<= 4;
            v += (c & 0xDF) - 'A' + 10;
            s++;
            break;
        default:
            more = 0;
            break;
        }
    } while (more);
    return v;
}

#ifndef FFX_PARTIAL_EE
/* AtelExecDrawShape copies the base transform before applying a shape's
 * position and scale. The translation is in GS screen coordinates. */
ShapeMat g_AtelShapeBaseMatrix PAL_DATA("atel_shape_matrix") = {{
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
    { 1792.0f, 1840.0f, 0.0f, 1.0f }
}};

/* Both digit writers read through the terminating zero. */
u32 g_AtelDigitDivisors[] PAL_DATA("atel_digits") = {
    1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10, 1, 0
};
u32 g_AtelDigitDivisors64[] PAL_DATA("atel_digits64") = {
    10000, 1000, 100, 10, 1, 0
};
#endif
