/* tu_009 0x10ad70-0x10d0a0: low; ~Ch (config/tu_map.tsv) */
#define func_001074C0 _hdr_func_001074C0
#define func_0010B358 _hdr_func_0010B358
#define func_0010B558 _hdr_func_0010B558
#define func_0010BE38 _hdr_func_0010BE38
#define func_0010BFA0 _hdr_func_0010BFA0
#define func_0010EA70 _hdr_func_0010EA70
#define func_0010EA80 _hdr_func_0010EA80
#define func_0010EA90 _hdr_func_0010EA90
#define func_0010EAA0 _hdr_func_0010EAA0
#define func_0010EAC0 _hdr_func_0010EAC0
#define func_0010EAD0 _hdr_func_0010EAD0
#define func_0010EAE0 _hdr_func_0010EAE0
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
#undef func_001074C0
#undef func_0010B358
#undef func_0010B558
#undef func_0010BE38
#undef func_0010BFA0
#undef func_0010EA70
#undef func_0010EA80
#undef func_0010EA90
#undef func_0010EAA0
#undef func_0010EAC0
#undef func_0010EAD0
#undef func_0010EAE0


extern char D_00569600[];

void Ch_Check(s32 a, s32 b)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active && p->hdr->h06 == 0) {
            func_002F0008(D_00308100, D_00569600, p->w04, a, b);
        }
    }
}

void func_0010AE48(void) {
}

s32 func_0010AE50(s32 v)
{
    s8 old = D_0057EA08;

    D_0057EA08 = v & 1;
    if (v != old && ffx_debugmode) {
        func_2035A80();
    }
    return old;
}

s8 func_0010AEA0(void)
{
    return D_0057EA08;
}

s8 func_0010AEB0(s32 v)
{
    s8 old = D_00303690;

    D_00303690 = v & 1;
    return old;
}

void func_0010AEC8(void)
{
    D_00303690 = ((u8)D_00303690 + 1) & 1; /* DEBT(TYPE): read as unsigned here, signed elsewhere */
}

extern float D_0057EA50[];
extern float D_0057EA88[];

void func_0010AEE0(void)
{
    int i;
    float a;

    for (i = 0; i < 13; i++) {
        a = (float)i * (3.141592f * 2.0f) / 12.0f;
        D_0057EA50[i] = func_002E8648(a);
        D_0057EA88[i] = func_002E89C0(a);
    }
}

void func_0010AF88(Chr *chr, float v)
{
    chr->f188 = v;
}

extern void *D_0057EA0C;
void func_002DD900(void *out, void *m, void *v, s32 w);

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

ShadowPkt *func_0010AF90(void *mat, ShadowPkt *pkt, float r, float alpha, float y)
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
        vp->x = D_0057EA50[i] * r;
        vp->y = y;
        vp->z = D_0057EA88[i] * r;
        vp->w = 1.0f;
    }
    ((volatile u64 *)pkt)[0] = 0; /* DEBT(FAKE): keeps the overwritten packet store */
    *(void *volatile *)&D_0057EA0C = pkt;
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
    func_002DD900(pkt, mat, center, 0);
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
        func_002DD900(pkt, mat, &ring[i], 0);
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

extern float D_0057EA10[4][4];
double func_002EBC70(double, double);

void *func_0010B230(Chr *chr, void *unused, void *pkt)
{
    struct {
        u8 pad00[0x10];
        float matrix[4][4];
        u8 pad50[0xC0];
    } frame;
    float radius;
    float (*matrix)[4] = chr->matrix120;

    func_002DD128(frame.matrix);
    frame.matrix[0][1] = chr->normal[0];
    frame.matrix[1][1] = chr->normal[1];
    frame.matrix[2][1] = chr->normal[2];
    frame.matrix[3][0] = chr->v6A0.value.x;
    frame.matrix[3][1] = chr->f178;
    frame.matrix[3][2] = chr->v6A0.value.z;
    func_002DCE38(matrix, D_0057EA10, frame.matrix);
    radius = func_002EC440(func_002EBC70(func_002ED038(chr->f4F0), 1.3));
    if (chr->h00 == 7 || chr->h00 == 0x6B) {
        radius = 3.9f;
    }
    return func_0010AF90(matrix, pkt, radius, chr->tweens[CHR_TWEEN_ALPHA].cur, chr->f188);
}

