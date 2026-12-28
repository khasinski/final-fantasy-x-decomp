/* tu_150 0x1944c0-0x194f80: medium; rcbgMain (config/tu_map.tsv) */
/* Main file of the map background module (rcbg). It creates and frees the main work with the guide map, runs and
 * draws the current scene each frame, and reads the chunks of the background data into scenes, layers, models and
 * textures. It also adds the field particle object of the current map and lets other code add, find and delete scene
 * objects. The Yn_ functions in yn_19BAD8.c start it, load the data and run it each frame. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_fx_ext.h"

void rcbgTrxTexLoad(RcbgTrxTex *o, RcdtParse *r) {
    rcdtParseGetBin(r, &o->width, 2);
    rcdtParseGetBin(r, &o->height, 2);
    rcdtParseAdvance(r, 12);
    rcbgTrxLoad(&o->image, r);
    rcbgTrxLoad(&o->palette, r);
}

void rcbgInit(void) {
    if (g_pMainWork != 0) {
        rcbgFini();
    }
    g_pMainWork = _rcCalloc(1, 0x1C, g_RcbgMainSrcFileName, 46);
    g_pMainWork->guide = rcbgGuideNew();
    sceVu0UnitMatrix(g_RcbgWorldMatrix);
    sceVu0UnitMatrix(g_RcbgScreenWorldMatrix);
    sceVu0UnitMatrix(g_RcbgClipMatrix);
    sceVu0UnitMatrix(g_RcbgClipWorldMatrix);
    if (FFXIsDebug() && FFXIsPC()) {
        rcbgDebugInitStub();
    }
}

void rcbgFini(void) {
    if (g_pMainWork != 0) {
        if (g_pMainWork->core != 0) {
            rcbgPreFini();
        }
        if (FFXIsDebug() && FFXIsPC()) {
            rcbgDebugFiniStub();
        }
        if (g_pMainWork->guide != 0) {
            rcbgGuideDelete(g_pMainWork->guide);
            g_pMainWork->guide = 0;
        }
        if (g_pMainWork->chunkFp != 0) {
            rcdtChunkDelete(g_pMainWork->chunkFp);
            g_pMainWork->chunkFp = 0;
        }
        if (g_pMainWork->chunkGuide != 0) {
            rcdtChunkDelete(g_pMainWork->chunkGuide);
            g_pMainWork->chunkGuide = 0;
        }
        if (g_pMainWork->extraChunk != 0) {
            rcdtChunkDelete(g_pMainWork->extraChunk);
            g_pMainWork->extraChunk = 0;
        }
        if (g_pMainWork != 0) {
            _rcFree(g_pMainWork);
            g_pMainWork = 0;
        }
    }
}

void rcbgProc(void) {
    if (FFXIsDebug() && FFXIsPC()) {
        Yn_BattleCaptureNum();
    }
    if (g_pMainWork->fpAdded == 0) {
        rcbgPreAddFpObjects();
    }
    if (g_pMainWork != 0 && g_pMainWork->core != 0) {
        rcbgPreProc();
    }
    if (FFXIsDebug() && FFXIsPC()) {
        rcbgDebugDraw();
    }
}

void rcbgDraw(void) {
    if (g_pMainWork != 0 && g_pMainWork->core != 0) {
        rcbgPreDraw();
    }
}

void rcbgDrawLayerChadist(void) {
    if (g_pMainWork != 0 && g_pMainWork->core != 0) {
        rcbgPreDrawLayerChadist();
    }
}

void Yn_BattleCaptureNum(void) {
    int v;

    if (g_pMainWork->battleNum == 0) {
        v = MsBattleGetNum();
        if (v != 0) {
            g_pMainWork->battleNum = v;
            g_pMainWork->fpAdded = 0;
        }
    }
}

void rcbgPreAddFpObjects(void) {
    if (g_pMainWork == 0 || g_pMainWork->core == 0) {
        rcbgPreDummyInit();
    }
    if (FFXIsDebug() && FFXIsPC() && g_pMainWork->fpAdded == 0) {
        rcbgFpSaveSub();
    }
    rcbgPreAddFp(rcbgPreGetMapNo());
    g_pMainWork->fpAdded = 1;
}

int rcbgPreGetMapNo(void) {
    int v = MsBattleGetNum();

    if (v != 0) {
        switch (v) {
        case 0x610000:
            v = 0x61;
            break;
        case 0x2350000:
            v = 0x235;
            break;
        case 0x2360000:
            v = 0x236;
            break;
        default:
            v = 0;
            break;
        }
    } else {
        v = AtelGetNowEventJumpMapNo();
    }
    return v;
}

void rcbgPreAddFp(int id) {
    switch (id) {
    case 0x235:
    case 0x236:
        rcbgPreAddObject(rcbgFPm565New());
        break;
    case 0x61:
        rcbgPreAddObject(rcbgFPm097New());
        break;
    case 0xAD:
        rcbgPreAddObject(rcbgFPm173New());
        break;
    }
}

void rcbgPreAddObject(void *a) {
    RcbgPre *core = RCBG_PRE();

    if (core == 0) {
        rcbgPreDummyInit();
    }
    rcbgSceneAddObject(RCBG_SCENE(), a);
}

extern int rcbgSceneCountObjects(RcbgScene *p, int a);

int Yn_SceneCountObjects(int a) {
    RcbgPre *c;
    int ret;
    RcbgScene *p;

    c = RCBG_PRE();
    ret = 0;
    if (c != 0) {
        p = RCBG_SCENE();
        if (p != 0) {
            ret = rcbgSceneCountObjects(p, a);
        }
    }
    return ret;
}

void *Yn_SceneGetObject(int a, int b) {
    RcbgPre *c;
    void *ret;
    RcbgScene *p;

    c = RCBG_PRE();
    ret = 0;
    if (c != 0) {
        p = RCBG_SCENE();
        if (p != 0) {
            ret = rcbgSceneGetObject(p, a, b);
        }
    }
    return ret;
}

RcbgObject *Yn_SceneFindObject(int a, int b) {
    RcbgPre *c;
    RcbgObject *ret;
    RcbgScene *p;
    int i;

    c = RCBG_PRE();
    ret = 0;
    if (c != 0) {
        p = RCBG_SCENE();
        if (p != 0) {
            ret = rcbgSceneGetObject(p, a, b);
            if (ret == 0) {
                for (i = 0; i < c->npool; i++) {
                    ret = rcbgSceneGetObject(&c->pools[i], a, b);
                    if (ret != 0) {
                        break;
                    }
                }
            }
        }
    }
    return ret;
}

void rcbgDelObject(void *a) {
    rcbgSceneDelObject(RCBG_SCENE(), a);
}

void rcbgDelObjects(int id) {
    RcbgPre *core;
    RcbgScene *scene;

    core = RCBG_PRE();
    if (core != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            rcbgSceneDelObjects(RCBG_SCENE(), id);
        }
    }
}

void rcbgLoadBin(YnChunk *c) {
    RcdtChunk blk;
    RcdtParse rd;
    RcbgScene *pool;
    RcbgScene *p;
    RcbgPre *core;
    YnChunk *h;
    void *o;
    int npool;
    int id;
    int size;

    pool = 0;
    if (rcbgChkId(c->tag) != 0) {
        return;
    }
    c++;
    npool = 0;
    for (;;) {
        h = c;
        id = rcbgChkId(c->tag);
        size = c->size * 16;
        c++;
        rcdtChunkSetBin(&blk, c);
        rcdtParseInit(&rd);
        rcdtParseSet(&rd, &blk);
        switch (id) {
        case 1:
            rcbgPreInit();
            rcbgPreLoad(&rd);
            break;
        case 2:
            pool = &RCBG_PRE()->pools[npool++];
            rcbgSceneLoad(pool, &rd);
            break;
        case 5:
            rcbgSceneModelLoad(pool, &rd);
            break;
        case 6:
            rcbgSceneTrxLoad(pool, &rd);
            break;
        case 8:
            o = rcbgTrxTexNew();
            rcbgTrxTexLoad(o, &rd);
            rcbgPreAddObject(o);
            break;
        case 10:
            o = rcbgFpTrxTexNew();
            rcbgTrxTexLoad(o, &rd);
            rcbgPreAddObject(o);
            break;
        case 11:
            core = RCBG_PRE();
            if (core == 0) {
                rcbgPreDummyInit();
                core = RCBG_PRE();
            }
            p = &core->pools[h->index];
            if (p->items[p->numItems] != 0) {
                rcbgModelDelete(p->items[p->numItems]);
            }
            o = rcbgModelNew();
            rcbgModelLoad(o, &rd);
            p->items[p->numItems] = o;
            p->numItems++;
            break;
        case 7:
            break;
        case 12:
            return;
        default:
            rcPrint(g_RcbgMainErrorFmt, g_RcbgMainSrcFileName, 0x1F1);
            rcPrint(g_RcbgBinHeaderErrorMsg);
            break;
        }
        rcdtParseFini(&rd);
        c = (YnChunk *)((u8 *)c + size);
    }
}

char *rcbgChunkTag(int id) {
    return g_rcbgChunkTags[id];
}

int rcbgChkId(char *tag) {
    int i;
    int r = -1;

    for (i = 0; g_rcbgChunkTags[i] != 0; i++) {
        if (strncmp(tag, g_rcbgChunkTags[i], 4) == 0) {
            r = i;
            break;
        }
    }
    return r;
}

#ifndef FFX_PARTIAL_EE
/* rcbgChkId returns the index of the first matching four-character tag.
 * The strings themselves belong to the background loader's .rodata. */
extern char D_0056D930[], D_0056D928[], D_0056D920[], D_0056D918[];
extern char D_0056D910[], D_0056D908[], D_0056D900[], D_0056D8F8[];
extern char D_0056D8F0[], D_0056D8E8[], D_0056D8E0[], D_0056D8D8[], D_0056D8D0[];

char *g_rcbgChunkTags[] PAL_DATA("rcbg_chunk_tags") = {
    D_0056D930, /* YNDT */
    D_0056D928, /* YNPR */
    D_0056D920, /* YNSC */
    D_0056D918, /* YNTX */
    D_0056D910, /* YNTM */
    D_0056D908, /* YNSM */
    D_0056D900, /* YNST */
    D_0056D8F8, /* YNSP */
    D_0056D8F0, /* YNTT */
    D_0056D8E8, /* YNSE */
    D_0056D8E0, /* YNFT */
    D_0056D8D8, /* YNGM */
    D_0056D8D0, /* YNED */
    0,
};
#endif
