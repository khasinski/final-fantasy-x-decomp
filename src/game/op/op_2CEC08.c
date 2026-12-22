/* tu_332 0x2cec08-0x2ceff0: medium; unk_2CEC08 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: bitfield/size helpers and wrappers (see w10.h). */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"

/* INLINE_ASM: Zero 4x4 matrix at q via 128-bit sq $0 and write 1.0f diagonal (matches op_unit_m).
 * Evidence (docs/ASM_POLICY.md §6 rule 2): 128-bit MMI sq $0 quadword stores interleaved with 1.0f diagonal setup.
 * Consumes: q (4x4 float matrix base); clobbers: $2 (explicitly written by lui $2, 0x3f80), memory. */
#define UNIT_MAT(q) do { \
    __asm__ volatile( \
        "lui $2, 0x3f80\n\t" \
        "sq $0, 0x0(%0)\n\t" \
        "sq $0, 0x10(%0)\n\t" \
        "sq $0, 0x20(%0)\n\t" \
        "sq $0, 0x30(%0)\n\t" \
        "sw $2, 0x0(%0)\n\t" \
        "sw $2, 0x14(%0)\n\t" \
        "sw $2, 0x28(%0)\n\t" \
        "sw $2, 0x3c(%0)" \
        : : "r"(q) : "$2", "memory"); \
} while (0)

extern s32 g_OpCameraMatrix;
extern s32 g_OpScreenMatrix;
void sceVu0ApplyMatrix(void *, void *, void *);
void sceVu0MulMatrix(void *, const void *, const void *);
void op_rot_m(void *, void *, void *);


typedef struct {
    float x;
    float y;
    float z;
    s32 w;
} OpPos4;

typedef struct {
    u8 pad0[0x18];
    u32 tblOff;
} OpResHdr;

void op_shape_draw_at(void *a0, void *a1, void *a2) {
    u_long128 q[4];
    ShapeDrawParams *ctx = a1;
    OpPos4 *pos = a2;
    UNIT_MAT(q);
    pos->w = 0x3F800000;
    sceVu0ApplyMatrix(&q[3], &g_OpCameraMatrix, pos);
    sceVu0MulMatrix(q, &g_OpScreenMatrix, q);
    ctx->secondMatrix = 0;
    ctx->matrix = q;
    op_shape_draw(a0, ctx);
}

void op_shape_draw_at_dual(void *a0, void *a1, void *a2) {
    u_long128 q[4];
    ShapeDrawParams *ctx = a1;
    OpPos4 *pos = a2;
    UNIT_MAT(q);
    pos->w = 0x3F800000;
    sceVu0ApplyMatrix(&q[3], &g_OpCameraMatrix, pos);
    sceVu0MulMatrix(q, &g_OpScreenMatrix, q);
    ctx->matrix = q;
    ctx->secondMatrix = q;
    op_shape_draw_dual(a0, ctx);
}

void op_shape_draw_at_rot_dual(void *a0, void *a1, void *a2, void *a3) {
    u_long128 q[4];
    ShapeDrawParams *ctx = a1;
    OpPos4 *pos = a2;

    UNIT_MAT(q);
    op_rot_m(q, q, a3);
    pos->w = 0x3F800000;
    sceVu0ApplyMatrix(&q[3], &g_OpCameraMatrix, pos);
    sceVu0MulMatrix(q, &g_OpScreenMatrix, q);
    ctx->matrix = q;
    ctx->secondMatrix = q;
    op_shape_draw_dual(a0, ctx);
}

void op_shape_tex0_set_range(ShapeAnimation *table, s64 value, int first, int last) {
    int count = table->packetCount;
    ShapeFrame *start = table->frames;
    ShapeFrame *entry;

    first &= 0xFFFF;
    last &= 0xFFFF;
    /* The original makes a count-only pass before updating packets. */
    for (; count > 0; count--) {
    }
    count = table->packetCount;
    entry = start;
    for (; count > 0; count--, entry++) {
        OpShapePacket *packet = shapePacketAt(table, entry->offset);
        int id = packet->tex0.words[0] & 0x3FFF;

        if (id >= (u16)first && id <= last) {
            packet->tex0.value = value;
        }
    }
}


void op_shape_tex0_set_all(ShapeAnimation *a, s32 b) {
    op_shape_tex0_set_range(a, b, 0, 0x4000);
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
    __asm__ volatile("addi %0, $0, -1" : "=r"(low));
    mask = 0x3fff;
    __asm__("" : "+r"(mask)); /* DEBT(ORDER): Keep mask live here before the update of mask. */
    mask <<= 37;
    __asm__ volatile("ori %0, %0, 0x3fff" : "+r"(mask));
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

void op_shape_tex0_set_uv(ShapeAnimation *a, u16 b, u16 c) {
    op_shape_tex0_set_uv_range(a, b, c, 0, 0x4000);
}

void op_shape_tex0_set(ShapeAnimation *a, s32 b) {
    op_shape_tex0_set_all(a, b);
}

void op_shape_tex0_remap(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    ShapeAnimation *table = arg0;
    ShapeFrame *entry;
    s32 count;
    /* DEBT(REG): reuse v0 when patching the two halves of the texture tag. */
    register u32 word __asm__("$2");
    OpShapePacket *packet;
    u32 s2 = arg2 << 5;
    u32 s4 = arg4 << 5;

    count = table->packetCount;
    entry = table->frames;
    for (; count > 0; count--, entry++) {
        packet = shapePacketAt(arg0, entry->offset);
        word = packet->tex0.words[0];
        if ((word & 0x3FFF) == arg1) {
            packet->tex0.words[0] = (word & 0xFFFFFC00) | arg3;
        }
        word = packet->tex0.words[1];
        if ((word & 0x7FFE0) == s2) {
            packet->tex0.words[1] = (word & 0xFFF8001F) | s4;
        }
    }
}

int op_shape_packet_size(OpShapePacket *packet)
{
    int multiplier = 7;
    if (packet->flags & 8) multiplier = 14;
    return (multiplier * packet->count + 7) * 16;
}

void *op_shape_entry_link(u8 *resource, int index) {
    OpResHdr *hdr = (OpResHdr *)resource;
    uptr entryAddress;
    u32 value;

    entryAddress = hdr->tblOff;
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