void func_0010B318(s32 v)
{
    D_0057EABC = v & 0x1;
}

s8 func_0010B328(void)
{
    return D_0057EABC;
}

void func_0010B338(s32 v)
{
    D_0057EABD = v & 0x1;
}

s8 func_0010B348(void)
{
    return D_0057EABD;
}

extern s8 D_00303698[];
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
extern void func_002DD900(void *, void *, void *, int);

s32 func_0010B358(Chr *chr, void *m)
{
    s32 pts[6][4];
    s32 tmp[4];
    s32 min_y = 0x11C80;
    s32 min_x = 0x12320;
    u32 min_z = 0x7FFFFFFF;
    s32 max_x = (s32)0xFFFF2320;
    s32 max_y = (s32)0xFFFF1C80;
    u32 i;
    s8 *idx = D_00303698;
    int dx, dy, d;
    u64 vis;

    for (i = 0; i < 6; i++) {
        Ch_OptposGet(chr, *idx, tmp);
        func_002DD900(pts[i], m, tmp, 0);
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

s32 func_0010B358(Chr *chr, void *m);
void func_002DD900(void *out, void *m, void *v, s32 w);

s32 func_0010B558(Chr *chr)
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
    r = func_0010B358(chr, D_0057EA10);
    func_002DD900(out, D_0057EA10, &chr->v6A0, 0);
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

void func_0010B6D0(Chr *chr)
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

void func_0010B7A8(Chr *chr, s32 i, void *dst)
{
    if (dst) {
        ChrSlotData *d = chr->ents[i].data;

        func_002DCE38(dst, chr->rootBone.matrix10, chr->slots[d->boneIndex].u90);
    }
}

void *Ch_ModelGetBaseMatrix(Chr *chr, s32 i, void *dst)
{
    ChrSlotData *d = chr->ents[i].data;
    u8 *p = chr->slots[d->boneIndex].u90;

    if (dst) {
        func_002DD0C0(dst, p);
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

void Ch_ModelCreateEffectPacket(Chr *chr, s32 index, s32 value)
{
    ChrEnt *entry;

    entry = &chr->ents[index];
    func_00123878(entry->positions, entry->normals);
    D_003036A8 = D_0057EA08 ? chr->textureLinks : 0;
    func_0010B6D0(chr);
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

u16 func_0010B948(Chr *chr)
{
    return chr->hdr->h0A;
}

s32 *func_0010B958(void)
{
    return &D_003036B0;
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_0010B968(s32 v)
{
    D_003036A0 = v;
}

R0Pkt *func_0010B978(int unused, R0Pkt *p)
{
    p->w0 = 0x30000008;
    p->w4 = (u32)func_0010EBB0(); /* DEBT(TYPE): getter returns s32 * */
    p->q8 = 0;
    return p + 1;
}

void func_0010B9B8(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 40, v);
}

void func_0010B9E8(s8 v)
{
    D_0057EAE8 = v;
}

s8 Sg_GuiGetTextureAnim(void)
{
    return D_0057EAE8;
}

s32 func_0010BA08(s32 a, s32 b, s32 c, s32 d)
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

extern s32 D_0057EAC0;
extern s32 D_0057EAC4;
extern s32 D_0057EAC8;
extern s32 D_0057EACC;
extern s32 D_0057EAD0;
extern s32 D_0057EAD4;
extern s32 D_0057EAD8;
extern s32 D_0057EADC;
extern s32 D_0057EAE0;
extern s32 D_0057EAE4;
Pkt16 *func_0010F0A8(Pkt16 *pkt);
Pkt16 *func_00116E50(Pkt16 *pkt, ChrTextureUpload *t);
Pkt16 *func_0010BA90(Chr *chr, Pkt16 *pkt);

Pkt16 *func_0010BA90(Chr *chr, Pkt16 *pkt)
{
    ChrTextureUpload *t;
    s32 i;
    s32 first;
    s32 last_end;
    s32 prev_end;
    s32 prev_start;
    s32 need_flush;

    if (!D_0057EA08) {
        D_003036A8 = 0;
        return pkt;
    }
    D_003036A8 = chr->textureLinks;
    if (D_003036A8 != 0) {
        t = chr->clutUploads;
        first = -1;
        prev_start = D_0057EAE0;
        need_flush = 1;
        prev_end = D_0057EAE4;
        last_end = 0;
        for (i = 0; i < chr->clutCount; i++, t++) {
            if ((s16)t->fixedBase == -1) {
                u16 size = t->blocks;
                if (D_0057EAD4 + size > D_0057EAD8) {
                    D_0057EAD4 = D_0057EADC;
                }
                if (func_0010BA08(prev_start, prev_end, D_0057EAD4, D_0057EAD4 + size) != 0) {
                    if (need_flush != 0) {
                        pkt = func_0010F0A8(pkt);
                        need_flush = 0;
                    }
                }
                if (first == -1) {
                    first = D_0057EAD4;
                }
                {
                    s32 cur = D_0057EAD4;
                    ChrTextureUpload *tp;
                    u16 sz;
                    u16 tbp;
                    tp = t;
                    sz = t->blocks;
                    tbp = D_0057EAD4;
                    cur = cur + (s32)sz;
                    t->tbp = tbp;
                    D_0057EAD4 = cur;
                    Sg_GsloadSetBase(tp);
                }
                pkt = func_00116E50(pkt, t);
                {
                    TexDataHdr *h = (TexDataHdr *)(t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->s.w4 = t->data - 0x20;
                    pkt->s.q8 = 0;
                    pkt++;
                }
            }
        }
        i = 0;
        D_0057EAE0 = first;
        D_0057EAE4 = D_0057EAD4;

        need_flush = 1;
        t = chr->imageUploads;
        prev_start = D_0057EACC;
        first = -1;
        prev_end = D_0057EAD0;
        for (; i < chr->imageCount; i++, t++) {
            register s32 h68 __asm__("$2") = (s16)t->fixedBase; /* DEBT(REG): test the signed fixed base in v0 before allocating VRAM. */
            if (h68 == -1) {
                u16 size = t->blocks;
                if (D_0057EAC0 + size > D_0057EAC4) {
                    D_0057EAC0 = D_0057EAC8;
                }
                if (func_0010BA08(prev_start, prev_end, D_0057EAC0, D_0057EAC0 + size) != 0) {
                    if (need_flush != 0) {
                        pkt = func_0010F0A8(pkt);
                        need_flush = 0;
                    }
                }
                {
                    register s32 sz __asm__("$2") = t->blocks; /* DEBT(REG): load the image block count into v0 before the sentinel check. */
                    register s32 neg1 __asm__("$4") = -1; /* DEBT(REG): keep the first-allocation sentinel in a0. */
                    s32 cur = D_0057EAC0;
                    register s32 cond __asm__("$6"); /* DEBT(REG): hold the first-allocation test in a2 while computing the next address. */
                    register u16 tbp __asm__("$7"); /* DEBT(REG): keep the image base in a3 until the halfword store. */
                    register s32 sz2 __asm__("$5"); /* DEBT(REG): copy the block count to a1 for the range end. */
                    register s32 nxt __asm__("$2"); /* DEBT(REG): reuse v0 for the next image allocation. */
                    s32 le;
                    __asm__("" : "+r"(neg1)); /* DEBT(ORDER): load the block count before testing the first allocation. */
                    cond = first ^ neg1;
                    tbp = D_0057EAC0;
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
                    D_0057EAC0 = nxt;
                    Sg_GsloadSetBase(t);
                }
                if (t->data != 0) {
                    pkt = func_00116E50(pkt, t);
                    {
                        TexDataHdr *h = (TexDataHdr *)(t->data - 0x8000);
                        h->vif1 = (u16)h->vif1 | 0x51000000;
                        pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                        pkt->s.w4 = t->data - 0x20;
                        pkt->s.q8 = 0;
                        pkt++;
                    }
                }
            }
        }
        D_0057EAD0 = last_end;
        D_0057EACC = first;
        if (chr->textureAnim != 0 && ((s32)((u64)chr->flags.raw >> 40) & 1) && D_0057EAE8 != 0) {
            pkt = chr_texanim_draw(chr->textureAnimSlot, pkt, first);
        }
        func_002F8660(0);
    }
    return pkt;
}

s8 func_0010BE28(void)
{
    return D_0057EAE9;
}

Pkt16 *func_0010BE38(Chr *chr, Pkt16 *pkt)
{
    ChrTextureUpload *t;
    s32 i;

    if (!D_0057EA08) {
        D_003036A8 = 0;
        return pkt;
    }
    D_003036A8 = chr->textureLinks;
    if (D_003036A8 != 0) {
        Ch_TextureSetImageBase(chr, 1, 0x3400);
        D_0057EAE9 = 1;
        t = chr->imageUploads;
        for (i = 0; i < chr->imageCount; i++, t++) {
            if ((s16)t->fixedBase != -1) {
                t->tbp = t->fixedBase;
                Sg_GsloadSetBase(t);
                if (t->data != 0) {
                    TexDataHdr *h;

                    pkt->s.w0 = 0x30000006;
                    pkt->s.w4 = (u32)t;
                    pkt->s.q8 = 0;
                    pkt++;
                    h = (TexDataHdr *)(t->data - 0x8000);
                    h->vif1 = (u16)h->vif1 | 0x51000000;
                    pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
                    pkt->s.w4 = t->data - 0x20;
                    pkt->s.q8 = 0;
                    pkt++;
                }
            }
        }
        func_002F8660(0);
    }
    return pkt;
}


void func_0010BFA0(Chr *chr)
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

void func_0010C078(s8 v)
{
    EnableClothSystem = v;
}

s8 func_0010C088(void)
{
    return EnableClothSystem;
}

void func_0010C098(void) {
}

void func_0010C0A0(s8 v)
{
    D_003036A5 = v;
}

s8 func_0010C0B0(void)
{
    return D_003036A5;
}

void func_0010C0C0(s8 v)
{
    D_003036A6 = v;
}

s8 func_0010C0D0(void)
{
    return D_003036A6;
}

void func_0010C0E0(s8 v)
{
    D_003036A7 = v;
}

s8 func_0010C0F0(void)
{
    return D_003036A7;
}

u8 func_0010C100(void)
{
    return D_0057EAEA;
}

u8 func_0010C110(void)
{
    return D_0057EAEB;
}

void Ch_DrawSetShadowMode(u8 v)
{
    D_0057EAEA = v;
}

void func_0010C130(u8 v)
{
    D_0057EAEB = v;
}

void func_0010C140(s8 a, s8 b, s8 c)
{
    D_0057EAEC = a;
    D_0057EAED = b;
    D_0057EAEE = c;
}

void func_0010C160(s32 *a, s32 *b, s32 *c)
{
    if (a) {
        *a = D_0057EAEC;
    }
    if (b) {
        *b = D_0057EAED;
    }
    if (c) {
        *c = D_0057EAEE;
    }
}

void func_0010C198(s32 a, s32 b)
{
    D_0057EAF0 = a;
    D_0057EAF4 = b;
}

void func_0010C1B0(s32 *a, s32 *b)
{
    if (a != 0) {
        *a = D_0057EAF0;
    }
    if (b != 0) {
        *b = D_0057EAF4;
    }
}

void func_0010C1D8(Chr *chr, s32 v)
{
    chr->w6E4 = v;
}

s32 func_0010C1E0(Chr *chr)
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

extern float D_00303720[4][4];
extern float D_003037A0[4][4];
extern float D_003037E0[4][4];
extern float D_00303820[4][4];

void func_0010EA60(s32);
s32 func_0010EA70(s32);
s32 func_0010EA80(s32);
void func_0010EA90(u8);
s32 func_0010EAA0(s32, s32, s32);
s32 func_0010EAC0(s32);
s32 func_0010EAD0(s32);
void func_0010EAE0(s8);
void func_0010EAF0(float);
void func_0010EB00(float);
void func_0010EB10(s32, s32, s32, s32);
void func_0010EB60(s32);
void func_0010EB70(float);
void func_0010EB90(float, float, float);
void func_00106810(Chr *);
s32 func_0010D648(Chr *);
void func_0010B6D0(Chr *);
void Sg_CalcViewClipMatrix(void *, u64);
void func_001201B0(float *, float, float);
void func_002DD718(float *out, float *p, float x, float y, float z, int flag);
struct QwPkt;
struct QwPkt *Ch_CreateVu1Packet(ChrEnt *arg);

void func_0010C278(Chr *chr)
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

    if (D_0057EAEA != 0) {
        mode = D_0057EAEA - 1;
    } else {
        mode = chr->b18F;
    }
    if (func_0010D648(chr) != 0) {
        mode = 3;
    }
    func_0010B6D0(chr);
    func_0010EA60((s32)(chr->flags.raw >> 19) & 1);
    func_0010EA70(func_0010AEA0());
    if (mode == 2 || mode == 3) {
        func_0010EA80(1);
        func_0010EAC0(chr->param->b65);
        func_0010EAA0(D_0057EAEC, D_0057EAED, D_0057EAEE);
        func_0010EA90(D_0057EAEB);
    } else {
        func_0010EA80(0);
    }
    func_0010EAD0(D_003036A6);
    func_0010EAE0(D_003036A7 == 0);
    if (D_003036A5 == 0) {
        float f = chr->tweens[CHR_TWEEN_EFFECT].cur;
        if (f == 0.0f) {
            func_0010EAD0(0);
            func_0010EAE0(0);
        } else {
            func_0010EAF0(chr->param->f58);
            func_0010EB00(chr->param->f5C);
            func_0010EB10(
                (s32)((float)chr->param->b60 * f),
                (s32)((float)chr->param->b61 * f),
                (s32)((float)chr->param->b62 * f),
                chr->param->b63
            );
        }
    }
    func_00106810(chr);
    camMat = func_00106450();
    Ch_DrawCalcShade(chr, &shadeX, &shadeY, &shadeZ);
    func_0010EB90(shadeX, shadeY, shadeZ);
    func_0010EB60(chr->hdr->w18);
    Sg_CalcViewClipMatrix(mat180, ((u64)chr->flags.raw >> 35) & 1);
    func_002DCE38(mat140, mat180, func_00106420());
    if (mode == 2 || mode == 3) {
        if (mode == 2) {
            float z = 0.0f;
            vec1C0[2] = z;
            vec1C0[1] = -1.0f;
            vec1C0[0] = z;
        } else {
            func_001201B0(vec1C0, (float)(chr->w6E4 != 0 ? chr->w6E4 : D_0057EAF0), (float)D_0057EAF4);
        }
        vec1C0[3] = 1.0f;
        func_002DD718((float *)mat80, vec1C0, 0.0f, -3.0f, 0.0f, 0);
    }
    alpha = chr->tweens[CHR_TWEEN_ALPHA].cur;
    for (i = 0; i < chr->hdr->h06; i++) {
        ChrEnt *ent = &chr->ents[i];
        if (ent->b18 == 0 && ent->f14 != 0.0f) {
            func_0010EB70(ent->f14 * alpha);
            func_002DCE38(mat0, chr->rootBone.matrix50, chr->slots[*(u16 *)ent->data].u90);
            func_002DCE38(&D_003036B0, camMat, mat0);
            func_002DCE38(D_00303760, chr->rootBone.matrix10, chr->slots[*(u16 *)ent->data].u90);
            func_002DCE38(D_003037A0, mat140, D_00303760);
            func_002DCE38(D_00303720, D_0057EA10, D_00303760);
            if ((u32)(mode - 2) < 2) {
                func_002DCE38(mat40, mat80, D_00303760);
                func_002DCE38(D_00303820, D_0057EA10, mat40);
                func_002DCE38(D_003037E0, mat140, mat40);
            }
            Ch_CreateVu1Packet(ent);
        }
    }
}

void func_0011EA68(s32 a);
void func_0011E490(void *a);
void func_0011E788(void *a, float b);

void func_0010C6B0(Chr *c)
{
    U0Vec tmp;

    if (D_0057EABC != 0) {
        func_0011EA68(4);
        func_0011E420();
        func_0011E490(&c->v6B0);
        func_0011E490(&c->v6A0);
        func_0011EA68(6);
        func_0011E788(&c->v6B0, c->collisionRadius);
        tmp = c->v6A0.value;
        tmp.y = c->f178;
        func_0011E788(&tmp, c->collisionRadius);
    }
}

void Ch_DrawInitAll(void)
{
    func_0010AE50(1);
    func_00107B78(0);
    func_0010AEE0();
}

s32 func_0010C768(Chr **a, Chr **b)
{
    return (*a)->w6E0 - (*b)->w6E0;
}

void func_0010C780(int v)
{
    D_0057EAF8 = v;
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

s32 func_0010D648(Chr *chr);

void func_0010C798(s32 use_spad)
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
    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (!p->active) {
            continue;
        }
        if (!(((u64)p->flags.raw >> 36) & 1)) {
            continue;
        }
        if (func_0010D648(p) != 0) {
            continue;
        }
        {
            s32 v = p->b192;
            if (v == 2) {
                continue;
            }
            if (v != 3) {
                s32 mode;

                if (D_0057EAEA != 0) {
                    mode = D_0057EAEA - 1;
                } else {
                    mode = p->b18F;
                }
                if (mode == 3) {
                    continue;
                }
                if (mode == 1) {
                    pkt = (DmaQword *)func_0010B230(p, p->matrix120, pkt);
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
            func_0010E028(pkt);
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
            func_002F8660(0);
            func_002DBF78(dmaGif, 0, 0);
            func_002DBA28(dmaGif, base - 4);
            func_002DBF78(dmaGif, 0, 0);
        }
    }
}

void func_00107EC8(Chr *chr);
s32 func_00114BA0(Chr *chr);
void func_0010DC60(Chr *chr);
s32 func_001074C0(s32 i, s32 v);
s32 func_00107D80(void);
void *func_0010F060(void *p);
void *func_00117700(void *p);
void func_002EF340(void *base, s32 nmemb, s32 size, s32 (*compar)(Chr **, Chr **));

void func_0010CA88(void)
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
    func_002DCE38(D_0057EA10, func_00106430(), func_00106420());
    D_0057EAE9 = 0;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (!p->active) {
            continue;
        }
        p->flags.raw &= ~(1ULL << 38);
        if ((s32)((u64)p->flags.raw >> 37) & 1) {
            continue;
        }
        p->flags.raw &= ~(1ULL << 36);
        if (func_0010B558(p) != 0) {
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
    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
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
        func_00107EC8(p);
        func_00114BA0(p);
        func_0010DC60(p);
        if (!FLAGS_BIT(p, 32)) {
            p->flags.raw |= (1ULL << 32);
            func_002984D8(p);
        }
    }
    func_001074C0(3, *(volatile u32 *)0x10000000 - timer); /* volatile: EE T0_COUNT (HW MMIO) */

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0) {
            continue;
        }
        func_0010C6B0(p);
        p->lastDrawPosition = p->position;
    }

    list = (void **)0x70000000;
    sum = 0;
    count = 0;
    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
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
        if (p->b193 != D_0057EAF8) {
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

    func_002EF340(list, count, 4, func_0010C768);
    for (i = 0; i < count - 1; i++) {
        ((Chr *)list[i])->drawNext = list[i + 1];
    }
    p = list[0];
    ((Chr *)list[count - 1])->drawNext = 0;

    func_00107D80();
    *(volatile u32 *)0x10000000 = 0; /* volatile: EE T0_COUNT (HW MMIO) */
    timer = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    pkt = func_0010F060(Sg_GetSpadPtr());
    if (sum != 0 || D_003036A6 != 0) {
        pkt = func_00117700(pkt);
    }
    __asm__("" : "+r"(pkt)); /* DEBT(ORDER): keep pkt move in func_0010E028 delay slot */
    func_0010E028(pkt);
    {
        D_0057EAC8 = D_0057EAC0 = 0x3C00;
        D_0057EAC4 = 0x4000;
        D_0057EAD4 = 0x2EE0;
        D_0057EADC = 0x2EE0;
        D_0057EAD8 = (D_0057EACC = (D_0057EAD0 = 0x4000) - 1, 0x2EF8);
        D_0057EAE0 = (D_0057EAE4 = 0x2EF8) - 1;
        __asm__("" : "+r"(p) : "r"(pkt));
    }

    for (; p != 0; p = p->drawNext) {
        pkt = func_0010B978((s32)p, Sg_GetSpadPtr());
        pkt = func_0010BA90(p, (Pkt16 *)pkt);
        if ((s32)((u64)p->flags.raw >> 39) & 1) {
            pkt = func_0010BE38(p, (Pkt16 *)pkt);
        }
        pkt = func_0010E028(pkt);
        func_0010F9E0(0);
        ((void (*)(Chr *, void *))func_0010C278)(p, pkt);
    }

    if (func_0010EB38() == 0) {
        func_0010C798(1);
    }

end:
    func_001074C0(4, *(volatile u32 *)0x10000000 - timer); /* volatile: EE T0_COUNT (HW MMIO) */
}
