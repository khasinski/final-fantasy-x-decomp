/* tu_167 0x19d688-0x19f190: medium; rcdtRsd2 (config/tu_map.tsv) */
/* The data parser of the rc module and the loader for RSD models. The parser reads a data block as binary values or
 * as text tokens; the background loader (rcbgLoad.c, rcbgMain.c) uses its binary mode for the map data. The RSD
 * loader reads the text files of a model: vertices, normals and polygons from the ply file, colors and texture
 * coordinates from the mat or ma2 file. Nothing in the game calls the RSD loader. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"

void rcdtParseDelete(RcdtParse *p)
{
    rcdtParseFini(p);
    _rcFree(p);
}

void rcdtParseInit(RcdtParse *cs) {
    cs->buf = 0;
    cs->cur = 0;
    cs->mode = 0;
    rcdtParseInitSeparators(cs);
}

void rcdtParseFini(RcdtParse *p) {
}

void rcdtParseSet(RcdtParse *cs, RcdtChunk *p)
{
    cs->buf = p;
    cs->cur = rcdtChunkGetBegin(p);
}

void rcdtParseAddSeparators(RcdtParse *cs, const u8 *chars)
{
    int i;
    int n;

    n = strlen(chars);
    for (i = 0; i < n; i++) {
        cs->delim[chars[i]] = 1;
    }
}

void rcdtParseInitSeparators(RcdtParse *cs)
{
    s8 *q;
    int i;

    memset(cs->delim, 0, 0x80);
    q = &cs->delim[0x20];
    for (i = 0x20; i >= 0; i--) {
        *q-- = 1;
    }
}

/* Binary mode (r->mode == 0) reads host-endian values straight from the byte cursor r->cur. */
u8 *rcdtParseGetBegin(RcdtParse *r)
{
    return rcdtChunkGetBegin(r->buf);
}

u8 *rcdtChunkHandleGetEnd(RcdtParse *r) {
    return rcdtChunkGetEnd(r->buf);
}

int rcdtParseIsEmpty(RcdtParse *r) {
    int res = 0;

    if (r->buf == 0 || rcdtChunkIsEmpty(r->buf) != 0) {
        res = 1;
    }
    return res;
}

int rcdtParseIsEnd(RcdtParse *r)
{
    return r->cur >= rcdtChunkHandleGetEnd(r);
}

void rcdtParseAdvance(RcdtParse *r, int n)
{
    r->cur += n;
}

void rcdtParseSeekChar(RcdtParse *r, char c)
{
    r->cur = rcdtParseFindChar(r, c);
}

void rcdtParseNextToken(RcdtParse *r)
{
    r->cur = rcdtParseSkipToken(r);
    r->cur = rcdtParseSkipSeparators(r);
}

void rcdtParseSkipLine(RcdtParse *r)
{
    rcdtParseSeekChar(r, '\n');
    r->cur++;
}

void rcdtParseAdvanceLine(RcdtParse *r)
{
    rcdtParseSkipLine(r);
    r->cur = rcdtParseSkipSeparators(r);
}

void rcdtParseSkipBracket(RcdtParse *r)
{
    u8 *p;
    u8 open;
    u8 close;
    int depth;

    p = r->cur;
    if (*p == '(' || *p == '{' || *p == '[') {
        open = *p++;
        if (open == '(') {
            close = ')';
        } else {
            close = open + 2;
        }
        depth = 1;
        do {
            if (*p == open) {
                depth++;
            }
            if (*p == close) {
                depth--;
            }
            p++;
        } while (depth > 0);
        r->cur = p;
        r->cur = rcdtParseSkipSeparators(r);
    }
}

void rcdtParseSetPos(RcdtParse *r, int n)
{
    r->cur = rcdtParseGetBegin(r) + n;
}

int rcdtParseGetOffset(RcdtParse *r)
{
    return r->cur - rcdtParseGetBegin(r);
}

u8 *rcdtParseSkipSeparators(RcdtParse *r)
{
    u8 *p;

    p = r->cur;
    while (r->delim[*p] != 0 && p < rcdtChunkHandleGetEnd(r)) {
        p++;
    }
    return p;
}

u8 *rcdtParseSkipToken(RcdtParse *r)
{
    u8 *p;

    p = r->cur;
    while (r->delim[*p] == 0 && p < rcdtChunkHandleGetEnd(r)) {
        p++;
    }
    return p;
}

