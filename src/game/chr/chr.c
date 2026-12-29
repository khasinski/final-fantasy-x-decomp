/* tu_000 0x1008d8-0x103c28: low; chr (config/tu_map.tsv) */
/* Creates, keeps and frees the characters: field, battle and menu code allocate them here. Each one takes a free
 * place in the character pool and shares the model data of its id, held in a table of 40 blocks loaded through the
 * cache. When something was freed, the memory move at the end of the main loop pass closes the gaps in the heap. The
 * file also sets up character drawing at boot and resets it when an event is loaded or removed. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ffx/ee_regs.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"

#ifdef FFX_TARGET_OPM
extern char g_ChrRemapHit[], g_ChrPacketSource[];
extern char g_ChrAngleExpr[], g_ChrCommonSource[], g_ChrAngleFmt[];
extern char g_ChrVersionExpr[], g_ChrBlockExpr[], g_ChrBlocksFull[], g_ChrAllocBlockFmt[], g_ChrEffectSizeFmt[];
extern char g_ChrVersionError[], g_ChrVersionFmt[], g_ChrMissingFmt[];
extern char g_ChrDisposeDataFmt[], g_ChrDisposeFail[], g_ChrInUseFmt[];
extern char g_ChrHandleExpr[], g_ChrPoolFull[], g_ChrAllocTagFmt[], g_ChrAllocFmt[];
extern char g_ChrViewerM136[], g_ChrViewerM137[], g_ChrViewerM140[];
extern char g_ChrHandleInvalid[], g_ChrModelsExpr[], g_ChrDisposeFmt[];
extern char g_ChrMoveFmt[], g_ChrMoveEventFmt[], g_ChrMoveLightFmt[], g_ChrSizeFmt[];
extern char g_ChrHistoryTitle[], g_ChrHistoryFmt[];
extern char g_ChrJumpDispose[], g_ChrJumpDisposeDone[], g_ChrJumpInitFmt[], g_ChrJumpInitDone[];
extern int g_ChrDisposeCaller;
void Ch_FunctionHistoryPush(s32 *chr);
void DebugPrintfEuc(char *fmt, ...);
char *Sg_GetFuncName(uptr a);
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
#define CHR_ASSERT(cond, expr, line, msg) if (!(cond)) { \
        int ra; \
        MIPS_STORE_RA_T7(&ra); \
        Sg_AssertMsg(1, expr, g_ChrPacketSource, line, msg, ra); \
}
#define checkChrVersion(r) if ((r)->version < 0x1621) { \
        yiAssert(1, g_ChrVersionError, g_ChrVersionFmt, (r)->identity.text.section, (r)->identity.text.name, (r)->version); \
}
#define CHR_ALLOC_FILE g_ChrPacketSource
#else
#define CHR_ALLOC_FILE g_ChrEmptyString
#define checkChrVersion(r) ((void)0)
#endif

#ifdef FFX_TARGET_OPM
#define CHR_VALIDATE_ANGLE(angle) if (!((angle) < 62.83184f && (angle) > -62.83184f)) { \
    int ra; \
    MIPS_STORE_RA_T7(&ra); \
    Sg_AssertMsg(2, g_ChrAngleExpr, g_ChrCommonSource, 119, g_ChrAngleFmt, ra, angle); \
} else
#else
#define CHR_VALIDATE_ANGLE(angle)
#endif

extern char g_ChrFmtElem[];
extern char g_ChrFmtFcv[];
extern char g_ChrFmtMdl[];
extern char g_ChrFmtCollision[];
void SG_InitBoneIdentity(ChrSlot *slot);
void *SgRealloc(void *a, s32 b);

void SG_InitBones(Chr *chr)
{
    char buf[0x20];
    ChrHdr *hdr = chr->hdr;
    s32 i;

    chr->slots = user_malloc(hdr->boneCount * sizeof(ChrSlot), MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0xE1 + CHR_INIT_LINE);
    sprintf(buf, g_ChrFmtElem, chr->name);
    Sg_MemSetStr(chr->slots, buf, -1);
    Sg_MemSetType(chr->slots, MEM_SUGI_CHR_WORK);
    CALL_bzero_INT(chr->slots, hdr->boneCount * sizeof(ChrSlot));

    chr->channels = user_malloc(hdr->boneCount * 9 * sizeof(ChrFcurve), MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0xE7 + CHR_INIT_LINE);
    sprintf(buf, g_ChrFmtFcv, chr->name);
    Sg_MemSetStr(chr->channels, buf, -1);
    Sg_MemSetType(chr->channels, MEM_SUGI_CHR_WORK);
    bzero((u8 *)chr->channels, hdr->boneCount * 9 * sizeof(ChrFcurve));

    chr->ents = user_malloc(hdr->modelCount * sizeof(ChrEnt), MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0xED + CHR_INIT_LINE);
    sprintf(buf, g_ChrFmtMdl, chr->name);
    Sg_MemSetStr(chr->ents, buf, -1);
    Sg_MemSetType(chr->ents, MEM_SUGI_CHR_WORK);
    CALL_bzero_INT(chr->ents, hdr->modelCount * sizeof(ChrEnt));

    if (hdr->collisionCount != 0) {
        chr->collisionWork = user_malloc(hdr->collisionCount * 0x60, MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0xF4 + CHR_INIT_LINE);
        sprintf(buf, g_ChrFmtCollision, chr->name);
        Sg_MemSetStr(chr->collisionWork, buf, -1);
        Sg_MemSetType(chr->collisionWork, MEM_SUGI_CHR_WORK);
        CALL_bzero_INT(chr->collisionWork, hdr->collisionCount * 0x30);
    }

    for (i = 0; i < hdr->boneCount; i++) {
        SG_InitBoneIdentity(&chr->slots[i]);
    }
    SG_InitBoneIdentity(&chr->rootBone);
    chr->rootBone.index = -1;

    for (i = 0; i < hdr->boneCount; i++) {
        ChrBoneInit *bi = &DISC_GET(ChrBoneInit, hdr->boneInit)[i];
        ChrSlot *b = &chr->slots[i];
        float rx, ry, rz;

        b->index = i;
        if (bi->parent == i) {
            b->parent = &chr->rootBone;
        } else {
            b->parent = &chr->slots[bi->parent];
        }

        rx = ((float)bi->rotX / 100.0f) * 3.141592f / 180.0f;
        CHR_VALIDATE_ANGLE(rx) {
            while (rx > 3.141592f) {
                rx -= 6.283184f;
            }
            while (rx < -3.141592f) {
                rx += 6.283184f;
            }
        }
        b->rotation[0] = rx;

        ry = ((float)bi->rotY / 100.0f) * 3.141592f / 180.0f;
        CHR_VALIDATE_ANGLE(ry) {
            while (ry > 3.141592f) {
                ry -= 6.283184f;
            }
            while (ry < -3.141592f) {
                ry += 6.283184f;
            }
        }
        b->rotation[1] = ry;

        rz = ((float)bi->rotZ / 100.0f) * 3.141592f / 180.0f;
        CHR_VALIDATE_ANGLE(rz) {
            while (rz > 3.141592f) {
                rz -= 6.283184f;
            }
            while (rz < -3.141592f) {
                rz += 6.283184f;
            }
        }
        b->rotation[2] = rz;

        b->translation[0] = (float)bi->transX;
        b->translation[1] = (float)bi->transY;
        b->translation[2] = (float)bi->transZ;
        b->scale[0] = (float)(bi->scaleX / 4096);
        b->scale[1] = (float)(bi->scaleY / 4096);
        b->scale[2] = (float)(bi->scaleZ / 4096);
    }

    for (i = 0; i < chr->hdr->modelCount; i++) {
        ChrEnt *p = &chr->ents[i];
        ChrSlotData *res;
        s32 flag;

        p->data = res = Ch_ModelGetData(i, hdr->models, hdr->version);
        p->alpha = 1.0f;
        flag = FLAGS_BIT(chr, CHR_FLAG_HAS_CLOTH);
        if (res->groupCount != 0) {
            flag |= 1;
        }
        FLAGS_SET(chr, CHR_FLAG_HAS_CLOTH, flag);
    }
    Ch_ModelCreatePacket(chr);
}

void Ch_ModelDataMapping(ChrHdr *hdr);
void Ch_RelElemMapping(ParamTblEntry *, u32);

void Ch_ArcMapping(ParamTbl *arc)
{
    s32 diff = DISC_ADDR(arc) - arc->base;
    s32 i;

    if (diff != 0) {
        arc->base = DISC_ADDR(arc);
        for (i = 0; (u32)i < arc->count; i++) {
            if (arc->entries[i].address != 0) {
                arc->entries[i].address += diff;
                switch (i) {
                case 0:
                    Ch_ModelDataMapping(DISC_PTR(ChrHdr, arc->entries[0].address));
                    break;
                case 4:
                    Ch_RelElemMapping(&arc->entries[4], diff);
                    break;
                case 1:
                    Ch_TexDataMapping(DISC_PTR(ChrParamSub, arc->entries[1].address));
                    break;
                }
            }
        }
    }
}

typedef struct {
    s32 version;
    float thickness;
    float camHeight;
    float dataScale;
    float thicknessBtl;
    float fixHeight;
    float thicknessBtlCam;
    float scale;
    float motionScale;
    u8 b24;
    u8 b25;
    s8 mouthAxis;
    s8 mouthReverse;
    float mouthRotX;
    float mouthRotY;
    float mouthRotZ;
    float f34;
    float specSize;
    float specCoefficient;
    u8 specR;
    u8 specG;
    u8 specB;
    u8 specA;
    u8 useSpecular;
    u8 shadowTexture;
} CbParamData;

/* The archive header with named entries, all addresses are relocated words. */
typedef struct {
    u32 base;
    u32 count;
    s32 pad08;
    s32 pad0C;
    u32 hdr; /* ChrHdr */
    s32 pad14;
    u32 textures; /* ChrParamSub */
    union { u32 w; } texturesCount; /* a union member, so the EE compiler reads it after earlier stores through pointers */
    u8 pad20[0x10];
    u32 boneRemaps;
    u32 boneRemapCount;
    u8 pad38[0x20];
    u32 params; /* CbParamData */
    s32 pad5C;
    u32 effectSource;
} CbArcHdr;

