/* tu_082 0x14c3a8-0x14ce18: low; ~Atel (config/tu_map.tsv) */
/* Draws and animates the 128 sprites (shapes) of the event scripts. The sprite natives set the animation, position,
 * scale, color and alpha of a slot; the event frame steps the animations, and the draw step builds the packets in a
 * buffer that the script supplies. Nothing is stepped or drawn during a battle. The end of the file has text helpers:
 * numbers to digits, removing or replacing leading characters, and reading a hex number. */
#include "common.h"
#include "ffx/gs_env.h"
#include "ffx/chr_motion_names.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"

void Atel_StepSprites(void) {
    AtelShapeSlot *e = atelShapeSlots;
    ShapeAnimation *anim;
    ShapeFrame *f;
    int i;
    int frame;
    int t;

    if (g_AtelShapeBuffer != 0 && MsBattleCheck_thunk() == 0 && g_AtelShapeEnable != 0) {
        for (i = 0x7F; i >= 0; i--, e++) {
            if (e->active != 0) {
                frame = e->frame;
                anim = e->animation;
                f = &anim->frames[frame];
                t = e->elapsed + 0x100;
                if (t >= f->duration) {
                    frame++;
                    t = 0;
                    if (frame >= anim->frameCount) {
                        frame = 0;
                        if (!(f->flags & 0x80)) {
                            e->active = 0;
                        }
                    }
                    e->frame = frame;
                }
                e->elapsed = t;
            }
        }
    }
}


u64 *AtelAddShapeTex1Nearest(int a, u64 *p)
{
    u64 *next;

    p[2] = 0x1000000000000001ULL;
    p[3] = 0xE;
    next = p + 6;
    p[4] = 1;
    p[5] = g_GsEnvInitPacket.tex1.ad.reg;
    op_packet_add_ot_main(p, 3, a, 0);
    return next;
}

u64 *AtelAddShapeTex1Default(int a, u64 *p)
{
    u64 *next;

    p[2] = 0x1000000000000001ULL;
    p[3] = 0xE;
    next = p + 6;
    p[4] = g_GsEnvInitPacket.tex1.ad.data;
    p[5] = g_GsEnvInitPacket.tex1.ad.reg;
    op_packet_add_ot_main(p, 3, a, 0);
    return next;
}

typedef struct {
    float m[4][4];
} __attribute__((aligned(8))) ShapeMat;


extern ShapeMat g_AtelShapeBaseMatrix;
struct OpTim2;
void *op_tim2_upload_packet(u8 *arg0, int a1, struct OpTim2 *tim2, s16 tbp, s16 cbp);

#ifdef FFX_TARGET_SEP28
extern const char g_AtelTracePacketOver[];
#endif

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
    shapeWork.draw.flags = 0x70;
    mode = 1;
    shapeWork.draw.field00 = 0;
    shapeWork.draw.matrix = &mat;
    shapeWork.draw.secondMatrix = 0;
    shapeWork.draw.params.p0 = 0;
    shapeWork.draw.params.p1 = 0;
    shapeWork.draw.field18 = 0;
    shapeWork.draw.params.depthBias = 0;
    if (g_AtelShapeTexture != 0) {
        ptr = op_tim2_upload_packet((u8 *)ptr, 8, g_AtelShapeTexture, 0x1A00, 0x1B00);
    }
    for (i = 0; i < 0x80; i++, e++) {
        if (e->active != 0 && e->animation != 0) {
            ShapeAnimation *base = e->animation;
            OpShapePacket *shape;
            mat = g_AtelShapeBaseMatrix;
            mat.m[0][0] = (float)e->scaleX * (1.0f / 256.0f);
            mat.m[1][1] = (float)e->scaleY * (1.0f / 256.0f);
            mat.m[3][0] += (float)e->x;
            mat.m[3][1] += (float)e->y;
            shape = shapePacketAt(base, (e->frame + base->frames)->offset);
            SHAPE_RGBA(shapeWork.draw)[0] = (u32)(e->brightness * e->red) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[1] = (u32)(e->brightness * e->green) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[2] = (u32)(e->brightness * e->blue) / 0xFFU;
            SHAPE_RGBA(shapeWork.draw)[3] = e->alpha;
            shapeWork.draw.params.otIndex = 0x1030;
            if (e->drawMode != mode) {
                if (e->drawMode != 0) {
                    ptr = AtelAddShapeTex1Default(0x1030, ptr);
                } else {
                    ptr = AtelAddShapeTex1Nearest(0x1030, ptr);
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
    if (mode == 0) {
        AtelAddShapeTex1Default(shapeWork.draw.params.otIndex, ptr);
    }
}

void AtelSetupShape(u64 *buffer, s32 size, struct OpTim2 *texture)
{
    g_AtelShapeBuffer = buffer;
    g_AtelShapeBufferLimit = (u8 *)buffer + size - 0xA0;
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
    op_shape_tex0_set_uv(animation, 0x1A00, 0x1B00);
    e = &atelShapeSlots[i];
    e->animation = animation;
    e->active = 1;
    e->brightness = 0xFF;
    e->red = 0x80;
    e->green = 0x80;
    e->blue = 0x80;
    e->alpha = 0x80;
    e->drawMode = 1;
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

void Atel_SetSpriteColor(int i, int r, int g, int b)
{
    int max;
    int b0;
    AtelShapeSlot *e;

    i = AtelShapeIndex(i);
    if (r >= 0) {
        max = 0xFF;
        if (r >= 0x100) {
            r = max;
        }
    } else {
        r = 0;
    }
    if (g >= 0) {
        max = 0xFF;
        if (g >= 0x100) {
            g = max;
        }
    } else {
        g = 0;
    }
    if (b >= 0) {
        if (b >= 0x100) {
            b0 = 0xFF;
        } else {
            b0 = b;
        }
    } else {
        b0 = 0;
    }
    e = &atelShapeSlots[i];
    e->red = r;
    e->green = g;
    e->blue = b0;
}

void Atel_SetSpriteAlpha(int i, int v)
{
    ATEL_SHAPE(i)->alpha = v;
}

void Atel_SetSpritePos(int i, int a, int b)
{
    AtelShapeSlot *e = ATEL_SHAPE(i);

    e->x = a;
    e->y = b;
}

void Atel_SetSpriteScale(s32 a, float x, float y)
{
    s32 n;

    if (a >= 0) {
        if (a > 0x7F) {
            n = 0x7F;
        } else {
            n = a;
        }
    } else {
        n = 0;
    }
    atelShapeSlots[n].scaleX = x * 256.0f;
    atelShapeSlots[n].scaleY = y * 256.0f;
}

void Atel_SetSpriteFlag(s32 a, s32 b)
{
    s32 n;

    if (a >= 0) {
        if (a > 0x7F) {
            n = 0x7F;
        } else {
            n = a;
        }
    } else {
        n = 0;
    }
    if (b) {
        b = 1;
    }
    atelShapeSlots[n].drawMode = b;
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

    for (i = 0; i < 128; i++, e++) {
        e->active = 0;
        e->b2 = 0;
        e->brightness = 0x80;
        e->x = 0;
        e->y = 0;
        e->scaleX = 0x100;
        e->scaleY = 0x100;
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
