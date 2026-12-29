/* tu_149 0x193c80-0x1944c0: medium; rcbgLoad (config/tu_map.tsv) */
/* Reads the map background data, chunk by chunk, for rcbgLoadBin in rcbgMain.c: the list of scenes, a scene with its
 * layers, animations, palettes and camera, the models and the images. It also gives layers that stay in GS memory
 * their texture and palette addresses and uploads them; rcbgScene.c repeats this when another scene is chosen. */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/battle_fx_ext.h"
#include "ffx/gs_image.h"

u8 *rcbgLayerGetPalData(RcbgLayer *v) {
    if (v->palette.img != 0) {
        return rcbgTrxGetEntryData(v->palette.img, 0);
    }
    return 0;
}

int rcPad16(int n) {
    int r = n % 16;

    if (r != 0) {
        return 16 - r;
    }
    return 0;
}

void rcbgPreLoad(RcdtParse *r) {
    RcbgPre *core;
    int i;

    core = 0;
    if (g_pMainWork != 0) {
        core = g_pMainWork->core;
    }
    rcdtParseGetBin(r, core, 4);
    core->pool = core->pools = _rcAlloc(core->npool * sizeof(RcbgScene), g_RcbgLoadSrcFileName, 0x29);
    for (i = 0; i < core->npool; i++) {
        rcbgSceneInit(&core->pools[i]);
    }
}

void rcbgSceneLoad(RcbgScene *p, RcdtParse *r) {
    int i;

    rcdtParseGetBin(r, &p->count, 4);
    rcdtParseAdvance(r, 0xC);
    if (p->count > 0) {
        p->layers = _rcAlloc(p->count * sizeof(RcbgLayer), g_RcbgLoadSrcFileName, 0x42);
        for (i = 0; i < p->count; i++) {
            rcbgLayerLoad(&p->layers[i], r);
        }
    }
    rcdtParseGetBin(r, p->eye, 0x10);
    rcdtParseGetBin(r, p->target, 0x10);
    rcdtParseGetBin(r, p->up, 0x10);
    rcdtParseGetBin(r, &p->fov, 4);
    rcdtParseGetBin(r, &p->baseOffsetY, 4);
    rcbgSceneChkLayer(p);
    rcbgSceneSetMatrix(p);
}

void rcbgSceneChkLayer(RcbgScene *t) {
    int i;
    RcbgLayer *e = t->layers;

    for (i = 0; i < t->count; i++, e++) {
        if (e->height >= 0x1C0) {
            t->highRes = 1;
        }
        if (e->flags & 0x10) {
            t->hasDepthLayers = 1;
        }
    }
    rcbgSceneChkSortLayer(t);
    if (t->highRes) {
        rcPrint(g_RcbgPreBgHiResoMsg);
    }
}

void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);

void rcbgSceneChkSortLayer(RcbgScene *t) {
    RcbgLayer *e;
    RcbgTrx *img;
    RcbgTrx *pal;
    int n = t->count;
    int overflow = 0;
    int tbp = 0;
    int tbw;
    int i;

    e = t->layers;
    for (i = 0; i < n; i++, e++) {
        if (e->flags & 0x10) {
            int size = ((e->width + 0x7F) & ~0x7F) * ((e->height + 0x3F) & ~0x3F);
            e->tbp0 = tbp / 64;
            if (overflow) {
                size /= 4;
            }
            tbp += size;
            if (!overflow && tbp > 0x67FFF) {
                tbp = 0xBC000;
                e->tbp0 = tbp / 64;
                overflow = 1;
            }
        }
    }
    if (!overflow) {
        tbp = 0xBC000;
    }
    e = t->layers;
    for (i = 0; i < n; i++, e++) {
        if (e->flags & 0x10) {
            img = e->anim.img;
            pal = e->palette.img;
            e->cbp = tbp / 64;
            tbp += 256;
            rcCalcTex0Prm(e->width, e->height, 0, 0, &tbw);
            img->bitbltbuf = GS_SET_BITBLTBUF(0, 0, 0, e->tbp0, tbw, 0x1B);
            pal->bitbltbuf = GS_SET_BITBLTBUF(0, 0, 0, e->cbp, 1, 0);
            rcbgTrxSetNo(img, 0);
            rcbgPalSetNo(&e->palette, 0);
            rcbgTrxDraw(&img->item);
            rcbgTrxDraw(&pal->item);
        }
    }
}

void rcbgSceneModelLoad(RcbgScene *owner, RcdtParse *r) {
    void *o = rcbgModelNew();

    rcbgModelLoad(o, r);
    rcbgSceneAddObject(owner, o);
}

void rcbgSceneTrxLoad(RcbgScene *owner, RcdtParse *r) {
    RcbgTrx *o = rcbgTrxNew();

    rcbgTrxLoad(o, r);
    rcbgSceneAddObject(owner, &o->item);
}

void rcbgLayerLoad(RcbgLayer *v, RcdtParse *r) {
    R2Anim *anim = &v->anim;
    RcPaletteAnimation *tex = &v->palette;
    int n;

    rcbgLayerInit(v);
    rcdtParseGetBin(r, v, 0x90);
    rcdtParseGetBin(r, &n, 4);
    rcdtParseAdvance(r, 0xC);
    if (n > 0) {
        rcbgAnimeSetDataCnt(anim, n);
        rcdtParseGetBin(r, anim->frames, anim->n * 4);
        if ((anim->n * 4) & 0xF) {
            rcdtParseAdvance(r, 0x10 - ((anim->n * 4) & 0xF));
        }
        anim->img = rcbgTrxNew();
        rcbgTrxLoad(anim->img, r);
    }
    rcdtParseGetBin(r, &tex->mode, 1);
    rcdtParseGetBin(r, &tex->delay, 1);
    rcdtParseAdvance(r, 0xE);
    tex->img = rcbgTrxNew();
    rcbgTrxLoad(tex->img, r);
    rcbgLayerLoadCalcCenter(v);
}

void rcbgLayerLoadCalcCenter(RcbgLayer *v) {
    float hw = v->width * 0.5f;
    float hh = v->height * 0.5f;

    v->moveToX = hw;
    v->moveFromX = hw;
    v->moveToY = hh;
    v->moveFromY = hh;
    v->centerX = hw;
    v->centerY = hh;
}

void rcbgModelLoad(S2Vt *o, RcdtParse *r) {
    int n;

    rcdtParseGetBin(r, &o->flags, 4);
    rcdtParseGetBin(r, &n, 4);
    o->data = _rcAlloc(n, g_RcbgLoadSrcFileName, 0x12B);
    rcdtParseGetBin(r, o->data, n);
    rcdtParseGetBin(r, o->drawState.bytes, 0x70);
    rcdtParseGetBin(r, &o->bounds, 0x20);
    rcdtParseGetBin(r, &o->fB0, 0x10);
    rcdtParseGetBin(r, o->localMatrix, 0x40);
    rcdtParseGetBin(r, o->worldMatrix, 0x40);
}

void rcbgTrxLoad(RcbgTrx *o, RcdtParse *r) {
    rcdtParseGetBin(r, &o->bitbltbuf, 8);
    rcdtParseGetBin(r, &o->trxpos, 8);
    rcdtParseGetBin(r, &o->trxreg, 8);
    rcdtParseGetBin(r, &o->frameCount, 4);
    rcdtParseGetBin(r, &o->stride, 4);
    o->buf = r->cur;
    rcdtParseAdvance(r, o->frameCount * o->stride);
    rcbgTrxInitImageTags(o);
}