void Ch_CbArcMapping(ChrParam *r, ParamTbl *arc_in)
{
    CbArcHdr *arc = (CbArcHdr *)arc_in;

    Ch_ArcMapping(arc_in);
    r->textures = DISC_PTR(ChrParamSub, arc->textures);
    r->hdr = DISC_PTR(ChrHdr, arc->hdr);
    r->texturesCount = arc->texturesCount.w;
    r->tbl6C = arc_in;
    r->boneRemapCount = arc->boneRemapCount;
    r->boneRemaps = DISC_PTR(u32, arc->boneRemaps);
    if (arc->count < 11) {
        r->effectSource = 0;
    } else {
        r->effectSource = DISC_PTR(u8, arc->effectSource);
    }
    r->thickness = 1.0f;
    r->thicknessBtl = 1.0f;
    r->thicknessBtlCam = 1.0f;
    r->camHeight = 8.0f;
    r->dataScale = 1.0f;
    r->scale = 1.0f;
    r->motionScale = 1.0f;
    r->mouthReverse = 1;
    r->b40 = 0;
    r->mouthAxis = 2;
    r->mouthRotX = r->mouthRotY = r->mouthRotZ = 0.0f;
    r->f50 = 1.0f;
    r->specSize = 1.0f;
    r->specCoefficient = 2.0f;
    r->specR = 0x80;
    r->specG = 0x80;
    r->specB = 0x80;
    r->specA = 0x7F;
    r->useSpecular = 0;
    r->shadowTexture = 0;
    if (((r->id & 0xF000) >> 12) == 2) {
        r->b40 = 1;
        r->mouthReverse = 0;
    }
    r->version = 0;
    r->invDataScale = 1000.0f;
    if (arc->count >= 10) {
        CbParamData *pa = DISC_PTR(CbParamData, arc->params);

        r->version = pa->version;
#ifdef FFX_TARGET_OPM
        CHR_ASSERT(pa->version >= 0x1621, g_ChrVersionExpr, 362, 0);
#endif
        r->dataScale = pa->dataScale;
        r->invDataScale = 1000.0f / r->dataScale;
        r->fixHeight = pa->fixHeight;
        r->camHeight = pa->camHeight;
        r->thickness = pa->thickness;
        r->thicknessBtl = pa->thicknessBtl;
        r->thicknessBtlCam = pa->thicknessBtlCam;
        r->scale = pa->scale;
        r->motionScale = pa->motionScale;
        r->b40 = pa->b24;
        r->mouthAxis = pa->mouthAxis;
        r->mouthReverse = pa->mouthReverse;
        r->mouthRotX = pa->mouthRotX;
        r->mouthRotY = pa->mouthRotY;
        r->mouthRotZ = pa->mouthRotZ;
        r->f50 = pa->f34;
        if (pa->version >= 0x1624) {
            r->specSize = pa->specSize;
            r->specCoefficient = pa->specCoefficient;
            r->specR = pa->specR;
            r->specG = pa->specG;
            r->specB = pa->specB;
            r->specA = pa->specA;
            r->useSpecular = pa->useSpecular;
            r->shadowTexture = pa->shadowTexture;
        }
    }
}

extern char g_ChrFmtEffectData[];

ChrParam *Ch_BlkAllocate(s32 id, ParamTbl *arc)
{
    ChrParam *r = 0;
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id == -1) {
            r = &chrblk[i];
            break;
        }
    }
#ifdef FFX_TARGET_OPM
    CHR_ASSERT(i != 40, g_ChrBlockExpr, 406, g_ChrBlocksFull);
    DebugPrintf(g_ChrAllocBlockFmt, id);
#endif
    CALL_bzero_INT((u8 *)r, sizeof(ChrParam));
    r->id = id;
    r->identity.flagsWord |= 1;
    Ch_CbArcMapping(r, arc);
    if (r->effectSource != 0) {
        s32 size = Sg_MemGetSize((u8 *)arc) - (r->effectSource - (u8 *)arc);

        r->effectSize = size;
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrEffectSizeFmt, ch_create_chrname(id), r->effectSize);
#endif
        r->residentEffect = user_malloc(r->effectSize, MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0x19E + CHR_INIT_LINE);
        sprintf(g_SgStringWorkBuf, g_ChrFmtEffectData, ch_create_chrname(id));
        Sg_MemSetStr(r->residentEffect, g_SgStringWorkBuf, -1);
        Sg_MemSetType(r->residentEffect, MEM_SUGI_CHR_EFFECT);
        memcpy(r->residentEffect, r->effectSource, r->effectSize);
    }
    return r;
}

ChrParam *Ch_BlkNew(s32 id, ChrHdr *hdr, ChrParamSub *tex)
{
    ChrParam *r = 0;
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id == -1) {
            r = &chrblk[i];
            break;
        }
    }
#ifdef FFX_TARGET_OPM
    CHR_ASSERT(i != 40, g_ChrBlockExpr, 436, g_ChrBlocksFull);
#endif
    CALL_bzero_INT((u8 *)r, sizeof(ChrParam));
    r->id = id;
    r->hdr = hdr;
    Ch_ModelDataMapping(hdr);
    r->textures = tex;
    r->dataScale = 1.0f;
    r->scale = 1.0f;
    r->motionScale = 0.1f;
    return r;
}

