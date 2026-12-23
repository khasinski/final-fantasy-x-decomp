/* tu_000 0x1008d8-0x103c28: low; chr (config/tu_map.tsv) */
/* Module guess: src/chr/chr.c (character/entity object code; the 0x840-byte Chr pool
 * g_ChrPool/g_ChrPoolCount, 64-bit flag word at +0x1A0). Chunks up to c_126830 are mostly
 * its accessors, the resource cache table (g_CacheHandleList) and a small command stream. */
#include "common.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"

extern char g_ChrFmtElem[];
extern char g_ChrFmtFcv[];
extern char g_ChrFmtMdl[];
extern char g_ChrFmtCollision[];
void func_00100108(void *);
void *SgRealloc(void *a, s32 b);

void SG_InitBones(Chr *chr)
{
    char buf[0x20];
    ChrHdr *hdr = chr->hdr;
    s32 i;

    chr->slots = user_malloc(hdr->boneCount * sizeof(ChrSlot), 6, g_ChrEmptyString, 0xE1);
    func_002F0008(buf, g_ChrFmtElem, chr->name);
    Sg_MemSetStr(chr->slots, buf, -1);
    Sg_MemSetType(chr->slots, 1);
    CALL_func_002ED0E0_INT(chr->slots, hdr->boneCount * sizeof(ChrSlot));

    chr->channels = user_malloc(hdr->boneCount * 9 * sizeof(ChrFcurve), 6, g_ChrEmptyString, 0xE7);
    func_002F0008(buf, g_ChrFmtFcv, chr->name);
    Sg_MemSetStr(chr->channels, buf, -1);
    Sg_MemSetType(chr->channels, 1);
    func_002ED0E0((u8 *)chr->channels, hdr->boneCount * 9 * sizeof(ChrFcurve));

    chr->ents = user_malloc(hdr->modelCount * sizeof(ChrEnt), 6, g_ChrEmptyString, 0xED);
    func_002F0008(buf, g_ChrFmtMdl, chr->name);
    Sg_MemSetStr(chr->ents, buf, -1);
    Sg_MemSetType(chr->ents, 1);
    CALL_func_002ED0E0_INT(chr->ents, hdr->modelCount * sizeof(ChrEnt));

    if (hdr->collisionCount != 0) {
        chr->collisionWork = user_malloc(hdr->collisionCount * 0x60, 6, g_ChrEmptyString, 0xF4);
        func_002F0008(buf, g_ChrFmtCollision, chr->name);
        Sg_MemSetStr(chr->collisionWork, buf, -1);
        Sg_MemSetType(chr->collisionWork, 1);
        CALL_func_002ED0E0_INT(chr->collisionWork, hdr->collisionCount * 0x30);
    }

    for (i = 0; i < hdr->boneCount; i++) {
        func_00100108(&chr->slots[i]);
    }
    func_00100108(&chr->rootBone);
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
        while (rx > 3.141592f) {
            rx -= 6.283184f;
        }
        while (rx < -3.141592f) {
            rx += 6.283184f;
        }
        b->rotation[0] = rx;

        ry = ((float)bi->rotY / 100.0f) * 3.141592f / 180.0f;
        while (ry > 3.141592f) {
            ry -= 6.283184f;
        }
        while (ry < -3.141592f) {
            ry += 6.283184f;
        }
        b->rotation[1] = ry;

        rz = ((float)bi->rotZ / 100.0f) * 3.141592f / 180.0f;
        while (rz > 3.141592f) {
            rz -= 6.283184f;
        }
        while (rz < -3.141592f) {
            rz += 6.283184f;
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

        p->data = res = func_00100178(i, hdr->models, hdr->version);
        p->alpha = 1.0f;
        flag = FLAGS_BIT(chr, 21);
        if (res->h18 != 0) {
            flag |= 1;
        }
        FLAGS_SET(chr, 21, flag);
    }
    Ch_ModelCreatePacket(chr);
}

void func_001001B8(ChrHdr *hdr);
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
                    func_001001B8(DISC_PTR(ChrHdr, arc->entries[0].address));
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
    u8 mouthAxis;
    u8 mouthReverse;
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
    u32 p10;
    s32 pad14;
    u32 p18;
    union { u32 w; } w1C; /* a union member, so the EE compiler reads it after earlier stores through pointers */
    u8 pad20[0x10];
    u32 p30;
    u32 w34;
    u8 pad38[0x20];
    u32 p58; /* CbParamData */
    s32 pad5C;
    u32 p60;
} CbArcHdr;

