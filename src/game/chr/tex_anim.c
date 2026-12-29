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

void tex_anim_no_set_new(int slot, int channel, int animation, int flags);

void tex_anim_pos_set(int slot, int channel, int value) {
    switch (g_TexAnimSlots[slot].version) {
    case 0:
        tex_anim_pos_set_old(slot, channel, value);
        break;
    case 1:
        TexAnim_ResetPos(slot, channel, value);
        break;
    }
}

/* The low byte of value selects the animation, the next one sets its flags. */
void tex_anim_no_set(int slot, int channel, int value) {
    switch (g_TexAnimSlots[slot].version) {
    case 0:
        tex_anim_no_set_old(slot, channel, value & 0xFF);
        break;
    case 1:
        tex_anim_no_set_new(slot, channel, value & 0xFF, (value >> 8) & 0xFF);
        break;
    }
}

int TexAnim_GetVersion(int slot) {
    return g_TexAnimSlots[slot].version;
}

void chr_texanim_main(int slot) {
    switch (g_TexAnimSlots[slot].version) {
    case 0:
        chr_texanim_main_sub_old(slot);
        break;
    case 1:
        chr_texanim_main_sub_new(slot);
        break;
    }
}

void *chr_texanim_draw(int index, void *packet, int unused)
{
    sptr address = (sptr)packet;

    switch (g_TexAnimSlots[index].version) {
    case 0:
        address = chr_texanim_draw_sub_old(index, address);
        break;
    case 1:
        address = chr_texanim_draw_sub_new(index, address);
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
void IpuBuildUploadChain(uptr chain, uptr image, s32 x, s32 y, s32 w, s32 h, s32 bufferWidth, s32 tbp, s32 stepRows, s32 output16, s32 output32);
void GsGifDmaStartChain(sptr chain);

enum { MOVIE_FONT_SIZE = 16, MOVIE_FONT_BYTES = MOVIE_FONT_SIZE * MOVIE_FONT_SIZE * 4 };

/* Upload one character into the back buffer, or into both when bothBuffers
 * is set. work holds the image and, behind it, the upload packet. */
void MovieDebug_DrawChar(s32 x, s32 y, s32 c, sptr work, s32 bothBuffers)
{
    s32 bufferY[2];
    s32 buffer;
    sptr chain = work + MOVIE_FONT_BYTES;

    bufferY[0] = 416;
    bufferY[1] = 0;
    if (bothBuffers == 0) {
        EE_PROTO(void (*)(s32 *), Sg_GetDBuffDC)(&buffer); /* no result is reserved here, other callers use it */
        buffer &= 1;
        MovieDebug_ExpandFontChar((u8 *)work, c);
        IpuBuildUploadChain(chain, work, x, y + bufferY[buffer], MOVIE_FONT_SIZE, MOVIE_FONT_SIZE, 512, 0, 0, 0, 0);
        GsGifDmaStartChain(chain);
        sceGsSyncPath(0, 0);
    } else {
        for (buffer = 0; buffer < 2; buffer++) {
            MovieDebug_ExpandFontChar((u8 *)work, c);
            IpuBuildUploadChain(chain, work, x, y + bufferY[buffer], MOVIE_FONT_SIZE, MOVIE_FONT_SIZE, 512, 0, 0, 0, 0);
            GsGifDmaStartChain(chain);
            sceGsSyncPath(0, 0);
        }
    }
}

void MovieDebug_DrawString(s32 x, s32 y, u8 *str, sptr work, s32 bothBuffers)
{
    u8 c;

    sceGsSyncPath(0, 0);
    while ((c = *str++) != 0) {
        if ((u32)(c - ' ') < 0x60) {
            MovieDebug_DrawChar(x, y, c, work, bothBuffers);
        }
        x += MOVIE_FONT_SIZE;
    }
}

void MovieDebug_SyncWaitMsgStub(void)
{
    if (TODebugGetPadPrintFlag()) {
        MovieDebug_PrintStub(0x20, 0x4C, g_MovieSyncWaitMsg);
    }
}

int tex_anim_dlg(int slot) {
    if (FFXIsPC() == 1) {
        return func_2072900(slot);
    }
    return 0;
}

sptr MovieGetMsgWorkBase(void) {
    return 0x1FA0040;
}

int MovieGetMsgWorkSize(void) {
    return 0x60000;
}

void TexAnim_StartNew(int slot, int channel, int mode) {
    TexAnimSlot *r = &g_TexAnimSlots[slot];

    if (r->header != 0) {
        TexAnimChannel *ent = &((TexAnimWorkNew *)r->work)->ent[channel];

        ent->mode = mode;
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

void tex_anim_timer(int slot, int speed) {
    g_TexAnimSlots[slot].speed = speed;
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
void TexAnim_ResetPos(int slot, int channel, int key);

/* Start of the file, a TexAnimHeader whose channel map is copied to the work */
typedef struct {
    u8 kind;
    u8 channelCount;
    u8 pad02[6];
    s32 dataOffset; /* TaNewData[] */
    TaBytes32 map;
} TaFileHdrNew;

/* One channel of the file */
typedef struct {
    float stepX, stepY;           /* of TEX_ANIM_SCROLL, in texels per frame */
    s16 x, y, textureIndex, h0E;  /* where the images go */
    TexAnimSequence anim[32];     /* keys per animation, offsets from the header */
} TaNewData;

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
    w->status = TEX_ANIM_OK;
    cnt = hdr->channelCount;
    for (i = 0; i < 32; i++) {
        if (w->map.b[i] != TEX_CHANNEL_NONE) {
            switch (w->map.b[i]) {
            case TEX_CHANNEL_EYES:
                TexAnim_StartNew(idx, i, TEX_ANIM_BLINK);
                TexAnim_ResetPos(idx, i, 0);
                break;
            case TEX_CHANNEL_LOOP:
                TexAnim_StartNew(idx, i, TEX_ANIM_LOOP);
                TexAnim_ResetPos(idx, i, 0);
                break;
            case TEX_CHANNEL_MOUTH:
            case TEX_CHANNEL_MOUTH2:
                TexAnim_StartNew(idx, i, TEX_ANIM_TOGGLE);
                TexAnim_ResetPos(idx, i, 1);
                break;
            case TEX_CHANNEL_SCROLL:
                TexAnim_StartNew(idx, i, TEX_ANIM_SCROLL);
                TexAnim_ResetPos(idx, i, 0);
                j = w->map.b[i];
                if (j != TEX_CHANNEL_NONE) {
                    TaNewData *d = &((TaNewData *)((u8 *)hdr + hdr->dataOffset))[i];
                    TexAnimChannel *e = &w->ent[i];
                    e->stepX = d->stepX;
                    e->stepY = d->stepY;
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

/* Animations played in the first pass. Entry 3 is replaced by the current one, -1 ends the list. */
typedef struct {
    s8 b[6];
} TaNewInitList;

extern TaNewInitList g_TexAnimNewPassInitList;

/* The checks of addresses record where a damaged file or work was found.
 * The number stops the drawing, and the US releases print it. */
#define TEX_ANIM_LAST_ADDRESS 0x1FFFFFFU

/* TexAnimSlot.flags, per animation */
enum { TEX_ANIM_FLAG_ON_TOP = 1, TEX_ANIM_FLAG_OFF = 2 };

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
    if (DISC_ADDR(hdr) > TEX_ANIM_LAST_ADDRESS) {
        w = r->work;
        w->status = TEX_ANIM_BAD_HEADER;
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
                    if (r->flags[anim] & TEX_ANIM_FLAG_OFF) {
                        continue;
                    }
                    if (r->flags[anim] & TEX_ANIM_FLAG_ON_TOP) {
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
                if (DISC_ADDR(w) > TEX_ANIM_LAST_ADDRESS) {
                    w->status = TEX_ANIM_BAD_WORK;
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

                            if (data_ofs > TEX_ANIM_LAST_ADDRESS) {
                                w->status = TEX_ANIM_BAD_OFFSET;
                                return;
                            }

                            dat_p = (u8 *)hdr + data_ofs;
                            if (DISC_ADDR(dat_p) > TEX_ANIM_LAST_ADDRESS) {
                                w->status = TEX_ANIM_BAD_DATA;
                                return;
                            }
                            dat_p += i * sizeof(TaNewData);
                            if (DISC_ADDR(dat_p) > TEX_ANIM_LAST_ADDRESS) {
                                w->status = TEX_ANIM_BAD_CHANNEL;
                                return;
                            }
                            dat = (TaNewData *)dat_p;
                        cnt = dat->anim[anim].count;
                        if (cnt != 0) {
                            switch (ent->mode) {
                            case TEX_ANIM_LOOP:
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
                            case TEX_ANIM_TOGGLE:
                            case TEX_ANIM_TOGGLE2:
                                {
                                    int closed = ent->keyIndex == 0;

                                    keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                                    key = &keys[closed];
                                }
                                break;
                            case TEX_ANIM_BLINK:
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
                            case TEX_ANIM_SCROLL:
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
                                ent->bufferWidth = tex->bufferWidth;
                                ent->h12 = tex->h02;
                                ent->image = img;
                                if (ent->mode == TEX_ANIM_SCROLL) {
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
            if (w->status == TEX_ANIM_OK) {
                for (i = 0; i < w->count; i++) {
                    if (w->map.b[i] != TEX_CHANNEL_NONE) {
                        TexAnimChannel *ent = &w->ent[i];

                        if (ent->hidden == 0 && ent->mode != TEX_ANIM_SCROLL && ent->image != 0) {
                            s32 base = Ch_TextureGetImageBase(w->owner, ent->textureIndex);

                            value = (sptr)setLoadImageTagsTexAnim(
                                (u32 *)value,
                                (u32 *)ent->image,
                                ent->x,
                                ent->y,
                                ent->width,
                                ent->height,
                                ent->bufferWidth,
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
