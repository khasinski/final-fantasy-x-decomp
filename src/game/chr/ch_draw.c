/* tu_009 0x10ad70-0x10d0a0: low; ~Ch (config/tu_map.tsv) */
/* Drawing of all characters. Ch_DrawMain, called by Sg_MainLoop, tests each character against the screen, computes
 * skin, cloth and light, and sorts the visible ones by depth. For each it then sends the textures and palettes and
 * builds the VU1 packets of its models with color, specular, light and shadow settings. The simple round shadow is a
 * dark circle at ground height; the other shadow is the model projected flat. */
#include "common.h"
#include "ch_func_check.h"
#ifdef FFX_TARGET_OPM
extern char g_ChDrawIndexExpr[], g_ChDrawAlphaError[];
extern char g_ChCalcPoolFmt[], g_ChCalcPoolWarning[], g_ChCalcPoolDetailFmt[], g_ChCalcPoolTitle[];
extern char g_ChDrawEntitiesExpr[], g_ChDrawModelDataExpr[], g_ChDrawSlotsExpr[], g_ChDrawHeaderExpr[];
extern char g_ChDrawIndexFmt[], g_ChDrawIndexError[], g_ChDrawShadeRExpr[], g_ChDrawShadeGExpr[], g_ChDrawShadeBExpr[];
extern char g_ChDrawShadowLowExpr[], g_ChDrawShadowHighExpr[], g_ChDrawShadowError[], g_ChDrawVif1HandlerFmt[];
void DebugPrintfEuc(char *fmt, ...);
void Sg_DbBoxX(s32 left, s32 top, s32 right, s32 bottom);
int AddDmacHandler(int channel, int (*handler)(void), int next);
int Ch_Vif1ChainEndHandler(void);
int EnableDmac(int channel);
int EnableIntc(int cause);
#endif
#include "ffx/dma_channel.h"
#include "ffx/ee_regs.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"
#include "chr_packet.h"

extern char g_ChrCheckLineFmt[];

void Ch_Check(const char *file, s32 line)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p->hdr->modelCount == 0) {
            sprintf(g_SgStringWorkBuf, g_ChrCheckLineFmt, p->name, file, line);
#ifdef FFX_TARGET_OPM
            CH_ASSERT(g_ChCalc, p->hdr->modelCount, g_ChCalcModelsExpr, 1801, g_SgStringWorkBuf);
#endif
        }
    }
}

int Ch_CheckNbBattleChr(void)
{
#ifdef FFX_TARGET_OPM
    Chr *p;
    int players = 0;
    int freeSlots = 0;
    int gap;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            freeSlots++;
        } else {
            if (p->id <= 9) {
                players++;
            }
            if (p->bindTarget && p->bindTarget->id <= 9) {
                players++;
            }
        }
    }
    gap = freeSlots - 21;
    freeSlots = gap + players;
    freeSlots -= 7;
    DebugPrintf(g_ChCalcPoolFmt, g_ChrPoolCount, players, freeSlots);
    if (freeSlots < 0) {
        DebugPrintfEuc(g_ChCalcPoolWarning);
        sprintf(g_SgStringWorkBuf, g_ChCalcPoolDetailFmt, g_ChrPoolCount, players, freeSlots);
        yiAssert(1, g_ChCalcPoolTitle, g_SgStringWorkBuf);
    }
#endif
    NO_RESULT;
}

s32 Ch_EnableSetTexture(s32 on)
{
    s8 old = g_ChrEnableTexture;

    g_ChrEnableTexture = on & 1;
    if (on != old && ffx_debugmode) {
        func_2035A80();
    }
    return old;
}

s8 Ch_EnableGetTexture(void)
{
    return g_ChrEnableTexture;
}

s8 Ch_SysSetSwitch7d8(s32 on)
{
    s8 old = D_00303690;

    D_00303690 = on & 1;
    return old;
}

void Ch_SysToggleSwitch7d8(void)
{
    D_00303690 = (D_00303690 + 1) & 1;
}

extern float g_ChrCircleCos[];
extern float g_ChrCircleSin[];

void Ch_InitCircleTable(void)
{
    int i;
    float a;

    for (i = 0; i < 13; i++) {
        a = (float)i * (3.141592f * 2.0f) / 12.0f;
        g_ChrCircleCos[i] = cosf(a);
        g_ChrCircleSin[i] = sinf(a);
    }
}

void Ch_ShadowSetHeight(Chr *chr, float height)
{
    CH_CHECK(g_ChDraw, chr, 98);
    chr->shadowHeight = height;
}

extern void *g_ChrShadowPacketHead;

typedef union {
    struct {
        u64 q0;
        u64 q8;
    } q;
    struct {
        u32 w0, w4, w8, wC;
    } w;
    struct {
        u8 r, g, b, a;
        u32 pad4;
        u64 q8;
    } rgba;
} ShadowPkt;

typedef struct {
    float x, y, z, w;
} ShadowVec4;