char *sg_getdbname(int a)
{
    switch (a) {
    case 6:
    case 'k':
        return g_ChrDbNameSkl;
    case 0:
    case 'c':
        return g_ChrDbNamePc;
    case 1:
    case 'm':
        return g_ChrDbNameMon;
    case 2:
    case 'n':
        return g_ChrDbNameNpc;
    case 3:
    case 's':
        return g_ChrDbNameSum;
    case 4:
    case 'w':
        return g_ChrDbNameWep;
    case 5:
    case 'f':
        return g_ChrDbNameObj;
    }
    return g_ChrEmptyString;
}

s32 sg_getdbnum(int c)
{
    switch (c) {
    case 'k':
        return 6;
    case 'c':
        return 0;
    case 'm':
        return 1;
    case 'n':
        return 2;
    case 's':
        return 3;
    case 'w':
        return 4;
    case 'f':
        return 5;
    }
    return -1;
}

s32 sg_getdbtype(int i)
{
    switch (i) {
    case 6:
        return 'k';
    case 0:
        return 'c';
    case 1:
        return 'm';
    case 2:
        return 'n';
    case 3:
        return 's';
    case 4:
        return 'w';
    case 5:
        return 'f';
    }
    return '-';
}

extern s32 g_ChrNameCount;
/* Three consecutive pointers per debug character, indexed by the low 12 bits. */
enum { CHR_NAME, CHR_CAPITALIZED_NAME, CHR_SECTION, CHR_NAME_STRIDE };
extern char *g_ChrNameTable[];
char *Sg_StrDup(char *s);

s32 Ch_IdGetFromName(char *s4, char *s2)
{
    s32 i;
    char *p;

    for (i = 0; i < g_ChrNameCount; i++) {
        if (strcmp(g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_NAME], s2) == 0 &&
            strcmp(g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_SECTION], s4) == 0) {
            return i + 0xF000;
        }
    }
    i = g_ChrNameCount++;
    g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_NAME] = Sg_StrDup(s2);
    p = Sg_StrDup(s2);
    g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_CAPITALIZED_NAME] = p;
    if ((u32)(p[0] - 'a') < 26) {
        p[0] -= 0x20;
    }
    g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_SECTION] = Sg_StrDup(s4);
    return i + 0xF000;
}

ChrParam *Ch_BlkGetHandleFast(s32 id)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id == id) {
            return &chrblk[i];
        }
    }
    return 0;
}

typedef struct {
    s32 id;
    u8 pad04[0x2C];
    char tag[0x50];
} ChrDbEnt;

extern char g_ChrPathFmtProt[];
#ifdef FFX_MSG_EARLY
extern char *g_ChrViewerRoot;
#endif
extern char g_ChrViewerName[];
extern char g_ChrFmtMdlChrFile[];
extern char g_ChrFmtTexFile[];
extern char g_ChrFmtViewChrData[];
extern char g_ChrFmtMdlMdlFile[];
extern char g_ChrFmtMdlData[];
extern char g_ChrPathFmtData[];
extern ChrDbEnt *g_ChrDbTables[];
extern s32 g_ChrDbCounts[];

void Chb_AttachMotionTBL_OLD(ChrParam *r);
char *ch_create_name(s32 id);
char *ch_create_section(s32 id);
s32 Cache_CheckYet(s32 a, s32 id);

ChrParam *Ch_BlkGetHandle(s32 id)
{
    char path[0x100];
    char dir[0x40];
    ChrParam *r;
    void *data;
    ChrParamSub *tex;
    char *name;
    char *section;
    char *tag;
    s32 num;
    ChrDbEnt *ent;

    r = Ch_BlkGetHandleFast(id);
    if (r != 0) {
        return r;
    }
    ent = 0;
    if ((id & 0xF000) == 0xF000) {
        num = id & 0xFFF;
        name = g_ChrNameTable[num * CHR_NAME_STRIDE + CHR_NAME];
        section = g_ChrNameTable[num * CHR_NAME_STRIDE + CHR_SECTION];
#ifdef FFX_MSG_EARLY
        sprintf(dir, g_ChrPathFmtProt, g_ChrViewerRoot, section, name);
#else
        sprintf(dir, g_ChrPathFmtProt, section, name);
#endif
        tag = g_ChrViewerName;
        sprintf(path, g_ChrFmtMdlChrFile, dir, name);
        data = Sg_PcRead(path);
        if (data != 0) {
            r = Ch_BlkAllocate(id, data);
            r->tag = tag;
            r->identity.flagsWord |= 2;
            sprintf(path, g_ChrFmtTexFile, dir, name);
            Sg_MemSetAlign(128);
            tex = Sg_PcRead(path);
            if (tex != 0) {
                Sg_MemSetStr(tex, path, -1);
                /* DEBT(CAST): called unprototyped in the original: the code after it needs an int result, the definition can only be void */
                EE_PROTO(int (*)(ChrParamSub *), Ch_TexDataMapping)(tex);
                r->textures = tex;
                r->identity.flagsWord |= 4;
            }
            strcpy(r->motionName, dir);
            strcpy(r->identity.text.name, name);
            strcpy(r->identity.text.section, section);
            checkChrVersion(r);
            sprintf(path, g_ChrFmtViewChrData, r->identity.text.section, r->identity.text.name);
            Sg_MemSetStr(data, path, -1);
        } else {
            sprintf(path, g_ChrFmtMdlMdlFile, dir, name);
            data = Sg_PcRead(path);
            if (data == 0) {
                return 0;
            }
            Sg_MemSetStr(data, path, -1);
            sprintf(path, g_ChrFmtTexFile, dir, name);
            Sg_MemSetAlign(128);
            tex = Sg_PcRead(path);
            Sg_MemSetStr(tex, path, -1);
            Ch_TexDataMapping(tex);
            r = Ch_BlkNew(id, data, tex);
            r->tag = tag;
            strcpy(r->motionName, dir);
            strcpy(r->identity.text.name, name);
            strcpy(r->identity.text.section, section);
            checkChrVersion(r);
            Chb_AttachMotionTBL_OLD(r);
            sprintf(path, g_ChrFmtMdlData, section, name);
            Sg_MemSetStr(data, path, -1);
        }
    } else {
        if (ffx_debugmode) {
            s32 i;
            s32 type = id >> 12;

            num = id & 0xFFF;
            for (i = 0; i < g_ChrDbCounts[type]; i++) {
                if (g_ChrDbTables[type][i].id == num) {
                    ent = &g_ChrDbTables[type][i];
                }
            }
            if (ent == 0) {
#ifdef FFX_TARGET_OPM
                DebugPrintf(g_ChrMissingFmt, id);
#endif
                return 0;
            }
            tag = ent->tag;
        } else {
            tag = g_ChrEmptyString;
        }
        name = ch_create_name(id);
        section = ch_create_section(id);
        data = Cache_Exist3(1, id);
        if (data == 0) {
            Ch_DataRead(id);
            Ch_ReadSync(0);
            data = Cache_Exist3(1, id);
            if (data == 0) {
                return 0;
            }
        }
        if (Cache_CheckYet(1, id) == 1) {
            Ch_ReadSync(0);
        }
        Cache_Use(1, id);
        r = Ch_BlkAllocate(id, data);
        r->tag = tag;
        if (ffx_debugmode) {
            sprintf(dir, g_ChrPathFmtData, section, name);
            strcpy(r->motionName, dir);
        } else {
            r->motionName[0] = g_ChrEmptyString[0];
        }
        strcpy(r->identity.text.name, ch_create_name(id));
        strcpy(r->identity.text.section, ch_create_section(id));
        checkChrVersion(r);
    }
    return r;
}

u8 *Ch_GetBlkDirName(Chr *chr)
{
    return chr->param->motionName;
}

