/* tu_010 0x10d0a0-0x10d6d0: low; ~Ch (config/tu_map.tsv) */
/* Texture upload of characters into GS memory. It sets the GS base address of a character's images and palettes
 * (CLUTs), sends them over the GIF DMA channel, and sends the current pictures of an animated texture over VIF1.
 * Particle effects and ATEL scripts call the upload directly. The rest is loose helpers: the VIF1 interrupt that
 * counts finished chains, a GS screen clear, and the save flag that forces projected shadows in battle. */
#include "common.h"
#include "ch_func_check.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"

#include "ffx/chr_gs_packet.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"


extern char g_ChrVu1Label[];
extern void Sg_DumpWords(u32 *addr, int size, void *p);
extern void Sg_Break(void);

int func_0010D008(void)
{
    Sg_DumpWords((u32 *)0x1100C000, 0x4000, g_ChrVu1Label);
    SYNC();
    EI();
    Sg_Break();
    return 0;
}

extern volatile int g_ChrVif1ChainEndCount; /* volatile: VIF1 interrupt counter */

int Ch_Vif1ChainEndHandler(void)
{
    if ((*(volatile u32 *)0x10009000 & 0xFFFF0000) == 0xF0000000) { /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
        g_ChrVif1ChainEndCount++;
        Sg_StoreVif1IntrTime();
    }
    SYNC();
    EI();
    return 0;
}

s32 Ch_TextureSetBase(ChrTextureUpload *tbl, int cnt, int base, int idx)
{
    int i;

    if (idx == -1) {
        for (i = 0; i < cnt; i++, tbl++) {
            tbl->fixedBase = base;
            tbl->tbp = base;
            Sg_GsloadSetBase(tbl);
            if (base != -1) {
                base += tbl->blocks;
            }
        }
    } else {
#ifdef FFX_TARGET_OPM
        extern char g_ChDrawTextureRangeFmt[];
        void DebugPrintf(char *fmt, ...);

        if (cnt < idx) {
            DebugPrintf(g_ChDrawTextureRangeFmt, idx, cnt);
            return base;
        }
#endif
        tbl += idx;
        tbl->fixedBase = base;
        tbl->tbp = base;
        Sg_GsloadSetBase(tbl);
        if (base != -1) {
            base += tbl->blocks;
        }
    }
    return base;
}


void ch_TextureLoad(ChrTextureUpload *uploads, int cnt, int unused)
{
    ChrTextureUpload *tbl = uploads;
    s64 pkt[6];
    int i;
    int loaded = 0;

    for (i = 0; i < cnt; i++, tbl++) {
        if (tbl->fixedBase != -1) {
            s32 p;
            s32 qwc;

            tbl->tbp = tbl->fixedBase;
            Sg_GsloadSetBase(tbl);
            p = tbl->data;
            if (p != 0) {
                sceDmaSync(dmaGif, 0, 0);
                loaded = 1;
                ((s32 *)pkt)[1] = (s32)(uptr)tbl + 0x10;
                ((s32 *)pkt)[0] = 0x30000005;
                pkt[1] = 0;
                pkt[3] = 0;
                qwc = *DISC_PTR(s32, p - 0x10) & 0x7FFF;
                ((s32 *)pkt)[5] = tbl->data - 0x10;
                ((s32 *)pkt)[4] = qwc + 1;
                FlushCache(0);
                sceDmaSend(dmaGif, pkt);
            }
        }
    }
    if (loaded != 0) {
        sceDmaSync(dmaGif, 0, 0);
        pkt[0] = 0x70000002;
        pkt[2] = 0x1000000000008001L;
        pkt[3] = 0xE;
        pkt[5] = GS_REG_TEXFLUSH;
        pkt[1] = 0;
        FlushCache(0);
        sceDmaSend(dmaGif, pkt);
    }
    sceDmaSync(dmaGif, 0, 0);
}

u16 Ch_TextureGetImageBase(Chr *o, s32 i) {
    ChrTextureUpload *e = o->imageUploads;
    if (o->imageCount < i) {
        return 0;
    }
    return e[i].tbp;
}

u16 Ch_TextureGetClutBase(Chr *o, s32 i) {
    ChrTextureUpload *e = o->clutUploads;
    if (o->clutCount < i) {
        return 0;
    }
    return e[i].tbp;
}

s32 Ch_TextureGetImageAddr(Chr *o, s32 i) {
    ChrTextureUpload *e = o->imageUploads;
    if (o->imageCount < i) {
        return 0;
    }
    return e[i].data;
}

