/* tu_332 0x2cec08-0x2ceff0: medium; unk_2CEC08 (config/tu_map.tsv) */
/* Helpers for shape animations, the sprites that op_2B6B50.c draws. They change the texture and palette addresses in
 * all frames of an animation, give the packet size that one frame needs, and find an animation in a resource.
 * atel_14C3A8.c uses them for the sprites of the event scripts, op_2B4630.c when it changes the texture addresses of
 * a whole OEF2 file. The three functions at the top draw a shape at a given point, but nothing calls them. */
/* DEBT(NAME): module and names guessed: bitfield/size helpers and wrappers (see w10.h). */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "op_vu0.h"

extern Vec4 g_OpCameraMatrix[4];
extern Vec4 g_OpScreenMatrix[4];
void op_rot_m(void *dst, void *src, void *angles);

/* A point whose w is written as an integer */
typedef struct {
    float x;
    float y;
    float z;
    s32 w;
} OpPos4;

/* Draws a shape with the unit matrix at pos, a point of the world. pos->w is set to 1. */
void op_shape_draw_at(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos)
{
    u_long128 matrix[4];
    MMI_UNIT_MATRIX(matrix);
    pos->w = 0x3F800000; /* 1.0f */
    sceVu0ApplyMatrix(&matrix[3], g_OpCameraMatrix, pos);
    sceVu0MulMatrix(matrix, g_OpScreenMatrix, matrix);
    draw->secondMatrix = 0;
    draw->matrix = matrix;
    op_shape_draw(shape, draw);
}

/* The same with the matrix also as the second one. */
void op_shape_draw_at_dual(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos)
{
    u_long128 matrix[4];
    MMI_UNIT_MATRIX(matrix);
    pos->w = 0x3F800000; /* 1.0f */
    sceVu0ApplyMatrix(&matrix[3], g_OpCameraMatrix, pos);
    sceVu0MulMatrix(matrix, g_OpScreenMatrix, matrix);
    draw->matrix = matrix;
    draw->secondMatrix = matrix;
    op_shape_draw_dual(shape, draw);
}

/* The same, turned by three angles. */
void op_shape_draw_at_rot_dual(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos, void *angles)
{
    u_long128 matrix[4];

    MMI_UNIT_MATRIX(matrix);
    op_rot_m(matrix, matrix, angles);
    pos->w = 0x3F800000; /* 1.0f */
    sceVu0ApplyMatrix(&matrix[3], g_OpCameraMatrix, pos);
    sceVu0MulMatrix(matrix, g_OpScreenMatrix, matrix);
    draw->matrix = matrix;
    draw->secondMatrix = matrix;
    op_shape_draw_dual(shape, draw);
}

/* Gives all packets of an animation the new TEX0 value whose TBP lies between first and last. */
void op_shape_tex0_set_range(ShapeAnimation *animation, s64 tex0, int first, int last)
{
    int count = animation->packetCount;
    ShapeFrame *frames = animation->frames;
    ShapeFrame *frame;

    first &= 0xFFFF;
    last &= 0xFFFF;
    /* The original makes a count-only pass before updating packets. */
    for (; count > 0; count--) {
    }
    count = animation->packetCount;
    frame = frames;
    for (; count > 0; count--, frame++) {
        OpShapePacket *packet = shapePacketAt(animation, frame->offset);
        int tbp = packet->tex0.words[0] & 0x3FFF;

        if (tbp >= (u16)first && tbp <= last) {
            packet->tex0.value = tex0;
        }
    }
}

void op_shape_tex0_set_all(ShapeAnimation *animation, s32 tex0)
{
    op_shape_tex0_set_range(animation, tex0, 0, 0x4000);
}

/* The same with a TEX0 value made from that of the first packet, with other texture and palette addresses (the uv in the name). Only
 * the low 14 bits of tbp and cbp count. */
void op_shape_tex0_set_uv_range(ShapeAnimation *animation, s32 tbp, s32 cbp, s32 first, s32 last)
{
    OpShapePacket *packet = shapePacketAt(animation, animation->frames[0].offset);
    u64 tex0 = packet->tex0.value;
    u32 newTbp = (u16)tbp;
    u32 newCbp = (u16)cbp;
    u32 start = (u16)first;
    u32 stop = (u16)last;

    OP_TEX0_SET_BASES(tex0, newTbp, newCbp);
    op_shape_tex0_set_range(animation, tex0, start, stop);
}

void op_shape_tex0_set_uv(ShapeAnimation *animation, u16 tbp, u16 cbp)
{
    op_shape_tex0_set_uv_range(animation, tbp, cbp, 0, 0x4000);
}

void op_shape_tex0_set(ShapeAnimation *animation, s32 tex0)
{
    op_shape_tex0_set_all(animation, tex0);
}

/* Moves the textures at oldTbp and the palettes at oldCbp. The mask keeps bits 10 to 13 of the old TBP; op_md_tex0_remap clears all 14. */
void op_shape_tex0_remap(ShapeAnimation *animation, u16 oldTbp, u16 oldCbp, u16 newTbp, u16 newCbp)
{
    ShapeFrame *frame;
    s32 count;
    u32 word;
    u32 base;
    OpShapePacket *packet;
    u32 oldCbpBits = oldCbp << 5;
    u32 newCbpBits = newCbp << 5;

    count = animation->packetCount;
    frame = animation->frames;
    for (; count > 0; count--, frame++) {
        packet = shapePacketAt(animation, frame->offset);
        word = packet->tex0.words[0];
        base = word & 0x3FFF;
        if (base == oldTbp) {
            packet->tex0.words[0] = (word & 0xFFFFFC00) | newTbp;
        }
        word = packet->tex0.words[1];
        base = word & 0x7FFE0;
        if (base == oldCbpBits) {
            packet->tex0.words[1] = (word & 0xFFF8001F) | newCbpBits;
        }
    }
}

/* Bytes that op_shape_draw needs for a frame: a head of 7 quadwords and 7 for each sprite, twice as many with flag 8. */
int op_shape_packet_size(OpShapePacket *packet)
{
    int spriteQwords = 7;

    if (packet->flags & 8) {
        spriteQwords = 14;
    }
    return (spriteQwords * packet->count + 7) * 16;
}

/* Animation index of the table in a particle resource. Above 0xFFFFF the table is an address and so are its entries, else both are offsets
 * from the resource. An entry without an animation gives 0. */
void *op_shape_entry_link(HeapCfg *resource, int index)
{
    DISC_WORD(ShapeAnimation) *entry = DISC_PTR(DISC_WORD(ShapeAnimation), resource->tbl);
    ShapeAnimation *animation;

    if (DISC_ADDR(entry) > 0xFFFFF) {
        entry += index;
        animation = DISC_PTR(ShapeAnimation, *entry);
        if ((void *)animation == (void *)resource) {
            animation = 0;
        }
        return animation;
    }

    /* not relocated: both words are offsets from the resource */
    entry += index;
    entry = (DISC_WORD(ShapeAnimation) *)((u8 *)entry + (uptr)resource);
    animation = DISC_PTR(ShapeAnimation, *entry);
    if (animation == 0) {
        return 0;
    }
    return (u8 *)animation + (uptr)resource;
}

void op_shape_draw_dual(void *data, void *draw)
{
    op_shape_draw(data, draw);
}