u8 *rcdtParseFindChar(RcdtParse *r, char c)
{
    u8 *p;

    p = r->cur;
    while (*p != c && p < rcdtChunkHandleGetEnd(r)) {
        p++;
    }
    return p;
}

int rcdtParseTokenLen(RcdtParse *r)
{
    return rcdtParseSkipToken(r) - r->cur;
}

float rcdtParseGetFloat(RcdtParse *r)
{
    float f;

    if (r->mode == 0) {
        f = *(float *)r->cur;
        rcdtParseAdvance(r, 4);
        return f;
    }
    f = (float)atof(r->cur);
    rcdtParseNextToken(r);
    return f;
}

float rcdtParsePeekTextFloat(RcdtParse *r)
{
    return (float)atof(r->cur);
}

s64 rcdtParseGetLong(RcdtParse *r)
{
    s64 d;

    if (r->mode == 0) {
        d = *(s64 *)r->cur;
        rcdtParseAdvance(r, 8);
        return d;
    }
    d = atol(r->cur);
    rcdtParseNextToken(r);
    return d;
}

int rcdtParseGetInt(RcdtParse *r)
{
    int v;

    if (r->mode == 0) {
        v = *(int *)r->cur;
        rcdtParseAdvance(r, 4);
        return v;
    }
    v = atoi(r->cur);
    rcdtParseNextToken(r);
    return v;
}

int rcdtParsePeekTextInt(RcdtParse *r)
{
    return atoi(r->cur);
}

int rcdtParseGetBinInt(RcdtParse *r)
{
    int v;

    v = *(int *)r->cur;
    rcdtParseAdvance(r, 4);
    return v;
}

int rcdtParseGetBinShort(RcdtParse *r)
{
    int v;

    v = *(u16 *)r->cur;
    rcdtParseAdvance(r, 2);
    return v;
}

int rcdtParseGetBinByte(RcdtParse *r)
{
    int v;

    v = *r->cur;
    rcdtParseAdvance(r, 1);
    return v;
}

int rcdtParseGetText(RcdtParse *r, u8 *buf)
{
    int n;

    n = rcdtParseTokenLenText(r);
    if (n > 0) {
        strncpy(buf, r->cur, n);
        buf[n] = 0;
        rcdtParseNextToken(r);
    }
    return n;
}

int rcdtParseTokenLenText(RcdtParse *r)
{
    int n;

    n = 0;
    if (r->mode == 1) {
        n = rcdtParseSkipToken(r) - r->cur;
    }
    return n;
}

void rcdtParseGetBin(RcdtParse *r, void *dst, s32 n) {
    memcpy(dst, r->cur, n);
    rcdtParseAdvance(r, n);
}

float rcdtParseGetFloatBE(RcdtParse *r) {
    u32 u;
    V2Word w;

    u = *(u32 *)r->cur;
    rcdtParseAdvance(r, 4);
    w.u = (u << 0x18) | ((u >> 0x18) | (((u >> 8) & 0xFF00) | ((u & 0xFF00) << 8)));
    return w.f;
}

s64 rcdtParseGetIntBEAsLong(RcdtParse *r) {
    u32 w;

    w = *(u32 *)r->cur;
    rcdtParseAdvance(r, 4);
    w = (w << 0x18) | ((w >> 0x18) | (((w >> 8) & 0xFF00) | ((w & 0xFF00) << 8)));
    return *(s64 *)&w;
}

u32 rcdtParseGetIntBE(RcdtParse *r) {
    u32 temp_16 = *(u32 *)r->cur;
    rcdtParseAdvance(r, 4);
    return (temp_16 << 0x18) | ((temp_16 >> 0x18) | (((temp_16 >> 8) & 0xFF00) | ((temp_16 & 0xFF00) << 8)));
}

s32 rcdtParseGetShortBE(RcdtParse *r) {
    u16 temp_16;

    temp_16 = *(u16 *)r->cur;
    rcdtParseAdvance(r, 2);
    return ((temp_16 >> 8) | (temp_16 << 8)) & 0xFFFF;
}

int rcdtParseGetTokenNo(RcdtParse *r, u8 **names)
{
    int ret;
    int len;
    int i;

    ret = -1;
    if (r->delim[*r->cur] != 0) {
        r->cur = rcdtParseSkipSeparators(r);
    }
    len = rcdtParseTokenLen(r);
    if (len > 0) {
        for (i = 0; names[i] != 0; i++) {
            if (len == strlen(names[i]) && strncasecmp(r->cur, names[i], len) == 0) {
                ret = i;
                break;
            }
        }
        rcdtParseNextToken(r);
    }
    return ret;
}

