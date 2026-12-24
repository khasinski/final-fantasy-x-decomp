/* tu_332 0x2cec08-0x2ceff0: medium; unk_2CEC08 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: bitfield/size helpers and wrappers (see w10.h). */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "op_vu0.h"

extern Vec4 g_OpCameraMatrix[4];
extern Vec4 g_OpScreenMatrix[4];
void sceVu0MulMatrix(void *, const void *, const void *);
void op_rot_m(void *, void *, void *);


/* A point whose w is written as an integer */
typedef struct {
    float x;
    float y;
    float z;
    s32 w;
} OpPos4;

void op_shape_draw_at(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos) {
    u_long128 matrix[4];
    MMI_UNIT_MATRIX(matrix);
    pos->w = 0x3F800000; /* 1.0f */
    sceVu0ApplyMatrix(&matrix[3], g_OpCameraMatrix, pos);
    sceVu0MulMatrix(matrix, g_OpScreenMatrix, matrix);
    draw->secondMatrix = 0;
    draw->matrix = matrix;
    op_shape_draw(shape, draw);
}

void op_shape_draw_at_dual(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos) {
    u_long128 matrix[4];
    MMI_UNIT_MATRIX(matrix);
    pos->w = 0x3F800000; /* 1.0f */
    sceVu0ApplyMatrix(&matrix[3], g_OpCameraMatrix, pos);
    sceVu0MulMatrix(matrix, g_OpScreenMatrix, matrix);
    draw->matrix = matrix;
    draw->secondMatrix = matrix;
    op_shape_draw_dual(shape, draw);
}

void op_shape_draw_at_rot_dual(OpShapePacket *shape, ShapeDrawParams *draw, OpPos4 *pos, void *angles) {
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

void op_shape_tex0_set_range(ShapeAnimation *animation, s64 value, int first, int last) {
    int count = animation->packetCount;
    ShapeFrame *frames = animation->frames;
    ShapeFrame *entry;

    first &= 0xFFFF;
    last &= 0xFFFF;
    /* The original makes a count-only pass before updating packets. */
    for (; count > 0; count--) {
    }
    count = animation->packetCount;
    entry = frames;
    for (; count > 0; count--, entry++) {
        OpShapePacket *packet = shapePacketAt(animation, entry->offset);
        int tbp = packet->tex0.words[0] & 0x3FFF;

        if (tbp >= (u16)first && tbp <= last) {
            packet->tex0.value = value;
        }
    }
}


void op_shape_tex0_set_all(ShapeAnimation *animation, s32 tex0) {
    op_shape_tex0_set_range(animation, tex0, 0, 0x4000);
}

void op_shape_tex0_set_uv_range(ShapeAnimation *table, s32 x, s32 y, s32 first, s32 last)
{
    u32 start = (u16)first;
    register int offset __asm__("$9"); /* DEBT(REG): offset in $9 holds the texture-table entry's packet address. */
    u32 stop;
    u64 v;
    u64 u;
    OpShapePacket *packet;
    u64 value;
    register u64 low __asm__("$2"); /* DEBT(REG): low in $2 holds the all-ones mask and later the combined coordinate field. */
    register u64 mask __asm__("$3"); /* DEBT(REG): mask in $3 holds the clearing mask and later the shifted high coordinate. */

    offset = table->frames[0].offset;
    stop = (u16)last;
    v = (u16)y;
    u = (u16)x;
    packet = (OpShapePacket *)((u8 *)table + offset);
    value = packet->tex0.value;
    MIPS_ADDI0(low, -1);
    mask = 0x3fff;
    __asm__("" : "+r"(mask)); /* DEBT(ORDER): Keep mask live here before the update of mask. */
    mask <<= 37;
    MIPS_ASM_ORI(mask, 0x3fff);
    mask ^= low;
    value &= mask;
    low = u & 0x3fff;
    mask = v & 0x3fff;
    mask <<= 37;
    low |= mask;
    __asm__(""); /* DEBT(ORDER): Keep low live here before the update of value. */
    value |= low;
    op_shape_tex0_set_range(table, value, start, stop);
}

void op_shape_tex0_set_uv(ShapeAnimation *animation, u16 tbp, u16 cbp) {
    op_shape_tex0_set_uv_range(animation, tbp, cbp, 0, 0x4000);
}

void op_shape_tex0_set(ShapeAnimation *animation, s32 tex0) {
    op_shape_tex0_set_all(animation, tex0);
}

/* Moves the textures at oldTbp and the palettes at oldCbp. The mask keeps bits 10 to 13 of the old TBP; op_md_tex0_remap clears all 14. */
void op_shape_tex0_remap(ShapeAnimation *animation, u16 oldTbp, u16 oldCbp, u16 newTbp, u16 newCbp) {
    ShapeFrame *entry;
    s32 count;
    u32 word;
    u32 base;
    OpShapePacket *packet;
    u32 oldCbpBits = oldCbp << 5;
    u32 newCbpBits = newCbp << 5;

    count = animation->packetCount;
    entry = animation->frames;
    for (; count > 0; count--, entry++) {
        packet = shapePacketAt(animation, entry->offset);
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

int op_shape_packet_size(OpShapePacket *packet)
{
    int multiplier = 7;
    if (packet->flags & 8) multiplier = 14;
    return (multiplier * packet->count + 7) * 16;
}

void *op_shape_entry_link(HeapCfg *resource, int index) {
    uptr entryAddress;
    u32 value;

    entryAddress = DISC_ADDR(resource->tbl);
    if (entryAddress > 0xFFFFF) {
        entryAddress += index * 4;
        value = *DISC_PTR(u32, entryAddress);
        if (value == DISC_ADDR(resource)) {
            value = 0;
        }
        return DISC_PTR(void, value);
    }

    entryAddress += index * 4;
    entryAddress += (uptr)resource;
    value = *(u32 *)entryAddress;
    if (value == 0) {
        return 0;
    }
    return (void *)((s32)value + (sptr)resource);
}

void op_shape_draw_dual(void *data, void *draw) {
    op_shape_draw(data, draw);
}
