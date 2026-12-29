/* tu_106 0x160780-0x161aa0: high; tex_anim (config/tu_map.tsv) */
/* Texture animation of the characters: pieces of a character's texture are replaced by the images of its animation
 * file. For each of the 64 slots this file calls the code for the version of its animation file, the old one in
 * tex_anim_old.c or the new one, most of which is here. The character update steps the animations, and the texture
 * upload in ch_draw.c appends the new images. In between are a few movie debug text functions. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"
#include "ffx/tex_anim.h"

void tex_anim_no_set_new(int a0, int a1, int a2, int a3);

void tex_anim_pos_set(int a, int channel, int value) {
    switch (g_TexAnimSlots[a].version) {
    case 0:
        tex_anim_pos_set_old(a, channel, value);
        break;
    case 1:
        TexAnim_ResetPos(a, channel, value);
        break;
    }
}

void tex_anim_no_set(int a, int b, int c) {
    switch (g_TexAnimSlots[a].version) {
    case 0:
        tex_anim_no_set_old(a, b, c & 0xFF);
        break;
    case 1:
        tex_anim_no_set_new(a, b, c & 0xFF, (c >> 8) & 0xFF);
        break;
    }
}

int TexAnim_GetVersion(int i) {
    return g_TexAnimSlots[i].version;
}

void chr_texanim_main(int a) {
    switch (g_TexAnimSlots[a].version) {
    case 0:
        chr_texanim_main_sub_old(a);
        break;
    case 1:
        chr_texanim_main_sub_new(a);
        break;
    }
}

void *chr_texanim_draw(int index, void *packet, int unused)
{
    sptr address = (sptr)packet;
    sptr result;
    s8 kind;

    kind = g_TexAnimSlots[index].version;
    switch (kind)
    {
    case 0:
        result = chr_texanim_draw_sub_old(index, address);
        address = result;
        break;
    case 1:
        result = chr_texanim_draw_sub_new(index, address);
        address = result;
        break;
    }
    return (void *)address;
}

/* Keep -fno-strict-aliasing for the original ordering of pointer/word stores. */
void chr_texanim_init(void) {
    int i, j;

    for (i = 0; i < 64; i++) {
        g_TexAnimSlots[i].header = 0;
        g_TexAnimSlots[i].work = 0;
        g_TexAnimSlots[i].animation = 0;
        g_TexAnimSlots[i].version = 0;
        g_TexAnimSlots[i].speed = 1;
        for (j = 31; j >= 0; j--) {
            g_TexAnimSlots[i].flags[j] = 0;
        }
    }
    g_ChrMovieActive = 0;
    g_ChrMovieIndex = -1;
}


void ChrMovie_MainIfActive(void)
{
    if (g_ChrMovieActive && g_ChrMovieIndex >= 0) {
        chr_movie_main(g_ChrMovieIndex);
    }
}

void MovieDebug_PrintStub(s32 x, s32 y, char *str) {
#if defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
    TODapsSetPos(x, y);
    TODapsPrintf("%s", str);
#endif
}

void MovieDebug_ExpandFontChar(u8 *out, int ch);
void IpuBuildUploadChain(uptr a0, uptr a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10);
void GsGifDmaStartChain(sptr a0);

void MovieDebug_DrawChar(s32 x, s32 y, s32 c, sptr a3, s32 a4)
{
    s32 tbl[2];
    s32 idx;
    sptr p2 = a3 + 0x400;

    tbl[0] = 0x1A0;
    tbl[1] = 0;
    if (a4 == 0) {
        EE_PROTO(void (*)(s32 *), Sg_GetDBuffDC)(&idx); /* no result is reserved here, other callers use it */
        idx &= 1;
        MovieDebug_ExpandFontChar((u8 *)a3, c);
        IpuBuildUploadChain(p2, a3, x, y + tbl[idx], 0x10, 0x10, 0x200, 0, 0, 0, 0);
        GsGifDmaStartChain(p2);
        sceGsSyncPath(0, 0);
    } else {
        for (idx = 0; idx < 2; idx++) {
            MovieDebug_ExpandFontChar((u8 *)a3, c);
            IpuBuildUploadChain(p2, a3, x, y + tbl[idx], 0x10, 0x10, 0x200, 0, 0, 0, 0);
            GsGifDmaStartChain(p2);
            sceGsSyncPath(0, 0);
        }
    }
}

void MovieDebug_DrawString(s32 x, s32 y, u8 *str, sptr a3, s32 a4)
{
    u8 c;

    sceGsSyncPath(0, 0);
    while ((c = *str++) != 0) {
        if ((u32)(c - 0x20) < 0x60) {
            MovieDebug_DrawChar(x, y, c, a3, a4);
        }
        x += 0x10;
    }
}