s32 Ch_TextureGetClutAddr(Chr *o, s32 i) {
    ChrTextureUpload *e = o->clutUploads;
    if (o->clutCount < i) {
        return 0;
    }
    return e[i].data;
}

s32 Ch_TextureSetImageBase(Chr *chr, s32 v, s32 w)
{
    return Ch_TextureSetBase(chr->imageUploads, chr->imageCount, w, v);
}

s32 Ch_TextureSetClutBase(Chr *chr, s32 v, s32 w)
{
    return Ch_TextureSetBase(chr->clutUploads, chr->clutCount, w, v);
}

extern DmaChannel *dmaVif1; /* DMA channel handle passed to sceDmaSend */
void Ch_TextureLoadAnim(Chr *chr) {
    u64 packet[0xA00 / 8];
    u64 *end;

    CH_CHECK_LOCAL(g_ChDraw, chr, 1280);
    if (chr->textureAnim != 0) {
        if (g_ChrTextureAnimOn != 0) {
            end = chr_texanim_draw(chr->textureAnimSlot, packet, Ch_TextureGetImageAddr(chr, 0));
            if (end != packet) {
#ifdef FFX_TARGET_OPM
                extern char g_ChDrawPacketLimitExpr[];
                CH_ASSERT(g_ChDraw, (sptr)end < (sptr)(packet + 0x140), g_ChDrawPacketLimitExpr, 1285, 0);
#endif
                end[1] = 0;
                end[0] = 0x70000000;
                FlushCache(0);
                do {
                } while (*(volatile s32 *)0x10009000 & 0x100); /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
                sceDmaSend(dmaVif1, packet);
                do {

                } while (*(volatile s32 *)0x10009000 & 0x100); /* volatile: DMA D1_CHCR (VIF1) (HW MMIO) */
            }
        }
    }
}

void Ch_TextureLoadImage(Chr *chr, int v)
{
    CH_CHECK(g_ChDraw, chr, 1295);
    ch_TextureLoad(chr->imageUploads, chr->imageCount, v);
    Ch_TextureLoadAnim(chr);
}

void Ch_TextureLoadClut(Chr *chr, int v)
{
    CH_CHECK(g_ChDraw, chr, 1301);
    ch_TextureLoad(chr->clutUploads, chr->clutCount, v);
}

GsAdEntry *Sg_GsGet(void);
void Sg_GsInc(void);
void Sg_GsZBUF(int zmsk);
void Sg_GsXYZF2L(int x, int y, int z);

void Sg_GsClear(int fbp, int fbw, int h, int rgba)
{
    GsAdEntry *p;

    Sg_GsSetPacket(0);
    Sg_GsStart();
    p = Sg_GsGet();
    p->data.raw = ((fbp / 0x800) & 0x1FF) | ((s64)((fbw / 0x40) & 0x3F) << 16);
    p->reg.d = GS_REG_FRAME_1;
    p->data.xyz.z = 0;
    p++;
    p->reg.d = GS_REG_XYOFFSET_1;
    p->data.raw = 0;
    p++;
    p->data.raw = ((s64)(fbw - 1) << 16) | ((s64)(h - 1) << 48);
    p->reg.d = GS_REG_SCISSOR_1;
    Sg_GsInc();
    Sg_GsInc();
    Sg_GsInc();
    Sg_GsTEST(0, 0, 0, 0, 0, 0, 0, 0);
    Sg_GsZBUF(1);
    Sg_GsPRIM(6);
    Sg_GsRGBAQ(rgba & 0xFF, (rgba >> 8) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 24) & 0xFF);
    Sg_GsXYZF2L(0, 0, 0);
    Sg_GsXYZF2L(fbw << 4, h << 4, 0);
    Sg_GsZBUF(0);
    Sg_GsEnd();
}

extern void *g_ChrShadowHideFlagPtr;
int Ch_IsShadowHidden(Chr *chr)
{
    u8 *p;
    void *ptr;

    p = (u8 *)TkGetSaveEventAddress();
    ptr = p + 0xD2;
    g_ChrShadowHideFlagPtr = ptr;
    *(void **)0x00100000 = ptr;
    if (MsBattleCheck() == 0) {
        return 0;
    }
    if (chr->motionType == 2) {
        return 0;
    }
    if (chr->motionType == 3) {
        return 0;
    }
    return p[0xD2];
}

SgPointLight **Sg_PLightGetPtr(void)
{
    return &g_SgPLightList;
}
