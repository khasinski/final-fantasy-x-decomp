/* tu_009 0x10ad70-0x10d0a0: low; ~Ch (config/tu_map.tsv) */
#define Ch_SetFuka _hdr_Ch_SetFuka
#define Ch_CalcScreenBounds _hdr_Ch_CalcScreenBounds
#define Ch_CullByDistance _hdr_Ch_CullByDistance
#define Ch_TextureUploadFixed _hdr_Ch_TextureUploadFixed
#define Ch_CalcHeight _hdr_Ch_CalcHeight
#define Ch_PacketSetTexture _hdr_Ch_PacketSetTexture
#define Ch_PacketSetShadow _hdr_Ch_PacketSetShadow
#define Ch_PacketSetShadowSemi _hdr_Ch_PacketSetShadowSemi
#define Ch_PacketSetShadowColor _hdr_Ch_PacketSetShadowColor
#define Ch_PacketSetShadowTexture _hdr_Ch_PacketSetShadowTexture
#define Ch_PacketSetFSpecular _hdr_Ch_PacketSetFSpecular
#define Ch_PacketSetSpecular _hdr_Ch_PacketSetSpecular
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#define Sg_GsloadSetBase _hdr_Sg_GsloadSetBase
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"
#undef Sg_GsloadSetBase
/* DEBT(TYPE): this caller reserves v0 for an unused result after setting the GS base. */
s32 Sg_GsloadSetBase(ChrTextureUpload *t);
#undef Ch_SetFuka
#undef Ch_CalcScreenBounds
#undef Ch_CullByDistance
#undef Ch_TextureUploadFixed
#undef Ch_CalcHeight
#undef Ch_PacketSetTexture
#undef Ch_PacketSetShadow
#undef Ch_PacketSetShadowSemi
#undef Ch_PacketSetShadowColor
#undef Ch_PacketSetShadowTexture
#undef Ch_PacketSetFSpecular
#undef Ch_PacketSetSpecular


extern char g_ChrCheckLineFmt[];

void Ch_Check(const char *file, s32 line)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p->hdr->h06 == 0) {
            func_002F0008(g_SgStringWorkBuf, g_ChrCheckLineFmt, p->w04, file, line);
        }
    }
}

void func_0010AE48(void) {
}

s32 Ch_EnableSetTexture(s32 v)
{
    s8 old = g_ChrEnableTexture;

    g_ChrEnableTexture = v & 1;
    if (v != old && ffx_debugmode) {
        func_2035A80();
    }
    return old;
}

s8 Ch_EnableGetTexture(void)
{
    return g_ChrEnableTexture;
}

s8 Ch_SysSetSwitch7d8(s32 v)
{
    s8 old = D_00303690;

    D_00303690 = v & 1;
    return old;
}

void Ch_SysToggleSwitch7d8(void)
{
    D_00303690 = ((u8)D_00303690 + 1) & 1; /* DEBT(TYPE): read as unsigned here, signed elsewhere */
}

extern float g_ChrCircleCos[];
extern float g_ChrCircleSin[];

void Ch_InitCircleTable(void)
{
    int i;
    float a;

    for (i = 0; i < 13; i++) {
        a = (float)i * (3.141592f * 2.0f) / 12.0f;
        g_ChrCircleCos[i] = func_002E8648(a);
        g_ChrCircleSin[i] = func_002E89C0(a);
    }
}

void Ch_ShadowSetHeight(Chr *chr, float v)
{
    chr->f188 = v;
}

extern void *g_ChrShadowPacketHead;
void sceVu0RotTransPers(void *out, void *m, void *v, s32 w);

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

typedef struct {
    u64 q0;
    u64 q8;
} ShadowTagA;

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
    ((volatile u64 *)pkt)[0] = 0; /* DEBT(FAKE): keeps the overwritten packet store */
    *(void *volatile *)&g_ChrShadowPacketHead = pkt;
    ((volatile u64 *)pkt)[1] = 0x4444444444444E4EULL; /* DEBT(FAKE): keeps the packet store order */
    ((volatile u64 *)pkt)[0] = 0x0126C00000008001ULL; /* DEBT(FAKE): keeps the overwritten packet store */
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
double func_002EBC70(double, double);

