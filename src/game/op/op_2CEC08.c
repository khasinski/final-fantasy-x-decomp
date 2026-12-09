/* tu_332 0x2cec08-0x2ceff0: medium; unk_2CEC08 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: bitfield/size helpers and wrappers (see w10.h). */
#define func_002CEDD8 _hdr_func_002CEDD8
#include "common.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#undef func_002CEDD8
void func_002CEDD8(s32 arg0, s64 arg1, int arg2, int arg3);

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
#define MMI_SQ_ZERO(off, p) __asm__ volatile("sq $0, " #off "(%0)" : : "r"(p) : "memory")

#define UNIT_MAT(q) do { \
    register s32 _one __asm__("$2") = 0x3F800000; \
    MMI_SQ_ZERO(0x0, q); \
    MMI_SQ_ZERO(0x10, q); \
    MMI_SQ_ZERO(0x20, q); \
    MMI_SQ_ZERO(0x30, q); \
    ((volatile s32 *)(q))[0] = _one; \
    ((volatile s32 *)(q))[5] = _one; \
    ((volatile s32 *)(q))[10] = _one; \
    ((volatile s32 *)(q))[15] = _one; \
} while (0)

extern s32 D_004F3FD0;
extern s32 D_004F4010;
void func_002DCE08(void *, void *, void *);
void func_002DCE38(void *, void *, void *);
void _m2c_func_002CD590(void *, void *) __asm__("func_002CD590");
void _m2c_func_002CEFE8(void *, void *) __asm__("func_002CEFE8");
void func_002B52C0(void *, void *, void *);

typedef struct {
    u32 pad0[4];
    void *mat4;
    u32 pad14[2];
    void *mat7;
} OpDrawCtx;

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

void func_002CEC08(void *a0, void *a1, void *a2) {
    u_long128 q[4];
    OpDrawCtx *ctx = a1;
    OpPos4 *pos = a2;
    register s32 _one3 __asm__("$3");

    UNIT_MAT(q);
    _one3 = 0x3F800000;
    pos->w = _one3;
    func_002DCE08(&q[3], &D_004F3FD0, pos);
    func_002DCE38(q, &D_004F4010, q);
    ctx->mat7 = 0;
    ctx->mat4 = q;
    _m2c_func_002CD590(a0, ctx);
}

void func_002CEC98(void *a0, void *a1, void *a2) {
    u_long128 q[4];
    OpDrawCtx *ctx = a1;
    OpPos4 *pos = a2;
    register s32 _one3 __asm__("$3");

    UNIT_MAT(q);
    _one3 = 0x3F800000;
    pos->w = _one3;
    func_002DCE08(&q[3], &D_004F3FD0, pos);
    func_002DCE38(q, &D_004F4010, q);
    ctx->mat4 = q;
    ctx->mat7 = q;
    _m2c_func_002CEFE8(a0, ctx);
}

void func_002CED28(void *a0, void *a1, void *a2, void *a3) {
    u_long128 q[4];
    OpDrawCtx *ctx = a1;
    OpPos4 *pos = a2;

    UNIT_MAT(q);
    func_002B52C0(q, q, a3);
    pos->w = 0x3F800000;
    func_002DCE08(&q[3], &D_004F3FD0, pos);
    func_002DCE38(q, &D_004F4010, q);
    ctx->mat4 = q;
    ctx->mat7 = q;
    _m2c_func_002CEFE8(a0, ctx);
}

void func_002CEDD8(int address, s64 value, int first, int last) {
    /* DEBT(CAST): the shared resource API passes addresses as integers. */
    W10TextureTable *table = (W10TextureTable *)address;
    int count = table->count;
    s16 *start = &table->entries[0][0];
    s16 *entry;

    first &= 0xFFFF;
    last &= 0xFFFF;
    /* The original makes a count-only pass before updating packets. */
    for (; count > 0; count--) {
    }
    count = table->count;
    entry = start;
    for (; count > 0; count--, entry += 4) {
        W10TexturePacket *packet = (W10TexturePacket *)(address + *entry);
        int id = packet->tag.words[0] & 0x3FFF;

        if (id >= (u16)first && id <= last) {
            packet->tag.value = value;
        }
    }
}


void func_002CEE60(s32 a, s32 b) {
    func_002CEDD8(a, b, 0, 0x4000);
}