ShadowPkt *Ch_ShadowBuildCirclePacket(void *mat, ShadowPkt *pkt, float r, float alpha, float y)
{
    float center[4];
    u8 pad10[0xA0];
    ShadowVec4 ring[13];
    u8 pad180[0x30];
    ShadowPkt *orig = pkt;
    ShadowVec4 *vp;
    s32 i;
    s32 clipped;

    vp = ring;
    for (i = 0; i < 13; i++, vp++) {
        vp->x = g_ChrCircleCos[i] * r;
        vp->y = y;
        vp->z = g_ChrCircleSin[i] * r;
        vp->w = 1.0f;
    }
    pkt->q.q0 = 0; /* in the original code too: sd $0,0($16) at 0x10B030, overwritten at 0x10B068 */
    g_ChrShadowPacketHead = pkt;
    pkt->q.q0 = 0x0126C00000008001ULL;
    pkt->q.q8 = 0x4444444444444E4EULL;
    pkt++;
    pkt->w.w8 = 0;
    pkt->rgba.b = 0;
    pkt->rgba.g = 0;
    pkt->rgba.r = 0;
    pkt->rgba.a = (s32)(alpha * 104.0f);
    pkt->q.q8 = 1;
    pkt++;
    center[0] = 0.0f;
    center[1] = y;
    center[2] = 0.0f;
    center[3] = 1.0f;
    sceVu0RotTransPers(pkt, mat, center, 0);
    if ((s32)pkt->w.w0 < 0x6E70) {
        return orig;
    }
    if ((s32)pkt->w.w0 > 0x9190) {
        return orig;
    }
    if ((s32)pkt->w.w4 < 0x71C0) {
        return orig;
    }
    if ((s32)pkt->w.w4 > 0x8E40) {
        return orig;
    }
    if (pkt->w.w8 > 0x7FFFFFFU) {
        return orig;
    }
    pkt++;
    pkt->w.w8 = 0;
    pkt->q.q8 = 1;
    pkt->rgba.b = 0;
    pkt->rgba.g = 0;
    pkt->rgba.r = 0;
    pkt->rgba.a = 0;
    pkt++;
    clipped = 0;
    for (i = 0; i < 13; i++) {
        sceVu0RotTransPers(pkt, mat, &ring[i], 0);
        pkt->w.wC = 0;
        if ((s32)pkt->w.w0 < 0x6E70) {
            pkt->w.w0 = 0x6E70;
        } else if ((s32)pkt->w.w0 > 0x9190) {
            pkt->w.w0 = 0x9190;
        }
        if ((s32)pkt->w.w4 < 0x71C0) {
            pkt->w.w4 = 0x71C0;
        } else if ((s32)pkt->w.w4 > 0x8E40) {
            pkt->w.w4 = 0x8E40;
        }
        if (pkt->w.w8 > 0x7FFFFFFU) {
            clipped = 1;
            pkt->w.wC |= 0x8000;
        } else if (clipped != 0) {
            clipped = 0;
            pkt->w.wC |= 0x8000;
        }
        pkt++;
    }
    return pkt;
}

extern float g_ChrWorldToScreen[4][4];

ShadowPkt *Ch_DrawSingleShadow(Chr *chr, void *unused, ShadowPkt *pkt)
{
    struct {
        u8 pad00[0x10];
        float matrix[4][4];
        u8 pad50[0xC0];
    } frame;
    float radius;
    float (*matrix)[4] = chr->matrix120;

    sceVu0UnitMatrix(frame.matrix);
    frame.matrix[0][1] = chr->normal[0];
    frame.matrix[1][1] = chr->normal[1];
    frame.matrix[2][1] = chr->normal[2];
    frame.matrix[3][0] = chr->bottom.x;
    frame.matrix[3][1] = chr->groundY;
    frame.matrix[3][2] = chr->bottom.z;
    sceVu0MulMatrix(matrix, g_ChrWorldToScreen, frame.matrix);
    radius = chr->thickness * 1.3;
    if (chr->id == 7 || chr->id == 0x6B) {
        radius = 3.9f;
    }
    return Ch_ShadowBuildCirclePacket(matrix, pkt, radius, chr->tweens[CHR_TWEEN_ALPHA].cur, chr->shadowHeight);
}

void Ch_SetDrawIcon(s32 on)
{
    g_ChrDrawIcon = on & 0x1;
}

s8 Ch_GetDrawIcon(void)
{
    return g_ChrDrawIcon;
}

void Ch_SetDrawIcon2(s32 on)
{
    g_ChrDrawIcon2 = on & 0x1;
}

s8 Ch_GetDrawIcon2(void)
{
    return g_ChrDrawIcon2;
}

extern s8 g_ChrScreenBoundOptpos[];
struct Chr;

s32 Ch_CalcScreenBounds(Chr *chr, void *worldToScreen)
{
    s32 pts[6][4];
    s32 tmp[4];
    s32 min_y = 0x11C80;
    s32 min_x = 0x12320;
    u32 min_z = 0x7FFFFFFF;
    s32 max_x = (s32)0xFFFF2320;
    s32 max_y = (s32)0xFFFF1C80;
    u32 i;
    s8 *idx = g_ChrScreenBoundOptpos;
    int dx, dy, d;
    u64 vis;

    for (i = 0; i < 6; i++) {
        Ch_OptposGet(chr, *idx, tmp);
        sceVu0RotTransPers(pts[i], worldToScreen, tmp, 0);
        idx++;
        if (pts[i][0] < min_x) {
            min_x = pts[i][0];
        }
        if (pts[i][0] > max_x) {
            max_x = pts[i][0];
        }
        if (pts[i][1] < min_y) {
            min_y = pts[i][1];
        }
        if (pts[i][1] > max_y) {
            max_y = pts[i][1];
        }
        if ((u32)pts[i][2] < min_z) {
            min_z = pts[i][2];
        }
    }

    dx = max_x - min_x;
    dy = max_y - min_y;
    if (dy < dx) {
        dy = dx;
    }
    d = dy;
    chr->drawOrderZ = min_z;
    chr->screenSize = (float)d;

    vis = 0;
    if (max_x <= 0x918F && min_x >= 0x6E71 && max_y <= 0x8E3F && min_y >= 0x71C1) {
        vis = 1;
    }
#ifdef FFX_TARGET_OPM
    ((struct { unsigned long padding:28, visible:1; } *)&chr->flags)->visible = vis;
#else
    chr->flags.raw = (chr->flags.raw & ~(1ULL << CHR_FLAG_ON_SCREEN)) | (vis << CHR_FLAG_ON_SCREEN);
#endif

    if (max_x < 0x6E70) {
        return 6;
    }
    if (min_x > 0x9190) {
        return 5;
    }
    if (max_y < 0x71C0) {
        return 4;
    }
    if (min_y > 0x8E40) {
        return 3;
    }
    if (min_z > 0x8000000U) {
        return 2;
    }
#ifdef FFX_TARGET_OPM
    if (g_ChrDrawIcon) {
        if ((s32)(chr->flags.raw >> CHR_FLAG_ON_SCREEN) & 1) {
            Sg_DbColor(255, 0, 255);
        } else {
            Sg_DbColor(255, 0, 0);
        }
        Sg_DbBoxX(min_x, min_y, max_x, max_y);
    }
#endif
    return 0;
}