void Ch_CbArcMapping(ChrParam *r, ParamTbl *arc_in)
{
    CbArcHdr *arc = (CbArcHdr *)arc_in;

    Ch_ArcMapping(arc_in);
    r->textures = DISC_PTR(ChrParamSub, arc->p18);
    r->hdr = DISC_PTR(ChrHdr, arc->p10);
    r->w18 = arc->w1C.w;
    r->tbl6C = arc_in;
    r->boneRemapCount = arc->w34;
    r->boneRemaps = DISC_PTR(u32, arc->p30);
    if (arc->count < 11) {
        r->effectSource = 0;
    } else {
        r->effectSource = DISC_PTR(u8, arc->p60);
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
        CbParamData *pa = DISC_PTR(CbParamData, arc->p58);

        r->dataScale = pa->dataScale;
        r->version = pa->version;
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
    CALL_func_002ED0E0_INT((u8 *)r, sizeof(ChrParam));
    r->id = id;
    r->identity.flagsWord |= 1;
    Ch_CbArcMapping(r, arc);
    if (r->effectSource != 0) {
        s32 size = Sg_MemGetSize((u8 *)arc) - (r->effectSource - (u8 *)arc);

        r->effectSize = size;
        r->residentEffect = user_malloc(size, 6, g_ChrEmptyString, 0x19E);
        func_002F0008(g_SgStringWorkBuf, g_ChrFmtEffectData, ch_create_chrname(id));
        Sg_MemSetStr(r->residentEffect, g_SgStringWorkBuf, -1);
        Sg_MemSetType(r->residentEffect, 5);
        func_002EEF1C(r->residentEffect, r->effectSource, r->effectSize);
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
    CALL_func_002ED0E0_INT((u8 *)r, sizeof(ChrParam));
    r->id = id;
    r->hdr = hdr;
    func_001001B8(hdr);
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
        if (func_002F05E8(g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_NAME], s2) == 0 &&
            func_002F05E8(g_ChrNameTable[i * CHR_NAME_STRIDE + CHR_SECTION], s4) == 0) {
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
    char s30[0x50];
} ChrDbEnt;

extern char g_ChrPathFmtProt[];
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
    char buf0[0x100];
    char buf1[0x40];
    ChrParam *r;
    void *p;
    ChrParamSub *tex;
    char *name;
    char *sec;
    char *tag;

    r = Ch_BlkGetHandleFast(id);
    if (r != 0) {
        return r;
    }
    {
        ChrDbEnt *found = 0;
        s32 idx;
        if ((id & 0xF000) == 0xF000) {
        register char *fmt __asm__("$5"); /* DEBT(REG): Select the format in a1 before the shared formatting call. */
        register char *arg2 __asm__("$6"); /* DEBT(REG): Keep the first path component in a2 at the branch join. */
        register char *arg3 __asm__("$7"); /* DEBT(REG): Keep the second path component in a3 at the branch join. */
        idx = id & 0xFFF;
        name = g_ChrNameTable[idx * CHR_NAME_STRIDE];
        sec = g_ChrNameTable[idx * CHR_NAME_STRIDE + CHR_SECTION];
        func_002F0008(buf1, g_ChrPathFmtProt, sec, name);
        tag = g_ChrViewerName;
        func_002F0008(buf0, g_ChrFmtMdlChrFile, buf1, name);
        p = Sg_PcRead(buf0);
        if (p != 0) {
            r = Ch_BlkAllocate(id, p);
            r->tag = tag;
            r->identity.flagsWord |= 2;
            func_002F0008(buf0, g_ChrFmtTexFile, buf1, name);
            Sg_MemSetAlign(0x80);
            tex = Sg_PcRead(buf0);
            if (tex != 0) {
                register s32 f __asm__("$3"); /* DEBT(REG): Load the flag word in v1 before assigning the texture pointer. */
                Sg_MemSetStr(tex, buf0, -1);
                Ch_TexDataMapping(tex);
                f = r->identity.flagsWord;
                r->textures = tex;
                r->identity.flagsWord = f | 4;
            }
            func_002F072C((char *)r->motionName, buf1);
            func_002F072C(r->identity.text.name, name);
            func_002F072C(r->identity.text.section, sec);
            fmt = g_ChrFmtViewChrData;
            arg2 = r->identity.text.section;
            arg3 = r->identity.text.name;
        } else {
            func_002F0008(buf0, g_ChrFmtMdlMdlFile, buf1, name);
            p = Sg_PcRead(buf0);
            if (p == 0) {
                return 0;
            }
            Sg_MemSetStr(p, buf0, -1);
            func_002F0008(buf0, g_ChrFmtTexFile, buf1, name);
            Sg_MemSetAlign(0x80);
            tex = Sg_PcRead(buf0);
            Sg_MemSetStr(tex, buf0, -1);
            Ch_TexDataMapping(tex);
            r = Ch_BlkNew(id, p, tex);
            r->tag = tag;
            func_002F072C((char *)r->motionName, buf1);
            func_002F072C(r->identity.text.name, name);
            func_002F072C(r->identity.text.section, sec);
            Chb_AttachMotionTBL_OLD(r);
            fmt = g_ChrFmtMdlData;
            arg2 = sec;
            arg3 = name;
        }
        func_002F0008(buf0, fmt, arg2, arg3);
        Sg_MemSetStr(p, buf0, -1);
        return r;
    } else {
        if (ffx_debugmode != 0) {
            s32 grp = id >> 12;
            s32 i;
            idx = id & 0xFFF;
            for (i = 0; i < g_ChrDbCounts[grp]; i++) {
                if (g_ChrDbTables[grp][i].id == idx) {
                    found = &g_ChrDbTables[grp][i];
                }
            }
            if (found == 0) {
                return 0;
            }
            tag = found->s30;
        } else {
            tag = g_ChrEmptyString;
        }
        name = ch_create_name(id);
        sec = ch_create_section(id);
        p = Cache_Exist3(1, id);
        if (p == 0) {
            Ch_DataRead(id);
            Ch_ReadSync(0);
            p = Cache_Exist3(1, id);
            if (p == 0) {
                return 0;
            }
        }
        if (Cache_CheckYet(1, id) == 1) {
            Ch_ReadSync(0);
        }
        Cache_Use(1, id);
        r = Ch_BlkAllocate(id, p);
        r->tag = tag;
        if (ffx_debugmode != 0) {
            func_002F0008(buf1, g_ChrPathFmtData, sec, name);
            func_002F072C((char *)r->motionName, buf1);
        } else {
            r->motionName[0] = g_ChrEmptyString[0];
        }
        func_002F072C(r->identity.text.name, ch_create_name(id));
        func_002F072C(r->identity.text.section, ch_create_section(id));
        return r;
    }
    }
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
                user_free(r->residentEffect, 6);
                r->residentEffect = 0;
            }
        } else {
            user_free(r->hdr, 6);
            user_free(r->textures, 6);
            user_free(r->p10C, 6);
            user_free(r->p108, 6);
        }
        if ((r->identity.flagsWord & 3) == 3) {
            user_free(r->tbl6C, 6);
            if (r->identity.flagsWord & 4) {
                user_free(r->textures, 6);
            }
        }
        user_free(r->work11C, 6);
        user_free(r->work68, 6);
        user_free(r->viewer.clip.samples, 6);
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

    if (Ch_HandleFromId(id) != 0) {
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

void Ch_ReadMotionViewer(Chr *chr, char *a1, char *a2, char *a3)
{
    char buf[0x80];
    ChrParam *blk;
    ChrViewerSlot *slot;
    u16 *p;
    s32 id;
    s32 i;
    u32 *tbl;
    char *a2_r = a2;
    register char *a3_r __asm__("$19") = a3; /* DEBT(REG): Preserve the final path argument in s3 across file setup. */

    chr->flags.raw &= ~(1ULL << 31);
    blk = chr->param;
    if (blk->isFallback != 0) {
        return;
    }
    if ((chr->id & 0xF000) == 0xF000) {
        func_002F0008(buf, g_ChrFmtAnmFile, blk->motionName);
    } else {
        func_002F0008(buf, g_ChrPathFmtAnmFile, a1, a2_r, a3_r);
    }
    p = Sg_PcRead(buf);
    if (p == 0) {
        return;
    }
    slot = &blk->viewer;
    if (slot->clip.samples != 0) {
        user_free(slot->clip.samples, 6);
        slot->clip.samples = 0;
    }
    slot->clip.samples = (s16 *)p;
    slot->name = Sg_StrDup(a3_r);
    if (p[4] < 2) {
        u16 h = p[0];
        u64 bit31 = 1ULL << 31;
        u16 c256 = 0x100;
        chr->motionFrame = 0;
        slot->clip.frameCount = h;
        chr->frameStep = c256;
        chr->flags.raw |= bit31;
    } else {
        Ch_SetMotionSeq(chr, slot->clip.samples, 0, 0, -1);
    }
    id = (sg_getdbnum(a2_r[0]) << 12) | func_002ED098(a2_r + 1);
    chr->boneRemap = 0;
    tbl = blk->boneRemaps;
    if (tbl != 0) {
        for (i = 0; i < blk->boneRemapCount; i++) {
            if ((s16)DISC_PTR(ChrBoneRemap, tbl[i])->group == id) {
                chr->boneRemap = DISC_PTR(ChrBoneRemap, tbl[i]);
                break;
            }
        }
    }
    {
        u64 f = chr->flags.raw | 0x40;
        s16 four = 4;
        chr->motionClip = &slot->clip;
        chr->hokanFrames = four;
        chr->flags.raw = f;
    }
}

void Ch_ChrMemHeapSet(void)
{
    void *h = user_malloc(0x1000, 6, g_ChrEmptyString, 0x31A);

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
        user_free(g_ChrPool, 6);
        g_ChrPool = 0;
        g_ChrPoolCount = 0;
    }
}

