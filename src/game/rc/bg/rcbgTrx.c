/* tu_158 0x199e00-0x19a1a0: medium; rcbgTrx (config/tu_map.tsv) */
/* Pictures of the pre-rendered background that have several frames in main memory (RcbgTrx): create, free, set the GS
 * transfer registers and allocate the frames, in 8-bit or 32-bit pixels. The background layers use them for their
 * picture cells and palettes; the sending is in rcbgTrxTex.c. In front stands a query for the alpha of one pixel of a
 * layer, which nothing calls. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

u8 *rcbgSceneGetLayerPixelsStub(RcbgScene *p, int idx, int *w, int *h)
{
    return 0;
}

int rcbgSceneGetLayerAlpha(RcbgScene *p, int idx, int x, int y)
{
    RcbgLayer *v = &p->layers[idx];
    int dx;
    int dy;
    int size[2];
    int w;
    int h;
    u8 *pix;
    u8 *pal;

    dx = x - v->i0C;
    dy = y - v->i10;
    w = v->i04;
    h = v->i08;
    size[0] = w;
    size[1] = h;
    if (dx < 0 || dy < 0 || dx >= w || dy >= h) {
        return 0;
    }
    pix = rcbgSceneGetLayerPixelsStub(p, idx, &size[0], &size[1]);
    pal = rcbgLayerGetPalData(v);
    return pal[pix[dx + v->i24 + (dy + v->i28) * size[0]] * 4 + 3];
}

RcbgTrx *rcbgTrxNew(void) {
    RcbgTrx *p = _rcAlloc(sizeof(RcbgTrx), g_RcbgTrxSrcFileName, 0x1C);

    rcbgTrxInit(p);
    return p;
}

void rcbgTrxDelete(RcbgObject *item)
{
    RcbgTrx *img = (RcbgTrx *)item;

    rcbgTrxFini(img);
    _rcFree(img);
}

void rcbgTrxInit(RcbgTrx *o) {
    o->item.id = 0x20002;
    o->item.dtor = rcbgTrxDelete;
    o->item.update = 0;
    o->item.draw = rcbgTrxDraw;
    o->flags = 0;
    o->trxreg = 0;
    o->trxpos = 0;
    o->bitbltbuf = 0;
    o->frameCount = 0;
    o->stride = 0;
    o->buf = 0;
    o->pendingFrame = -1;
}

void rcbgTrxFini(RcbgTrx *img)
{
    if (img->flags & 1) {
        if (img->buf != 0) {
            _rcFree(img->buf);
            img->buf = 0;
        }
    }
}

void rcbgTrxSetRegsAlloc(void *o, short a, short b, short c, short d, short e, short f, short g, int x) {
    rcbgTrxSetRegs(o, a, b, c, d, e, f, g);
    rcbgTrxAllocEntries(o, c, f, g, x);
}

/* old-style definition: the shorts arrive promoted to int (callers use the int prototype) */
void rcbgTrxSetRegs(p, a, b, c, d, e, f, g)
    void *p;
    short a, b, c, d, e, f, g;
{
    RcbgTrx *img = p;

    img->bitbltbuf = (s64)a << 32 | (s64)b << 48 | (s64)c << 56;
    img->trxpos = (s64)d << 32 | (s64)e << 48;
    img->trxreg = (s64)f | (s64)g << 32;
}

void rcbgTrxAllocEntries(void *p, short kind, short w, short h, int n)
{
    RcbgTrx *img = p;

    img->frameCount = n;
    switch (kind) {
    case SCE_GS_PSMT8:
        img->stride = w * h + 0x10;
        break;
    case SCE_GS_PSMCT32:
        img->stride = w * h * 4 + 0x10;
        break;
    }
    img->buf = _rcAlloc(img->stride * img->frameCount, g_RcbgTrxSrcFileName, 0x6B);
    img->flags |= 1;
    rcbgTrxInitImageTags(img);
}
