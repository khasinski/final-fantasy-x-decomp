/* tu_159 0x19a1a0-0x19a708: medium; rcbgTrxTex (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void func_0019A1A0(W3Img *img, int v)
{
    img->pendingFrame = v;
}

int func_0019A1A8(W3Img *img)
{
    return img->frameCount;
}

void rcbgTrxDraw(W3Item *item)
{
    W3Img *img = (W3Img *)item;

    if (img->pendingFrame != -1) {
        func_0019A2E0(img);
        img->pendingFrame = -1;
    }
}

R2Qw *func_0019A1F8(W3Img *img, R2Qw *p)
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
    p->tag.addr = (u32)func_0019A3F0(img, img->pendingFrame);
    p->tag.pad = 0;
    return p + 1;
}

void func_0019A2E0(W3Img *img)
{
    R2Qw *p = D_00303550;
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
    p->tag.addr = (u32)func_0019A3F0(img, img->pendingFrame);
    p->tag.pad = 0;
    ch = func_002DB6D8(2);
    FlushCache(0);
    sceDmaSend(ch, D_00303550);
    sceDmaSync(ch, 0, 0);
}

void *func_0019A3F0(W3Img *img, int n)
{
    return img->buf + img->stride * n;
}

u8 *func_0019A408(W3Img *o, int n) {
    return o->buf + o->stride * n + 0x10;
}

void func_0019A420(W3Img *o) {
    int i;
    R2Qw *q;
    u32 w;
    for (i = 0; i < o->frameCount; i++) {
        q = func_0019A3F0(o, i);
        w = ((u32)(o->stride - 0x10) >> 4) | 0x8000;
        q->d.hi = 0;
        q->d.lo = w | ((u64)0x8000 << 44);
    }
}

W3ImgPair *func_0019A4A8(void) {
    W3ImgPair *p = _rcAlloc(0xA0, D_0056DB70, 0x18);

    func_0019A510(p);
    return p;
}

void func_0019A4E8(W3ImgPair *p) {
    func_0019A578(p);
    func_0018FC10(p);
}

void func_0019A510(W3ImgPair *o) {
    o->id = 0x20003;
    o->dtor = func_0019A4E8;
    o->update = 0;
    o->draw = func_0019A6A8;
    o->height = 0;
    o->width = 0;
    o->w14 = -1;
    o->tex0.raw = 0;
    func_00199F40(&o->image);
    func_00199F40(&o->palette);
}

void func_0019A578(W3ImgPair *o) {
    func_00199F90(&o->image);
    func_00199F90(&o->palette);
}

void func_0019A5A8(void) {
}

void func_0019A5B0(W3ImgPair *o, int v) {
    func_0019A1A0(&o->image, v);
    func_0019A1A0(&o->palette, v);
}

int func_0019A5F0(W3ImgPair *o)
{
    return func_0019A1A8(&o->image);
}

void func_0019A610(W3ImgPair *o, V2Tex0 tex)
{
    int tbp = tex.tbp0;
    int tbw = tex.tbw;
    int cbp = tex.cbp;

    o->tex0.fields = tex;
    func_0019A078(&o->image, tbp, tbw, 0x13, 0, 0, o->width, o->height);
    func_0019A078(&o->palette, cbp, 1, 0, 0, 0, 0x10, 0x10);
}

void func_0019A6A8(W3ImgPair *o)
{
    rcbgTrxDraw(&o->palette.item);
    rcbgTrxDraw(&o->image.item);
}

W3ImgPair *func_0019A6D8(void) {
    W3ImgPair *o = func_0019A4A8();

    o->id = 0x20006;
    return o;
}