void Ch_BlkDispose(ChrParam *r)
{
    if (r->id != -1) {
        if (r->identity.flagsWord & 1) {
            ChN_DisposeSystemMGRP(r->id, 0);
            ChN_DisposeSystemMGRP(r->id, 1);
            ChN_DisposeSystemMGRP(r->id, 2);
            ChN_DisposeSystemMGRP(r->id, 3);
            Cache_Unuse(1, r->id);
            if (r->residentEffect != 0) {
                user_free(r->residentEffect, MEM_OWNER_SUGI);
                r->residentEffect = 0;
            }
        } else {
            user_free(r->hdr, MEM_OWNER_SUGI);
            user_free(r->textures, MEM_OWNER_SUGI);
            user_free(r->boneRemapTable, MEM_OWNER_SUGI);
            user_free(r->oldMotions, MEM_OWNER_SUGI);
        }
        if ((r->identity.flagsWord & 3) == 3) {
            user_free(r->tbl6C, MEM_OWNER_SUGI);
            if (r->identity.flagsWord & 4) {
                user_free(r->textures, MEM_OWNER_SUGI);
            }
        }
        user_free(r->work11C, MEM_OWNER_SUGI);
        user_free(r->work68, MEM_OWNER_SUGI);
        user_free(r->viewer.clip.samples, MEM_OWNER_SUGI);
        r->viewer.clip.samples = 0;
        r->id = -1;
    }
}

Chr *Ch_HandleFromId(s32 id)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && p->id == id) {
            return p;
        }
    }
    return 0;
}

int ChN_DataDispose(int id, int quiet)
{
    ChrParam *r;
    s32 w;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrDisposeDataFmt, ch_create_chrname(id));
#endif
    if (Ch_HandleFromId(id) != 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrDisposeFail);
        DebugPrintfEuc(g_ChrInUseFmt, ch_create_chrname(id));
#endif
        if (quiet != 0) {
            yiAssert(0, g_ChrAssertDisposeFunc, g_ChrAssertDisposeMsg, ch_create_chrname(id));
        }
        return -1;
    }
    r = Ch_BlkGetHandleFast(id);
    if (r == 0) {
        return 0;
    }
    w = r->id;
    Ch_BlkDispose(r);
    Sg_CacheDisposeChr(w);
    return 0;
}

void Ch_BlkDisposeAll(void)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id != -1) {
            Ch_BlkDispose(&chrblk[i]);
        }
    }
}

void Ch_BlkDisposeHandle(int id)
{
    int i;
    ChrParam *r;

    for (i = 0; i < 40; i++) {
        r = &chrblk[i];
        if (r->id == id) {
            Ch_BlkDispose(r);
            Sg_CacheDisposeChr(id);
            break;
        }
    }
}

extern char g_ChrFmtAnmFile[];
extern char g_ChrPathFmtAnmFile[];

#ifdef FFX_TARGET_JP
void Ch_ReadMotionViewer(Chr *chr, char *motion)
#else
void Ch_ReadMotionViewer(Chr *chr, char *folder, char *model, char *motion)
#endif
{
    char path[0x80];
    ChrViewerSlot *slot;
    ChrParam *r = chr->param;
    u16 *data;
#ifndef FFX_TARGET_JP
    s32 num;
    s32 i;
#endif

    chr->flags.raw &= ~(1ULL << CHR_FLAG_RAW_CLIP);
    if (r->isFallback != 0) {
        return;
    }
#ifdef FFX_TARGET_JP
    sprintf(path, g_ChrFmtAnmFile, r->motionName, motion);
#elif defined(FFX_MSG_EARLY)
    sprintf(path, g_ChrPathFmtAnmFile, folder, model, motion);
#else
    if ((chr->id & 0xF000) == 0xF000) {
        sprintf(path, g_ChrFmtAnmFile, r->motionName, motion);
    } else {
        sprintf(path, g_ChrPathFmtAnmFile, folder, model, motion);
    }
#endif
    data = Sg_PcRead(path);
    if (data == 0) {
        return;
    }
    slot = &r->viewer;
    if (slot->clip.samples != 0) {
        user_free(slot->clip.samples, MEM_OWNER_SUGI);
        slot->clip.samples = 0;
    }
    slot->clip.samples = (s16 *)data;
    slot->name = Sg_StrDup(motion);
    if (data[4] < 2) {
        slot->clip.frameCount = data[0];
        chr->motionFrame = 0;
        chr->frameStep = 0x100;
        chr->flags.raw |= (1ULL << CHR_FLAG_RAW_CLIP);
    } else {
        Ch_SetMotionSeq(chr, slot->clip.samples, 0, 0, -1);
    }
#ifndef FFX_TARGET_JP
    num = (sg_getdbnum(model[0]) << 12) | atoi(model + 1);
    chr->boneRemap = 0;
    if (r->boneRemaps != 0) {
        for (i = 0; i < r->boneRemapCount; i++) {
            ChrBoneRemap *map = DISC_PTR(ChrBoneRemap, r->boneRemaps[i]);
            if (map->group == num) {
                chr->boneRemap = map;
#ifdef FFX_TARGET_OPM
                DebugPrintf(g_ChrRemapHit);
#endif
                break;
            }
        }
    }
#endif
    chr->flags.raw |= (1 << CHR_FLAG_CLIP_MOTION);
    chr->hokanFrames = 4;
    chr->motionClip = &slot->clip;
}

void Ch_ChrMemHeapSet(void)
{
#ifdef FFX_TARGET_JP
    void *h = user_malloc(0x1000, MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0x317);
#else
    void *h = user_malloc(0x1000, MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0x31A + CHR_POOL_LINE);
#endif

    SgRealloc(h, 0);
    Sg_MemSetStr(h, g_ChrHeapMarkerLabel, -1);
    Sg_MemSetMoveHeapStartAddr(h);
}

void Ch_DisposeAll(void)
{
    Chr *p;

    if (g_ChrPool != 0) {
        for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
            if (p->active) {
                Ch_Dispose(p);
            }
        }
        user_free(g_ChrPool, MEM_OWNER_SUGI);
        g_ChrPool = 0;
        g_ChrPoolCount = 0;
    }
}

void Ch_Allocate_InitAll(int n)
{
    s32 i;

    g_ChrAllocateErr = 0;
    g_ChrPoolCount = n;
    g_ChrPool = user_malloc(n * 0x1080, MEM_OWNER_SUGI, CHR_ALLOC_FILE, 0x332 + CHR_POOL_LINE);
    for (i = 0; i < g_ChrPoolCount; i++) {
        g_ChrPool[i].active = 0;
    }
    Sg_MemSetStr(g_ChrPool, g_ChrWorkLabel, -1);
    Ch_CalcNormalAutoInit();
}

Chr *Ch_WorkSwap(Chr *pool)
{
    pool[g_ChrPoolCount] = pool[0];
    return &pool[g_ChrPoolCount];
}

typedef struct {
    u64 b0 : 1;
    u64 b1 : 1;
    u64 b2 : 1;
    u64 b3 : 1;
    u64 b4 : 1;
    u64 b5 : 1;
    u64 b6 : 1;
    u64 b7 : 1;
    u64 b8 : 1;
    u64 b9 : 1;
    u64 b10 : 1;
    u64 b11 : 1;
    u64 b12 : 1;
    u64 b13 : 1;
    u64 b14 : 1;
    u64 b15 : 1;
    u64 b16 : 1;
    u64 b17 : 1;
    u64 b18 : 1;
    u64 b19 : 1;
    u64 b20 : 1;
    u64 b21 : 1;
    u64 b22 : 1;
    u64 b23 : 1;
    u64 b24 : 1;
    u64 b25 : 1;
    u64 b26 : 1;
    u64 b27 : 1;
    u64 b28 : 1;
    u64 b29 : 1;
    u64 b30 : 1;
    u64 b31 : 1;
    u64 b32 : 1;
    u64 b33 : 1;
    u64 b34 : 1;
    u64 b35 : 1;
    u64 b36 : 1;
    u64 b37 : 1;
    u64 b38 : 1;
    u64 b39 : 1;
    u64 b40 : 1;
    u64 b41 : 1;
    u64 b42 : 22;
} ChrFlagBits;

typedef struct {
    u64 d[2];
} ChrVec16;