s32 Ch_CalcScreenBounds(Chr *chr, void *worldToScreen);

s32 Ch_CullByDistance(Chr *chr)
{
    u8 pad0[0x10];
    ChrVector v;
    ChrVector cam;
    u8 unused[0x80];
    s32 out[4];
    float d;
    s32 r;

    chr->hideFlags &= (u8)~(CHR_HIDE_OFF_SCREEN | CHR_HIDE_DISTANCE);
    chr->flags.raw &= ~(1L << CHR_FLAG_ON_SCREEN);
    v = chr->bottom;
    MsCameraGetPosNow(1, &cam.x);
    v.x -= cam.x;
    v.y -= cam.y;
    v.z -= cam.z;
    d = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    chr->cameraDistance = d;
    if (chr->hideFlags != 0) {
        return 1;
    }
    r = Ch_CalcScreenBounds(chr, g_ChrWorldToScreen);
    sceVu0RotTransPers(out, g_ChrWorldToScreen, &chr->bottom, 0);
    chr->drawOrderZ = out[2];
    if (FLAGS_BIT(chr, CHR_FLAG_CLIP)) {
        if (r != 0) {
            chr->hideFlags |= CHR_HIDE_OFF_SCREEN;
            return 1;
        }
        if (chr->clipZ < d) {
            chr->hideFlags |= CHR_HIDE_DISTANCE;
            return 1;
        }
    }
    return 0;
}

void Ch_TextureSetTex0(Chr *chr)
{
    ChrTextureInfo *base = chr->textureLinks;
    ChrTextureUpload *up;
    int i;

    g_ChrCurTextureLinks = base;
    if (base == 0) {
        return;
    }
    for (i = 0; i < chr->textureLinkCount; i++) {
        up = chr->imageUploads;
        base[i].tex0.bits.TBP0 = up[base[i].imageIndex].tbp;
        up = chr->clutUploads;
        base[i].tex0.bits.CBP = up[base[i].clutIndex].tbp;
    }
}

void Ch_DrawEnEffect(Chr *chr, s32 on)
{
    FLAGS_SET(chr, CHR_FLAG_EFFECT_DRAWS, on);
}

void Ch_ModelGetMatrix(Chr *chr, s32 i, void *dst)
{
    if (dst) {
        ChrSlotData *d = chr->ents[i].data;

        sceVu0MulMatrix(dst, chr->rootBone.matrix10, chr->slots[d->boneIndex].baseMatrix);
    }
}

void *Ch_ModelGetBaseMatrix(Chr *chr, s32 i, void *dst)
{
    ChrSlotData *d;
    u8 *p;

#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChDraw, chr->ents, g_ChDrawEntitiesExpr, 372, 0);
    CH_ASSERT(g_ChDraw, chr->ents[i].data, g_ChDrawModelDataExpr, 373, 0);
    CH_ASSERT(g_ChDraw, chr->slots, g_ChDrawSlotsExpr, 374, 0);
    CH_ASSERT(g_ChDraw, chr->hdr, g_ChDrawHeaderExpr, 375, 0);
    if (i >= chr->hdr->modelCount) {
        DebugPrintf(g_ChDrawIndexFmt, chr->name, i, chr->hdr->modelCount);
        CH_ASSERT(g_ChDraw, i < chr->hdr->modelCount, g_ChDrawIndexExpr, 381, g_ChDrawIndexError);
    }
#endif
    d = chr->ents[i].data;
    p = chr->slots[d->boneIndex].baseMatrix;

    if (dst) {
        sceVu0CopyMatrix(dst, p);
    }
    return p;
}

s32 Ch_ModelCalcSizeEffectPacket(Chr *chr, int i)
{
    ChrEnt *e = &chr->ents[i];

    g_ChrCurTextureLinks = 0;
    Ch_EffectPacketSetPtr(0);
    Ch_EffectPacketCreateMain(e);
    return Ch_EffectPacketGetSize();
}

void Ch_ModelCreateEffectPacket(Chr *chr, s32 index, sptr value)
{
    ChrEnt *entry;

    entry = &chr->ents[index];
    sg_setvtex_and_normal(entry->positions, entry->normals);
    g_ChrCurTextureLinks = g_ChrEnableTexture ? chr->textureLinks : 0;
    Ch_TextureSetTex0(chr);
    Ch_EffectPacketSetPtr(value);
    Ch_EffectPacketCreateMain(entry);
}

s32 Ch_GetNbModel(Chr *chr)
{
    ChrHdr *hdr = chr->hdr;

    if (hdr->version >= 0x831) {
        return hdr->modelCount;
    }
    return 0;
}

u16 Ch_GetNbElem(Chr *chr)
{
    return chr->hdr->boneCount;
}