void Ch_Allocate_InitAll(int n)
{
    s32 i;

    g_ChrAllocateErr = 0;
    g_ChrPoolCount = n;
    g_ChrPool = user_malloc(n * 0x1080, 6, g_ChrEmptyString, 0x332);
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

    COPY_FLAG_LO(dst, src, 0);
    COPY_FLAG_LO(dst, src, 1);
    COPY_FLAG_LO(dst, src, 2);
    COPY_FLAG_LO(dst, src, 6);
    COPY_FLAG_LO(dst, src, 7);
    COPY_FLAG_LO(dst, src, 8);
    COPY_FLAG_LO(dst, src, 11);
    COPY_FLAG_LO(dst, src, 18);
    COPY_FLAG_LO(dst, src, 19);
    COPY_FLAG_LO(dst, src, 20);
    COPY_FLAG_LO(dst, src, 21);
    COPY_FLAG_LO(dst, src, 22);
    COPY_FLAG_LO(dst, src, 29);
    COPY_FLAG_LO(dst, src, 30);
    COPY_FLAG_LO(dst, src, 31);
    COPY_FLAG_HI(dst, src, 33);
    COPY_FLAG_HI(dst, src, 34);
    COPY_FLAG_HI(dst, src, 35);
    COPY_FLAG_HI(dst, src, 39);
    COPY_FLAG_HI(dst, src, 40);
    dst->flags.raw = (dst->flags.raw & ~(1ULL << 41)) | ((s64)(((s32)((u64)src->flags.raw >> 41)) & 1) << 41);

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
    dst->f508 = src->f508;
    dst->weight = src->weight;
    dst->f820 = src->f820;
    dst->f824 = src->f824;
    dst->u828.s.f828 = src->u828.s.f828;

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

/* DEBT(CAST) */
void Ch_CbMapping(Chr *chr, ChrParam *blk)
{
    s32 i;
    ChrHdr *hdr;
    char *name = blk->identity.text.name;

    hdr = blk->hdr;
    chr->id = (u16)blk->id;
    chr->name = name;
    chr->hdr = hdr;
    if (chr->ents != 0) {
        for (i = 0; i < hdr->modelCount; i++) {
            chr->ents[i].data = func_00100178(i, hdr->models, hdr->version);
        }
    }
}

typedef struct {
    s32 id;
    float f4;
    float f8;
} RecC_3005C8;

extern s16 D_00300500[0x62];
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

Chr *Ch_Allocate(s32 id)
{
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
    func_002EF0D0(chr, 0, sizeof(Chr));
    chr->param = blk;
    chr->active = 1;
    Ch_CbMapping(chr, blk);
    *(volatile s32 *)&chr->bindTargetId = -1;
    *(volatile s32 *)&chr->w7F0 = -1;
    *(volatile s32 *)&chr->eventCharId = -1;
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
    Cache_SetLock(1, id, 1);
    {
        register u64 f __asm__("$3") = chr->flags.raw; /* DEBT(REG): update bit 42 in v1 across character initialization */
        f |= (1ULL << 42);
        chr->flags.raw = f;
    }
    SG_InitBones(chr);
    Ch_TextureSetup(chr);
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    op_et_monster_init(chr, id);
    Ch_EffectSetEffectLevel(chr, 1);
    Cache_SetLock(1, id, 0);
    chr->flags.raw &= ~(1ULL << 42);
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
        chr->flags.raw |= 0x40;
        break;
    }
    Ch_MouthInit(chr);
    Ch_CalcElement(chr);
    Ch_OptposCalc(chr);
    Ch_NeckInit(chr);
    Ch_ClothReset(chr);
    Ch_ClothSetFast(chr);
    {
        s16 *p = D_00300500;
        u32 k;
        for (i = 0; (u32)i < 0x62; i++, p++) {
            if (chr->id == *p) {
                chr->flags.raw |= 2;
            }
        }
        chr->f820 = g_ChrIdFloats[0].f4;
        chr->f824 = g_ChrIdFloats[0].f8;
        for (k = 1; k < 13; k++) {
            if (chr->id == g_ChrIdFloats[k].id) {
                chr->f820 = g_ChrIdFloats[k].f4;
                chr->f824 = g_ChrIdFloats[k].f8;
            }
        }
    }
    switch (chr->id) {
    case 0x1088:
    case 0x1089:
    case 0x108C:
        chr->flags.raw |= (1ULL << 39);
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
        chr->flags.raw |= (1ULL << 41);
        break;
    }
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
            user_free(entry->normals, 6);
            user_free(entry->positions, 6);
            user_free(entry->work0C, 6);
        }
        if (chr->textureAnim != 0) {
            chr_texanim_del(chr->textureAnimSlot);
        }
        user_free(chr->slots, 6);
        user_free(chr->ents, 6);
        user_free(chr->channels, 6);
        user_free(chr->work6E8, 6);
        user_free(chr->collisionWork, 6);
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
    Ch_Check(g_ChrSourceFileName, 0x4ED);
    moved = 0;
    for (c = g_ChrPool; c != g_ChrPool + g_ChrPoolCount; c++) {
        if (c->active == 0) {
            continue;
        }
        {
            u64 f = c->flags.raw;
            if (((u32)(f >> 42) & 1) || ((u32)(f >> 43) & 1)) {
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
            op_mdc_mem_transfer();
            moved = 0;
            return 1;
        }
    }
    Ch_Check(g_ChrSourceFileName, 0x520);
    if (Ch_MemMoveEventMgrp() != 0) {
        return 1;
    }
    if (Sg_MemMoveWork(Sg_PLightGetPtr(), &moved) != 0) {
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

    func_002ED0E0((u8 *)chrblk, 40 * sizeof(ChrParam));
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
            func_002F0008(buf, g_ChrPathFmtCommonTbl, sg_getdbname(i));
            g_ChrDbTables[i] = Sg_PcReadD(buf);
            g_ChrDbCounts[i] = (u32)Sg_PcReadGetLen() / sizeof(ChrDbEnt);
        } else {
            g_ChrDbTables[i] = 0;
            g_ChrDbCounts[i] = 0;
        }
    }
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

    for (i = 0; i < 0x7F; i++) {
        if (g_ChrFunctionHistory[idx & 0x7F].name[0] == 0) {
            break;
        }
        idx--;
    }
}