void func_002CEE70(s32 address, s32 x, s32 y, s32 first, s32 last)
{
    W10TextureTable *table = (W10TextureTable *)address;
    register u32 start __asm__("$10") = (u16)first; /* DEBT(REG): start in $10 holds one end of the texture entry range. */
    register int offset __asm__("$9"); /* DEBT(REG): offset in $9 holds the texture-table entry's packet address. */
    register u32 stop __asm__("$7"); /* DEBT(REG): stop in $7 holds one end of the texture entry range. */
    register u32 v __asm__("$6"); /* DEBT(REG): v in $6 holds the incoming texture coordinate before masking to fourteen bits. */
    register u32 u __asm__("$8"); /* DEBT(REG): u in $8 holds the incoming texture coordinate before masking to fourteen bits. */
    register W10TexturePacket *packet __asm__("$9"); /* DEBT(REG): packet in $9 holds the texture-table entry's packet address. */
    register u64 value __asm__("$5"); /* DEBT(REG): value in $5 holds the tag value held while the coordinate fields are replaced. */
    register u64 all __asm__("$2"); /* DEBT(REG): all in $2 holds the mask preserving the existing tag fields while replacing coordinates. */
    register u64 mask __asm__("$3"); /* DEBT(REG): mask in $3 holds the mask preserving the existing tag fields while replacing coordinates. */
    register u32 lowBits __asm__("$2"); /* DEBT(REG): lowBits in $2 holds the coordinate field widened and positioned for the packet tag. */
    register u32 highBits __asm__("$3"); /* DEBT(REG): highBits in $3 holds the coordinate field widened and positioned for the packet tag. */
    register u64 low __asm__("$2"); /* DEBT(REG): low in $2 holds the coordinate field widened and positioned for the packet tag. */
    register u64 high __asm__("$3"); /* DEBT(REG): high in $3 holds the coordinate field widened and positioned for the packet tag. */

    __asm__ volatile("" : "+r"(start)); /* DEBT(ORDER): Keep start live here before the update of offset. */
    offset = table->entries[0][0];
    __asm__ volatile("" : "+r"(offset)); /* DEBT(ORDER): Keep offset live here before the update of stop. */
    stop = (u16)last;
    __asm__ volatile("" : "+r"(stop)); /* DEBT(ORDER): Keep stop live here before the update of v. */
    v = (u16)y;
    __asm__ volatile("" : "+r"(v)); /* DEBT(ORDER): Keep v live here before the update of u. */
    u = (u16)x;
    __asm__ volatile("" : "+r"(u)); /* DEBT(ORDER): Keep u live here before the update of packet. */
    packet = (W10TexturePacket *)(address + offset);
    value = packet->tag.value;
    __asm__ volatile("" : "+r"(value)); /* DEBT(ORDER): Keep value live here before the update of mask. */
    __asm__ volatile("addi %0, $0, -1" : "=r"(all));
    mask = 0x3fff;
    __asm__ volatile("" : "+r"(mask)); /* DEBT(ORDER): Keep mask live here before the update of mask. */
    mask <<= 37;
    __asm__ volatile("ori %0, %0, 0x3fff" : "+r"(mask));
    mask ^= all;
    value &= mask;
    __asm__ volatile("" : "+r"(value)); /* DEBT(ORDER): Keep value live here before the update of lowBits. */
    lowBits = u & 0x3fff;
    __asm__ volatile("" : "+r"(lowBits)); /* DEBT(ORDER): Keep lowBits live here before the update of highBits. */
    highBits = v & 0x3fff;
    __asm__ volatile("" : "=r"(low) : "r"(lowBits)); /* DEBT(FAKE): Expose low from lowBits without emitting a move. */
    __asm__ volatile("" : "=r"(high) : "r"(highBits)); /* DEBT(FAKE): Expose high from highBits without emitting a move. */
    high <<= 37;
    low |= high;
    __asm__ volatile("" : "+r"(low)); /* DEBT(ORDER): Keep low live here before the update of value. */
    value |= low;
    func_002CEDD8(address, value, start, stop);
}

void func_002CEEC0(s32 a, u16 b, u16 c) {
    func_002CEE70(a, b, c, 0, 0x4000);
}

void func_002CEED8(s32 a, s32 b) {
    func_002CEE60(a, b);
}

void func_002CEEE0(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    W10TextureTable *table = arg0;
    s16 *entry;
    s32 count;
    register u32 word __asm__("$2");
    W10TexturePacket *packet;
    u32 s2 = arg2 << 5;
    u32 s4 = arg4 << 5;

    count = table->count;
    entry = &table->entries[0][0];
    for (; count > 0; count--, entry += 4) {
        packet = (W10TexturePacket *)((u8 *)arg0 + *entry);
        word = packet->tag.words[0];
        if ((word & 0x3FFF) == arg1) {
            packet->tag.words[0] = (word & 0xFFFFFC00) | arg3;
        }
        word = packet->tag.words[1];
        if ((word & 0x7FFE0) == s2) {
            packet->tag.words[1] = (word & 0xFFF8001F) | s4;
        }
    }
}

/* DEBT(CAST): explicit width views follow the existing shared interfaces. */
int func_002CEF70(W10SoundVoice *voice)
{
    int multiplier = 7;
    if (voice->header.half[0] & 8) multiplier = 14;
    return (multiplier * (s16)voice->header.half[1] + 7) * 16;
}

void *func_002CEF98(u8 *resource, int index) {
    OpResHdr *hdr = (OpResHdr *)resource;
    u32 entryAddress;
    s32 value;

    entryAddress = hdr->tblOff;
    if (entryAddress > 0xFFFFF) {
        entryAddress += index * 4;
        value = *(s32 *)entryAddress;
        if (value == (s32)resource) {
            value = 0;
        }
        return (void *)value;
    }

    entryAddress += index * 4;
    entryAddress += (u32)resource;
    value = *(s32 *)entryAddress;
    if (value == 0) {
        return 0;
    }
    return (void *)(value + (s32)resource);
}

void func_002CEFE8(void) {
    func_002CD590();
}
