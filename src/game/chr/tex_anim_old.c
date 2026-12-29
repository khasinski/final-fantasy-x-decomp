/* tu_107 0x161aa0-0x162618: high; tex_anim_old (config/tu_map.tsv) */
/* Texture animation of characters for files of version 0; tex_anim.c calls these functions and has the newer variant.
 * Each channel shows one image on a part of the character's texture: keys with a duration, a fixed key, keys played
 * after a random pause, or a scrolling image. Scrolled images are copied into the texture in memory, all others are
 * added to the upload packet. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/movie_work.h"
#include "ffx/tex_anim.h"

void TexAnim_StartOld(int index, int channel, int mode)
{
    TexAnimSlot *slot = &g_TexAnimSlots[index];

    if (slot->header != 0) {
        TexAnimChannel *ent = &((TexAnimWorkOld *)slot->work)->ent[channel];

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

extern char g_TexAnimOldSrcFileName[];
void tex_anim_pos_set_old(int index, int channel, int key);

typedef struct {
    u8 pad00;
    s8 channelCount;
    u8 pad02[6];
    TaWord0 dataOffset;
    TaBytes16 map;
} TaFileHdrOld;

typedef struct {
    float stepX;
    float stepY;
    u8 pad08[0x90 - 8];
} TaDataEntOld;

void chr_texanim_set_old(int idx, Chr *owner, ChrParamSub *sub)
{
    TaFileHdrOld *hdr = (TaFileHdrOld *)g_TexAnimSlots[idx].header;
    TexAnimWorkOld *w;
    TexAnimChannel *ent;
    int i;
    int j;
    int cnt;

    w = (TexAnimWorkOld *)user_malloc(sizeof(TexAnimWorkOld), MEM_OWNER_SASA, g_TexAnimOldSrcFileName, 0x69 + TEX_ANIM_LINE);
    g_TexAnimSlots[idx].work = w;
    g_TexAnimSlots[idx].animation = 0;
    ent = w->ent;
    for (i = 7; i >= 0; i--, ent++) {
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
    }
    w->map = hdr->map;
    w->owner = owner;
    cnt = hdr->channelCount;
    for (i = 0; i < 16; i++) {
        if (w->map.b[i] != -1) {
            switch (w->map.b[i]) {
            case 0:
                TexAnim_StartOld(idx, i, TEX_ANIM_BLINK);
                tex_anim_pos_set_old(idx, i, 0);
                break;
            case 4:
                TexAnim_StartOld(idx, i, TEX_ANIM_LOOP);
                tex_anim_pos_set_old(idx, i, 0);
                break;
            case 1:
            case 3:
                TexAnim_StartOld(idx, i, TEX_ANIM_TOGGLE);
                tex_anim_pos_set_old(idx, i, 0);
                break;
            case 2:
                TexAnim_StartOld(idx, i, TEX_ANIM_SCROLL);
                tex_anim_pos_set_old(idx, i, 0);
                j = w->map.b[i];
                if (j != -1) {
                    TaDataEntOld *d = &((TaDataEntOld *)((u8 *)hdr + hdr->dataOffset.w))[i];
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
    w->count.w = cnt;
    for (j = 0; j < sub->imageCount; j++) {
        w->images[j].w = CHR_TEX_IMAGES(sub)[j].data;
        w->widths[j].h = CHR_TEX_IMAGES(sub)[j].w;
        w->heights[j].h = CHR_TEX_IMAGES(sub)[j].h;
    }
}

typedef struct {
    float stepX;
    float stepY;
    s16 x, y, textureIndex, h0E;
    TexAnimSequence anim[16];
} TaOldData;

void chr_texanim_main_sub_old(int idx)
{
    TexAnimSlot *r;
    TexAnimHeader *hdr;
    TexAnimWorkOld *w;
    TexAnimTexture *tex_tbl;
    int anim;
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
    switch (hdr->kind) {
    case 1:
        break;
    case 2:
        w = r->work;
        tex_tbl = (TexAnimTexture *)((u8 *)hdr + hdr->texturesOffset);
        anim = r->animation;
        for (i = 0; i < w->count.w; i++) {
            y = w->map.b[i];
            if (y != -1) {
                TaOldData *dat = (TaOldData *)((u8 *)hdr + hdr->dataOffset);
                TexAnimChannel *ent = &w->ent[i];
                dat += i;

                switch (ent->mode) {
                case 0:
                case 5:
                default:
                    cnt = dat->anim[anim].count;
                    if (cnt != 0) {
                        keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                        key = &keys[ent->keyIndex];
                        if (key->duration >= 0) {
                            ent->elapsed++;
                            if (ent->elapsed > key->duration + ent->extraDuration) {
                                ent->elapsed = 0;
                                ent->keyIndex++;
                                if (ent->keyIndex >= cnt) {
                                    ent->keyIndex = 0;
                                    key = keys;
                                }
                                ent->extraDuration = ((rand() & 0xFF) * key->randomDuration) / 256;
                            }
                        }
                    }
                    break;
                case 1:
                case 4:
                    cnt = dat->anim[anim].count;
                    if (cnt != 0) {
                        keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                        key = &keys[ent->keyIndex];
                    }
                    break;
                case 2:
                    cnt = dat->anim[anim].count;
                    if (cnt != 0) {
                        keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                        switch (ent->phase) {
                        case 0:
                            ent->timer = rand() % 90 + 60;
                            ent->phase = 1;
                            ent->keyIndex = 0;
                            break;
                        case 1:
                            ent->timer--;
                            if (ent->timer < 0) {
                                ent->phase = 2;
                                ent->timer = 4;
                            }
                            break;
                        case 2:
                            ent->timer--;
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
                    }
                    break;
                case 3:
                    cnt = dat->anim[anim].count;
                    if (cnt != 0) {
                        keys = (TexAnimKey *)((u8 *)hdr + dat->anim[anim].offset);
                        key = &keys[ent->keyIndex];
                        if (key->duration >= 0) {
                            ent->elapsed++;
                            if (ent->elapsed > key->duration + ent->extraDuration) {
                                ent->elapsed = 0;
                                ent->keyIndex++;
                                if (ent->keyIndex >= cnt) {
                                    ent->keyIndex = 0;
                                    key = keys;
                                }
                                ent->extraDuration = ((rand() & 0xFF) * key->randomDuration) / 256;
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
                    }
                    break;
                }
                if (cnt != 0) {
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
                        u8 *dst = DISC_PTR(u8, w->images[dat->textureIndex].w);
                        int pitch = (s16)w->widths[dat->textureIndex].h;
                        int y0 = (int)ent->offsetY;

                        dst += (s16)x;
                        for (y = 0; y < tex->h; y++) {
                            int sy = (y + y0) % ent->height;
                            memcpy(dst + pitch * (y + ent->y), src + ent->width * sy, ent->width);
                        }
                    }
                } else {
                    ent->hidden = 1;
                }
            }
        }
        break;
    }
}

u16 Ch_TextureGetImageBase(Chr *o, s32 i);
u32 *setLoadImageTagsTexAnim(u32 *tag, u32 *data, u32 x, u32 y, int w, int h, int tbw, u32 tbp);

sptr chr_texanim_draw_sub_old(int index, sptr value)
{
    TexAnimSlot *r = &g_TexAnimSlots[index];
    TexAnimWorkOld *w;
    int i;

    if (r->header != 0) {
        switch (r->header->kind) {
        case 1:
            break;
        case 2:
            w = r->work;
            for (i = 0; i < w->count.w; i++) {
                if (w->map.b[i] != -1) {
                    TexAnimChannel *ent = &w->ent[i];

                    if (ent->hidden == 0 && ent->mode != TEX_ANIM_SCROLL) {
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
            break;
        }
    }
    return value;
}

void chr_texanim_memory_move_old(ChrParamSub *sub, int idx)
{
    TexAnimWorkOld *w;
    int i = 0;

    g_TexAnimSlots[idx].header = DISC_PTR(TexAnimHeader, sub->animation);
    w = g_TexAnimSlots[idx].work;
    if (sub->imageCount != 0) {
        do {
            w->images[i].w = CHR_TEX_IMAGES(sub)[i].data;
            i++;
        } while (i < sub->imageCount);
    }
}

void tex_anim_pos_set_old(int index, int channel, int key)
{
    TexAnimSlot *slot = &g_TexAnimSlots[index];

    if (slot->header != 0) {
        TexAnimWorkOld *w = slot->work;
        TexAnimChannel *ent;

        if (channel == 1) {
            s8 *p = &w->map.b[1];
            int n;

            for (n = 0; n < 8; n++) {
                if (*p == 1) {
                    ent = &w->ent[1];
                    ent->keyIndex = key;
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
        } else {
            ent = &w->ent[channel];
            ent->keyIndex = key;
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
}

void tex_anim_no_set_old(int i, int mode, int v)
{
    TexAnimSlot *r;
    TexAnimChannel *s;
    int n;

    if (mode == 4) {
        r = &g_TexAnimSlots[i];
        if (r->header != 0) {
            r->animation = v;
            s = ((TexAnimWorkOld *)r->work)->ent;
            for (n = 7; n >= 0; n--) {
                s->keyIndex = 0;
                s->elapsed = 0;
                s->extraDuration = 0;
                s->timer = 0;
                s->offsetX = 0.0f;
                s->offsetY = 0.0f;
                s->phase = 0;
                s++;
            }
        }
    }
}