void Ch_FunctionHistoryPush(s32 *a0)
{
    s32 ra_save;

    {
        register void *t7 __asm__("$15"); /* DEBT(REG): Pass the return-address slot in t7 to MIPS_STORE_RA. */
        __asm__(""); /* DEBT(ORDER): prevent move t7,sp hoisting into prologue */
        t7 = &ra_save;
        MIPS_STORE_RA(t7);
    }
    func_002F0C10((u8 *)&g_ChrFunctionHistory[g_ChrFunctionHistoryIdx], DISC_PTR(void, a0[1]), 7);
    g_ChrFunctionHistory[g_ChrFunctionHistoryIdx].ra = ra_save;
    g_ChrFunctionHistory[g_ChrFunctionHistoryIdx].arg = D_00307F2C;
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
    *(volatile u32 *)0x10000010 = 0x83; /* EE timer 0 mode register */
    *(volatile u32 *)0x10000810 = 0x83; /* EE timer 1 mode register */
    g_SgPacketPtr = (void *)0x1F00000;
    if (ffx_debugmode) {
        func_2026AC0();
    }
    Sg_InitFilter();
    Sg_DbInitAll();
    func_0011ECC8();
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
    Sg_MemSetFast(0);
    Ch_DisposeAll();
    Ch_BlkDisposeAll();
    Ch_DisposeAllMGRP();
    Sg_PLightDispose();
}

/* DEBT(TYPE): The original call passes 1000000 in a0. The callee reads f12. */

void Sg_EventjumpInit(s32 n)
{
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
    EE_PROTO(int (*)(), Sg_PlayerSetDirFix)(0, 0);
    Ch_SysDrawSetSituation(0);
    EE_PROTO(void (*)(s32), Sg_SetSuimen)(1000000);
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
}
