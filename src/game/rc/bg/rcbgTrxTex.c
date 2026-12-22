/* tu_159 0x19a1a0-0x19a708: medium; rcbgTrxTex (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void rcbgTrxSetNo(W3Img *img, int v)
{
    img->pendingFrame = v;
}

int rcbgTrxGetCnt(W3Img *img)
{
    return img->frameCount;
}

void rcbgTrxDraw(W3Item *item)
{
    W3Img *img = (W3Img *)item;

    if (img->pendingFrame != -1) {
        rcbgTrxSendFrame(img);
        img->pendingFrame = -1;
    }
}

R2Qw *rcbgTrxPacketMake(W3Img *img, R2Qw *p)
{
    p->tag.qwc = 5;
    p->tag.id = 0x1000;
    p->tag.addr = 0;
    p->tag.pad = 0;
    p++;
    p->d.lo = 0x1000000000008004;
    p->d.hi = 0xE;
    p++;
    p->d.lo = img->bitbltbuf;
    p->d.hi = 0x50;
    p++;
    p->d.lo = img->trxpos;
    p->d.hi = 0x51;
    p++;
    p->d.lo = img->trxreg;
    p->d.hi = 0x52;
    p++;
    p->d.lo = 0;
    p->d.hi = 0x53;
    p++;
    p->tag.qwc = img->stride / 16;
    p->tag.id = 0x3000;
    p->tag.addr = (u32)(uptr)rcbgTrxGetEntry(img, img->pendingFrame);
    p->tag.pad = 0;
    return p + 1;
}

void rcbgTrxSendFrame(W3Img *img)
{
    R2Qw *p = g_SgPacketPtr;
    DmaChannel *ch;

    p->tag.qwc = 5;
    p->tag.id = 0x1000;
    p->tag.addr = 0;
    p->tag.pad = 0;
    p++;
    p->d.lo = 0x1000000000008004;
    p->d.hi = 0xE;
    p++;
    p->d.lo = img->bitbltbuf;
    p->d.hi = 0x50;
    p++;
    p->d.lo = img->trxpos;
    p->d.hi = 0x51;
    p++;
    p->d.lo = img->trxreg;
    p->d.hi = 0x52;
    p++;
    p->d.lo = 0;
    p->d.hi = 0x53;
    p++;
    p->tag.qwc = img->stride / 16;
    p->tag.id = 0;
    p->tag.addr = (u32)(uptr)rcbgTrxGetEntry(img, img->pendingFrame);
    p->tag.pad = 0;
    ch = sceDmaGetChan(2);
    FlushCache(0);
    sceDmaSend(ch, g_SgPacketPtr);
    sceDmaSync(ch, 0, 0);
}

void *rcbgTrxGetEntry(W3Img *img, int n)
{
    return img->buf + img->stride * n;
}

u8 *rcbgTrxGetEntryData(W3Img *o, int n) {
    return o->buf + o->stride * n + 0x10;
}

void rcbgTrxInitImageTags(W3Img *o) {
    int i;
    R2Qw *q;
    u32 w;
    for (i = 0; i < o->frameCount; i++) {
        q = rcbgTrxGetEntry(o, i);
        w = ((u32)(o->stride - 0x10) >> 4) | 0x8000;
        q->d.hi = 0;
        q->d.lo = w | ((u64)0x8000 << 44);
    }
}

W3ImgPair *rcbgTrxTexNew(void) {
    W3ImgPair *p = _rcAlloc(0xA0, g_RcbgTrxTexSrcFileName, 0x18);

    rcbgTrxTexInit(p);
    return p;
}

void rcbgTrxTexDelete(W3ImgPair *p) {
    rcbgTrxTexFini(p);
    _rcFree(p);
}

void rcbgTrxTexInit(W3ImgPair *o) {
    o->id = 0x20003;
    o->dtor = rcbgTrxTexDelete;
    o->update = 0;
    o->draw = rcbgTrxTexDraw;
    o->height = 0;
    o->width = 0;
    o->w14 = -1;
    o->tex0.raw = 0;
    rcbgTrxInit(&o->image);
    rcbgTrxInit(&o->palette);
}

void rcbgTrxTexFini(W3ImgPair *o) {
    rcbgTrxFini(&o->image);
    rcbgTrxFini(&o->palette);
}

void func_0019A5A8(void) {
}

void rcbgTrxPairSetNo(W3ImgPair *o, int v) {
    rcbgTrxSetNo(&o->image, v);
    rcbgTrxSetNo(&o->palette, v);
}

int rcbgTrxPairGetCnt(W3ImgPair *o)
{
    return rcbgTrxGetCnt(&o->image);
}

void rcbgTrxTexSetAddr(W3ImgPair *o, V2Tex0 tex)
{
    int tbp = tex.tbp0;
    int tbw = tex.tbw;
    int cbp = tex.cbp;

    o->tex0.fields = tex;
    rcbgTrxSetRegs(&o->image, tbp, tbw, 0x13, 0, 0, o->width, o->height);
    rcbgTrxSetRegs(&o->palette, cbp, 1, 0, 0, 0, 0x10, 0x10);
}

void rcbgTrxTexDraw(W3ImgPair *o)
{
    rcbgTrxDraw(&o->palette.item);
    rcbgTrxDraw(&o->image.item);
}

W3ImgPair *rcbgFpTrxTexNew(void) {
    W3ImgPair *o = rcbgTrxTexNew();

    o->id = 0x20006;
    return o;
}
