#include "iopsound.h"

typedef struct {
    s16 f00;            /* 0x00 */
    s16 f02;            /* 0x02 */
    s32 f04;            /* 0x04 */
    s32 f08;            /* 0x08 */
    s32 f0c;            /* 0x0c */
    s32 f10;            /* 0x10 */
} WaveHdr;

typedef struct {
    s32 f00;            /* 0x00 */
    s32 f04;            /* 0x04 */
    s32 f08;            /* 0x08 */
    WaveHdr *f0c;       /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
} WaveSlot; /* size 0x18 = 24 */

typedef struct {
    s32 lsn;
} SectorInfo;

extern WaveSlot *D_019308;
extern volatile s32 D_019350;
extern s8 D_122570[];
extern s32 *D_0192F4;
extern char *D_018FC0;
extern s32 D_018700;
extern s32 D_01875C;
#if IOP_SOUND_VERSION == 0x136
extern SectorInfo D_018F70[];
#define WAVE_LSN sector->lsn
#else
extern s32 D_018F70;
#define WAVE_LSN D_018F70
#endif
extern char *D_018FB8;
extern u8 *D_018FB4;

extern char D_016168[];
extern char D_016184[];
extern char D_016200[];
extern char D_016268[];
extern char D_01627C[];
extern char D_0162A8[];
extern char D_0162D4[];
extern char D_0162F0[];

extern s32 func_009C14(WaveSlot *);
extern s32 func_009BB0(s32);
extern void func_009B74(WaveSlot *);
extern s32 func_00F4C8(char *);
extern s32 func_00F714(void *, void *, s32, s32);
extern void func_00EFBC(s32, s32);
extern s32 func_00A7A0(s32, void *, s32);
extern void func_00FDF4(s32, void *, s32);
extern s32 func_00FC2C(s32, s32, void *, s32, s32);
extern s32 func_00FE3C(s32, s32);

#if IOP_SOUND_VERSION == 0x136
extern volatile s32 D_05A050;

/* Count both hardware channels before reusing a wave buffer. */
s32 waveTransferComplete(void) {
    D_05A050++;
    return D_05A050;
}
#endif