typedef struct {
    u64 d[26];
} ChrBlkD0;

typedef struct {
    u32 w[4];
} ChrBlk10;

typedef struct {
    u32 w[21];
} ChrBlk54;

typedef struct {
    u32 w[32];
} ChrBlk80;

Chr *AtelGetEventCharHandleFromID(int id);

#define COPY_FLAG_LO(dst, src, n) \
    ((dst)->flags.raw = ((dst)->flags.raw & ~(1LL << (n))) | ((s64)(((s32)((s64)(src)->flags.raw >> (n))) & 1) << (n)))

#define COPY_FLAG_HI(dst, src, n) \
    ((dst)->flags.raw = ((dst)->flags.raw & ~(1ULL << (n))) | ((s64)(((s32)((u64)(src)->flags.raw >> (n))) & 1) << (n)))

void Ch_WorkRestore(Chr *dst, Chr *src)
{
    dst->position = src->position;
    dst->previousPosition = src->previousPosition;
    dst->lastDrawPosition = src->lastDrawPosition;
    *(ChrVec16 *)&dst->scaleX = *(ChrVec16 *)&src->scaleX;
    *(ChrVec16 *)&dst->offsetX = *(ChrVec16 *)&src->offsetX;
    *(ChrVec16 *)dst->normal = *(ChrVec16 *)src->normal;
    *(ChrVec16 *)&dst->shadeEffectR = *(ChrVec16 *)&src->shadeEffectR;

    dst->rot = src->rot;
    dst->rotX = src->rotX;
    dst->rotXTarget = src->rotXTarget;
    dst->rotXStep = src->rotXStep;
    dst->dir = src->dir;
    dst->groundY = src->groundY;
    dst->runSpeed = src->runSpeed;
    dst->clipZ = src->clipZ;
    dst->shadowHeight = src->shadowHeight;

    dst->hideFlags = src->hideFlags;
    dst->hideCalc = src->hideCalc;
    dst->gravityMode = src->gravityMode;
    dst->shadowMode = src->shadowMode;
    dst->fieldMode = src->fieldMode;
    dst->motionType = src->motionType;
    dst->drawSituation = src->drawSituation;
    dst->pointLightEnable = src->pointLightEnable;

    COPY_FLAG_LO(dst, src, CHR_FLAG_CALC_NORMALS);
    COPY_FLAG_LO(dst, src, CHR_FLAG_NORMALS_IN_TURN_ID);
    COPY_FLAG_LO(dst, src, CHR_FLAG_NORMALS_IN_TURN);
    COPY_FLAG_LO(dst, src, CHR_FLAG_CLIP_MOTION);
    COPY_FLAG_LO(dst, src, CHR_FLAG_NO_MAP_ID);
    COPY_FLAG_LO(dst, src, CHR_FLAG_NO_BODY_HIT);
    COPY_FLAG_LO(dst, src, CHR_FLAG_CLIP);
    COPY_FLAG_LO(dst, src, CHR_FLAG_MAP_SHADE);
    COPY_FLAG_LO(dst, src, CHR_FLAG_CULL);
    COPY_FLAG_LO(dst, src, CHR_FLAG_KEEP_FPS);
    COPY_FLAG_LO(dst, src, CHR_FLAG_HAS_CLOTH);
    COPY_FLAG_LO(dst, src, CHR_FLAG_CLOTH_ON);
    COPY_FLAG_LO(dst, src, CHR_FLAG_UNDER_WATER);
    COPY_FLAG_LO(dst, src, CHR_FLAG_HEIGHT_HIT);
    COPY_FLAG_LO(dst, src, CHR_FLAG_RAW_CLIP);
    COPY_FLAG_HI(dst, src, CHR_FLAG_WIND);
    COPY_FLAG_HI(dst, src, CHR_FLAG_CHOCOBO);
    COPY_FLAG_HI(dst, src, CHR_FLAG_CLIP_MODE);
    COPY_FLAG_HI(dst, src, CHR_FLAG_FIXED_TEXTURE);
    COPY_FLAG_HI(dst, src, CHR_FLAG_TEXTURE_ANIM);
    dst->flags.raw = (dst->flags.raw & ~(1ULL << CHR_FLAG_BATTLE_TEXTURE_ANIM)) | ((s64)(((s32)((u64)src->flags.raw >> CHR_FLAG_BATTLE_TEXTURE_ANIM)) & 1) << CHR_FLAG_BATTLE_TEXTURE_ANIM);

    dst->bindElement = src->bindElement;
    *(ChrVec16 *)dst->bindOffset = *(ChrVec16 *)src->bindOffset;
    dst->bindTargetId = src->bindTargetId;
    dst->bindScale = src->bindScale;
    dst->effectLevel = src->effectLevel;

    *(ChrBlkD0 *)&dst->neckEnable = *(ChrBlkD0 *)&src->neckEnable;
    *(ChrBlk10 *)&dst->mouthAutoTalk = *(ChrBlk10 *)&src->mouthAutoTalk;

    dst->thickness = src->thickness;
    dst->shadowDirH = src->shadowDirH;
    dst->motionSpeed = src->motionSpeed;
    dst->thicknessBtlCam = src->thicknessBtlCam;
    dst->fixHeight = src->fixHeight;
    dst->camHeight = src->camHeight;
    dst->hiju = src->hiju;
    dst->groundDistance = src->groundDistance;
    dst->weight = src->weight;
    dst->clothFollowY = src->clothFollowY;
    dst->clothFollowXZ = src->clothFollowXZ;
    dst->clothState.s.maxFollow = src->clothState.s.maxFollow;

    *(ChrBlk54 *)dst->tweens = *(ChrBlk54 *)src->tweens;
    *(ChrBlk80 *)dst->moves = *(ChrBlk80 *)src->moves;

    if (dst->bindTargetId == -1) {
        dst->bindTarget = 0;
    } else {
        dst->bindTarget = AtelGetEventCharHandleFromID(dst->bindTargetId);
    }
}

s32 Ch_SysGetNbUse(void)
{
    Chr *p;
    s32 n = 0;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            n++;
        }
    }
    return n;
}

char *Ch_GetName(Chr *chr)
{
    return chr->name;
}

u16 Ch_GetId(Chr *chr)
{
    return chr->id;
}

void Ch_HandleRewind(void)
{
    g_ChrHandleCursor = 0;
}

Chr *Ch_HandleGetNext(void)
{
    Chr *c;

    while (g_ChrHandleCursor < g_ChrPoolCount) {
        c = &g_ChrPool[g_ChrHandleCursor++];
        if (c->active != 0) {
            return c;
        }
    }
    return 0;
}

void Ch_SetAllocateErr(void)
{
    g_ChrAllocateErr = 0x1;
}

Chr *Ch_Allocate2(s32 id, s32 v)
{
    Chr *chr = Ch_Allocate(id);

    chr->eventCharId = v;
    return chr;
}

void Ch_CbMapping(Chr *chr, ChrParam *blk)
{
    s32 i;
    ChrHdr *hdr;
    char *name = blk->identity.text.name;

    hdr = blk->hdr;
    chr->id = blk->id;
    chr->name = name;
    chr->hdr = hdr;
    if (chr->ents != 0) {
        for (i = 0; i < hdr->modelCount; i++) {
            chr->ents[i].data = Ch_ModelGetData(i, hdr->models, hdr->version);
        }
    }
}

typedef struct {
    s32 id;
    float f4;
    float f8;
} RecC_3005C8;

extern s16 g_ChrFlag2Ids[0x62];
extern RecC_3005C8 g_ChrIdFloats[13];
void Ch_SetPos3(Chr *chr, float x, float y, float z);
void Ch_SetShade(Chr *chr, float v, s32 frames);
void Ch_SetShadeID(Chr *chr, float v, s32 frames);
void Ch_SetSpecularAlpha(Chr *chr, float v, s32 frames);
float Ch_SetClipZ(Chr *chr, float v);
void Ch_SetCamHeight(Chr *chr, float v);
void Ch_SetFixHeight(Chr *chr, float v);
void Ch_SetThicknessBtlCam(Chr *chr, float v);
float Ch_MoveSetChgRun(Chr *chr, float v);
void Ch_NeckSetSpeed(Chr *chr, float v);

