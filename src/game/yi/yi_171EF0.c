/* tu_123 0x171ef0-0x174ff8: low; ~yi (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"
#include "ffx/chr_atel_ext.h"

void yiInit(void)
{
    yiRender_init(&D_00597F00, 0, 0x3000, 0x2400);
    D_00597F00.f68210[2] = D_00597F00.f68210[1] = D_00597F00.f68210[0] = 32.0f;
    yiRender_reset(&D_00597F00);
    Yn_BgInit();
}

void yiResetObj(void)
{
    int sync[16]; /* DEBT(PADDING): only 4 elements written, frame size 0x70 */
    int i;

    func_002DA610(0, 0);
    TkFlushSyncH(5);
    TkRestartSyncH(5);
    Sg_MapSetPtr(0);
    Yn_BgEnd();
    Yn_BgInit();
    Sg_MapSetPtr(0);
    TkFlushSyncH(5);
    sync[0] = TkGetSyncH(5);
    TkRestartSyncH(5);
    TkFlushSyncH(5);
    sync[1] = TkGetSyncH(5);
    TkRestartSyncH(5);
    if (D_00597F00.preBgData != 0) {
        D_00597F00.preBgData = 0;
    }
    if (D_00597F00.particleData != 0) {
        pppFpFree();
        D_00597F00.particleData = 0;
    }
    if (D_00597F00.ownedParticleData != 0) {
        yiFree(D_00597F00.ownedParticleData);
        D_00597F00.ownedParticleData = 0;
    }
    TkFlushSyncH(5);
    sync[2] = TkGetSyncH(5);
    TkRestartSyncH(5);
    yiRender_resetobj(&D_00597F00);
    TkFlushSyncH(5);
    sync[3] = TkGetSyncH(5);
    TkRestartSyncH(5);
    func_00174A08(2);
    for (i = 0; i < 4; i++) {
    }
}

void func_001720A0(void) {
    func_002DA610(0, 0);
    yiRender_resettex(&D_00597F00);
    func_00174A08(1);
}

void yiReset(void) {
    yiResetObj();
    func_001720A0();
    Sg_MapSetPtr(0);
}

