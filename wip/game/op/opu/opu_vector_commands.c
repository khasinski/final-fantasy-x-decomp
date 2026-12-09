/* WIP replacements for the three coordinate commands in opu_29DC40.c.
 * All component masks were checked against the original code. The compiled
 * functions still set up a stack frame and call the handler; the originals
 * jump directly to it. EE GCC 991111-01 emits jalr v0 even at -O3 with
 * -mno-abicalls -mno-long-calls. Its sibling-call pass requires a named callee.
 * The 2.96 compiler also emits jalr v0 with -foptimize-sibling-calls. */

#include "common.h"
#include "vu0.h"
#include "ffx/t6.h"

extern const u_long128 opuVectorScale[] __asm__("D_003735C0");
extern const u_long128 opuVector256Scale[] __asm__("D_00373620");
extern u16 *(*opuVectorDispatch[])(ScriptThread *, u16 *) __asm__("jtbl_00373518");

static inline void opuDecodeVector(const s16 *src, u_long128 scale)
{
    s32 x = src[0], y = src[1], z = src[2], w = src[3];
    u_long128 xz, yw, packed;

    MMI_OP3V("pextlw", xz, z, x);
    MMI_OP3V("pextlw", yw, w, y);
    MMI_OP3V("pextlw", packed, yw, xz);
    MMI_OP3V("pmulth", packed, packed, scale);
    VU0_QMTC2_NI(31, packed);
    VU0_OP("vitof12.xyzw $vf31, $vf31");
}

/* Enabled lanes consume one field from the packed value and one script halfword. */
static inline void opuVectorLane(u32 flags, u32 mask, float *out, u16 **pc, int additive, int rotate)
{
    s32 bits;
    VU0_QMFC2_NI(bits, 31);
    if (flags & mask) {
        if (additive) {
            float value;
            /* DEBT(FAKE): MIPS_MTC1 explicitly selects the instruction for value, bits. */
            MIPS_MTC1(value, bits);
            *out = value + *out;
        } else {
            __builtin_memcpy(out, &bits, sizeof(bits));
        }
        if (rotate) {
            VU0_OP("vmr32.xyzw $vf31, $vf31");
        }
        ++*pc;
    }
}

static inline u16 *opuStoreVector(ScriptThread *th, u16 *pc, int index,
                                  const u_long128 *scales, int additive)
{
    u32 flags = th->flags;
    u8 *sub = (u8 *)th->sub;
    float *out = (float *)(sub + D_003735B0[index]);

    ++pc;
    opuDecodeVector((const s16 *)pc, scales[index]);
    opuVectorLane(flags, 0x1000, out + 0, &pc, additive, 1);
    opuVectorLane(flags, 0x2000, out + 1, &pc, additive, 1);
    opuVectorLane(flags, 0x4000, out + 2, &pc, additive, 1);
    opuVectorLane(flags, 0x8000, out + 3, &pc, additive, 0);
    if (flags & 0x200) {
        return opuVectorDispatch[sub[0xba]](th, pc);
    }
    return pc;
}

u16 *func_0029E360(ScriptThread *th, u16 *pc)
{
    return opuStoreVector(th, pc, (th->flags & 0x1ff) - 0xa, opuVectorScale, 0);
}

u16 *opu_v_256(ScriptThread *th, u16 *pc)
{
    return opuStoreVector(th, pc, (th->flags >> 9) & 7, opuVector256Scale, 0);
}

u16 *func_0029E598(ScriptThread *th, u16 *pc)
{
    return opuStoreVector(th, pc, (th->flags & 0x1ff) - 0xd6, opuVectorScale, 1);
}