void MovieDebug_SyncWaitMsgStub(void)
{
    if (TODebugGetPadPrintFlag()) {
        MovieDebug_PrintStub(0x20, 0x4C, g_MovieSyncWaitMsg);
    }
}

int tex_anim_dlg(int a) {
    if (FFXIsPC() == 1) {
        return func_2072900(a);
    }
    return 0;
}

sptr MovieGetMsgWorkBase(void) {
    return 0x1FA0040;
}

int MovieGetMsgWorkSize(void) {
    return 0x60000;
}

void TexAnim_StartNew(int a0, int a1, int a2) {
    TexAnimSlot *r = &g_TexAnimSlots[a0];

    if (r->header != 0) {
        TexAnimChannel *ent = &((TexAnimWorkNew *)r->work)->ent[a1];

        ent->mode = a2;
        ent->keyIndex = 0;
        ent->elapsed = 0;
        ent->extraDuration = 0;
        ent->stepX = 0.0f;
        ent->stepY = 0.0f;
        ent->offsetX = 0.0f;
        ent->offsetY = 0.0f;
        ent->timer = 0;
        ent->phase = 0;
    }
}

void tex_anim_timer(int i, int v) {
    g_TexAnimSlots[i].speed = v;
}

void chr_texanim_memory_move_new(ChrParamSub *sub, int idx)
{
    TexAnimWorkNew *w;
    int i = 0;

    g_TexAnimSlots[idx].header = DISC_PTR(TexAnimHeader, sub->animation);
    w = g_TexAnimSlots[idx].work;
    if (sub->imageCount != 0) {
        do {
            w->images[i] = CHR_TEX_IMAGES(sub)[i].data;
            i++;
        } while (i < sub->imageCount);
    }
}

extern char g_TexAnimNewSrcFileName[];
void TexAnim_ResetPos(int a0, int a1, int a2);

typedef struct {
    u8 b00;
    u8 b01;
    u8 pad02[6];
    s32 w08;
    TaBytes32 map;
} TaFileHdrNew;

typedef struct {
    float f00;
    float f04;
    u8 pad08[0x110 - 8];
} TaDataEntNew;

void chr_texanim_set_new(int idx, Chr *owner, ChrParamSub *sub)
{
    TaFileHdrNew *hdr = (TaFileHdrNew *)g_TexAnimSlots[idx].header;
    TexAnimWorkNew *w;
    TexAnimChannel *ent;
    int i;
    int j;
    int cnt;

    w = (TexAnimWorkNew *)user_malloc(sizeof(TexAnimWorkNew), MEM_OWNER_SASA, g_TexAnimNewSrcFileName, 0x90 + TEX_ANIM_LINE);
    g_TexAnimSlots[idx].work = w;
    g_TexAnimSlots[idx].animation = 0;
    for (i = 31; i >= 0; i--) {
        g_TexAnimSlots[idx].flags[i] = 0;
    }
    for (i = 0; i < 64; i++) {
        ent = &w->ent[i];
        ent->keyIndex = 0;
        ent->elapsed = 0;
        ent->extraDuration = 0;
        ent->timer = 0;
        ent->phase = 0;
        ent->stepX = 0.0f;
        ent->stepY = 0.0f;
        ent->offsetX = 0.0f;
        ent->offsetY = 0.0f;
        ent->mode = 0;
        ent->hidden = 0;
        ent->image = 0;
    }
    w->map = hdr->map;
    w->owner = owner;
    w->status = 0;
    cnt = hdr->b01;
    for (i = 0; i < 32; i++) {
        if (w->map.b[i] != -1) {
            switch (w->map.b[i]) {
            case 0:
                TexAnim_StartNew(idx, i, 2);
                TexAnim_ResetPos(idx, i, 0);
                break;
            case 4:
                TexAnim_StartNew(idx, i, 0);
                TexAnim_ResetPos(idx, i, 0);
                break;
            case 1:
            case 3:
                TexAnim_StartNew(idx, i, 1);
                TexAnim_ResetPos(idx, i, 1);
                break;
            case 2:
                TexAnim_StartNew(idx, i, 3);
                TexAnim_ResetPos(idx, i, 0);
                j = w->map.b[i];
                if (j != -1) {
                    TaDataEntNew *d = &((TaDataEntNew *)((u8 *)hdr + hdr->w08))[i];
                    TexAnimChannel *e = &w->ent[i];
                    e->stepX = d->f00;
                    e->stepY = d->f04;
                }
                break;
            }
            if (cnt < i + 1) {
                cnt = i + 1;
            }
        }
    }
    w->count = cnt;
    for (j = 0; j < sub->imageCount; j++) {
        w->images[j] = CHR_TEX_IMAGES(sub)[j].data;
        w->widths[j] = CHR_TEX_IMAGES(sub)[j].w;
        w->heights[j] = CHR_TEX_IMAGES(sub)[j].h;
    }
}