V2Vec4 *Ch_PacketGetLocalLightMatrixPtr(void)
{
    return g_ChrPacketLocalLightMatrix;
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_0010B968(s32 v)
{
    D_003036A0 = v;
}

ChrDmaTag *Ch_EffectPacketAddRefTag(Chr *unused, ChrDmaTag *p)
{
    p->tag = 0x30000008;
    p->address = (u32)(uptr)Ch_EffectPacketGetBuffer();
    p->vif = 0;
    return p + 1;
}

void Ch_TextureAnimSetEnable(Chr *chr, s32 on)
{
    CH_CHECK(g_ChDraw, chr, 459);
    FLAGS_SET(chr, CHR_FLAG_TEXTURE_ANIM, on);
}

void Sg_GuiSetTextureAnim(s8 on)
{
    g_ChrTextureAnimOn = on;
}

s8 Sg_GuiGetTextureAnim(void)
{
    return g_ChrTextureAnimOn;
}

s32 Chr_RangeClass(s32 start, s32 end, s32 otherStart, s32 otherEnd)
{
    if (start == end) {
        return 1;
    }
    if (start < end) {
        if (otherStart >= start && otherStart < end) {
            return 2;
        }
        if (otherEnd >= start && otherEnd < end) {
            return 4;
        }
    } else {
        if (otherStart >= start || otherStart < end) {
            return 3;
        }
        if (otherEnd >= start || otherEnd < end) {
            return 5;
        }
    }
    return 0;
}

typedef struct {
    u8 pad[0x7FEC];
    u32 vif1;
    u32 gif;
} TexDataHdr;

extern s32 g_ChrTexDynCursor;
extern s32 g_ChrTexDynLimit;
extern s32 g_ChrTexDynBase;
extern s32 g_ChrImagePrevStart;
extern s32 g_ChrImagePrevEnd;
extern s32 g_ChrClutVramCursor;
extern s32 g_ChrClutVramLimit;
extern s32 g_ChrClutVramBase;
extern s32 g_ChrClutPrevStart;
extern s32 g_ChrClutPrevEnd;

QwPkt *Ch_TextureUploadDynamic(Chr *chr, QwPkt *pkt)
{
    ChrTextureUpload *t;
    s32 i;
    s32 first;
    s32 last_end;
    s32 prev_end;
    s32 prev_start;
    s32 need_flush;

    if (!g_ChrEnableTexture) {
        g_ChrCurTextureLinks = 0;
        return pkt;
    }
    g_ChrCurTextureLinks = chr->textureLinks;
    if (g_ChrCurTextureLinks != 0) {
        t = chr->clutUploads;
        first = -1;
        prev_start = g_ChrClutPrevStart;
        need_flush = 1;
        prev_end = g_ChrClutPrevEnd;
        last_end = 0;
        for (i = 0; i < chr->clutCount; i++, t++) {
            if ((s16)t->fixedBase == -1) {
                u16 size = t->blocks;
                if (g_ChrClutVramCursor + size > g_ChrClutVramLimit) {
                    g_ChrClutVramCursor = g_ChrClutVramBase;
                }
                if (Chr_RangeClass(prev_start, prev_end, g_ChrClutVramCursor, g_ChrClutVramCursor + size) != 0) {
                    if (need_flush != 0) {
                        pkt = Ch_PacketAppendFlush(pkt);
                        need_flush = 0;
                    }
                }
                if (first == -1) {
                    first = g_ChrClutVramCursor;
                }
                t->tbp = g_ChrClutVramCursor;
                g_ChrClutVramCursor += t->blocks;
                Sg_GsloadSetBase(t);
                pkt = Ch_TextureUploadPktWrite(pkt, t);
                {
                    TexDataHdr *h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->dma.tag = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->dma.address = t->data - 0x20;
                    pkt->dma.vif = 0;
                    pkt++;
                }
            }
        }
        i = 0;
        g_ChrClutPrevStart = first;
        g_ChrClutPrevEnd = g_ChrClutVramCursor;

        need_flush = 1;
        t = chr->imageUploads;
        prev_start = g_ChrImagePrevStart;
        first = -1;
        prev_end = g_ChrImagePrevEnd;
        for (; i < chr->imageCount; i++, t++) {
            if ((s16)t->fixedBase == -1) {
                u16 size = t->blocks;
                if (g_ChrTexDynCursor + size > g_ChrTexDynLimit) {
                    g_ChrTexDynCursor = g_ChrTexDynBase;
                }
                if (Chr_RangeClass(prev_start, prev_end, g_ChrTexDynCursor, g_ChrTexDynCursor + size) != 0) {
                    if (need_flush != 0) {
                        pkt = Ch_PacketAppendFlush(pkt);
                        need_flush = 0;
                    }
                }
                last_end = g_ChrTexDynCursor + t->blocks;
                if (first == -1) {
                    first = g_ChrTexDynCursor;
                }
                t->tbp = g_ChrTexDynCursor;
                g_ChrTexDynCursor += t->blocks;
                Sg_GsloadSetBase(t);
                if (t->data != 0) {
                    pkt = Ch_TextureUploadPktWrite(pkt, t);
                    {
                        TexDataHdr *h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                        h->vif1 = (u16)h->vif1 | 0x51000000;
                        pkt->dma.tag = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                        pkt->dma.address = t->data - 0x20;
                        pkt->dma.vif = 0;
                        pkt++;
                    }
                }
            }
        }
        g_ChrImagePrevEnd = last_end;
        g_ChrImagePrevStart = first;
        if (chr->textureAnim != 0 && ((s32)((u64)chr->flags.raw >> CHR_FLAG_TEXTURE_ANIM) & 1) && g_ChrTextureAnimOn != 0) {
            pkt = chr_texanim_draw(chr->textureAnimSlot, pkt, first);
        }
        FlushCache(0);
    }
    return pkt;
}

s8 Ch_TextureGetFixedUploaded(void)
{
    return g_ChrTexFixedUploaded;
}

QwPkt *Ch_TextureUploadFixed(Chr *chr, QwPkt *pkt)
{
    ChrTextureUpload *t;
    s32 i;

    if (!g_ChrEnableTexture) {
        g_ChrCurTextureLinks = 0;
        return pkt;
    }
    g_ChrCurTextureLinks = chr->textureLinks;
    if (g_ChrCurTextureLinks != 0) {
        Ch_TextureSetImageBase(chr, 1, 0x3400);
        g_ChrTexFixedUploaded = 1;
        t = chr->imageUploads;
        for (i = 0; i < chr->imageCount; i++, t++) {
            if ((s16)t->fixedBase != -1) {
                t->tbp = t->fixedBase;
                Sg_GsloadSetBase(t);
                if (t->data != 0) {
                    TexDataHdr *h;

                    pkt->dma.tag = 0x30000006;
                    pkt->dma.address = DISC_ADDR(t);
                    pkt->dma.vif = 0;
                    pkt++;
                    h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->dma.tag = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->dma.address = t->data - 0x20;
                    pkt->dma.vif = 0;
                    pkt++;
                }
            }
        }
        FlushCache(0);
    }
    return pkt;
}


void Ch_CalcHeight(Chr *chr)
{
    s32 i, j;
    float max_y = 0.0f;

    for (i = 0; i < chr->hdr->modelCount; i++) {
        ChrEnt *e = &chr->ents[i];

        for (j = 0; j < e->data->vertexCount; j++) {
            float y = e->positions[j].y;

            max_y = (max_y < y) ? y : max_y;
        }
    }
    max_y /= 1000.0f;
    chr->offsetY = -max_y;
}

void Ch_DrawSetCull(Chr *chr, s32 on)
{
    FLAGS_SET(chr, CHR_FLAG_CULL, on);
}

void Ch_SetEnableClothSystem(s8 on)
{
    EnableClothSystem = on;
}

s8 Ch_GetEnableClothSystem(void)
{
    return EnableClothSystem;
}

void Ch_EngineSetFast(Chr *chr, int fast) {
}

void Ch_DrawSetParaEdit(s8 on)
{
    g_ChrDrawParaEdit = on;
}

s8 Ch_DrawGetParaEdit(void)
{
    return g_ChrDrawParaEdit;
}

void Ch_DrawSetFourceSpec(s8 on)
{
    g_ChrDrawFourceSpec = on;
}

s8 Ch_DrawGetFourceSpec(void)
{
    return g_ChrDrawFourceSpec;
}

void Ch_DrawSetDisableSpec(s8 on)
{
    g_ChrDrawDisableSpec = on;
}

s8 Ch_DrawGetDisableSpec(void)
{
    return g_ChrDrawDisableSpec;
}

u8 Ch_DrawGetShadowMode(void)
{
    return g_ChrShadowMode;
}

u8 Ch_DrawGetShadowSemi(void)
{
    return g_ChrShadowSemi;
}

void Ch_DrawSetShadowMode(u8 mode)
{
    g_ChrShadowMode = mode;
}

void Ch_DrawSetShadowSemi(u8 on)
{
    g_ChrShadowSemi = on;
}

void Ch_DrawSetShadowColor(s8 r, s8 g, s8 b)
{
    g_ChrShadowColor = r;
    g_ChrShadowColorG = g;
    g_ChrShadowColorB = b;
}

void Ch_DrawGetShadowColor(s32 *r, s32 *g, s32 *b)
{
    if (r) {
        *r = g_ChrShadowColor;
    }
    if (g) {
        *g = g_ChrShadowColorG;
    }
    if (b) {
        *b = g_ChrShadowColorB;
    }
}

void Ch_DrawSetShadowDir(s32 angle, s32 elevation)
{
    g_ChrShadowDirAngle = angle;
    g_ChrShadowDirElev = elevation;
}

void Ch_DrawGetShadowDir(s32 *angle, s32 *elevation)
{
    if (angle != 0) {
        *angle = g_ChrShadowDirAngle;
    }
    if (elevation != 0) {
        *elevation = g_ChrShadowDirElev;
    }
}

void Ch_SetShadowDirH(Chr *chr, s32 degrees)
{
#ifdef FFX_TARGET_OPM
    /* Both checks are present in the magazine demo, even though no angle satisfies both. */
    CH_ASSERT(g_ChDraw, degrees < 0, g_ChDrawShadowLowExpr, 751, g_ChDrawShadowError);
    CH_ASSERT(g_ChDraw, degrees > 90, g_ChDrawShadowHighExpr, 752, g_ChDrawShadowError);
#endif
    chr->shadowDirH = degrees;
}

s32 Ch_GetShadowDirH(Chr *chr)
{
    return chr->shadowDirH;
}

void Ch_DrawCalcShade(Chr *chr, float *x, float *y, float *z)
{
    float s;

#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChDraw, x, g_ChDrawShadeRExpr, 763, 0);
    CH_ASSERT(g_ChDraw, y, g_ChDrawShadeGExpr, 764, 0);
    CH_ASSERT(g_ChDraw, z, g_ChDrawShadeBExpr, 765, 0);
#endif
    if (EnableClothSystem) {
        s = chr->tweens[CHR_TWEEN_SHADE_SCALE].cur * chr->tweens[CHR_TWEEN_LINKED_SCALE].cur;
    } else {
        s = chr->tweens[CHR_TWEEN_SHADE_SCALE].cur;
    }
    *x = chr->tweens[CHR_TWEEN_SHADE_R].cur * s * chr->shadeEffectR;
    *y = chr->tweens[CHR_TWEEN_SHADE_G].cur * s * chr->shadeEffectG;
    *z = chr->tweens[CHR_TWEEN_SHADE_B].cur * s * chr->shadeEffectB;
}

float Ch_DrawGetModelAlpha(Chr *chr, s32 i)
{
    CH_CHECK(g_ChDraw, chr, 778);
    if (i == -1) {
        return chr->tweens[CHR_TWEEN_ALPHA].cur;
    }
#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChDraw, i < chr->hdr->modelCount, g_ChDrawIndexExpr, 782, g_ChDrawAlphaError);
#endif
    return chr->ents[i].alpha * chr->tweens[CHR_TWEEN_ALPHA].cur;
}

void Ch_PacketSetCull(s32);
void Ch_PacketSetShadowSemi(u8);
void Ch_PacketSetSpecular(s8);
void Ch_PacketSetSpecSize(float);
void Ch_PacketSetSpecCoefficient(float);
void Ch_PacketSetSpecColor(s32, s32, s32, s32);
void Ch_PacketSetName(u32);
void Ch_EffectSetAlpha(float);
void Ch_EffectSetColor(float, float, float);
void Sg_LightSetChr(Chr *);
s32 Ch_IsShadowHidden(Chr *);
void Ch_TextureSetTex0(Chr *);
void Sg_CreateVectorFromHV(float *, float, float);
void sceVu0DropShadowMatrix(float *out, float *p, float x, float y, float z, int flag);

void Ch_DrawSetPacketParams(Chr *chr, void *unused)
{
    float mat0[4][4];
    float mat40[4][4];
    float mat80[4][4];
    float padC0[4][4];
    float pad100[4][4];
    float mat140[4][4];
    float mat180[4][4];
    float vec1C0[4];
    float pad1D0[4];
    float shadeX;
    float shadeY;
    float shadeZ;
    void *camMat;
    s32 mode;
    s32 i;
    float alpha;

    if (g_ChrShadowMode != 0) {
        mode = g_ChrShadowMode - 1;
    } else {
        mode = chr->shadowMode;
    }
    if (Ch_IsShadowHidden(chr) != 0) {
        mode = 3;
    }
    Ch_TextureSetTex0(chr);
#ifdef FFX_TARGET_OPM
    Ch_PacketSetChrName((sptr)chr->name);
#endif
    Ch_PacketSetCull((s32)(chr->flags.raw >> CHR_FLAG_CULL) & 1);
    Ch_PacketSetTexture(Ch_EnableGetTexture());
    if (mode == 2 || mode == 3) {
#ifdef FFX_TARGET_OPM
        Ch_PacketSetShadow(Sg_CaptureGetFilter());
#else
        Ch_PacketSetShadow(1);
#endif
        Ch_PacketSetShadowTexture(chr->param->shadowTexture);
        Ch_PacketSetShadowColor(g_ChrShadowColor, g_ChrShadowColorG, g_ChrShadowColorB);
        Ch_PacketSetShadowSemi(g_ChrShadowSemi);
    } else {
        Ch_PacketSetShadow(0);
    }
    Ch_PacketSetFSpecular(g_ChrDrawFourceSpec);
    Ch_PacketSetSpecular(g_ChrDrawDisableSpec == 0);
    if (g_ChrDrawParaEdit == 0) {
        float f = chr->tweens[CHR_TWEEN_EFFECT].cur;
        if (f == 0.0f) {
            Ch_PacketSetFSpecular(0);
            Ch_PacketSetSpecular(0);
        } else {
            Ch_PacketSetSpecSize(chr->param->specSize);
            Ch_PacketSetSpecCoefficient(chr->param->specCoefficient);
            Ch_PacketSetSpecColor(
                (s32)((float)chr->param->specR * f),
                (s32)((float)chr->param->specG * f),
                (s32)((float)chr->param->specB * f),
                chr->param->specA
            );
        }
    }
    Sg_LightSetChr(chr);
    camMat = Sg_LightGetNormalMatrixPtr();
    Ch_DrawCalcShade(chr, &shadeX, &shadeY, &shadeZ);
    Ch_EffectSetColor(shadeX, shadeY, shadeZ);
    Ch_PacketSetName(chr->hdr->materials);
    Sg_CalcViewClipMatrix(mat180, ((u64)chr->flags.raw >> CHR_FLAG_CLIP_MODE) & 1);
    sceVu0MulMatrix(mat140, mat180, Ch_SysGetScreenMatrixPtr());
    if (mode == 2 || mode == 3) {
        if (mode == 2) {
            float z = 0.0f;
            vec1C0[2] = z;
            vec1C0[1] = -1.0f;
            vec1C0[0] = z;
        } else {
            Sg_CreateVectorFromHV(vec1C0, (float)(chr->shadowDirH != 0 ? chr->shadowDirH : g_ChrShadowDirAngle), (float)g_ChrShadowDirElev);
        }
        vec1C0[3] = 1.0f;
        sceVu0DropShadowMatrix((float *)mat80, vec1C0, 0.0f, -3.0f, 0.0f, 0);
    }
    alpha = chr->tweens[CHR_TWEEN_ALPHA].cur;
    for (i = 0; i < chr->hdr->modelCount; i++) {
        ChrEnt *ent = &chr->ents[i];
        if (ent->hidden == 0 && ent->alpha != 0.0f) {
            Ch_EffectSetAlpha(ent->alpha * alpha);
            sceVu0MulMatrix(mat0, chr->rootBone.matrix50, chr->slots[*(u16 *)ent->data].baseMatrix);
            sceVu0MulMatrix(g_ChrPacketLocalLightMatrix, camMat, mat0);
            sceVu0MulMatrix(g_ChrPacketLocalWorldMatrix, chr->rootBone.matrix10, chr->slots[*(u16 *)ent->data].baseMatrix);
            sceVu0MulMatrix(g_ChrPacketLocalClipMatrix, mat140, g_ChrPacketLocalWorldMatrix);
            sceVu0MulMatrix(g_ChrPacketLocalScreenMatrix, g_ChrWorldToScreen, g_ChrPacketLocalWorldMatrix);
            if ((u32)(mode - 2) < 2) {
                sceVu0MulMatrix(mat40, mat80, g_ChrPacketLocalWorldMatrix);
                sceVu0MulMatrix(g_ChrPacketShadowScreenMatrix, g_ChrWorldToScreen, mat40);
                sceVu0MulMatrix(g_ChrPacketShadowClipMatrix, mat140, mat40);
            }
            Ch_CreateVu1Packet(ent);
        }
    }
}

void Sg_DbColor8(s32 a);
void Sg_DbVertex(void *a);
void Sg_DbCircle(void *a, float b);

void Ch_DrawIcons(Chr *c)
{
    ChrVector tmp;

    if (g_ChrDrawIcon != 0) {
        Sg_DbColor8(4);
        Sg_DbLine();
        Sg_DbVertex(&c->top);
        Sg_DbVertex(&c->bottom);
        Sg_DbColor8(6);
        Sg_DbCircle(&c->top, c->collisionRadius);
        tmp = c->bottom;
        tmp.y = c->groundY;
        Sg_DbCircle(&tmp, c->collisionRadius);
    }
}

void Ch_DrawInitAll(void)
{
#ifdef FFX_TARGET_OPM
    int handler = AddDmacHandler(1, Ch_Vif1ChainEndHandler, 0);

    DebugPrintf(g_ChDrawVif1HandlerFmt, handler);
    EnableDmac(1);
    EnableIntc(7);
#endif
    Ch_EnableSetTexture(1);
    Ch_GuiSetCalcNormAll(0);
    Ch_InitCircleTable();
}

s32 Ch_CompareDrawOrder(Chr **a, Chr **b)
{
    return (*a)->drawOrderZ - (*b)->drawOrderZ;
}

void Ch_SysDrawSetSituation(int situation)
{
    g_ChrDrawSituation = situation;
}

void Ch_DrawSetSituation(Chr *chr, int situation)
{
    chr->drawSituation = situation;
}

s32 Ch_IsShadowHidden(Chr *chr);

void Ch_DrawShadow(s32 use_spad)
{
    ShadowPkt *base;
    ShadowPkt *pkt;
    Chr *p;
    s32 qwc;

    if (use_spad != 0) {
        base = Sg_GetSpadPtr();
        pkt = base + 5;
    } else {
        base = Sg_PacketGetPtr();
        pkt = base + 4;
    }
    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            continue;
        }
        if (!(((u64)p->flags.raw >> CHR_FLAG_SHADOW_READY) & 1)) {
            continue;
        }
        if (Ch_IsShadowHidden(p) != 0) {
            continue;
        }
        {
            s32 v = p->motionType;
            if (v == 2) {
                continue;
            }
            if (v != 3) {
                s32 mode;

                if (g_ChrShadowMode != 0) {
                    mode = g_ChrShadowMode - 1;
                } else {
                    mode = p->shadowMode;
                }
                if (mode == 3) {
                    continue;
                }
                if (mode == 1) {
                    pkt = Ch_DrawSingleShadow(p, p->matrix120, pkt);
                }
            }
        }
    }
    qwc = (s32)((u8 *)pkt - (u8 *)base) / 16;
    if (use_spad != 0) {
        if (qwc >= 6) {
            base->q.q8 = 0;
            base->q.q0 = (qwc - 1) | 0x10000000;
            base++;
            base->q.q0 = 0;
            base->w.w8 = 0x11000000;
            base->w.wC = (qwc - 2) | 0x50000000;
            base++;
            base->q.q0 = 0x2000000000008001ULL;
            base->q.q8 = 0xEEEE;
            base++;
            base->q.q0 = 0x46;
            base->q.q8 = 0x43;
            base++;
            base->q.q0 = 0x51001;
            base->q.q8 = GS_REG_TEST_2;
            SendSpadToMFIFO(pkt);
        }
    } else {
        if (qwc >= 5) {
            base->q.q8 = 0;
            base->q.q0 = (qwc - 1) | 0x70000000;
            base++;
            base->q.q0 = 0x2000000000008001ULL;
            base->q.q8 = 0xEEEE;
            base++;
            base->q.q0 = 0x46;
            base->q.q8 = 0x43;
            base++;
            base->q.q0 = 0x51001;
            base->q.q8 = GS_REG_TEST_2;
            base++;
            FlushCache(0);
            sceDmaSync(dmaGif, 0, 0);
            sceDmaSend(dmaGif, base - 4);
            sceDmaSync(dmaGif, 0, 0);
        }
    }
}