Chr *Ch_Allocate(s32 inputId)
{
#if defined(FFX_TARGET_OPM) && VU0_ASM
    register s32 id __asm__("$18") = inputId; /* DEBT(REG): keep the id in s2 through allocation. */
#else
    s32 id = inputId;
#endif
    u8 pad[0x40];
    Chr *chr = 0;
    ChrParam *blk;
    s32 i;

    Sg_MemSetCheck(0);
    for (i = 0; i < g_ChrPoolCount; i++) {
        if (g_ChrPool[i].active == 0) {
            chr = &g_ChrPool[i];
            break;
        }
    }
#ifdef FFX_TARGET_OPM
    CHR_ASSERT(chr != 0, g_ChrHandleExpr, 957, g_ChrPoolFull);
#endif
    blk = Ch_BlkGetHandle(id);
    if (blk == 0) {
        if (g_ChrAllocateErr != 0) {
            g_ChrAllocateErr = 0;
            return 0;
        }
        blk = Ch_BlkGetHandle(1);
        blk->isFallback = 1;
    }
    g_ChrAllocateErr = 0;
#ifdef FFX_TARGET_OPM
    if (ffx_debugmode) {
        DebugPrintfEuc(g_ChrAllocTagFmt, blk->identity.text.section, blk->identity.text.name, blk->tag);
    } else {
        DebugPrintf(g_ChrAllocFmt, blk->identity.text.section, blk->identity.text.name);
    }
#endif
    memset(chr, 0, sizeof(Chr));
    chr->param = blk;
    chr->active = 1;
    Ch_CbMapping(chr, blk);
    chr->missingSequence = -1;
    chr->eventCharId = -1;
    chr->bindTargetId = -1;
    Ch_SetPos3(chr, 0.0f, 0.0f, 0.0f);
    Ch_SetGravMode(chr, 1);
    Ch_SetShade(chr, 1.0f, 0);
    Ch_SetShadeCol(chr, 1.0f, 1.0f, 1.0f, 0);
    Ch_SetShadeColEffect(chr, 1.0f, 1.0f, 1.0f);
    Ch_SetShadeID(chr, 1.0f, 0);
    Ch_SetTransparent(chr, 1.0f, 0);
    Ch_SetSpecularAlpha(chr, 1.0f, 0);
    Ch_SetMotionSpeed(chr, 0x100);
    Ch_SetClipZ(chr, 50.0f);
    Ch_SetWeight(chr, 1.0f);
    Ch_SetScaleAll(chr, blk->scale);
    Ch_SetCamHeight(chr, -1.0f);
    Ch_SetFixHeight(chr, -1.0f);
    Ch_SetThickness(chr, -1.0f);
    Ch_SetThicknessBtlCam(chr, -1.0f);
    Ch_ShadowSetHeight(chr, 0.6f);
    Ch_SetKeepFps(chr, 1);
    Ch_MotionSetMoves(chr, 0, 0);
    Ch_MotionSetMoves(chr, 1, 1);
    Ch_MotionSetMoves(chr, 2, 2);
    Ch_MotionSetMoves(chr, 0x10, -1);
    Ch_MotionSetMoves(chr, 0x11, -1);
    Ch_MotionSetMoves(chr, 0x12, -1);
    Ch_MotionSetMoves(chr, 0x13, -1);
    Ch_MotionSetNextHokan(chr, 1);
    Ch_EnClip(chr, 1);
    Ch_MoveSetChgRun(chr, -1.0f);
    Ch_EnRotHokan(chr, 1);
    Ch_IdEnableShade(chr, 1);
    Ch_IdSetDefPid(chr);
    Ch_DrawSetCull(chr, 1);
    Ch_BindSetScale(chr, 1.0f);
    Ch_SetOverlapHit(chr, 1);
    Ch_ClothSetEnable(chr, 1);
    Ch_ClothEnableGrav(chr, 1);
    Ch_Vu1SetClipmode(chr, 0);
    Ch_NeckSetSpeed(chr, 0.0f);
    Ch_TextureAnimSetEnable(chr, 1);
    Ch_SetOrgMatrixScale(chr, 1.0f);
    /* DEBT(CAST): called unprototyped in the original: the code after it needs an int result, the definition can only be void */
    EE_PROTO(int (*)(s32, s32, s32), Cache_SetLock)(1, id, 1);
    chr->flags.raw |= 1ULL << CHR_FLAG_INITIALIZING;
    SG_InitBones(chr);
    Ch_TextureSetup(chr);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    op_et_monster_init(chr, id);
    Ch_EffectSetEffectLevel(chr, 1);
    Cache_SetLock(1, id, 0);
    chr->flags.raw &= ~(1ULL << CHR_FLAG_INITIALIZING);
    switch (chr->id >> 12) {
    case 0:
    case 1:
    case 2:
    case 3:
        Ch_SetShadowMode(chr, 1);
        break;
    case 4:
    case 5:
    case 6:
        Ch_SetShadowMode(chr, 0);
        break;
    case 15:
        Ch_SetShadowMode(chr, 3);
        chr->flags.raw |= (1 << CHR_FLAG_CLIP_MOTION);
        break;
    }
    Ch_MouthInit(chr);
    Ch_CalcElement(chr);
    Ch_OptposCalc(chr);
    Ch_NeckInit(chr);
    Ch_ClothReset(chr);
    Ch_ClothSetFast(chr);
    {
        s16 *p = g_ChrFlag2Ids;
        u32 k;
        for (i = 0; (u32)i < 0x62; i++, p++) {
            if (chr->id == *p) {
                chr->flags.raw |= (1 << CHR_FLAG_NORMALS_IN_TURN_ID);
            }
        }
        chr->clothFollowY = g_ChrIdFloats[0].f4;
        chr->clothFollowXZ = g_ChrIdFloats[0].f8;
        for (k = 1; k < 13; k++) {
            if (chr->id == g_ChrIdFloats[k].id) {
                chr->clothFollowY = g_ChrIdFloats[k].f4;
                chr->clothFollowXZ = g_ChrIdFloats[k].f8;
            }
        }
    }
    switch (chr->id) {
    case 0x1088:
    case 0x1089:
    case 0x108C:
        chr->flags.raw |= (1ULL << CHR_FLAG_FIXED_TEXTURE);
        break;
    }
    switch (chr->id) {
    case 0x10A6:
    case 0x10B2:
    case 0x10B3:
    case 0x10B4:
    case 0x111E:
    case 0x1121:
    case 0x1122:
    case 0x1123:
    case 0x3004:
    case 0x3009:
    case 0x300A:
    case 0x300B:
        chr->flags.raw |= (1ULL << CHR_FLAG_BATTLE_TEXTURE_ANIM);
        break;
    }
#ifdef FFX_TARGET_OPM
    if (Sg_GetViewerMode() && (strcmp(chr->name, g_ChrViewerM136) == 0 ||
                               strcmp(chr->name, g_ChrViewerM137) == 0 ||
                               strcmp(chr->name, g_ChrViewerM140) == 0)) {
        chr->flags.raw |= (1ULL << CHR_FLAG_FIXED_TEXTURE);
    }
#endif
    return chr;
}

int Ch_CheckHandle(Chr *chr)
{
    Chr *p;

    if (chr == 0) {
        return -1;
    }
    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            if (p == chr) {
                return 0;
            }
        }
    }
    return -1;
}

void Ch_MemMoveSetTrigger(void)
{
    g_ChrMemMoveTrigger = 0x1;
}