typedef struct {
    s8 b[6];
} TaNewInitList;

extern TaNewInitList g_TexAnimNewPassInitList;

typedef struct {
    float f00;
    float f04;
    s16 x, y, textureIndex, h0E;
    TexAnimSequence anim[32];
} TaNewData;

void chr_texanim_main_sub_new(int idx)
{
    TaNewInitList pass0_list = g_TexAnimNewPassInitList;
    s8 pass1_list[48];
    TexAnimTexture *tex_tbl;
    TexAnimSlot *r;
    int pass;
    int pass1_cnt;
    TexAnimHeader *hdr;
    TexAnimWorkNew *w;
    int anim;
    s8 speed;
    int k;
    int i;
    int y;
    int cnt;
    TexAnimKey *keys;
    TexAnimKey *key;
    TexAnimTexture *tex;

    r = &g_TexAnimSlots[idx];
    hdr = r->header;
    if (hdr == 0) {
        return;
    }
    if (DISC_ADDR(hdr) > 0x1FFFFFFU) {
        w = r->work;
        w->status = 1;
        return;
    }
    switch (hdr->kind) {
    case 1:
        break;
    case 2:
        anim = r->animation;
        speed = r->speed;
        pass1_cnt = 0;
        pass1_list[0] = -1;
        pass0_list.b[3] = anim;
        if (anim == 1) {
            pass0_list.b[3] = -1;
        }
        if (anim == 2) {
            pass0_list.b[3] = -1;
        }
        if (anim == 21) {
            pass0_list.b[3] = -1;
        }
        for (pass = 0; pass != 2; pass++) {
            for (k = 0; ; k++) {
                if (pass == 0) {
                    anim = pass0_list.b[k];
                    if (anim == -1) {
                        break;
                    }
                    if (r->flags[anim] & 2) {
                        continue;
                    }
                    if (r->flags[anim] & 1) {
                        pass1_list[pass1_cnt++] = anim;
                        pass1_list[pass1_cnt] = -1;
                        continue;
                    }
                } else {
                    anim = pass1_list[k];
                    if (anim == -1) {
                        break;
                    }
                }
                w = r->work;
                if (DISC_ADDR(w) > 0x1FFFFFFU) {
                    w->status = 2;
                    return;
                }
                tex_tbl = (TexAnimTexture *)((u8 *)hdr + hdr->texturesOffset);
                for (i = 0; i < w->count; i++) {
                    {
                        y = w->map.b[i];
                        if (y != -1) {
                            TexAnimChannel *ent = &w->ent[i];
                            u32 data_ofs = (u32)hdr->dataOffset;
                            u8 *dat_p;
                            TaNewData *dat;

                            if (data_ofs > 0x1FFFFFFU) {
                                w->status = 3;
                                return;
                            }

                            dat_p = (u8 *)hdr + data_ofs;
                            if (DISC_ADDR(dat_p) > 0x1FFFFFFU) {
                                w->status = 4;
                                return;
                            }
                            dat_p += i * sizeof(TaNewData);
                            if (DISC_ADDR(dat_p) > 0x1FFFFFFU) {
                                w->status = 5;
                                return;
                            }
                            dat = (TaNewData *)dat_p;
                        cnt = dat->anim[anim].count;
                        if (cnt != 0) {
                            switch (ent->mode) {
                            case 0:
                            case 5:
                            default:
                                keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                                key = &keys[ent->keyIndex];
                                if (key->duration >= 0) {
                                    ent->elapsed += speed;
                                    if (ent->elapsed >= key->duration + ent->extraDuration) {
                                        ent->elapsed = 0;
                                        ent->extraDuration = ((rand() & 0xFF) * key->randomDuration) / 256;
                                        ent->keyIndex++;
                                        if (ent->keyIndex >= cnt) {
                                            ent->keyIndex = 0;
                                            key = keys;
                                        }
                                    }
                                }
                                break;
                            case 1:
                            case 4:
                                {
                                    u8 *ap = (u8 *)dat + (anim << 3);
                                    int w04;
                                    s32 ofs;
                                    int kidx;
                                    w04 = ent->keyIndex;
                                    ofs = *(s32 *)(ap + 0x10);
                                    kidx = (w04 == 0);
                                    keys = (TexAnimKey *)((u8 *)hdr + ofs);
                                    key = &keys[kidx];
                                }
                                break;
                            case 2:
                                keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                                switch (ent->phase) {
                                case 0:
                                    ent->timer = rand() % 90 + 60;
                                    ent->phase = 1;
                                    ent->keyIndex = 0;
                                    break;
                                case 1:
                                    ent->timer -= speed;
                                    if (ent->timer < 0) {
                                        ent->phase = 2;
                                        ent->timer = 4;
                                    }
                                    break;
                                case 2:
                                    ent->timer -= speed;
                                    if (ent->timer < 0) {
                                        ent->keyIndex++;
                                        if (ent->keyIndex < cnt) {
                                            ent->timer = 1;
                                        } else {
                                            ent->keyIndex--;
                                            ent->timer = 0;
                                            ent->phase = 0;
                                        }
                                    }
                                    break;
                                }
                                key = &keys[ent->keyIndex];
                                break;
                            case 3:
                                keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                                key = &keys[ent->keyIndex];
                                if (key->duration >= 0) {
                                    ent->elapsed += speed;
                                    if (ent->elapsed > key->duration + ent->extraDuration) {
                                        ent->elapsed = 0;
                                        ent->extraDuration = ((rand() & 0xFF) * key->randomDuration) / 256;
                                        ent->keyIndex++;
                                        if (ent->keyIndex >= cnt) {
                                            ent->keyIndex = 0;
                                            key = keys;
                                        }
                                    }
                                }
                                ent->offsetX += ent->stepX;
                                ent->offsetY += ent->stepY;
                                tex = &tex_tbl[key->imageIndex];
                                if (ent->offsetX < 0.0f) {
                                    ent->offsetX += tex->w;
                                }
                                if (ent->offsetY < 0.0f) {
                                    ent->offsetY += tex->h;
                                }
                                if (ent->offsetX >= tex->w) {
                                    ent->offsetX -= tex->w;
                                }
                                if (ent->offsetY >= tex->h) {
                                    ent->offsetY -= tex->h;
                                }
                                break;
                            }
                            {
                                u16 x;
                                u8 *img;

                                ent->hidden = 0;
                                tex = &tex_tbl[key->imageIndex];
                                img = (u8 *)hdr + tex->offset;
                                x = dat->x;
                                ent->x = x;
                                ent->y = dat->y;
                                ent->textureIndex = dat->textureIndex;
                                ent->width = tex->w;
                                ent->height = tex->h;
                                ent->h10 = tex->h00;
                                ent->h12 = tex->h02;
                                ent->image = img;
                                if (ent->mode == 3) {
                                    u8 *src = img + 0x20;
                                    u8 *dst = DISC_PTR(u8, w->images[dat->textureIndex]);
                                    int pitch = (s16)w->widths[dat->textureIndex];
                                    int y0 = (int)ent->offsetY;

                                    dst += (s16)x;
                                    for (y = 0; y < tex->h; y++) {
                                        int sy = (y + y0) % ent->height;
                                        memcpy(dst + pitch * (y + ent->y), src + ent->width * sy, ent->width);
                                    }
                                }
                            }
                        } else if (k == 0) {
                            ent->hidden = 1;
                        }
                        }
                    }
                }
            }
        }
        break;
    }
}