void *yiLibReadmalloc(char *path)
{
    int fd;
    int size;
    void *buf;

    fd = sceOpen(path, 1);
    if (fd < 0) {
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceLseek(fd, 0, 0);
    buf = yiMalloc(size);
    sceRead(fd, buf, size);
    sceClose(fd);
    return buf;
}

int yiLibFilesize(char *path)
{
    int fd;
    int size;

    fd = sceOpen(path, 1);
    if (fd < 0) {
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    sceClose(fd);
    return size;
}


void *yiReadFileToWorkBuf(char *path) {
    int fd;
    u32 size;

    fd = sceOpen(path, 1);
    if (fd < 0) {
        return 0;
    }
    size = sceLseek(fd, 0, 2);
    if (D_00597F00.wBCB1C < size >> 4) {
        BREAK();
    }
    sceLseek(fd, 0, 0);
    sceRead(fd, D_00597F00.wBCB10, size);
    sceClose(fd);
    return D_00597F00.wBCB10;
}

extern char D_0056C1B8[];
extern char D_0056C1C8[];
void yiSplitPath(char *path, char *dir, char *name, char *ext);

void yiMapSetup(char *vpa, char *txa)
{
    char path[0x400];
    char dir[0x400];
    char name[0x400];
    char ext[0x400];
    void *p;

    yiReset();
    yiSplitPath(txa, dir, name, ext);
    func_002F0008(path, D_0056C1B8, dir, name);
    p = yiLibReadmalloc(path);
    if (p != 0) {
        yiArc_readmem(&D_00597F00, p);
        yiFree(p);
    }
    yiSplitPath(vpa, dir, name, ext);
    func_002F0008(path, D_0056C1C8, dir, name);
    p = yiLibReadmalloc(path);
    if (p != 0) {
        yiArc_readmem(&D_00597F00, p);
        D_00597F00.w67F20 |= 0x11;
        D_00597F00.mapFile = p;
        D_00597F00.w67F24 = 0xFFFFFFFF;
        yiAnimAttachDefault(&D_00597F00);
    }
    func_00174A08(0);
}

void *yiMapGetSection(YiMapHeader *p, int n)
{
    u8 magic[4];
    int i;
    int ofs;

    magic[0] = 'M';
    magic[1] = 'A';
    magic[2] = 'P';
    magic[3] = '1';
    for (i = 0; i < 4; i++) {
        if (p->magic[i] != magic[i]) {
            return 0;
        }
    }
    ofs = p->ofs[n];
    if (ofs == 0) {
        return 0;
    }
    return (u8 *)p + ofs;
}

int yiMapGetSectionSize(YiMapHeader *hdr, int n, int total)
{
    int i;
    int *p;

    if (hdr->ofs[n] == 0) {
        return 0;
    }
    i = n + 1;
    p = hdr->ofs;
    if (i < YI_MAP_SECTIONS) {
        __asm__("" : "+r"(p)); /* DEBT(ORDER): keep the offset table base live across the scan. */
        do {
            if (*(int *)((i << 2) + (u8 *)p) != 0) {
                return p[i] - *(int *)((n << 2) + (u8 *)p);
            }
            i++;
            __asm__("" : "+r"(i)); /* DEBT(ORDER): increment the index before testing the section limit. */
        } while (i < YI_MAP_SECTIONS);
        goto not_found; /* DEBT(GOTO): structured if/loop likely original */
        return p[i] - *(int *)((n << 2) + (u8 *)p);
    } else {
        __asm__(""); /* DEBT(ORDER): keep the last-section path using the same table base. */
    }
not_found:
    return total - *(int *)((n << 2) + (u8 *)p);
}

void *func_001724C8(u32 group, int idx) {
    u32 size;

    size = Yi_GetPackedFileSize(group, idx);
    if ((int)size < 0) {
        return 0;
    }
    if (D_00597F00.wBCB1C < size >> 4) {
        BREAK();
    }
    Yi_LoadPackedFile(group, idx, D_00597F00.wBCB10);
    return D_00597F00.wBCB10;
}

void func_00172550(int a, int b)
{
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has room for an unused local */
    SysVt *vt = GetCD();

    vt->f10(a);
    vt->f14(b);
}

YiMapHeader *yiCdReadFileAlloc(int a, int b)
{
    CdReadArgs req; /* No completion handler consumes the uninitialized caller words. */
    SysVt *vt = GetCD();
    int size;
    void *buf;

    vt->f10(a);
    size = vt->f14(b);
    if (size == 0) {
        return 0;
    }
    buf = yiMalloc64(size);
    vt->readFile(b, buf, 0, &req);
    vt->f8(0);
    return buf;
}

int yiMapReadMaster(int a, int b, int c, int d, int e) { /* DEBT(TYPE): the success path leaves v0 to yiAnimAttachDefault */
    YiMapHeader *p;
    void *h;

    func_002DA610(0, 0);
    yiReset();
    func_00174A08(0);
    if (a != D_00658D28 || b != D_00658D2C) {
        p = yiCdReadFileAlloc(a, b);
        if (p == 0) {
            return -1;
        }
        func_00172550(a, b);
        h = yiMapGetSection(p, 1);
        if (h != 0) {
            if (yiArc_readmem(&D_00597F00, h) < 0) {
                return -1;
            }
        }
        h = yiMapGetSection(p, 2);
        if (h != 0) {
            pppSetFpTex(h);
        }
        yiFree(p);
        D_00658D28 = a;
        D_00658D2C = b;
    }
    if (c != D_00658D20 || d != D_00658D24) {
        p = yiCdReadFileAlloc(c, d);
        if (p == 0) {
            return -1;
        }
        D_00597F00.mapFile = p;
        h = yiMapGetSection(p, 0);
        if (h != 0) {
            D_00597F00.preBgData = h;
            Yn_PreBgSetData(h);
            D_00597F00.w67F20 |= 0x4000;
        }
        h = yiMapGetSection(p, 1);
        if (h != 0) {
            yiArc_readmem(&D_00597F00, h);
        }
        if (!(e < 8)) {
            BREAK();
        }
        h = yiMapGetSection(p, e + 2);
        if (h != 0) {
            Sg_MapSetPtr(h);
        }
        h = yiMapGetSection(p, 10);
        if (h != 0) {
            D_00597F00.particleData = h;
            pppSetFpPdt(h);
        }
        h = yiMapGetSection(p, 12);
        if (h != 0) {
            Yn_FpSetData(h);
        }
        h = yiMapGetSection(p, 11);
        if (h != 0) {
            Yn_GuideMapSetData(h);
        }
        D_00658D20 = c;
        D_00658D24 = d;
    }
    D_00597F00.w67F20 |= 0x11;
    if (MsBattleGetMapCircleOn()) {
        D_00597F00.w67F24 = 0xFFFFFFFF;
    } else {
        D_00597F00.w67F24 = 0xFFFFFFF7;
    }
    yiAnimAttachDefault(&D_00597F00);
}

extern int _int_TkRestartSyncH(int) __asm__("TkRestartSyncH"); /* DEBT(TYPE): funcs.h declares void; caller reserves $v0 */

void yiObjReadCallback(CdReadRequest *req)
{
    int sync[16]; /* DEBT(PADDING): only 7 elements written, frame size 0xB0 */
    YiMapHeader *p;
    int e;
    void *h;
    int i;
    int n = 0;

    TkFlushSyncH(5);
    p = req->user.model.data;
    e = req->user.model.level;
    D_00597F00.mapFile = p;
    TkFlushSyncH(5);
    _int_TkRestartSyncH(5);
    h = yiMapGetSection(p, 0);
    if (h != 0) {
        D_00597F00.preBgData = h;
        Yn_PreBgSetData(h);
        D_00597F00.w67F20 |= 0x4000;
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    h = yiMapGetSection(p, 1);
    if (h != 0) {
        yiArc_readmem(&D_00597F00, h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    if (!(e < 8)) {
        BREAK();
    }
    h = yiMapGetSection(p, e + 2);
    if (h != 0) {
        Sg_MapSetPtr(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    h = yiMapGetSection(p, 10);
    if (h != 0) {
        D_00597F00.particleData = h;
        pppSetFpPdt(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    h = yiMapGetSection(p, 12);
    if (h != 0) {
        Yn_FpSetData(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    h = yiMapGetSection(p, 11);
    if (h != 0) {
        Yn_GuideMapSetData(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    D_00597F00.w67F20 |= 0x11;
    if (MsBattleGetMapCircleOn()) {
        D_00597F00.w67F24 = 0xFFFFFFFF;
    } else {
        D_00597F00.w67F24 = 0xFFFFFFF7;
    }
    ((int (*)(void *))yiAnimAttachDefault)(&D_00597F00);
    D_00597F00.w67F48 = req->user.model.index;
    D_00597F00.w67F20 &= 0xFFFFFFDF;
    D_00597F00.w67F20 &= 0xFFFFFF7F;
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    _int_TkRestartSyncH(5);
    for (i = 0; i < n; i++) {
    }
}

void yiTexReadCallback(CdReadRequest *req)
{
    YiMapHeader *p = req->user.model.data;
    void *h;

    yiMapGetSection(p, 0);
    h = yiMapGetSection(p, 1);
    if (h != 0) {
        if (yiArc_readmem(&D_00597F00, h) < 0) {
            return;
        }
    }
    h = yiMapGetSection(p, 2);
    if (h != 0) {
        pppSetFpTex(h);
    }
    yiFree(p);
    D_00597F00.w67F20 &= 0xFFFFFFBF;
    D_00597F00.w67F20 &= 0xFFFFFF7F;
    D_00597F00.w67F4C = req->user.model.index;
}

int yiObjReadNB(int id, int n, int c)
{
    u8 unused[0x20]; /* DEBT(PADDING): unused stack space before req */
    int file = n * 2 + 1;
    SysVt *vt;
    int size;
    void *buf;
    CdReadArgs req;

    vt = GetCD();
    func_002DA610(0, 0);
    yiResetObj();
    func_00174A08(0);
    if (id != D_00658D20 || file != D_00658D24) {
        vt->f10(id);
        size = vt->f14(file);
        if (size == 0) {
            return -1;
        }
        buf = yiMalloc64(size);
        D_00597F00.w67F20 |= 0xA0;
        req.key = 1;
        req.kind = c;
        req.index = n;
        req.value = (int)buf;
        vt->f10(id);
        return vt->readFile(file, buf, yiObjReadCallback, &req);
    }
    /* DEBT(TYPE): no return value when already loaded */
}

int yiTexReadNB(int id, int n)
{
    int file = n * 2;
    SysVt *vt;
    int size;
    void *buf;
    struct { CdReadArgs args; u8 pad[0x20]; } req; /* DEBT(PADDING): texture loader reserves 0x40 bytes. */

    vt = GetCD();
    func_002DA610(0, 0);
    func_001720A0();
    func_00174A08(0);
    if (id != D_00658D28 || file != D_00658D2C) {
        vt->f10(id);
        size = vt->f14(file);
        if (size == 0) {
            return -1;
        }
        buf = yiMalloc64(size);
        D_00597F00.w67F20 |= 0xC0;
        req.args.index = n;
        req.args.key = 0;
        req.args.value = (int)buf;
        vt->f10(id);
        return vt->readFile(file, buf, yiTexReadCallback, &req.args);
    }
    /* DEBT(TYPE): no return value here, as in the original (v0 is whatever func_00174A08 left) */
}

int yiFieldTexReadNB(int a) {
    return yiTexReadNB(0x13, a);
}

int yiBattleTexReadNB(int a) {
    return yiTexReadNB(0x1A, a);
}

int yiFieldObjReadNB(int a, int b)
{
    int r = yiObjReadNB(0x13, a, b);

    D_00597F00.w67F20 |= 0x2000;
    return r;
}

int yiBattleObjReadNB(int a, int b)
{
    int r; /* never set; the original returns whatever is in s0 */

    yiObjReadNB(0x1A, a, b);
    D_00597F00.w67F20 |= 0x1000;
    return r;
}

int yiFieldMapRead(int a, int unused) {
    int v = a * 2;
    int r = yiMapReadMaster(0x13, v, 0x13, v | 1, unused);
    D_00597F00.w67F20 |= 0x2000;
    return r;
}

int yiBattleMapRead(int a, int unused) {
    int v = a * 2;
    int r = yiMapReadMaster(0x1A, v, 0x1A, v | 1, unused);
    D_00597F00.w67F20 |= 0x1000;
    return r;
}

void yiFieldMapReadNB(int a, int b)
{
    yiObjReadNB(0x13, a, b);
    yiTexReadNB(0x13, a);
    D_00597F00.w67F20 |= 0x2000;
}

void yiBattleMapReadNB(int a, int b)
{
    yiObjReadNB(0x1A, a, b);
    yiTexReadNB(0x1A, a);
    D_00597F00.w67F20 |= 0x1000;
}

void yiAnimMain(void) {
    yiAnim_UpdateAll(&D_00597F00);
}

void yiGui_setfogparam(void) {
    func_202F848(5, 5, 0xA0, 0x60, 0xE, yiGui_setfogparam_proc);
}

int func_001730F0(void) {
    return D_00597F00.w67F48;
}

int func_00173108(void) {
    if (D_00597F00.w67F20 & 0x1000000) {
        yiScreff_entry(&D_00597F00, D_00597F00.w67F40);
    }
    return 0;
}

void func_00173150(void)
{
    yiRenderEnable(0x1000000);
    D_00597F00.w67F40 = 0;
    D_00597F00.wC0E10 = 0;
}

void func_00173190(void) {
    yiRenderDisable(0x1000000);
    D_00597F00.w67F40 = 0;
}

void func_001731C0(int a, float x, float y, float z) {
    D_00597F00.fC0DF8 = x;
    D_00597F00.fC0DFC = y;
    D_00597F00.fC0E00 = z;
    D_00597F00.wC0E08 = a;
}

void func_001731E8(int a, int b, int c) {
    D_00597F00.bC0E0C = a;
    D_00597F00.bC0E0D = b;
    D_00597F00.bC0E0E = c;
}

void func_00173208(int a, float x, float y) {
    u32 fl = D_00597F00.wC0DE0;

    D_00597F00.fC0DE4 = x;
    D_00597F00.fC0E04 = y;
    D_00597F00.wC0DE0 = fl | 1;
    if (a != 0) {
        D_00597F00.wC0DE0 = fl | 3;
    }
}

void func_00173240(void) {
    yiRender_initfog(&D_00597F00);
}

void yiDisp(void) {
    yiGetLightInfo();
    yiRender_draw(&D_00597F00, 0);
}

void yiDisp2(void) {
    yiRender_draw(&D_00597F00, 1);
}

void yiCallFieldParticle(void) {
    if (D_00597F00.particleData != 0 && (D_00597F00.w67F20 & 1)) {
        pppFpLoop();
    }
}

void yiTerm(void) {
    Yn_BgEnd();
    yiRender_term(&D_00597F00);
}

void yiSetScreenMatrix(float *m)
{
    if (!(D_00597F00.w67F20 & 0x800) && m != 0) {
        sceVu0CopyMatrix(&g_YiRenderMatrices[0], m);
        D_00597F00.f68398 = m[8];
        D_00597F00.f6839C = m[9];
    }
}

void yiSetCameraMatrix(float *m)
{
    float t[16];

    if (!(D_00597F00.w67F20 & 0x800) && m != 0) {
        sceVu0MulMatrix(t, m, &g_YiCameraMulMatrix);
        sceVu0CopyMatrix(&D_005FFE90, t);
        sceVu0CopyMatrix(&D_005FFED0, t);
        sceVu0CopyMatrix(&D_005FFF10, t);
        D_00597F00.f68000[0] = D_00597F00.f68000[2] = D_00597F00.f68000[1] = 0.0f;
        D_00597F00.f68390 = MsCameraGetScrDpt();
    }
}

void yiSetScaleFactor(float *p) {
    D_00597F00.f68210[0] = p[0];
    D_00597F00.f68210[1] = p[1];
    D_00597F00.f68210[2] = p[2];
}

void yiSetOverrideMatrix(float *m, float *n)
{
    float t[16];

    if (m != 0) {
        sceVu0CopyMatrix(&g_YiRenderMatrices[0], m);
        D_00597F00.f68398 = m[8];
        D_00597F00.f6839C = m[9];
    }
    if (n != 0) {
        sceVu0MulMatrix(t, n, &g_YiRenderMatrices[4]);
        sceVu0CopyMatrix(&g_YiRenderMatrices[1], t);
        sceVu0CopyMatrix(&g_YiRenderMatrices[2], t);
        sceVu0CopyMatrix(&g_YiRenderMatrices[3], t);
        D_00597F00.f68000[0] = D_00597F00.f68000[2] = D_00597F00.f68000[1] = 0.0f;
        D_00597F00.f68390 = MsCameraGetScrDpt();
    }
}

void yiGetBackColor(int *v)
{
    Sys597F00 *s = &D_00597F00;
    float col[4];
    int i;
    int fl = s->w67F20;

    if ((fl & 1) && (s->w67F20 & 4)) {
        col[0] = s->b683A8;
        col[1] = s->b683A9;
        col[2] = s->b683AA;
        col[3] = s->b683AB;
        for (i = 0; i < 4; i++) {
            __asm__(".set mips3");
            col[i] = col[i] * s->f68230[i] + s->f68240[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
                __asm__(".set mips4");
            }
            if (col[i] > 255.0f) {
                col[i] = 255.0f;
            }
            v[i] = col[i];
        }
    } else {
        v[0] = s->b683A8;
        v[1] = s->b683A9;
        v[2] = s->b683AA;
        v[3] = s->b683AB;
    }
}

void yiSetBackColor(const int *rgba) {
    D_00597F00.b683A8 = rgba[0];
    D_00597F00.b683A9 = rgba[1];
    D_00597F00.b683AA = rgba[2];
    D_00597F00.b683AB = rgba[3];
}

void func_00173688(void) {
}

int func_00173690(void) {
    if (D_00597F00.mapFile == 0) {
        return -1;
    }
    return D_00597F00.mapFile->w04;
}

int func_001736C0(void) {
    if (D_00597F00.mapFile == 0) {
        return -1;
    }
    return D_00597F00.mapFile->w04;
}

void yiSetDrawMask(int v) {
    D_00597F00.w67F24 = v;
}

int yiGetDrawMask(void) {
    return D_00597F00.w67F24;
}

void yiSetColorScale(void *a) {
    sceVu0CopyVector(g_YiColorScale, a);
}

void yiGetColorScale(void *a) {
    sceVu0CopyVector(a, g_YiColorScale);
}

void yiSetColorOffset(int *c)
{
    D_00597F00.f68240[0] = c[0] - 0x80;
    D_00597F00.f68240[1] = c[1] - 0x80;
    D_00597F00.f68240[2] = c[2] - 0x80;
    D_00597F00.f68240[3] = c[3] - 0x80;
}

void yiGetColorOffsetInt(int *c)
{
    c[0] = (s32)(D_00597F00.f68240[0] + 128.0f);
    c[1] = (s32)(D_00597F00.f68240[1] + 128.0f);
    c[2] = (s32)(D_00597F00.f68240[2] + 128.0f);
    c[3] = (s32)(D_00597F00.f68240[3] + 128.0f);
}

void yiSetColorShift(void *a) {
    sceVu0CopyVector(g_YiColorShift, a);
}

void yiGetColorShift(void *a) {
    sceVu0CopyVector(a, g_YiColorShift);
}

void func_00173828(float *x, float *y, float *z)
{
    *y = D_00597F00.f68210[0] * 0.03125f * 32.0f * D_00597F00.f6837C;
    *x = D_00597F00.f68210[0] * 0.03125f * 32.0f * D_00597F00.f68378;
    *z = D_00597F00.f68374;
}

void yiGetFogColor(int *v)
{
    Sys597F00 *s = &D_00597F00;
    float col[4];
    int i;

    if (s->w67F20 & 4) {
        col[0] = s->b68370;
        col[1] = s->b68371;
        col[2] = s->b68372;
        col[3] = s->b68373;
        for (i = 0; i < 4; i++) {
            __asm__(".set mips3\n.macro bc1tl, lbl\n.purgem bc1tl\nnop\nbc1tl \\lbl\n.endm");
            col[i] = col[i] * s->f68230[i] + s->f68240[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
                __asm__(".set mips4");
            }
            if (col[i] > 255.0f) {
                col[i] = 255.0f;
            }
        }
        v[0] = col[0];
        v[1] = col[1];
        v[2] = col[2];
        v[3] = col[3];
    } else {
        v[0] = s->b68370;
        v[1] = s->b68371;
        v[2] = s->b68372;
        v[3] = s->b68373;
    }
}

void yiSetFogParam(float x, float y, float z)
{
    float s;

    s = D_00597F00.f68210[0] * 0.03125f * 32.0f;
    D_00597F00.f6837C = y / s;
    D_00597F00.f68378 = x / s;
    D_00597F00.f68374 = z;
}

void yiGetViewAdjust(void *a) {
    sceVu0CopyVector(a, D_00600280);
}

void yiSetFogColor(int *rgba) {
    D_00597F00.b68370 = rgba[0];
    D_00597F00.b68371 = rgba[1];
    D_00597F00.b68372 = rgba[2];
    D_00597F00.b68373 = rgba[3];
}

void yiRenderEnable(int v) {
    D_00597F00.w67F20 |= v;
}

void yiRenderDisable(int v) {
    D_00597F00.w67F20 &= ~v;
}

int yiGetRenderStatus(void) {
    return D_00597F00.w67F20;
}

int yiGetnDObj(void) {
    return D_00597F00.w687B8;
}

int yiGetDObjGroup(u32 i) {
    if (i >= D_00597F00.w687B8) {
        return -1;
    }
    return D_00597F00.ent[i].h84;
}

int yiCheckDObj(u32 i)
{
    u8 unused[0x20];
    int k = 0x68000;

    if (i >= D_00597F00.w687B8) {
        return -1;
    }
    __asm__("" :  : "r"(i), "r"(&D_00597F00), "r"(k)); /* DEBT(ORDER): keep branch and address setup instead of movn */
    return 0;
}

int yiDObjToOMD(int a, int b) {
    return yiPacketConvToOMD((u8 *)&D_00597F00, (struct YiOmdHdr *)a, b);
}

int yiRectToOMD(void *buf, int size, void *aux, int flags, void *matrix, float *min, float *max, int debug)
{
    if (!FFXIsDebug()) {
        debug = 0;
    }
    return yiOmd_BuildInBounds(&D_00597F00, buf, size, aux, flags, matrix, min, max, debug);
}

void yiRectToOMD_old(void *buf, int size, void *aux, int flags, void *matrix, float *min, float *max)
{
    yiOmd_BuildInBounds(&D_00597F00, buf, size, aux, flags, matrix, min, max, FFXIsDebug() != 0);
}

int yiRectToOMD_maketex(struct YiMesh1854D8 *mesh, float *min, float *max, int height, u64 frame, u64 scissor, float scale) {
    return yiPacketConvToOMD_DRAWACC(&D_00597F00, mesh, min, max, (void *)height, frame, scissor, scale);
}

int yiRectToOMD_maketex_old(struct YiMesh1854D8 *mesh, float *min, float *max, u64 frame, u64 scissor, float scale) {
    return yiPacketConvToOMD_DRAWACC(&D_00597F00, mesh, min, max, (void *)0x100, frame, scissor, scale);
}

typedef struct {
    float v[4];
} YiVec4;

void sceVu0RotMatrixX(void *d, void *a, float r);
void sceVu0RotMatrixY(void *d, void *a, float r);
void sceVu0RotMatrixZ(void *d, void *a, float r);

void yiSetRotTransDObj(u32 i, YiVec4 *a, YiVec4 *b)
{
    Blk64 t;
    YiVec4 *v50;
    YiVec4 *v60;

    if (i < D_00597F00.w687B8) {
        v50 = (YiVec4 *)D_00597F00.ent[i].v50;
        *v50 = *a;
        v60 = (YiVec4 *)D_00597F00.ent[i].v60;
        *v60 = *b;
        sceVu0UnitMatrix(&t);
        yiRotMatrixSeq(&t, v50->v, D_00597F00.ent[i].h86);
        sceVu0TransMatrix(&t, &t, v60->v);
        *D_00597F00.ent[i].m10 = t;
    }
}

void yiSetRotTransGroup(int id, YiVec4 *a, YiVec4 *b)
{
    Blk64 t;
    u32 i;

    sceVu0UnitMatrix(&t);
    sceVu0RotMatrixX(&t, &t, a->v[0]);
    sceVu0RotMatrixY(&t, &t, a->v[1]);
    sceVu0RotMatrixZ(&t, &t, a->v[2]);
    sceVu0TransMatrix(&t, &t, b->v);
    for (i = 0; i < D_00597F00.w687B8; i++) {
        if (D_00597F00.ent[i].h84 == id) {
            *(YiVec4 *)D_00597F00.ent[i].v50 = *a;
            *(YiVec4 *)D_00597F00.ent[i].v60 = *b;
            *D_00597F00.ent[i].m10 = t;
        }
    }
}

void yiAddRotTransDObj(u32 i, float *a, float *b)
{
    Blk64 t;
    float *v50;
    float *v60;

    if (i < D_00597F00.w687B8) {
        v50 = D_00597F00.ent[i].v50;
        sceVu0AddVector(v50, v50, a);
        v60 = D_00597F00.ent[i].v60;
        sceVu0AddVector(v60, v60, b);
        sceVu0UnitMatrix(&t);
        yiRotMatrixSeq(&t, v50, D_00597F00.ent[i].h86);
        sceVu0TransMatrix(&t, &t, v60);
        *D_00597F00.ent[i].m10 = t;
    }
}

void yiAddRotTransGroup(int id, float *a, float *b)
{
    Blk64 unused; /* DEBT(PADDING): the original frame has room for an unused 64-byte local */
    u32 i;

    for (i = 0; i < D_00597F00.w687B8; i++) {
        if (D_00597F00.ent[i].h84 == id) {
            yiAddRotTransDObj(i, a, b);
        }
    }
}

int yiGetMatrixDObj(u32 i, Blk64 *out)
{
    if (i >= D_00597F00.w687B8) {
        return -1;
    }
    *out = *D_00597F00.ent[i].m10;
    return 0;
}

int yiGetMatrixGroup(int id, Blk64 *out)
{
    u32 i;

    for (i = 0; i < D_00597F00.w687B8; i++) {
        if (D_00597F00.ent[i].h84 == id) {
            *out = *D_00597F00.ent[i].m10;
            return 0;
        }
    }
    return -1;
}

int yiSetMatrixDObj(u32 i, Blk64 *in)
{
    if (i >= D_00597F00.w687B8) {
        return -1;
    }
    *D_00597F00.ent[i].m10 = *in;
    return 0;
}

int yiSetMatrixGroup(int id, Blk64 *in)
{
    u32 i;

    for (i = 0; i < D_00597F00.w687B8; i++) {
        if (D_00597F00.ent[i].h84 == id) {
            *D_00597F00.ent[i].m10 = *in;
            return 0;
        }
    }
    return -1;
}

int yiGetLastGSaddr(void)
{
    u32 i;
    int max;
    int size;
    int bp;

    max = 0;

    for (i = 0; i < D_00597F00.w9E7D8; i++) {
        bp = D_00597F00.res[i].bp;
        size = D_00597F00.res[i].w * D_00597F00.res[i].h;
        switch (D_00597F00.res[i].psm) {
        case 0x14:
            size /= 8;
            break;
        case 0x13:
            size /= 4;
            break;
        case 2:
            size /= 2;
            break;
        case 0:
        case 1:
            break;
        }
        size /= 64;
        bp += size;
        if (max < bp) {
            max = bp;
        }
    }
    return max;
}

void yiGetBattleCenter(float *v)
{
    int i;

    sceVu0CopyVector(v, g_YiBattleCenter);
    for (i = 0; i < 4; i++) {
        v[i] *= D_00597F00.f68210[i];
    }
}

/* DEBT(TYPE): one backing view keeps the divisor and output vector within the same work array. */
void func_001745E8(void *input)
{
    float *values;
    s32 remaining;

    sceVu0CopyVector((D_00600110 + 16), input);
    values = (D_00600110 + 16);
    remaining = 3;
    do
    {
        remaining -= 1;
        values[0] /= values[-16];
        values += 1;
    } while (remaining >= 0);
}

void func_00174648(Blk64 *p)
{
    g_YiCameraMulMatrix = *p;
}

void func_00174698(Blk64 *p)
{
    *p = g_YiCameraMulMatrix;
}

int yiAttachAnimDObj(int a, int b, int c) {
    return yiKeyFrame_attachDObj(&D_00597F00, a, b, c);
}

int yiDisposeAnimDObj(int a, int b) {
    if (b < 0) {
        return yiAnimDetachAll(&D_00597F00, a, b);
    }
    return yiAnimDetach(&D_00597F00, a, b);
}

u32 yiGetDObjStatus(u32 i) {
    if (i >= D_00597F00.w687B8) {
        return 0xFFFFFFFF;
    }
    return D_00597F00.ent[i].h80;
}

void yiAttachChrDObj(int a, int b, int c) {
    func_00187EA0(&D_00597F00, a, b, c);
}

void yiSetMIMeParamDObj(u32 i, float *v)
{
    if (i < D_00597F00.w687B8) {
        D_00597F00.ent[i].f98 = *v;
    }
}

void yiTexSwapSetFrame(u32 i, u32 v)
{
    if (i < D_00597F00.wA0108) {
        if (v < D_00597F00.grp[i].id[4]) {
            D_00597F00.grp[i].w00 |= 1;
            D_00597F00.grp[i].w04 = v;
        }
    }
}

void yiLoadFieldParticle(char *bin, char *pdt)
{
    void *r;

    if (D_00597F00.particleData != 0) {
        pppFpFree();
        D_00597F00.particleData = 0;
        if (D_00597F00.ownedParticleData != 0) {
            yiFree(D_00597F00.ownedParticleData);
            D_00597F00.ownedParticleData = 0;
        }
    }
    r = yiLibReadmalloc(bin);
    yiLibFilesize(bin);
    if (r != 0) {
        pppSetFpTex(r);
        yiFree(r);
    }
    r = yiLibReadmalloc(pdt);
    if (r != 0) {
        D_00597F00.ownedParticleData = r;
        D_00597F00.particleData = r;
        pppSetFpPdt(r);
    }
    func_00174A08(0);
}

void yiLoadFieldParticleNo(int n)
{
    char bin[0x100];
    char pdt[0x100];

    func_002F0008(bin, g_YiFieldParticleBinPathFmt, n);
    func_002F0008(pdt, g_YiFieldParticlePdtPathFmt, n);
    yiLoadFieldParticle(bin, pdt);
}

void yiLoadBattleFieldParticleNo(int n)
{
    char bin[0x100];
    char pdt[0x100];

    func_002F0008(bin, g_YiBattleFieldParticleBinPathFmt, n);
    func_002F0008(pdt, g_YiBattleFieldParticlePdtPathFmt, n);
    yiLoadFieldParticle(bin, pdt);
}

void func_00174A08(int c)
{
    switch (c) {
    case 0:
        D_00658D20 = -1;
        D_00658D24 = -1;
        D_00658D28 = -1;
        D_00658D2C = -1;
        break;
    case 1:
        D_00658D28 = -1;
        D_00658D2C = -1;
        break;
    case 2:
        D_00658D20 = -1;
        D_00658D24 = -1;
        break;
    }
}

void yiSetPreBgPage(int n)
{
    struct GuideSrc *r;

    if (D_00597F00.mapFile != 0) {
        r = yiMapGetSection(D_00597F00.mapFile, n + 2);
        if (r != 0) {
            Sg_MapSetPtr(r);
            Yn_PreBgChangeStage(n);
        }
    }
}

void yiSetIDPage(int n)
{
    struct GuideSrc *r;

    if (D_00597F00.mapFile != 0) {
        r = yiMapGetSection(D_00597F00.mapFile, n + 2);
        if (r != 0) {
            Sg_MapSetPtr(r);
        }
    }
}

void yiGetLightInfo(void)
{
    float axis[3][4];
    float col[4][4];

    Sg_LightGetDir(0, axis[0]);
    Sg_LightGetDir(1, axis[1]);
    Sg_LightGetDir(2, axis[2]);
    sceVu0Normalize(axis[0], axis[0]);
    sceVu0Normalize(axis[1], axis[1]);
    sceVu0Normalize(axis[2], axis[2]);
    Sg_LightGetColor(0, col[0]);
    Sg_LightGetColor(1, col[1]);
    Sg_LightGetColor(2, col[2]);
    Sg_LightGetColor(3, col[3]);
    sceVu0NormalLightMatrix(&g_YiLightInfo[0], axis[0], axis[1], axis[2]);
    sceVu0LightColorMatrix(&g_YiLightInfo[1], col[0], col[1], col[2], col[3]);
}

typedef struct {
    u8 b[4];
} YiColor4;

typedef struct {
    u64 d[8];
} YiMat64;

typedef struct {
    YiMat64 m00;
    float f40[4];
    float f50[4];
    u8 pad60[0x28];
    float f88;
    u8 pad8C[0x34];
} YiObjCur;

typedef struct {
    float f00;
    u8 pad04[0xC];
    float f10[4];
    float f20[4];
    YiMat64 m30;
} YiObjSave;

typedef struct {
    u8 pad_00000[0x67F20];
    u32 w67F20;
    u8 pad_67F24[0x30C];
    float f68230[4];
    float f68240[4];
    u8 pad_68250[0x120];
    YiColor4 c68370;
    float f68374;
    float f68378;
    float f6837C;
    float f68380[4];
    u8 pad_68390[0x440];
    YiObjCur cur[128];
    u8 pad_6E7D0[0x4E3B0];
    u32 save_w67F20;
    u8 pad_BCB84[0xC];
    float save_f68230[4];
    float save_f68240[4];
    YiColor4 save_c68370;
    float save_f68374;
    float save_f68378;
    float save_f6837C;
    float save_f68380[4];
    YiObjSave save[128];
} YiSaveSys;

extern YiSaveSys _yi_D_00597F00 __asm__("D_00597F00");

void yiPushRenderState(void)
{
    int i;

    _yi_D_00597F00.save_w67F20 = _yi_D_00597F00.w67F20;
    _yi_D_00597F00.save_c68370 = _yi_D_00597F00.c68370;
    _yi_D_00597F00.save_f68374 = _yi_D_00597F00.f68374;
    _yi_D_00597F00.save_f68378 = _yi_D_00597F00.f68378;
    _yi_D_00597F00.save_f6837C = _yi_D_00597F00.f6837C;
    sceVu0CopyVector(_yi_D_00597F00.save_f68380, _yi_D_00597F00.f68380);
    sceVu0CopyVector(_yi_D_00597F00.save_f68230, _yi_D_00597F00.f68230);
    sceVu0CopyVector(_yi_D_00597F00.save_f68240, _yi_D_00597F00.f68240);
    for (i = 0; i < 128; i++) {
        _yi_D_00597F00.save[i].f00 = _yi_D_00597F00.cur[i].f88;
        sceVu0CopyVector(_yi_D_00597F00.save[i].f10, _yi_D_00597F00.cur[i].f40);
        sceVu0CopyVector(_yi_D_00597F00.save[i].f20, _yi_D_00597F00.cur[i].f50);
        __builtin_memcpy(&_yi_D_00597F00.save[i].m30, &_yi_D_00597F00.cur[i].m00, 0x40);
    }
}

int yiPopRenderState(void)
{
    int i;

    _yi_D_00597F00.w67F20 = _yi_D_00597F00.save_w67F20;
    _yi_D_00597F00.c68370 = _yi_D_00597F00.save_c68370;
    _yi_D_00597F00.f68374 = _yi_D_00597F00.save_f68374;
    _yi_D_00597F00.f68378 = _yi_D_00597F00.save_f68378;
    _yi_D_00597F00.f6837C = _yi_D_00597F00.save_f6837C;
    sceVu0CopyVector(_yi_D_00597F00.f68380, _yi_D_00597F00.save_f68380);
    sceVu0CopyVector(_yi_D_00597F00.f68230, _yi_D_00597F00.save_f68230);
    sceVu0CopyVector(_yi_D_00597F00.f68240, _yi_D_00597F00.save_f68240);
    for (i = 0; i < 128; i++) {
        _yi_D_00597F00.cur[i].f88 = _yi_D_00597F00.save[i].f00;
        sceVu0CopyVector(_yi_D_00597F00.cur[i].f40, _yi_D_00597F00.save[i].f10);
        sceVu0CopyVector(_yi_D_00597F00.cur[i].f50, _yi_D_00597F00.save[i].f20);
        __builtin_memcpy(&_yi_D_00597F00.cur[i].m00, &_yi_D_00597F00.save[i].m30, 0x40);
    }
}
