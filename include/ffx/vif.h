#ifndef FFX_VIF_H
#define FFX_VIF_H

/* A VIFcode has CMD in bits 24..30, NUM in 16..23 and the immediate in 0..15. */
enum {
    VIF_STCYCL       = 0x01 << 24,
    VIF_OFFSET       = 0x02 << 24,
    VIF_BASE         = 0x03 << 24,
    VIF_STMOD        = 0x05 << 24,
    VIF_MSKPATH3     = 0x06 << 24,
    VIF_MARK         = 0x07 << 24,
    VIF_FLUSHE       = 0x10 << 24,
    VIF_FLUSH        = 0x11 << 24,
    VIF_DIRECTHL     = 0x51 << 24,
    VIF_UNPACK_V4_32 = 0x6C << 24
};

#define VIF_STCYCL_CODE(wl, cl) (VIF_STCYCL | ((wl) << 8) | (cl))
#define VIF_UNPACK_V4_32_CODE(count, dest) ((dest) | ((count) << 16) | VIF_UNPACK_V4_32)

#endif