u16 Ch_TextureGetImageBase(Chr *o, s32 i);
u32 *setLoadImageTagsTexAnim(u32 *tag, u32 *data, u32 x, u32 y, int w, int h, int tbw, u32 tbp);

sptr chr_texanim_draw_sub_new(int index, sptr value)
{
    TexAnimSlot *r = &g_TexAnimSlots[index];
    sptr start = value;
    TexAnimWorkNew *w;
    int i;

    if (r->header != 0) {
        switch (r->header->kind) {
        case 1:
            break;
        case 2:
            w = r->work;
            if (w->status == 0) {
                for (i = 0; i < w->count; i++) {
                    if (w->map.b[i] != -1) {
                        TexAnimChannel *ent = &w->ent[i];

                        if (ent->hidden == 0 && ent->mode != 3 && ent->image != 0) {
                            s32 base = Ch_TextureGetImageBase(w->owner, ent->textureIndex);

                            value = (sptr)setLoadImageTagsTexAnim(
                                (u32 *)value,
                                (u32 *)ent->image,
                                ent->x,
                                ent->y,
                                ent->width,
                                ent->height,
                                ent->h10,
                                base
                            );
                        }
                    }
                }
            } else {
#if defined(FFX_TARGET_USA) || defined(FFX_TARGET_OCT26)
                if (TODebugGetPadPrintFlag()) {
                    extern char g_TexAnimErrorFmt[]; /* "tex anim err %d !!!" */

                    TODapsSetPos(32, 198);
                    TODapsPrintf(g_TexAnimErrorFmt, w->status);
                }
#else
                TODebugGetPadPrintFlag();
#endif
            }
            break;
        }
    }
    if (value - start >= 0xA00) {
        Ch_GetName(Ch_TextureAnimGetHandle(index));
    }
    return value;
}