void Apply_Envelope(Chr *chr);
int Sg_ClothStep(Chr *chr);
void Ch_PLightCalc(Chr *chr);
void *Ch_DrawBuildSetupPacket(void *p);
void qsort(void *base, s32 nmemb, s32 size, s32 (*compar)(Chr **, Chr **));

void Ch_DrawMain(void)
{
    u32 timer;
    Chr *p;
    Chr *head;
    s32 count;
    s32 sum;
    struct Chr **list;
    s32 i;
    void *pkt;

    timer = 0;
    count = 0;
    sceVu0MulMatrix(g_ChrWorldToScreen, Ch_SysGetCameraMatrixPtr(), Ch_SysGetScreenMatrixPtr());
    g_ChrTexFixedUploaded = 0;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            continue;
        }
        p->flags.raw &= ~(1ULL << CHR_FLAG_DRAWN);
        if ((s32)((u64)p->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) {
            continue;
        }
        p->flags.raw &= ~(1ULL << CHR_FLAG_SHADOW_READY);
        if (Ch_CullByDistance(p) != 0) {
            continue;
        }
        if (p->tweens[CHR_TWEEN_ALPHA].cur != 0.0f) {
            count++;
        }
    }

    if (count != 0) {
        timer = EE_T0_COUNT;
        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (!p->active) {
                continue;
            }
            if (p->hideFlags != 0) {
                continue;
            }
            if (FLAGS_BIT(p, CHR_FLAG_SKINNED)) {
                continue;
            }
            if (p->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
                continue;
            }
            if ((s32)((u64)p->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) {
                continue;
            }
            p->flags.raw |= (1 << CHR_FLAG_SKINNED);
            Apply_Envelope(p);
            Sg_ClothStep(p);
            Ch_PLightCalc(p);
            if (!FLAGS_BIT(p, CHR_FLAG_EFFECT_DRAW_ON)) {
                p->flags.raw |= (1ULL << CHR_FLAG_EFFECT_DRAW_ON);
                op_et_chr_draw_on(p);
            }
        }
        Ch_SetFuka(3, EE_T0_COUNT - timer);

        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (!p->active) {
                continue;
            }
            if (p->hideFlags != 0) {
                continue;
            }
            Ch_DrawIcons(p);
            p->lastDrawPosition = p->position;
        }

        list = (struct Chr **)EE_SCRATCHPAD;
        sum = 0;
        count = 0;
        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (!p->active) {
                continue;
            }
            if (p->hideFlags != 0) {
                continue;
            }
            if ((s32)((u64)p->flags.raw >> CHR_FLAG_PACKET_FREED) & 1) {
                continue;
            }
            if (FLAGS_BIT(p, CHR_FLAG_EFFECT_DRAWS)) {
                continue;
            }
            if (p->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
                continue;
            }
            if (p->drawSituation != g_ChrDrawSituation) {
                continue;
            }
            list[count++] = p;
            {
                ChrParam *param = p->param;
                u64 fl = p->flags.raw;
                u32 b64;
                fl |= (1ULL << CHR_FLAG_SHADOW_READY);
                fl |= (1ULL << CHR_FLAG_DRAWN);
                p->flags.raw = fl;
                b64 = param->useSpecular;
                sum += b64;
            }
        }

        if (count != 0) {
            qsort(list, count, 4, Ch_CompareDrawOrder);
            for (i = 0; i < count - 1; i++) {
                list[i]->drawNext = list[i + 1];
            }
            head = list[0];
            list[count - 1]->drawNext = 0;

            EE_PROTO(s32 (*)(void), Ch_DrawReserveCalcNorm)(); /* an int result is reserved here, the definition can only be void */
            EE_T0_COUNT = 0;
            timer = EE_T0_COUNT;
            pkt = Ch_DrawBuildSetupPacket(Sg_GetSpadPtr());
            if (sum != 0 || g_ChrDrawFourceSpec != 0) {
                pkt = Ch_TextureSendSpecular(pkt);
            }
            SendSpadToMFIFO(pkt);
            g_ChrTexDynBase = g_ChrTexDynCursor = 0x3C00;
            g_ChrTexDynLimit = 0x4000;
            g_ChrClutVramBase = g_ChrClutVramCursor = 0x2EE0;
            g_ChrClutVramLimit = 0x2EF8;
            g_ChrImagePrevStart = (g_ChrImagePrevEnd = 0x4000) - 1;
            g_ChrClutPrevStart = (g_ChrClutPrevEnd = 0x2EF8) - 1;
            for (p = head; p != 0; p = p->drawNext) {
                pkt = Ch_EffectPacketAddRefTag(p, Sg_GetSpadPtr());
                pkt = Ch_TextureUploadDynamic(p, pkt);
                if ((s32)((u64)p->flags.raw >> CHR_FLAG_FIXED_TEXTURE) & 1) {
                    pkt = Ch_TextureUploadFixed(p, pkt);
                }
                pkt = SendSpadToMFIFO(pkt);
                func_0010F9E0(0);
                Ch_DrawSetPacketParams(p, pkt);
            }

            if (Ch_IsShadowDrawDeferred() == 0) {
                Ch_DrawShadow(1);
            }
        }
    }
    Ch_SetFuka(4, EE_T0_COUNT - timer);
}