s32 func_00AAA8(s32 slot_idx, s32 wave_id) {
    s32 found;
    s32 spu_addr;

    if (slot_idx >= 0) {
        WaveSlot *ws = (WaveSlot *)(slot_idx * 24 + (u32)D_019308);
        if (ws->f04 != wave_id) {
            func_009C14(ws);
        }
    }

    found = func_009BB0(wave_id);
    if (found >= 0) {
        if (slot_idx >= 0) {
            WaveSlot *src = (WaveSlot *)(found * 24 + (u32)D_019308);
            if (src->f00 != slot_idx) {
                WaveSlot *dst = (WaveSlot *)(slot_idx * 24 + (u32)D_019308);
                dst->f04 = src->f04;
                dst->f08 = src->f08;
                dst->f0c = src->f0c;
                dst->f10 = src->f10;
                found = slot_idx;
            }
            func_009B74(&D_019308[found]);
            spu_addr = D_019308[found].f0c->f10;
        } else {
            func_009B74(&D_019308[found]);
            spu_addr = D_019308[found].f0c->f10;
        }
    } else {
        s32 file_off;
        s32 rem;
#if IOP_SOUND_VERSION == 0x136
        SectorInfo *sector;
#endif

        while (D_019350 != 0) {
            imp_thbase_33(500);
        }

        file_off = 0;
#if IOP_SOUND_VERSION == 0x136
        sector = D_018F70;
        *(volatile s32 *)&WAVE_LSN = 0;
        D_019350 |= 2;
#else
        D_019350 |= 2;
        WAVE_LSN = 0;
#endif

        if (D_122570[0] != 0) {
            rem = D_0192F4[wave_id];
            file_off = rem << 11;
            rem++;
            imp_sysclib_23(D_018FC0, D_122570);
        } else if (D_018700 == 0) {
            rem = D_0192F4[wave_id];
            WAVE_LSN = D_01875C + rem;
            rem++;
        } else {
            imp_sysclib_19(D_018FC0, D_016268, D_018FB8, wave_id);
            rem = func_00F4C8(D_018FC0);
        }

        spu_addr = 0;
        if (rem > 0) {
            if (D_018700 == 0 && D_122570[0] == 0) {
                func_00F714(&WAVE_LSN, D_018FB4, spu_addr, 0x8000);
            } else {
                if (func_00F714(D_018FC0, D_018FB4, file_off, 0x8000) != 0) {
                    return 1;
                }
            }

            {
                WaveHdr *hdr = (WaveHdr *)D_018FB4;
                if (hdr->f00 != 0x4457) {
                    imp_sysmem_14(D_01627C, D_016168, D_016200, wave_id, *(s32 *)hdr, D_016184);
                    imp_sysmem_14(D_0162A8, D_016168, D_016200, D_01875C, D_01875C, WAVE_LSN, ((SectorInfo *)&WAVE_LSN)->lsn, D_016184);
                    func_00F0D4(1);
                    func_00EFBC(12, *(s32 *)D_018FB4);
                    func_00EFBC(14, D_01875C);
                }
            }

            spu_addr = func_00A7A0(slot_idx, D_018FB4, wave_id);
            if (spu_addr != 0) {
                WaveHdr *hdr = (WaveHdr *)D_018FB4;
                s32 total;
                s32 chunk;
                s32 buf_off;

                rem = hdr->f04;
                found = (hdr->f08 + 3) & ~3;
                {
                    s32 a = found * 4;
                    s32 b = hdr->f0c * 32 + 32;
                    found = a + b;
                }
                total = rem + found;
                chunk = (total > 0x8000) ? 0x8000 : total;

                chunk -= found;
#if IOP_SOUND_VERSION == 0x136
                func_00FDF4(0, waveTransferComplete, 0);
                func_00FDF4(1, waveTransferComplete, 0);
#else
                func_00FDF4(0, NULL, 0);
                func_00FDF4(1, NULL, 0);
#endif

                buf_off = (chunk >> 1) & ~63;
                if (buf_off < 64) {
                    buf_off = chunk;
                }
                slot_idx = chunk - buf_off;
                if (slot_idx == 0) {
#if IOP_SOUND_VERSION == 0x136
                    D_05A050 = 1;
#endif
                    func_00FC2C(0, 0, D_018FB4 + found, spu_addr, buf_off);
                } else {
#if IOP_SOUND_VERSION == 0x136
                    D_05A050 = 0;
#endif
                    func_00FC2C(0, 0, D_018FB4 + found, spu_addr, slot_idx);
                    func_00FC2C(1, 0, D_018FB4 + (found + slot_idx), spu_addr + slot_idx, buf_off);
                }

                spu_addr += chunk;
                rem -= chunk;
                file_off += 0x8000;
                buf_off = 0x8000;

                while (rem > 0) {
                    s32 dma_wait;
                    if (D_018700 == 0 && D_122570[0] == 0) {
                        func_00F714(&WAVE_LSN, D_018FB4 + buf_off, file_off, 0x8000);
                    } else {
                        if (func_00F714(D_018FC0, D_018FB4 + buf_off, file_off, 0x8000) != 0) {
#if IOP_SOUND_VERSION <= 0x20d
                            found = func_009BB0(wave_id);
                            func_009C14(&D_019308[found]);
#else
                            func_009C14(&D_019308[func_009BB0(wave_id)]);
#endif
                            return -1;
                        }
                    }

                    chunk = (rem > 0x8000) ? 0x8000 : rem;

#if IOP_SOUND_VERSION == 0x136
                    while (D_05A050 < 2) {
                        imp_thbase_33(100);
                    }
#else
                    do {
                        dma_wait = func_00FE3C(0, 0) | func_00FE3C(1, 0);
                        if (dma_wait != 0) {
                            imp_thbase_33(100);
                        }
                    } while (dma_wait != 0);
#endif

                    found = (chunk >> 1) & ~63;
                    chunk -= found;
#if IOP_SOUND_VERSION == 0x136
                    D_05A050 = 0;
#elif !IOP_SOUND_SEPTEMBER
                    if ((chunk | found) == 0) {
                        imp_sysmem_14(D_0162D4, chunk, found);
                    }
#endif

                    func_00FC2C(0, 0, D_018FB4 + buf_off, spu_addr, chunk);
                    func_00FC2C(1, 0, D_018FB4 + (buf_off + chunk), spu_addr + chunk, found);
                    rem -= 0x8000;
                    buf_off ^= 0x8000;
                    file_off += 0x8000;
                    spu_addr += 0x8000;
                    if (rem <= 0) {
                        break;
                    }
                    if (rem < 0x800) {
                        rem += 0x800;
                        file_off -= 0x800;
                        spu_addr -= 0x800;
                    }
                }

#if IOP_SOUND_VERSION == 0x136
                while (D_05A050 < 2) {
                    imp_thbase_33(100);
                }
                func_00FDF4(0, NULL, 0);
                func_00FDF4(1, NULL, 0);
#else
                do {
                    s32 dma_wait = func_00FE3C(0, 0) | func_00FE3C(1, 0);
                    if (dma_wait == 0) {
                        break;
                    }
                    imp_thbase_33(100);
                } while (1);
#endif
            }
        } else {
            imp_sysmem_14(D_0162F0, D_016168, D_016200, wave_id, D_016184);
            func_00F0D4(3);
        }

        D_019350 &= ~2;
    }

    return spu_addr;
}
