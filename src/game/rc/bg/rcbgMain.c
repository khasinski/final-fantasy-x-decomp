/* tu_150 0x1944c0-0x194f80: medium; rcbgMain (config/tu_map.tsv) */
/* Main file of the map background module (rcbg). It creates and frees the main work with the guide map, runs and
 * draws the current scene each frame, and reads the chunks of the background data into scenes, layers, models and
 * textures. It also adds the field particle object of the current map and lets other code add, find and delete scene
 * objects. The Yn_ functions in ynBg.c start it, load the data and run it each frame. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/battle_fx_ext.h"

/* Keep these indices in the order of g_rcbgChunkTags. */
enum RcbgChunkId {
    RCBG_YNDT, RCBG_YNPR, RCBG_YNSC, RCBG_YNTX, RCBG_YNTM,
    RCBG_YNSM, RCBG_YNST, RCBG_YNSP, RCBG_YNTT, RCBG_YNSE,
    RCBG_YNFT, RCBG_YNGM, RCBG_YNED
};

/* A texture transfer consists of the image and a separate palette. */
void rcbgTrxTexLoad(RcbgTrxTex *o, RcdtParse *r) {
    rcdtParseGetBin(r, &o->width, sizeof(o->width));
    rcdtParseGetBin(r, &o->height, sizeof(o->height));
    rcdtParseAdvance(r, 12);
    rcbgTrxLoad(&o->image, r);
    rcbgTrxLoad(&o->palette, r);
}

void rcbgInit(void) {
    if (g_pMainWork != 0) {
        rcbgFini();
    }
    g_pMainWork = _rcCalloc(1, sizeof(*g_pMainWork), g_RcbgMainSrcFileName, 46);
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
    int battleNum;

    if (g_pMainWork->battleNum == 0) {
        battleNum = MsBattleGetNum();
        if (battleNum != 0) {
            g_pMainWork->battleNum = battleNum;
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

/* Only these three battle numbers reuse a map's sea particle controller.
 * The comparison includes the low halfword of the battle number. */
int rcbgPreGetMapNo(void) {
    int mapNo = MsBattleGetNum();

    if (mapNo != 0) {
        switch (mapNo) {
        case 97 << 16:
            mapNo = 97;
            break;
        case 565 << 16:
            mapNo = 565;
            break;
        case 566 << 16:
            mapNo = 566;
            break;
        default:
            mapNo = 0;
            break;
        }
    } else {
        mapNo = AtelGetNowEventJumpMapNo();
    }
    return mapNo;
}

void rcbgPreAddFp(int mapNo) {
    switch (mapNo) {
    case 565:
    case 566:
        rcbgPreAddObject(rcbgFPm565New());
        break;
    case 97:
        rcbgPreAddObject(rcbgFPm097New());
        break;
    case 173:
        rcbgPreAddObject(rcbgFPm173New());
        break;
    }
}

void rcbgPreAddObject(void *object) {
    RcbgPre *core = RCBG_PRE();

    if (core == 0) {
        rcbgPreDummyInit();
    }
    rcbgSceneAddObject(RCBG_SCENE(), object);
}

extern int rcbgSceneCountObjects(RcbgScene *scene, int id);

int Yn_SceneCountObjects(int id) {
    RcbgPre *core;
    int count;
    RcbgScene *scene;

    core = RCBG_PRE();
    count = 0;
    if (core != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            count = rcbgSceneCountObjects(scene, id);
        }
    }
    return count;
}

void *Yn_SceneGetObject(int id, int index) {
    RcbgPre *core;
    void *object;
    RcbgScene *scene;

    core = RCBG_PRE();
    object = 0;
    if (core != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            object = rcbgSceneGetObject(scene, id, index);
        }
    }
    return object;
}

/* Each scene counts matches of id from zero, including the fallback pools. */
RcbgObject *Yn_SceneFindObject(int id, int index) {
    RcbgPre *core;
    RcbgObject *object;
    RcbgScene *scene;
    int i;

    core = RCBG_PRE();
    object = 0;
    if (core != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            object = rcbgSceneGetObject(scene, id, index);
            if (object == 0) {
                for (i = 0; i < core->npool; i++) {
                    object = rcbgSceneGetObject(&core->pools[i], id, index);
                    if (object != 0) {
                        break;
                    }
                }
            }
        }
    }
    return object;
}

void rcbgDelObject(void *object) {
    rcbgSceneDelObject(RCBG_SCENE(), object);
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

/* Scene chunks advance the pool in file order. A YNGM model instead
 * selects a scene explicitly using the index in its own header. */
void rcbgLoadBin(YnChunk *chunk) {
    RcdtChunk blk;
    RcdtParse rd;
    RcbgScene *pool;
    RcbgScene *scene;
    RcbgPre *core;
    YnChunk *header;
    void *object;
    int nextPool;
    int id;
    int payloadBytes;

    pool = 0;
    if (rcbgChkId(chunk->tag) != RCBG_YNDT) {
        return;
    }
    chunk++;
    nextPool = 0;
    for (;;) {
        header = chunk;
        id = rcbgChkId(chunk->tag);
        payloadBytes = chunk->size * sizeof(Qword);
        chunk++;
        rcdtChunkSetBin(&blk, chunk);
        rcdtParseInit(&rd);
        rcdtParseSet(&rd, &blk);
        switch (id) {
        case RCBG_YNPR:
            rcbgPreInit();
            rcbgPreLoad(&rd);
            break;
        case RCBG_YNSC:
            pool = &RCBG_PRE()->pools[nextPool++];
            rcbgSceneLoad(pool, &rd);
            break;
        case RCBG_YNSM:
            rcbgSceneModelLoad(pool, &rd);
            break;
        case RCBG_YNST:
            rcbgSceneTrxLoad(pool, &rd);
            break;
        case RCBG_YNTT:
            object = rcbgTrxTexNew();
            rcbgTrxTexLoad(object, &rd);
            rcbgPreAddObject(object);
            break;
        case RCBG_YNFT:
            object = rcbgFpTrxTexNew();
            rcbgTrxTexLoad(object, &rd);
            rcbgPreAddObject(object);
            break;
        case RCBG_YNGM:
            core = RCBG_PRE();
            if (core == 0) {
                rcbgPreDummyInit();
                core = RCBG_PRE();
            }
            scene = &core->pools[header->index];
            if (scene->items[scene->numItems] != 0) {
                rcbgModelDelete(scene->items[scene->numItems]);
            }
            object = rcbgModelNew();
            rcbgModelLoad(object, &rd);
            scene->items[scene->numItems] = object;
            scene->numItems++;
            break;
        case RCBG_YNSP:
            break;
        case RCBG_YNED:
            return;
        default:
            rcPrint(g_RcbgMainErrorFmt, g_RcbgMainSrcFileName, 497);
            rcPrint(g_RcbgBinHeaderErrorMsg);
            break;
        }
        rcdtParseFini(&rd);
        chunk = (YnChunk *)((u8 *)chunk + payloadBytes);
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