#ifndef FFX_PARTIAL_EE
/* The six positions projected by Ch_CalcScreenBounds. */
s8 g_ChrScreenBoundOptpos[] PAL_DATA("chr_bound_positions") = { 1, 4, 5, 6, 7, 8 };
s8 EnableClothSystem PAL_DATA("chr_cloth_enabled") = 1;
#endif

#ifndef FFX_PARTIAL_EE
/* Ch_ModelCreateEffectPacket selects the texture links. Ch_DrawSetPacketParams
 * transforms each model and its projected shadow separately. */
ChrTextureInfo *g_ChrCurTextureLinks PAL_DATA("chr_texture_links") = 0;
V2Vec4 g_ChrPacketLocalLightMatrix[4] PAL_DATA("chr_local_light") = { 0 };
V2Vec4 g_ChrPacketLocalScreenMatrix[4] PAL_DATA("chr_local_screen") = { 0 };
float g_ChrPacketLocalWorldMatrix[4][4] PAL_DATA("chr_local_world") = { 0 };
V2Vec4 g_ChrPacketLocalClipMatrix[4] PAL_DATA("chr_local_clip") = { 0 };
V2Vec4 g_ChrPacketShadowClipMatrix[4] PAL_DATA("chr_shadow_clip") = { 0 };
V2Vec4 g_ChrPacketShadowScreenMatrix[4] PAL_DATA("chr_shadow_screen") = { 0 };
#endif