RcdtChunk *rcdtParseGetChunk(RcdtParse *r)
{
    return r->buf;
}

u8 *rcdtParseGetPos(RcdtParse *r)
{
    return r->cur;
}

void rcdtParseSetMode(RcdtParse *r, int mode) {
    r->mode = mode;
}

int rcdtParseGetMode(RcdtParse *r) {
    return r->mode;
}

void *rcdtRsd2New(void) {
    void *p = _rcAlloc(0x20, g_RcdtSrcFileName, 0x1C);

    rcdtRsd2Init(p);
    return p;
}

void rcdtRsd2Delete(void *p) {
    rcdtRsd2Fini(p);
    _rcFree(p);
}

void rcdtRsd2Init(RsdData *p) {
    memset(p, 0, 0x20);
}

void rcdtRsd2Fini(RsdData *d) {
    int i;

    if (d->vtx != 0) {
        _rcFree(d->vtx);
        d->vtx = 0;
    }
    if (d->nrm != 0) {
        _rcFree(d->nrm);
        d->nrm = 0;
    }
    if (d->prim != 0) {
        _rcFree(d->prim);
        d->prim = 0;
    }
    for (i = 0; i < d->count; i++) {
        if (d->names[i] != 0) {
            _rcFree(d->names[i]);
            d->names[i] = 0;
        }
    }
    if (d->names != 0) {
        _rcFree(d->names);
        d->names = 0;
    }
}

int rcdtRsdLoad(RsdData *d, char *file) {
    u8 *keys[7];
    char dir[0x100];
    char path[0x100];
    char name[0x100];
    RcdtChunk *blk;
    RcdtParse *rd;
    char *s;
    int n;

    __builtin_memcpy(keys, g_RcdtRsdKeys, sizeof(keys));
    strcpy(dir, file);
    s = strrchr(dir, '/');
    if (s != 0) {
        s[1] = 0;
    }
    blk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(blk, file) == 0) {
        if (blk != 0) {
            rcdtChunkDelete(blk);
        }
        rcPrint(g_RcdtErrorFmt, g_RcdtSrcFileName, 96);
        rcPrint(g_RcdtRsdNotFoundMsg);
        return 0;
    }
    rd = rcdtParseNew();
    rcdtParseSet(rd, blk);
    rcdtParseSetMode(rd, 1);
    rcdtParseAddSeparators(rd, (u8 *)g_RcdtRsdSeparators);
    while (!rcdtParseIsEnd(rd)) {
        if (*rd->cur == '@' || *rd->cur == '#') {
            rcdtParseAdvanceLine(rd);
            continue;
        }
        switch (rcdtParseGetTokenNo(rd, keys)) {
        case 0:
            rcdtParseGetText(rd, (u8 *)name);
            yiStrToLower(name);
            strcpy(path, dir);
            strcat(path, name);
            rcdtRsdLoad_LoadPly(d, path);
            break;
        case 1:
            rcdtParseGetText(rd, (u8 *)name);
            yiStrToLower(name);
            strcpy(path, dir);
            strcat(path, name);
            rcdtRsdLoad_LoadMat(d, path);
            break;
        case 2:
            rcdtParseGetText(rd, (u8 *)name);
            yiStrToLower(name);
            break;
        case 3:
            n = rcdtParseGetInt(rd);
            if (n > 0) {
                d->names = _rcAlloc(n * 4, g_RcdtSrcFileName, 139);
            }
            break;
        case 4:
            n = rcdtParseGetInt(rd);
            d->names[n] = _rcAlloc(rcdtParseTokenLenText(rd) + 1, g_RcdtSrcFileName, 146);
            rcdtParseGetText(rd, (u8 *)d->names[n]);
            break;
        case 5:
            rcdtParseGetText(rd, (u8 *)name);
            break;
        }
    }
    if (rd != 0) {
        rcdtParseDelete(rd);
    }
    if (blk != 0) {
        rcdtChunkDelete(blk);
    }
    return 1;
}

