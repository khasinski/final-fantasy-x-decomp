/* tu_159 0x19a1a0-0x19a708: medium; rcbgTrxTex (config/tu_map.tsv) */
/* Sends a selected frame of a background picture (RcbgTrx) to GS memory, once after each selection or as part of a
 * layer's packet. Also holds the animated texture RcbgTrxTex: an 8-bit picture and its palette whose frames change
 * together. rcbgLoadBin in rcbgMain.c loads these from the map data, and the field particles choose their frame and
 * GS address through rc_19CFE0.c. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void rcbgTrxSetNo(RcbgTrx *img, int v)
{
    img->pendingFrame = v;
}

int rcbgTrxGetCnt(RcbgTrx *img)
{
    return img->frameCount;
}

void rcbgTrxDraw(RcbgObject *item)
{
    RcbgTrx *img = (RcbgTrx *)item;

    if (img->pendingFrame != -1) {
        rcbgTrxSendFrame(img);
        img->pendingFrame = -1;
    }
}

R2Qw *rcbgTrxPacketMake(RcbgTrx *img, R2Qw *p)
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

void rcbgTrxSendFrame(RcbgTrx *img)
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

void *rcbgTrxGetEntry(RcbgTrx *img, int n)
{
    return img->buf + img->stride * n;
}

u8 *rcbgTrxGetEntryData(RcbgTrx *o, int n) {
    return o->buf + o->stride * n + 0x10;
}

void rcbgTrxInitImageTags(RcbgTrx *o) {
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

RcbgTrxTex *rcbgTrxTexNew(void) {
    RcbgTrxTex *p = _rcAlloc(0xA0, g_RcbgTrxTexSrcFileName, 0x18);

    rcbgTrxTexInit(p);
    return p;
}

void rcbgTrxTexDelete(RcbgTrxTex *p) {
    rcbgTrxTexFini(p);
    _rcFree(p);
}

void rcbgTrxTexInit(RcbgTrxTex *o) {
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

void rcbgTrxTexFini(RcbgTrxTex *o) {
    rcbgTrxFini(&o->image);
    rcbgTrxFini(&o->palette);
}

void func_0019A5A8(void) {
}

void rcbgTrxPairSetNo(RcbgTrxTex *o, int v) {
    rcbgTrxSetNo(&o->image, v);
    rcbgTrxSetNo(&o->palette, v);
}

int rcbgTrxPairGetCnt(RcbgTrxTex *o)
{
    return rcbgTrxGetCnt(&o->image);
}

void rcbgTrxTexSetAddr(RcbgTrxTex *o, V2Tex0 tex)
{
    int tbp = tex.tbp0;
    int tbw = tex.tbw;
    int cbp = tex.cbp;

    o->tex0.fields = tex;
    rcbgTrxSetRegs(&o->image, tbp, tbw, SCE_GS_PSMT8, 0, 0, o->width, o->height);
    rcbgTrxSetRegs(&o->palette, cbp, 1, SCE_GS_PSMCT32, 0, 0, 0x10, 0x10);
}

void rcbgTrxTexDraw(RcbgTrxTex *o)
{
    rcbgTrxDraw(&o->palette.item);
    rcbgTrxDraw(&o->image.item);
}

RcbgTrxTex *rcbgFpTrxTexNew(void) {
    RcbgTrxTex *o = rcbgTrxTexNew();

    o->id = 0x20006;
    return o;
}