void *Ch_DrawSingleShadow(Chr *chr, void *unused, void *pkt)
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
    frame.matrix[3][0] = chr->v6A0.value.x;
    frame.matrix[3][1] = chr->f178;
    frame.matrix[3][2] = chr->v6A0.value.z;
    sceVu0MulMatrix(matrix, g_ChrWorldToScreen, frame.matrix);
    radius = func_002EC440(func_002EBC70(func_002ED038(chr->f4F0), 1.3));
    if (chr->h00 == 7 || chr->h00 == 0x6B) {
        radius = 3.9f;
    }
    return Ch_ShadowBuildCirclePacket(matrix, pkt, radius, chr->tweens[CHR_TWEEN_ALPHA].cur, chr->f188);
}

void Ch_SetDrawIcon(s32 v)
{
    g_ChrDrawIcon = v & 0x1;
}

s8 Ch_GetDrawIcon(void)
{
    return g_ChrDrawIcon;
}

void Ch_SetDrawIcon2(s32 v)
{
    g_ChrDrawIcon2 = v & 0x1;
}

s8 Ch_GetDrawIcon2(void)
{
    return g_ChrDrawIcon2;
}

extern s8 g_ChrScreenBoundOptpos[];
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
extern void sceVu0RotTransPers(void *, void *, void *, int);

s32 Ch_CalcScreenBounds(Chr *chr, void *m)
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
        sceVu0RotTransPers(pts[i], m, tmp, 0);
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
    chr->w6E0 = min_z;
    chr->f524 = (float)d;

    vis = 0;
    if (max_x <= 0x918F && min_x >= 0x6E71 && max_y <= 0x8E3F && min_y >= 0x71C1) {
        vis = 1;
    }
    chr->flags.raw = (chr->flags.raw & 0xFFFFFFFFEFFFFFFFULL) | (vis << 28);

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
    return (min_z > 0x8000000U) ? 2 : 0;
}

s32 Ch_CalcScreenBounds(Chr *chr, void *m);
void sceVu0RotTransPers(void *out, void *m, void *v, s32 w);

s32 Ch_CullByDistance(Chr *chr)
{
    u8 pad0[0x10];
    U0Vec v;
    U0Vec cam;
    u8 unused[0x80];
    s32 out[4];
    float d;
    s32 r;

    chr->b18C &= 0xD7;
    chr->flags.raw &= ~0x10000000L;
    v = chr->v6A0.value;
    MsCameraGetPosNow(1, &cam.x);
    v.x -= cam.x;
    v.y -= cam.y;
    v.z -= cam.z;
    d = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    chr->cameraDistance = d;
    if (chr->b18C != 0) {
        return 1;
    }
    r = Ch_CalcScreenBounds(chr, g_ChrWorldToScreen);
    sceVu0RotTransPers(out, g_ChrWorldToScreen, &chr->v6A0, 0);
    chr->w6E0 = out[2];
    if (FLAGS_BIT(chr, 11)) {
        if (r != 0) {
            chr->b18C |= 0x8;
            return 1;
        }
        if (chr->f180 < d) {
            chr->b18C |= 0x20;
            return 1;
        }
    }
    return 0;
}

void Ch_TextureSetTex0(Chr *chr)
{
    ChrTextureInfo *base = chr->textureLinks;
    int i;

    D_003036A8 = base;
    if (base == 0) {
        return;
    }
    for (i = 0; i < chr->textureLinkCount; i++) {
        u32 h02 = base[i].imageIndex;
        register u32 tbp __asm__("$2") = chr->imageUploads[h02].tbp; /* DEBT(REG): pass the image base through v0 into TEX0. */
        register u32 cbp __asm__("$2"); /* DEBT(REG): reuse v0 for the palette base. */
        base[i].tex0.bits.TBP0 = tbp;
        cbp = chr->clutUploads[base[i].clutIndex].tbp;
        base[i].tex0.bits.CBP = cbp;
    }
}