void rcdtRsdLoad_LoadPly(RsdData *d, char *file) {
    RcdtChunk *blk;
    RcdtParse *rd;
    Vec4 *v;
    RsdPrim *p;
    int i;
    int j;

    blk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(blk, file) == 0) {
        if (blk != 0) {
            rcdtChunkDelete(blk);
        }
        rcPrint(g_RcdtErrorFmt, g_RcdtSrcFileName, 180);
        rcPrint(g_RcdtRsdLoadPlyNotFoundMsg);
        return;
    }
    rd = rcdtParseNew();
    rcdtParseSet(rd, blk);
    rcdtParseSetMode(rd, 1);
    while (*rd->cur == '@' || *rd->cur == '#') {
        rcdtParseAdvanceLine(rd);
    }
    d->nvtx = rcdtParseGetInt(rd);
    d->nnrm = rcdtParseGetInt(rd);
    d->nprim = rcdtParseGetInt(rd);
    rcdtParseAdvanceLine(rd);
    v = d->vtx = _rcAlloc(d->nvtx * sizeof(Vec4), g_RcdtSrcFileName, 200);
    for (i = 0; i < d->nvtx; i++) {
        v->x = rcdtParseGetFloat(rd);
        v->y = rcdtParseGetFloat(rd);
        v->z = rcdtParseGetFloat(rd);
        v->w = 1.0f;
        v++;
    }
    rcdtParseAdvanceLine(rd);
    v = d->nrm = _rcAlloc(d->nnrm * sizeof(Vec4), g_RcdtSrcFileName, 214);
    for (i = 0; i < d->nnrm; i++) {
        v->x = rcdtParseGetFloat(rd);
        v->y = rcdtParseGetFloat(rd);
        v->z = rcdtParseGetFloat(rd);
        v->w = 1.0f;
        v++;
    }
    rcdtParseAdvanceLine(rd);
    d->prim = _rcAlloc(d->nprim * sizeof(RsdPrim), g_RcdtSrcFileName, 227);
    memset(d->prim, 0, d->nprim * sizeof(RsdPrim));
    p = d->prim;
    for (i = 0; i < d->nprim; i++) {
        if (rcdtParseGetInt(rd) != 0) {
            p->flags |= 1;
        }
        for (j = 0; j < 4; j++) {
            p->vtx[j] = (u16)rcdtParseGetInt(rd);
        }
        for (j = 0; j < 4; j++) {
            p->nrm[j] = (u16)rcdtParseGetInt(rd);
        }
        p++;
    }
    if (rd != 0) {
        rcdtParseDelete(rd);
    }
    if (blk != 0) {
        rcdtChunkDelete(blk);
    }
}

void rcdtRsdLoad_LoadMat(RsdData *d, char *file) {
    char *ext;

    ext = strrchr(file, '.');
    if (ext != 0) {
        ext++;
        if (strcasecmp(ext, g_RcdtExtMat) == 0) {
            rcdtRsdLoad_LoadMatRsd(d, file);
        } else if (strcasecmp(ext, g_RcdtExtMa2) == 0) {
            rcdtRsdLoad_LoadMatRsd2(d, file);
        }
    }
}

