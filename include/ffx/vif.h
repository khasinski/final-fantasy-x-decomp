#ifndef FFX_VIF_H
#define FFX_VIF_H

/* A VIFcode has CMD in bits 24..30, NUM in 16..23 and the immediate in 0..15. */
enum {
    VIF_NOP          = 0x00 << 24,
    VIF_STCYCL       = 0x01 << 24,
    VIF_OFFSET       = 0x02 << 24,
    VIF_BASE         = 0x03 << 24,
    VIF_ITOP         = 0x04 << 24,
    VIF_STMOD        = 0x05 << 24,
    VIF_MSKPATH3     = 0x06 << 24,
    VIF_MARK         = 0x07 << 24,
    VIF_FLUSHE       = 0x10 << 24,
    VIF_FLUSH        = 0x11 << 24,
    VIF_FLUSHA       = 0x13 << 24,
    VIF_MSCAL        = 0x14 << 24,
    VIF_MSCALF       = 0x15 << 24,
    VIF_MSCNT        = 0x17 << 24,
    VIF_STMASK       = 0x20 << 24,
    VIF_STROW        = 0x30 << 24,
    VIF_STCOL        = 0x31 << 24,
    VIF_MPG          = 0x4A << 24,
    VIF_DIRECT       = 0x50 << 24,
    VIF_DIRECTHL     = 0x51 << 24,
    VIF_UNPACK       = 0x60 << 24,
    VIF_UNPACK_V4_32 = 0x6C << 24
};

#define VIF_OPCODE(code) (((code) >> 24) & 0x7f)
#define VIF_STCYCL_CODE(wl, cl) (VIF_STCYCL | ((wl) << 8) | (cl))
#define VIF_UNPACK_V4_32_CODE(count, dest) ((dest) | ((count) << 16) | VIF_UNPACK_V4_32)

#endif