void Ch_DrawEnEffect(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 13, v);
}

void Ch_ModelGetMatrix(Chr *chr, s32 i, void *dst)
{
    if (dst) {
        ChrSlotData *d = chr->ents[i].data;

        sceVu0MulMatrix(dst, chr->rootBone.matrix10, chr->slots[d->boneIndex].u90);
    }
}

void *Ch_ModelGetBaseMatrix(Chr *chr, s32 i, void *dst)
{
    ChrSlotData *d = chr->ents[i].data;
    u8 *p = chr->slots[d->boneIndex].u90;

    if (dst) {
        sceVu0CopyMatrix(dst, p);
    }
    return p;
}

s32 Ch_ModelCalcSizeEffectPacket(Chr *chr, int i)
{
    ChrEnt *e = &chr->ents[i];

    D_003036A8 = 0;
    Ch_EffectPacketSetPtr(0);
    Ch_EffectPacketCreateMain(e);
    return Ch_EffectPacketGetSize();
}

void Ch_ModelCreateEffectPacket(Chr *chr, s32 index, sptr value)
{
    ChrEnt *entry;

    entry = &chr->ents[index];
    func_00123878(entry->positions, entry->normals);
    D_003036A8 = g_ChrEnableTexture ? chr->textureLinks : 0;
    Ch_TextureSetTex0(chr);
    Ch_EffectPacketSetPtr(value);
    Ch_EffectPacketCreateMain(entry);
}

s32 Ch_GetNbModel(Chr *chr)
{
    ChrHdr *hdr = chr->hdr;

    if (hdr->h04 >= 0x831) {
        return hdr->h06;
    }
    return 0;
}

u16 Ch_GetNbElem(Chr *chr)
{
    return chr->hdr->h0A;
}

s32 *Ch_PacketGetLocalLightMatrixPtr(void)
{
    return &g_ChrPacketLocalLightMatrix;
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_0010B968(s32 v)
{
    D_003036A0 = v;
}

R0Pkt *Ch_EffectPacketAddRefTag(Chr *unused, R0Pkt *p)
{
    p->w0 = 0x30000008;
    p->w4 = (u32)(uptr)Ch_EffectPacketGetBuffer();
    p->q8 = 0;
    return p + 1;
}

void Ch_TextureAnimSetEnable(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 40, v);
}

void Sg_GuiSetTextureAnim(s8 v)
{
    D_0057EAE8 = v;
}

s8 Sg_GuiGetTextureAnim(void)
{
    return D_0057EAE8;
}