void Ch_Dispose(Chr *chr)
{
    ChrHdr *hdr;
    int i;

    if (Ch_CheckHandle(chr) == 0) {
#ifdef FFX_TARGET_OPM
#if VU0_ASM
        /* DEBT(REG): keep the caller address store in the branch delay slot. */
        register int *pc __asm__("$15");
        register int ra __asm__("$31");
        register int *dest __asm__("$2") = &g_ChrDisposeCaller;
        __asm__("" : "+r"(dest));
        pc = dest;
        __asm__("" : "+r"(pc), "=r"(ra));
        *pc = ra;
#else
        MIPS_STORE_RA_T7(&g_ChrDisposeCaller);
#endif
        CHR_ASSERT(chr != 0, g_ChrHandleExpr, 1150, g_ChrHandleInvalid);
        Ch_FunctionHistoryPush((s32 *)chr);
        CHR_ASSERT(chr->hdr->modelCount != 0, g_ChrModelsExpr, 1150, 0);
        DebugPrintf(g_ChrDisposeFmt, chr->name);
#endif
        Ch_ClutDispose(chr);
        if (!(chr->param->identity.flagsWord & 2)) {
            op_et_monster_free(chr);
        }
        chr->active = 0;
        if (Sg_GetPlayer() == chr) {
            Sg_SetPlayer(0);
        }
        hdr = chr->hdr;
        for (i = 0; i < hdr->modelCount; i++) {
            ChrEnt *entry = &chr->ents[i];
            user_free(entry->normals, MEM_OWNER_SUGI);
            user_free(entry->positions, MEM_OWNER_SUGI);
            user_free(entry->work0C, MEM_OWNER_SUGI);
        }
        if (chr->textureAnim != 0) {
            chr_texanim_del(chr->textureAnimSlot);
        }
        user_free(chr->slots, MEM_OWNER_SUGI);
        user_free(chr->ents, MEM_OWNER_SUGI);
        user_free(chr->channels, MEM_OWNER_SUGI);
        user_free(chr->work6E8, MEM_OWNER_SUGI);
        user_free(chr->collisionWork, MEM_OWNER_SUGI);
        Ch_MemMoveSetTrigger();
    }
}

void Ch_ElemRemapping(Chr *chr, int d)
{
    ChrSlot *s = chr->slots;
    int i;

    for (i = 0; i < chr->hdr->boneCount; i++, s++) {
        if (s->parent != &chr->rootBone) {
            s->parent = (ChrSlot *)((u8 *)s->parent + d);
        }
    }
}

extern char g_ChrSourceFileName[];
extern void Ch_MotionRemappingFcurve(Chr *, int);
extern void *texanim_malloc_memory_get(int i);
extern void texanim_malloc_memory_set(int i, int v);
extern int Ch_MemMoveEventMgrp(void);
extern void op_mdc_mem_transfer(void);

s32 Ch_MemMove(void)
{
    int moved = 0;
    Chr *c;

    if (g_ChrMemMoveTrigger == 0) {
        return 0;
    }
    Ch_Check(g_ChrSourceFileName, 0x4ED + CHR_MOVE_LINE);
    moved = 0;
    for (c = g_ChrPool; c != g_ChrPool + g_ChrPoolCount; c++) {
        if (c->active == 0) {
            continue;
        }
        {
            u64 f = c->flags.raw;
            if (((u32)(f >> CHR_FLAG_INITIALIZING) & 1) || ((u32)(f >> CHR_FLAG_MAKING_PACKET) & 1)) {
                continue;
            }
        }
        {
            int d = Sg_MemMoveWork(&c->slots, &moved);
            if (d != 0) {
                Ch_ElemRemapping(c, d);
            }
        }
        {
            int d = Sg_MemMoveWork(&c->channels, &moved);
            if (d != 0) {
                Ch_MotionRemappingFcurve(c, d);
            }
        }
        Sg_MemMoveWork(&c->ents, &moved);
        Sg_MemMoveWork(&c->collisionWork, &moved);
        if (c->ents != 0) {
            int i;
            for (i = 0; i < c->hdr->modelCount; i++) {
                ChrEnt *e = &c->ents[i];
                Sg_MemMoveWork(&e->positions, &moved);
                Sg_MemMoveWork(&e->normals, &moved);
                Sg_MemMoveWork(&e->work0C, &moved);
            }
        }
        if (Sg_MemMoveWork(&c->work6E8, &moved) != 0) {
            Ch_TextureReMapping(c);
        }
        if (c->textureAnim != 0) {
            void *p = texanim_malloc_memory_get(c->textureAnimSlot);
            int d = Sg_MemMoveWork(&p, &moved);
            if (d != 0) {
                texanim_malloc_memory_set(c->textureAnimSlot, d);
            }
        }
        if (c->cluts != 0) {
            Sg_MemMoveWork(&c->cluts, &moved);
            Ch_ClutMapping(c, 0);
            Ch_ClutEnable(c, c->clutEnabled);
        }
        if (moved != 0) {
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_ChrMoveFmt, g_SgFrameCount, c->name, moved);
#endif
            op_mdc_mem_transfer();
            moved = 0;
            return 1;
        }
    }
    Ch_Check(g_ChrSourceFileName, 0x520 + CHR_MOVE_LINE);
    if (Ch_MemMoveEventMgrp() != 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrMoveEventFmt, g_SgFrameCount);
#endif
        return 1;
    }
    if (Sg_MemMoveWork(Sg_PLightGetPtr(), &moved) != 0) {
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrMoveLightFmt, g_SgFrameCount);
#endif
        return 1;
    }
    g_ChrMemMoveTrigger = 0;
    return 0;
}

s32 Ch_MemMove_Over(void)
{
    s32 n = 0;

    while (Ch_MemMove() != 0) {
        n++;
    }
    return n;
}

extern char g_ChrPathFmtCommonTbl[];
void Ch_RomDataReadInit(void);
void Ch_DrawInitAll(void);
void Sg_InitLight(void);
void Sg_InitCamera(void);

void Ch_InitAll(void)
{
    char buf[100];
    s32 i;

    bzero((u8 *)chrblk, 40 * sizeof(ChrParam));
    for (i = 0; i < 40; i++) {
        chrblk[i].id = -1;
    }
    Ch_RomDataReadInit();
    g_ChrPool = 0;
    g_ChrPoolCount = 0;
    g_ChrNameCount = 0;
    Ch_DrawInitAll();
    for (i = 0; i < 7; i++) {
        if (ffx_debugmode) {
            sprintf(buf, g_ChrPathFmtCommonTbl, sg_getdbname(i));
            g_ChrDbTables[i] = Sg_PcReadD(buf);
            g_ChrDbCounts[i] = (u32)Sg_PcReadGetLen() / sizeof(ChrDbEnt);
        } else {
            g_ChrDbTables[i] = 0;
            g_ChrDbCounts[i] = 0;
        }
    }
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrSizeFmt, sizeof(Chr));
#endif
    Ch_DisposeAll();
    Sg_InitLight();
    Sg_InitCamera();
}

void Ch_DrawMainSituation(int mode)
{
    Ch_SysDrawSetSituation(mode);
    Sg_MFIFOReset();
    Ch_DrawMain();
    Sg_MFIFOEnd();
    Sg_MFIFOSync();
    Ch_SysDrawSetSituation(0);
    op_gs1_transfer();
    if (Ch_TextureGetFixedUploaded()) {
        op_gs1_transfer_flush();
    }
}

void Ch_FunctionHistoryInit(void)
{
    s32 i;

    g_ChrFunctionHistoryIdx = 0;
    for (i = 0x7E; i >= 0; i--) {
        g_ChrFunctionHistory[i].name[0] = 0;
    }
}

void Ch_FunctionHistoryDump(void)
{
    int idx = g_ChrFunctionHistoryIdx - 1;
    int i;

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrHistoryTitle);
#endif
    for (i = 0; i < 0x7F; i++) {
        ChrFunctionHistory *entry = &g_ChrFunctionHistory[idx & 0x7F];
        if (entry->name[0] == 0) {
            break;
        }
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_ChrHistoryFmt, entry->arg, entry->name, Sg_GetFuncName(entry->ra));
#endif
        idx--;
    }
}

