/* tu_149 0x193c80-0x1944c0: medium; rcbgLoad (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_fx_ext.h"

u8 *func_00193C80(W3Voice *v) {
    if (v->palette.img != 0) {
        return rcbgTrxGetEntryData(v->palette.img, 0);
    }
    return 0;
}

int func_00193CB0(int n) {
    int r = n % 16;

    if (r != 0) {
        return 16 - r;
    }
    return 0;
}

void rcbgPreLoad(W3Reader *r) {
    W3Core *core;
    int i;

    core = 0;
    if (g_pMainWork != 0) {
        core = g_pMainWork->core;
    }
    func_0019DE78(r, core, 4);
    core->pool = core->pools = _rcAlloc(core->npool * sizeof(W3Pool), D_0056D810, 0x29);
    for (i = 0; i < core->npool; i++) {
        rcbgSceneInit(&core->pools[i]);
    }
}

void rcbgSceneLoad(W3Pool *p, W3Reader *r) {
    int i;

    func_0019DE78(r, &p->count, 4);
    rcdtParseAdvance(r, 0xC);
    if (p->count > 0) {
        p->voices = _rcAlloc(p->count * sizeof(W3Voice), D_0056D810, 0x42);
        for (i = 0; i < p->count; i++) {
            rcbgLayerLoad(&p->voices[i], r);
        }
    }
    func_0019DE78(r, p->blk70, 0x10);
    func_0019DE78(r, p->blk80, 0x10);
    func_0019DE78(r, p->blk90, 0x10);
    func_0019DE78(r, &p->iB0, 4);
    func_0019DE78(r, &p->i64, 4);
    rcbgSceneChkLayer(p);
    rcbgSceneSetMatrix(p);
}

void rcbgSceneChkLayer(W3Pool *t) {
    int i;
    W3Voice *e = t->voices;

    for (i = 0; i < t->count; i++, e++) {
        if (e->i08 >= 0x1C0) {
            t->i100 = 1;
        }
        if (e->flags & 0x10) {
            t->i104 = 1;
        }
    }
    rcbgSceneChkSortLayer(t);
    if (t->i100) {
        func_0018F5E8(D_0056D820);
    }
}

void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);

void rcbgSceneChkSortLayer(W3Pool *t) {
    int overflow = 0;
    int addr = 0;
    W3Voice *e = t->voices;
    int n = t->count;
    W3Voice *e0 = e;
    int i;

    for (i = 0; i < n; i++, e++) {
        if (e->flags & 0x10) {
            register int w0 __asm__("$4") = e->i04; /* DEBT(REG): pin to match ee-gcc allocation */
            register int neg1 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
            int h;
            int tmp;
            int cond;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            neg1 = -1;
            h = e->i08;
            tmp = addr + 63;
            __asm__("" : "+r"(h), "+r"(tmp) : "r"(neg1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            cond = (addr > neg1);
            w0 += 0x7F;
            h += 0x3F;
            __asm__("" : : "r"(h)); /* DEBT(ORDER): keep h rounding before conditional move */
            if (cond) {
                tmp = addr;
            }
            w0 = (w0 & ~0x7F) * (h & ~0x3F);
            e->tbp0 = tmp >> 6;
            if (overflow != 0) {
                w0 >>= 2;
            }
            addr += w0;
            if (overflow == 0 && addr > 0x67FFF) {
                addr = 0xBC000;
                e->tbp0 = 0x2F00;
                overflow = 1;
            }
        }
    }
    if (overflow == 0) {
        addr = 0xBC000;
    }
    for (i = 0, e = e0; i < n; i++, e++) {
        if (e->flags & 0x10) {
            s32 prm;
            W3Img *pA0 = e->sub90.img;
            W3Img *pBC = e->palette.img;
            e->cbp = addr / 64;
            rcCalcTex0Prm(e->i04, e->i08, 0, 0, (u32 *)&prm);
            addr += 0x100;
            pA0->bitbltbuf = ((u64)e->tbp0 << 32) | ((u64)(s64)prm << 48) | 0x1B00000000000000ULL;
            pBC->bitbltbuf = ((u64)e->cbp << 32) | 0x0001000000000000ULL;
            rcbgTrxSetNo(pA0, 0);
            rcbgPalSetNo(&e->palette, 0);
            rcbgTrxDraw(&pA0->item);
            rcbgTrxDraw(&pBC->item);
        }
    }
}

void rcbgSceneModelLoad(W3Pool *owner, W3Reader *r) {
    void *o = rcbgModelNew();

    rcbgModelLoad(o, r);
    rcbgSceneAddObject(owner, o);
}

void func_001941A0(W3Pool *owner, W3Reader *r) {
    W3Img *o = rcbgTrxNew();

    rcbgTrxLoad(o, r);
    rcbgSceneAddObject(owner, &o->item);
}

void rcbgLayerLoad(W3Voice *v, W3Reader *r) {
    R2Anim *anim = &v->sub90;
    RcPaletteAnimation *tex = &v->palette;
    int n;

    rcbgLayerInit(v);
    func_0019DE78(r, v, 0x90);
    func_0019DE78(r, &n, 4);
    rcdtParseAdvance(r, 0xC);
    if (n > 0) {
        rcbgAnimeSetDataCnt(anim, n);
        func_0019DE78(r, anim->frames, anim->n * 4);
        if ((anim->n * 4) & 0xF) {
            rcdtParseAdvance(r, 0x10 - ((anim->n * 4) & 0xF));
        }
        anim->img = rcbgTrxNew();
        rcbgTrxLoad(anim->img, r);
    }
    func_0019DE78(r, &tex->mode, 1);
    func_0019DE78(r, &tex->delay, 1);
    rcdtParseAdvance(r, 0xE);
    tex->img = rcbgTrxNew();
    rcbgTrxLoad(tex->img, r);
    rcbgLayerLoadCalcCenter(v);
}

void rcbgLayerLoadCalcCenter(W3Voice *v) {
    float hw = v->i04 * 0.5f;
    float hh = v->i08 * 0.5f;

    v->f68 = hw;
    v->f64 = hw;
    v->f70 = hh;
    v->f6C = hh;
    v->f4C = hw;
    v->f50 = hh;
}

void rcbgModelLoad(S2Vt *o, W3Reader *r) {
    int n;

    func_0019DE78(r, &o->flags, 4);
    func_0019DE78(r, &n, 4);
    o->data = _rcAlloc(n, D_0056D810, 0x12B);
    func_0019DE78(r, o->data, n);
    func_0019DE78(r, o->drawState.bytes, 0x70);
    func_0019DE78(r, &o->v90, 0x20);
    func_0019DE78(r, &o->fB0, 0x10);
    func_0019DE78(r, o->matC0, 0x40);
    func_0019DE78(r, o->mat100, 0x40);
}

void rcbgTrxLoad(W3Img *o, W3Reader *r) {
    func_0019DE78(r, &o->bitbltbuf, 8);
    func_0019DE78(r, &o->trxpos, 8);
    func_0019DE78(r, &o->trxreg, 8);
    func_0019DE78(r, &o->frameCount, 4);
    func_0019DE78(r, &o->stride, 4);
    o->buf = r->cur;
    rcdtParseAdvance(r, o->frameCount * o->stride);
    func_0019A420(o);
}