s32 Chr_RangeClass(s32 a, s32 b, s32 c, s32 d)
{
    if (a == b) {
        return 1;
    }
    if (a < b) {
        if (c >= a && c < b) {
            return 2;
        }
        if (d >= a && d < b) {
            return 4;
        }
    } else {
        if (c >= a || c < b) {
            return 3;
        }
        if (d >= a || d < b) {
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

typedef union {
    struct {
        u32 w0;
        u32 w4;
        u64 q8;
    } s;
    s16 h[8];
} Pkt16;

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
Pkt16 *Ch_PacketAppendFlush(Pkt16 *pkt);
Pkt16 *Ch_TextureUploadPktWrite(Pkt16 *pkt, ChrTextureUpload *t);
Pkt16 *Ch_TextureUploadDynamic(Chr *chr, Pkt16 *pkt);

Pkt16 *Ch_TextureUploadDynamic(Chr *chr, Pkt16 *pkt)
{
    ChrTextureUpload *t;
    s32 i;
    s32 first;
    s32 last_end;
    s32 prev_end;
    s32 prev_start;
    s32 need_flush;

    if (!g_ChrEnableTexture) {
        D_003036A8 = 0;
        return pkt;
    }
    D_003036A8 = chr->textureLinks;
    if (D_003036A8 != 0) {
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
                {
                    s32 cur = g_ChrClutVramCursor;
                    ChrTextureUpload *tp;
                    u16 sz;
                    u16 tbp;
                    tp = t;
                    sz = t->blocks;
                    tbp = g_ChrClutVramCursor;
                    cur = cur + (s32)sz;
                    t->tbp = tbp;
                    g_ChrClutVramCursor = cur;
                    Sg_GsloadSetBase(tp);
                }
                pkt = Ch_TextureUploadPktWrite(pkt, t);
                {
                    TexDataHdr *h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->s.w4 = t->data - 0x20;
                    pkt->s.q8 = 0;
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
            register s32 h68 __asm__("$2") = (s16)t->fixedBase; /* DEBT(REG): test the signed fixed base in v0 before allocating VRAM. */
            if (h68 == -1) {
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
                {
                    register s32 sz __asm__("$2") = t->blocks; /* DEBT(REG): load the image block count into v0 before the sentinel check. */
                    register s32 neg1 __asm__("$4") = -1; /* DEBT(REG): keep the first-allocation sentinel in a0. */
                    s32 cur = g_ChrTexDynCursor;
                    register s32 cond __asm__("$6"); /* DEBT(REG): hold the first-allocation test in a2 while computing the next address. */
                    register u16 tbp __asm__("$7"); /* DEBT(REG): keep the image base in a3 until the halfword store. */
                    register s32 sz2 __asm__("$5"); /* DEBT(REG): copy the block count to a1 for the range end. */
                    register s32 nxt __asm__("$2"); /* DEBT(REG): reuse v0 for the next image allocation. */
                    s32 le;
                    __asm__("" : "+r"(neg1)); /* DEBT(ORDER): load the block count before testing the first allocation. */
                    cond = first ^ neg1;
                    tbp = g_ChrTexDynCursor;
                    __asm__("" : "+r"(tbp)); /* DEBT(ORDER): compute the sentinel comparison before copying the base. */
                    sz2 = sz;
                    nxt = cur + sz;
                    if (cond == 0) {
                        first = cur;
                    }
                    __asm__("" :  : "r"(cond)); /* DEBT(ORDER): finish the first-address selection before writing the base. */
                    t->tbp = tbp;
                    __asm__("" :  : "r"(sz2)); /* DEBT(ORDER): keep the second block count live across the base store. */
                    le = cur + sz2;
                    __asm__("" : "+r"(nxt) : "r"(le)); /* DEBT(ORDER): retain the separate range-end calculation. */
                    last_end = le;
                    g_ChrTexDynCursor = nxt;
                    Sg_GsloadSetBase(t);
                }
                if (t->data != 0) {
                    pkt = Ch_TextureUploadPktWrite(pkt, t);
                    {
                        TexDataHdr *h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                        h->vif1 = (u16)h->vif1 | 0x51000000;
                        pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                        pkt->s.w4 = t->data - 0x20;
                        pkt->s.q8 = 0;
                        pkt++;
                    }
                }
            }
        }
        g_ChrImagePrevEnd = last_end;
        g_ChrImagePrevStart = first;
        if (chr->textureAnim != 0 && ((s32)((u64)chr->flags.raw >> 40) & 1) && D_0057EAE8 != 0) {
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

Pkt16 *Ch_TextureUploadFixed(Chr *chr, Pkt16 *pkt)
{
    ChrTextureUpload *t;
    s32 i;

    if (!g_ChrEnableTexture) {
        D_003036A8 = 0;
        return pkt;
    }
    D_003036A8 = chr->textureLinks;
    if (D_003036A8 != 0) {
        Ch_TextureSetImageBase(chr, 1, 0x3400);
        g_ChrTexFixedUploaded = 1;
        t = chr->imageUploads;
        for (i = 0; i < chr->imageCount; i++, t++) {
            if ((s16)t->fixedBase != -1) {
                t->tbp = t->fixedBase;
                Sg_GsloadSetBase(t);
                if (t->data != 0) {
                    TexDataHdr *h;

                    pkt->s.w0 = 0x30000006;
                    pkt->s.w4 = (u32)(uptr)t;
                    pkt->s.q8 = 0;
                    pkt++;
                    h = DISC_PTR(TexDataHdr, t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->s.w4 = t->data - 0x20;
                    pkt->s.q8 = 0;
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

    for (i = 0; i < chr->hdr->h06; i++) {
        ChrEnt *e = &chr->ents[i];

        for (j = 0; j < e->data->vertexCount; j++) {
            float y = e->positions[j].y;

            max_y = (max_y < y) ? y : max_y;
        }
    }
    max_y /= 1000.0f;
    chr->f74 = -max_y;
}

void Ch_DrawSetCull(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 19, v);
}

void Ch_SetEnableClothSystem(s8 v)
{
    EnableClothSystem = v;
}

s8 Ch_GetEnableClothSystem(void)
{
    return EnableClothSystem;
}

void Ch_EngineSetFast(void) {
}

void Ch_DrawSetParaEdit(s8 v)
{
    g_ChrDrawParaEdit = v;
}

s8 Ch_DrawGetParaEdit(void)
{
    return g_ChrDrawParaEdit;
}

void Ch_DrawSetFourceSpec(s8 v)
{
    g_ChrDrawFourceSpec = v;
}

s8 Ch_DrawGetFourceSpec(void)
{
    return g_ChrDrawFourceSpec;
}

void Ch_DrawSetDisableSpec(s8 v)
{
    g_ChrDrawDisableSpec = v;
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

void Ch_DrawSetShadowMode(u8 v)
{
    g_ChrShadowMode = v;
}

void Ch_DrawSetShadowSemi(u8 v)
{
    g_ChrShadowSemi = v;
}

void Ch_DrawSetShadowColor(s8 a, s8 b, s8 c)
{
    g_ChrShadowColor = a;
    g_ChrShadowColorG = b;
    g_ChrShadowColorB = c;
}

void Ch_DrawGetShadowColor(s32 *a, s32 *b, s32 *c)
{
    if (a) {
        *a = g_ChrShadowColor;
    }
    if (b) {
        *b = g_ChrShadowColorG;
    }
    if (c) {
        *c = g_ChrShadowColorB;
    }
}

void Ch_DrawSetShadowDir(s32 a, s32 b)
{
    g_ChrShadowDirAngle = a;
    g_ChrShadowDirElev = b;
}

void Ch_DrawGetShadowDir(s32 *a, s32 *b)
{
    if (a != 0) {
        *a = g_ChrShadowDirAngle;
    }
    if (b != 0) {
        *b = g_ChrShadowDirElev;
    }
}

void Ch_SetShadowDirH(Chr *chr, s32 v)
{
    chr->w6E4 = v;
}

s32 Ch_GetShadowDirH(Chr *chr)
{
    return chr->w6E4;
}

void Ch_DrawCalcShade(Chr *chr, float *x, float *y, float *z)
{
    float s;

    if (EnableClothSystem) {
        s = chr->tweens[CHR_TWEEN_SHADE_SCALE].cur * chr->tweens[CHR_TWEEN_LINKED_SCALE].cur;
    } else {
        s = chr->tweens[CHR_TWEEN_SHADE_SCALE].cur;
    }
    *x = chr->tweens[CHR_TWEEN_SHADE_R].cur * s * chr->fC0;
    *y = chr->tweens[CHR_TWEEN_SHADE_G].cur * s * chr->fC4;
    *z = chr->tweens[CHR_TWEEN_SHADE_B].cur * s * chr->fC8;
}

float Ch_DrawGetModelAlpha(Chr *chr, s32 i)
{
    if (i == -1) {
        return chr->tweens[CHR_TWEEN_ALPHA].cur;
    }
    return chr->ents[i].f14 * chr->tweens[CHR_TWEEN_ALPHA].cur;
}

extern float g_ChrPacketLocalScreenMatrix[4][4];
extern float g_ChrPacketLocalClipMatrix[4][4];
extern float g_ChrPacketShadowClipMatrix[4][4];
extern float g_ChrPacketShadowScreenMatrix[4][4];

void Ch_PacketSetCull(s32);
s32 Ch_PacketSetTexture(s32);
s32 Ch_PacketSetShadow(s32);
void Ch_PacketSetShadowSemi(u8);
s32 Ch_PacketSetShadowColor(s32, s32, s32);
s32 Ch_PacketSetShadowTexture(s32);
s32 Ch_PacketSetFSpecular(s32);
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
void Sg_CalcViewClipMatrix(void *, u64);
void Sg_CreateVectorFromHV(float *, float, float);
void sceVu0DropShadowMatrix(float *out, float *p, float x, float y, float z, int flag);
struct QwPkt;
struct QwPkt *Ch_CreateVu1Packet(ChrEnt *arg);

void Ch_DrawSetPacketParams(Chr *chr)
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
        mode = chr->b18F;
    }
    if (Ch_IsShadowHidden(chr) != 0) {
        mode = 3;
    }
    Ch_TextureSetTex0(chr);
    Ch_PacketSetCull((s32)(chr->flags.raw >> 19) & 1);
    Ch_PacketSetTexture(Ch_EnableGetTexture());
    if (mode == 2 || mode == 3) {
        Ch_PacketSetShadow(1);
        Ch_PacketSetShadowTexture(chr->param->b65);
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
            Ch_PacketSetSpecSize(chr->param->f58);
            Ch_PacketSetSpecCoefficient(chr->param->f5C);
            Ch_PacketSetSpecColor(
                (s32)((float)chr->param->b60 * f),
                (s32)((float)chr->param->b61 * f),
                (s32)((float)chr->param->b62 * f),
                chr->param->b63
            );
        }
    }
    Sg_LightSetChr(chr);
    camMat = Sg_LightGetNormalMatrixPtr();
    Ch_DrawCalcShade(chr, &shadeX, &shadeY, &shadeZ);
    Ch_EffectSetColor(shadeX, shadeY, shadeZ);
    Ch_PacketSetName(chr->hdr->w18);
    Sg_CalcViewClipMatrix(mat180, ((u64)chr->flags.raw >> 35) & 1);
    sceVu0MulMatrix(mat140, mat180, Ch_SysGetScreenMatrixPtr());
    if (mode == 2 || mode == 3) {
        if (mode == 2) {
            float z = 0.0f;
            vec1C0[2] = z;
            vec1C0[1] = -1.0f;
            vec1C0[0] = z;
        } else {
            Sg_CreateVectorFromHV(vec1C0, (float)(chr->w6E4 != 0 ? chr->w6E4 : g_ChrShadowDirAngle), (float)g_ChrShadowDirElev);
        }
        vec1C0[3] = 1.0f;
        sceVu0DropShadowMatrix((float *)mat80, vec1C0, 0.0f, -3.0f, 0.0f, 0);
    }
    alpha = chr->tweens[CHR_TWEEN_ALPHA].cur;
    for (i = 0; i < chr->hdr->h06; i++) {
        ChrEnt *ent = &chr->ents[i];
        if (ent->b18 == 0 && ent->f14 != 0.0f) {
            Ch_EffectSetAlpha(ent->f14 * alpha);
            sceVu0MulMatrix(mat0, chr->rootBone.matrix50, chr->slots[*(u16 *)ent->data].u90);
            sceVu0MulMatrix(&g_ChrPacketLocalLightMatrix, camMat, mat0);
            sceVu0MulMatrix(g_ChrPacketLocalWorldMatrix, chr->rootBone.matrix10, chr->slots[*(u16 *)ent->data].u90);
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
    U0Vec tmp;

    if (g_ChrDrawIcon != 0) {
        Sg_DbColor8(4);
        Sg_DbLine();
        Sg_DbVertex(&c->v6B0);
        Sg_DbVertex(&c->v6A0);
        Sg_DbColor8(6);
        Sg_DbCircle(&c->v6B0, c->collisionRadius);
        tmp = c->v6A0.value;
        tmp.y = c->f178;
        Sg_DbCircle(&tmp, c->collisionRadius);
    }
}

void Ch_DrawInitAll(void)
{
    Ch_EnableSetTexture(1);
    Ch_GuiSetCalcNormAll(0);
    Ch_InitCircleTable();
}

s32 Ch_CompareDrawOrder(Chr **a, Chr **b)
{
    return (*a)->w6E0 - (*b)->w6E0;
}

void Ch_SysDrawSetSituation(int v)
{
    g_ChrDrawSituation = v;
}

void Ch_DrawSetSituation(Chr *chr, s8 v)
{
    chr->b193 = v;
}

typedef union {
    struct {
        u64 nloop : 15;
        u64 eop : 1;
        u64 pad16 : 16;
        u64 id : 14;
        u64 pre : 1;
        u64 prim : 11;
        u64 flg : 2;
        u64 nreg : 4;
        u64 regs : 64;
    } tag;
    struct {
        u64 q0;
        u64 q8;
    } q;
    struct {
        u32 w0, w4, w8, wC;
    } w;
} DmaQword;

s32 Ch_IsShadowHidden(Chr *chr);

void Ch_DrawShadow(s32 use_spad)
{
    DmaQword *base;
    DmaQword *pkt;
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
        if (!(((u64)p->flags.raw >> 36) & 1)) {
            continue;
        }
        if (Ch_IsShadowHidden(p) != 0) {
            continue;
        }
        {
            s32 v = p->b192;
            if (v == 2) {
                continue;
            }
            if (v != 3) {
                s32 mode;

                if (g_ChrShadowMode != 0) {
                    mode = g_ChrShadowMode - 1;
                } else {
                    mode = p->b18F;
                }
                if (mode == 3) {
                    continue;
                }
                if (mode == 1) {
                    pkt = (DmaQword *)Ch_DrawSingleShadow(p, p->matrix120, pkt);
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
            base->q.q8 = 0x48;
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
            base->q.q8 = 0x48;
            base++;
            FlushCache(0);
            sceDmaSync(dmaGif, 0, 0);
            sceDmaSend(dmaGif, base - 4);
            sceDmaSync(dmaGif, 0, 0);
        }
    }
}

void Apply_Envelope(Chr *chr);
s32 Sg_ClothStep(Chr *chr);
void Ch_PLightCalc(Chr *chr);
s32 Ch_SetFuka(s32 i, s32 v);
s32 Ch_DrawReserveCalcNorm(void);
void *Ch_DrawBuildSetupPacket(void *p);
void *Ch_TextureSendSpecular(void *p);
void func_002EF340(void *base, s32 nmemb, s32 size, s32 (*compar)(Chr **, Chr **));

void Ch_DrawMain(void)
{
    u32 timer;
    Chr *p;
    s32 count;
    s32 sum;
    void **list;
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
        p->flags.raw &= ~(1ULL << 38);
        if ((s32)((u64)p->flags.raw >> 37) & 1) {
            continue;
        }
        p->flags.raw &= ~(1ULL << 36);
        if (Ch_CullByDistance(p) != 0) {
            continue;
        }
        if (p->tweens[CHR_TWEEN_ALPHA].cur != 0.0f) {
            count++;
        }
    }

    if (count == 0) {
        goto end; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

    timer = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0) {
            continue;
        }
        if (FLAGS_BIT(p, 12)) {
            continue;
        }
        if (p->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
            continue;
        }
        if ((s32)((u64)p->flags.raw >> 37) & 1) {
            continue;
        }
        p->flags.raw |= 0x1000;
        Apply_Envelope(p);
        Sg_ClothStep(p);
        Ch_PLightCalc(p);
        if (!FLAGS_BIT(p, 32)) {
            p->flags.raw |= (1ULL << 32);
            op_et_chr_draw_on(p);
        }
    }
    Ch_SetFuka(3, *(volatile u32 *)0x10000000 - timer); /* volatile: EE T0_COUNT (HW MMIO) */

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0) {
            continue;
        }
        Ch_DrawIcons(p);
        p->lastDrawPosition = p->position;
    }

    list = (void **)0x70000000;
    sum = 0;
    count = 0;
    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0) {
            continue;
        }
        if ((s32)((u64)p->flags.raw >> 37) & 1) {
            continue;
        }
        if (FLAGS_BIT(p, 13)) {
            continue;
        }
        if (p->tweens[CHR_TWEEN_ALPHA].cur == 0.0f) {
            continue;
        }
        if (p->b193 != g_ChrDrawSituation) {
            continue;
        }
        ((void * *)list)[count++] = p;
        {
            ChrParam *param = p->param;
            u64 fl = p->flags.raw;
            u32 b64;
            fl |= (1ULL << 36);
            fl |= (1ULL << 38);
            p->flags.raw = fl;
            b64 = param->b64;
            sum += b64;
        }
    }

    if (count == 0) {
        goto end; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

    func_002EF340(list, count, 4, Ch_CompareDrawOrder);
    for (i = 0; i < count - 1; i++) {
        ((Chr *)list[i])->drawNext = list[i + 1];
    }
    p = list[0];
    ((Chr *)list[count - 1])->drawNext = 0;

    Ch_DrawReserveCalcNorm();
    *(volatile u32 *)0x10000000 = 0; /* volatile: EE T0_COUNT (HW MMIO) */
    timer = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    pkt = Ch_DrawBuildSetupPacket(Sg_GetSpadPtr());
    if (sum != 0 || g_ChrDrawFourceSpec != 0) {
        pkt = Ch_TextureSendSpecular(pkt);
    }
    __asm__("" : "+r"(pkt)); /* DEBT(ORDER): keep pkt move in SendSpadToMFIFO delay slot */
    SendSpadToMFIFO(pkt);
    {
        g_ChrTexDynBase = g_ChrTexDynCursor = 0x3C00;
        g_ChrTexDynLimit = 0x4000;
        g_ChrClutVramCursor = 0x2EE0;
        g_ChrClutVramBase = 0x2EE0;
        g_ChrClutVramLimit = (g_ChrImagePrevStart = (g_ChrImagePrevEnd = 0x4000) - 1, 0x2EF8);
        g_ChrClutPrevStart = (g_ChrClutPrevEnd = 0x2EF8) - 1;
        __asm__("" : "+r"(p) : "r"(pkt));
    }

    for (; p != 0; p = p->drawNext) {
        pkt = Ch_EffectPacketAddRefTag(p, Sg_GetSpadPtr());
        pkt = Ch_TextureUploadDynamic(p, (Pkt16 *)pkt);
        if ((s32)((u64)p->flags.raw >> 39) & 1) {
            pkt = Ch_TextureUploadFixed(p, (Pkt16 *)pkt);
        }
        pkt = SendSpadToMFIFO(pkt);
        func_0010F9E0(0);
        ((void (*)(Chr *, void *))Ch_DrawSetPacketParams)(p, pkt);
    }

    if (Ch_IsShadowDrawDeferred() == 0) {
        Ch_DrawShadow(1);
    }

end:
    Ch_SetFuka(4, *(volatile u32 *)0x10000000 - timer); /* volatile: EE T0_COUNT (HW MMIO) */
}