void Ch_FunctionHistoryPush(s32 *chr)
{
    s32 ra_save;

    MIPS_STORE_RA_T7(&ra_save);
    strncpy((u8 *)&g_ChrFunctionHistory[g_ChrFunctionHistoryIdx], DISC_PTR(void, chr[1]), 7);
    g_ChrFunctionHistory[g_ChrFunctionHistoryIdx].ra = ra_save;
    g_ChrFunctionHistory[g_ChrFunctionHistoryIdx].arg = g_SgFrameCount;
    g_ChrFunctionHistoryIdx = (g_ChrFunctionHistoryIdx + 1) & 0x7F;
}

void *Sg_PacketGetPtr(void)
{
    return g_SgPacketPtr;
}

s32 Sg_PacketGetSize(void)
{
    return 0x100000;
}

void Sg_InitAll(void)
{
    Sg_LoadVramResource();
    EE_T0_MODE = EE_TIMER_COUNT_HBLANK;
    EE_T1_MODE = EE_TIMER_COUNT_HBLANK;
    g_SgPacketPtr = (void *)0x1F00000;
    if (ffx_debugmode) {
        func_2026AC0();
    }
    Sg_InitFilter();
    Sg_DbInitAll();
    Sg_Dmy();
    Ch_SysSetKeepSpeed(1);
    Ch_FunctionHistoryInit();
    Ch_TextureSpecInitAll();
    Ch_DrawSetShadowMode(0);
}

u16 *AtelGetEventExpandList(s32);
void Cache_ClearCheck(void);
s32 Cache_ToTop(s32, s32);
void Ch_RegMotionToTop(void);
void Cache_SweepBGAll(void);
void Ch_RegMotionUse(void);

void Sg_EventjumpCacheChrs(void)
{
    u16 *list = AtelGetEventExpandList(0);
    s32 i;

    Cache_ClearCheck();
    for (i = list[0]; i != 0; i--) {
        Cache_ToTop(1, list[i]);
        Cache_ToTop(2, list[i]);
    }
    Ch_RegMotionToTop();
    Cache_DisposeCheck();
    Cache_SweepBGAll();
    Ch_RegMotionUse();
    for (i = list[0]; i != 0; i--) {
        Ch_DataRead(list[i]);
        ChN_ReadSystemMGRPstart(list[i], 0);
    }
    Ch_ReadSync(0);
}

void Sg_EventjumpDispose(void)
{
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrJumpDispose);
#endif
    Sg_MemSetFast(0);
    Ch_DisposeAll();
    Ch_BlkDisposeAll();
    Ch_DisposeAllMGRP();
    Sg_PLightDispose();
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrJumpDisposeDone);
#endif
}

void Sg_EventjumpInit(s32 n)
{
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrJumpInitFmt, n);
#endif
    if (n < 10) {
        n = 10;
    }
    Sg_MemSetFast(0);
    Sg_FilterReset();
    Sg_FlashReset();
    Sg_FocusReset();
    Sg_AccInit();
    Sg_EnableDrawMap(1);
    Sg_EnableDrawChr(1);
    Sg_EnableDrawMenu(1);
    Sg_EnableCalcMap(1);
    Sg_EnableCalcChr(1);
    Sg_SetMapAlphaFast(1);
    Sg_SetMovieGomiAvoid(0);
    EE_PROTO(int (*)(), Sg_PlayerSetDirFix)(0, 0); /* called without a prototype: the second 0 is an int, the callee reads a float */
    Ch_SysDrawSetSituation(0);
    EE_PROTO(int (*)(), Sg_SetSuimen)(1000000); /* DEBT(TYPE): called unprototyped in the original (the int goes in a0, the callee reads f12) */
    Sg_SetWaterLimit(1000000.0f);
    Light_Set(0, 0x53, 0x53, 0x53, 0x82, 0x4C);
    Light_Set(1, 0x37, 0x37, 0x37, 0x136, 0xE);
    Light_Set(2, 0x12, 0x12, 0xD, 0x82, 0x11C);
    Light_Set(3, 0x50, 0x5A, 0x69, 0, 0);
    Sg_SetPlayerCameraFollowBit1(1);
    Sg_GlobalInitWind();
    Ch_DrawSetShadowSemi(1);
    Ch_DrawSetShadowColor(0, 0, 0);
    Ch_DrawSetShadowDir(0xE1, 0x2D);
    Sg_IdEventInitAll();
    Sg_PlayerInitDefault();
    Sg_SetKeepFps(1);
    Sg_EventjumpCacheChrs();
    Ch_Allocate_InitAll(n);
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_ChrJumpInitDone);
#endif
}

#ifndef FFX_PARTIAL_EE
/* Ch_Allocate tests this list for flag 2 before applying the ID overrides.
 * The count is fixed and there is no sentinel. */
s16 g_ChrFlag2Ids[0x62] PAL_DATA("chr_flag2_ids") = {
    0x1003, 0x1010, 0x1011, 0x1012, 0x1013, 0x1014, 0x1015, 0x1016,
    0x1017, 0x1018, 0x1019, 0x101a, 0x101b, 0x1033, 0x1034, 0x104d,
    0x104e, 0x104f, 0x1050, 0x1051, 0x1052, 0x1053, 0x10ad, 0x10ae,
    0x10d1, 0x10db, 0x10e8, 0x10ef, 0x10f3, 0x10f5, 0x1124, 0x1127,
    0x1128, 0x1132, 0x1009, 0x100a, 0x100b, 0x100c, 0x100d, 0x100e,
    0x100f, 0x101c, 0x101d, 0x101e, 0x1027, 0x1028, 0x1029, 0x102a,
    0x102b, 0x1037, 0x1038, 0x1039, 0x103b, 0x103c, 0x103d, 0x103e,
    0x103f, 0x1044, 0x1045, 0x1046, 0x1047, 0x1048, 0x1049, 0x104a,
    0x104b, 0x104c, 0x1097, 0x109b, 0x109c, 0x10dd, 0x10e7, 0x10e9,
    0x10ea, 0x1126, 0x1129, 0x112e, 0x112f, 0x1023, 0x1024, 0x1025,
    0x1026, 0x10e1, 0x10f2, 0x10f7, 0x101f, 0x1020, 0x1021, 0x1022,
    0x1001, 0x1002, 0x1004, 0x1005, 0x103a, 0x1073, 0x1074, 0x301a,
    0x301b, 0x301c
};

/* Row zero supplies both defaults when no character ID matches. */
RecC_3005C8 g_ChrIdFloats[13] PAL_DATA("chr_id_floats") = {
    { -1, 1.0f, 0.5f },
    { 2, 1.0f, 0.2f },
    { 6, 1.6f, 0.15f },
    { 7, 1.0f, 0.3f },
    { 41, 1.0f, 0.2f },
    { 43, 1.0f, 0.05f },
    { 44, 1.0f, 0.1f },
    { 45, 1.0f, 0.1f },
    { 121, 1.0f, 0.05f },
    { 122, 1.0f, 0.1f },
    { 102, 1.0f, 0.1f },
    { 106, 1.6f, 0.1f },
    { 107, 1.0f, 0.3f }
};

/* Ch_InitAll clears all forty shared model blocks and resets the
 * separately allocated character pool. */
Chr *g_ChrPool PAL_DATA("chr_pool") = 0;
s32 g_ChrPoolCount PAL_DATA("chr_pool_count") = 0;
ChrParam chrblk[40] PAL_DATA("chr_blocks") = { 0 };

/* Sg_InitAll resets the packet workspace to the last MiB of EE RAM. */
void *g_SgPacketPtr PAL_DATA("sg_packet_ptr") = (void *)0x1F00000;
#endif