void rcdtRsdLoad_LoadMatRsd(RsdData *d, char *file) {
    char type;
    RcdtChunk *blk;
    RcdtParse *rd;
    RsdPrim *p;
    int n;
    int i;
    int j;

    blk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(blk, file) == 0) {
        if (blk != 0) {
            rcdtChunkDelete(blk);
        }
        rcPrint(g_RcdtErrorFmt, g_RcdtSrcFileName, 301);
        rcPrint(g_RcdtRsdLoadMatRsdNotFoundMsg);
        return;
    }
    rd = rcdtParseNew();
    rcdtParseSet(rd, blk);
    rcdtParseSetMode(rd, 1);
    while (*rd->cur == '@' || *rd->cur == '#') {
        rcdtParseAdvanceLine(rd);
    }
    n = rcdtParseGetInt(rd);
    if (n != d->nprim) {
        rcPrint(g_RcdtRsdAssertFmt, g_RcdtRsdAssertPolygonCount, g_RcdtSrcFileName, 316);
    }
    p = d->prim;
    for (i = 0; i < n; i++) {
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetBin(rd, &type, 1);
        rcdtParseNextToken(rd);
        switch (type) {
        case 'C':
            p->col[0][0] = rcdtParseGetInt(rd);
            p->col[0][1] = rcdtParseGetInt(rd);
            p->col[0][2] = rcdtParseGetInt(rd);
            p->col[0][3] = 0x80;
            for (j = 1; j < 4; j++) {
                p->col[j][0] = p->col[0][0];
                p->col[j][1] = p->col[0][1];
                p->col[j][2] = p->col[0][2];
                p->col[j][3] = p->col[0][3];
            }
            break;
        case 'G':
            for (j = 0; j < 4; j++) {
                p->col[j][0] = rcdtParseGetInt(rd);
                p->col[j][1] = rcdtParseGetInt(rd);
                p->col[j][2] = rcdtParseGetInt(rd);
                p->col[j][3] = 0x80;
            }
            break;
        case 'T':
            p->flags |= 2;
            p->tex = rcdtParseGetInt(rd);
            for (j = 0; j < 4; j++) {
                (p->uv + j)->u = rcdtParseGetInt(rd);
                (p->uv + j)->v = rcdtParseGetInt(rd);
                p->col[j][0] = p->col[j][1] = p->col[j][2] = p->col[j][3] = 0x80;
            }
            break;
        case 'D':
            p->flags |= 2;
            p->tex = rcdtParseGetInt(rd);
            for (j = 0; j < 4; j++) {
                (p->uv + j)->u = rcdtParseGetInt(rd);
                (p->uv + j)->v = rcdtParseGetInt(rd);
            }
            p->col[0][0] = rcdtParseGetInt(rd);
            p->col[0][1] = rcdtParseGetInt(rd);
            p->col[0][2] = rcdtParseGetInt(rd);
            p->col[0][3] = 0x80;
            for (j = 1; j < 4; j++) {
                p->col[j][0] = p->col[0][0];
                p->col[j][1] = p->col[0][1];
                p->col[j][2] = p->col[0][2];
                p->col[j][3] = p->col[0][3];
            }
            break;
        case 'H':
            p->flags |= 2;
            p->tex = rcdtParseGetInt(rd);
            for (j = 0; j < 4; j++) {
                (p->uv + j)->u = rcdtParseGetInt(rd);
                (p->uv + j)->v = rcdtParseGetInt(rd);
            }
            for (j = 0; j < 4; j++) {
                p->col[j][0] = rcdtParseGetInt(rd);
                p->col[j][1] = rcdtParseGetInt(rd);
                p->col[j][2] = rcdtParseGetInt(rd);
                p->col[j][3] = 0x80;
            }
            break;
        }
        p++;
    }
    if (rd != 0) {
        rcdtParseDelete(rd);
    }
    if (blk != 0) {
        rcdtChunkDelete(blk);
    }
}

void rcdtRsdLoad_LoadMatRsd2(RsdData *d, char *file) {
    char type;
    RcdtChunk *blk;
    RcdtParse *rd;
    RsdPrim *p;
    int n;
    int i;
    int j;

    blk = rcdtChunkNew();
    if (rcdtChunkLoadFromFile(blk, file) == 0) {
        if (blk != 0) {
            rcdtChunkDelete(blk);
        }
        rcPrint(g_RcdtErrorFmt, g_RcdtSrcFileName, 436);
        rcPrint(g_RcdtRsdLoadMatRsd2NotFoundMsg);
        return;
    }
    rd = rcdtParseNew();
    rcdtParseSet(rd, blk);
    rcdtParseSetMode(rd, 1);
    while (*rd->cur == '@' || *rd->cur == '#') {
        rcdtParseAdvanceLine(rd);
    }
    n = rcdtParseGetInt(rd);
    if (n != d->nprim) {
        rcPrint(g_RcdtRsdAssertFmt, g_RcdtRsdAssertPolygonCount, g_RcdtSrcFileName, 450);
    }
    p = d->prim;
    for (i = 0; i < n; i++) {
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetInt(rd);
        rcdtParseGetBin(rd, &type, 1);
        rcdtParseNextToken(rd);
        if (type == 'H') {
            p->tex = rcdtParseGetInt(rd);
            for (j = 0; j < 4; j++) {
                (p->uv + j)->u = rcdtParseGetInt(rd);
                (p->uv + j)->v = rcdtParseGetInt(rd);
            }
        } else {
            p->tex = -1;
        }
        for (j = 0; j < 4; j++) {
            p->col[j][0] = rcdtParseGetInt(rd);
            p->col[j][1] = rcdtParseGetInt(rd);
            p->col[j][2] = rcdtParseGetInt(rd);
            p->col[j][3] = rcdtParseGetInt(rd);
        }
        p++;
    }
    if (rd != 0) {
        rcdtParseDelete(rd);
    }
    if (blk != 0) {
        rcdtChunkDelete(blk);
    }
}
