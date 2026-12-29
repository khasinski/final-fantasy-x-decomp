/* tu_123 0x171ef0-0x174ff8: low; ~yi (config/tu_map.tsv) */
/* The interface of the map renderer to the other modules, all on the one work g_YiRenderWork. It reads the texture
 * and object files of a field or battle map from CD, at once or in the background, and hands their sections to the
 * map, guide map and particle code. The main loop calls it every frame to animate and draw the map. The rest gets and
 * sets fog, colors, matrices, objects and the ripple screen effect for scripts and effects. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"
#include "ffx/chr_atel_ext.h"

void yiInit(void)
{
    yiRender_init(&g_YiRenderWork, 0, 0x3000, 0x2400);
    g_YiRenderWork.scaleFactor[2] = g_YiRenderWork.scaleFactor[1] = g_YiRenderWork.scaleFactor[0] = 32.0f;
    yiRender_reset(&g_YiRenderWork);
    Yn_BgInit();
}

void yiResetObj(void)
{
    int sync[16]; /* DEBT(PADDING): only 4 are written; the frame (0x70) has room for 16, as in yiObjReadCallback */
    int i;

    sceGsSyncPath(0, 0);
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
    if (g_YiRenderWork.preBgData != 0) {
        g_YiRenderWork.preBgData = 0;
    }
    if (g_YiRenderWork.particleData != 0) {
        pppFpFree();
        g_YiRenderWork.particleData = 0;
    }
    if (g_YiRenderWork.ownedParticleData != 0) {
        yiFree(g_YiRenderWork.ownedParticleData);
        g_YiRenderWork.ownedParticleData = 0;
    }
    TkFlushSyncH(5);
    sync[2] = TkGetSyncH(5);
    TkRestartSyncH(5);
    yiRender_resetobj(&g_YiRenderWork);
    TkFlushSyncH(5);
    sync[3] = TkGetSyncH(5);
    TkRestartSyncH(5);
    yiClearLoadedObjTexIds(2);
    for (i = 0; i < 4; i++) {
    }
}

void yiResetTex(void) {
    sceGsSyncPath(0, 0);
    yiRender_resettex(&g_YiRenderWork);
    yiClearLoadedObjTexIds(1);
}

void yiReset(void) {
    yiResetObj();
    yiResetTex();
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
    if (g_YiRenderWork.readBufferQwc < size >> 4) {
        YI_BREAK();
    }
    sceLseek(fd, 0, 0);
    sceRead(fd, g_YiRenderWork.readBuffer, size);
    sceClose(fd);
    return g_YiRenderWork.readBuffer;
}

extern char g_YiMapTxaPathFmt[];
extern char g_YiMapVpaPathFmt[];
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
    sprintf(path, g_YiMapTxaPathFmt, dir, name);
    p = yiLibReadmalloc(path);
    if (p != 0) {
        yiArc_readmem(&g_YiRenderWork, p);
        yiFree(p);
    }
    yiSplitPath(vpa, dir, name, ext);
    sprintf(path, g_YiMapVpaPathFmt, dir, name);
    p = yiLibReadmalloc(path);
    if (p != 0) {
        yiArc_readmem(&g_YiRenderWork, p);
        g_YiRenderWork.renderFlags |= YI_RENDER_ENABLED | YI_RENDER_DOBJ_FIRST_PASS;
        g_YiRenderWork.mapFile = p;
        g_YiRenderWork.drawMask = 0xFFFFFFFF;
        yiAnimAttachDefault(&g_YiRenderWork);
    }
    yiClearLoadedObjTexIds(0);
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
    } else {
        __asm__(""); /* DEBT(ORDER): keep the last-section path using the same table base. */
    }
    return total - *(int *)((n << 2) + (u8 *)p);
}

void *yiReadPackedFileToWorkBuf(u32 group, int idx) {
    u32 size;

    size = Yi_GetPackedFileSize(group, idx);
    if ((int)size < 0) {
        return 0;
    }
    if (g_YiRenderWork.readBufferQwc < size >> 4) {
        YI_BREAK();
    }
    TkReadMapFile(group, idx, g_YiRenderWork.readBuffer);
    return g_YiRenderWork.readBuffer;
}

void yiCdQueryFileSize(int a, int b)
{
    CdReadArgs unused; /* DEBT(PADDING): the frame has 0x20 unused bytes, the size of the req in yiCdReadFileAlloc below */
    SysVt *vt = GetCD();

    vt->selectGroup(a);
    vt->fileSize(b);
}

YiMapHeader *yiCdReadFileAlloc(int a, int b)
{
    CdReadArgs req HOST_ONLY(= { 0 }); /* No completion handler consumes the uninitialized caller words. */
    SysVt *vt = GetCD();
    int size;
    void *buf;

    vt->selectGroup(a);
    size = vt->fileSize(b);
    if (size == 0) {
        return 0;
    }
    buf = yiMalloc64(size);
    vt->readFile(b, buf, 0, &req);
    vt->sync(0);
    return buf;
}

int yiMapReadMaster(int a, int b, int c, int d, int e) {
    YiMapHeader *p;
    void *h;

    sceGsSyncPath(0, 0);
    yiReset();
    yiClearLoadedObjTexIds(0);
    if (a != g_YiLoadedTexGroup || b != g_YiLoadedTexFile) {
        p = yiCdReadFileAlloc(a, b);
        if (p == 0) {
            return -1;
        }
        yiCdQueryFileSize(a, b);
        h = yiMapGetSection(p, 1);
        if (h != 0) {
            if (yiArc_readmem(&g_YiRenderWork, h) < 0) {
                return -1;
            }
        }
        h = yiMapGetSection(p, 2);
        if (h != 0) {
            pppSetFpTex(h);
        }
        yiFree(p);
        g_YiLoadedTexGroup = a;
        g_YiLoadedTexFile = b;
    }
    if (c != g_YiLoadedObjGroup || d != g_YiLoadedObjFile) {
        p = yiCdReadFileAlloc(c, d);
        if (p == 0) {
            return -1;
        }
        g_YiRenderWork.mapFile = p;
        h = yiMapGetSection(p, 0);
        if (h != 0) {
            g_YiRenderWork.preBgData = h;
            Yn_PreBgSetData(h);
            g_YiRenderWork.renderFlags |= YI_RENDER_PRE_BG;
        }
        h = yiMapGetSection(p, 1);
        if (h != 0) {
            yiArc_readmem(&g_YiRenderWork, h);
        }
        if (!(e < 8)) {
            YI_BREAK();
        }
        h = yiMapGetSection(p, e + 2);
        if (h != 0) {
            Sg_MapSetPtr(h);
        }
        h = yiMapGetSection(p, 10);
        if (h != 0) {
            g_YiRenderWork.particleData = h;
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
        g_YiLoadedObjGroup = c;
        g_YiLoadedObjFile = d;
    }
    g_YiRenderWork.renderFlags |= YI_RENDER_ENABLED | YI_RENDER_DOBJ_FIRST_PASS;
    if (MsBattleGetMapCircleOn()) {
        g_YiRenderWork.drawMask = 0xFFFFFFFF;
    } else {
        g_YiRenderWork.drawMask = 0xFFFFFFF7;
    }
    yiAnimAttachDefault(&g_YiRenderWork);
    HOST_ONLY(return 0;) /* $v0 of yiAnimAttachDefault, zero from its last loop test */
}

void yiObjReadCallback(CdReadRequest *req)
{
    int sync[16]; /* DEBT(PADDING): only 7 are written; the frame (0xB0) has room for 16, as in yiResetObj */
    YiMapHeader *p;
    int e;
    void *h;
    int i;
    int n = 0;

    TkFlushSyncH(5);
    p = req->user.model.data;
    e = req->user.model.level;
    g_YiRenderWork.mapFile = p;
    TkFlushSyncH(5);
    TkRestartSyncH(5);
    h = yiMapGetSection(p, 0);
    if (h != 0) {
        g_YiRenderWork.preBgData = h;
        Yn_PreBgSetData(h);
        g_YiRenderWork.renderFlags |= YI_RENDER_PRE_BG;
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    h = yiMapGetSection(p, 1);
    if (h != 0) {
        yiArc_readmem(&g_YiRenderWork, h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    if (!(e < 8)) {
        YI_BREAK();
    }
    h = yiMapGetSection(p, e + 2);
    if (h != 0) {
        Sg_MapSetPtr(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    h = yiMapGetSection(p, 10);
    if (h != 0) {
        g_YiRenderWork.particleData = h;
        pppSetFpPdt(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    h = yiMapGetSection(p, 12);
    if (h != 0) {
        Yn_FpSetData(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    h = yiMapGetSection(p, 11);
    if (h != 0) {
        Yn_GuideMapSetData(h);
    }
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
    g_YiRenderWork.renderFlags |= YI_RENDER_ENABLED | YI_RENDER_DOBJ_FIRST_PASS;
    if (MsBattleGetMapCircleOn()) {
        g_YiRenderWork.drawMask = 0xFFFFFFFF;
    } else {
        g_YiRenderWork.drawMask = 0xFFFFFFF7;
    }
    EE_PROTO(int (*)(void *), yiAnimAttachDefault)(&g_YiRenderWork); /* an int result is reserved here, the definition can only be void */
    g_YiRenderWork.loadedObjects = req->user.model.index;
    g_YiRenderWork.renderFlags &= ~(u32)YI_RENDER_OBJECTS_BUSY;
    g_YiRenderWork.renderFlags &= ~(u32)YI_RENDER_READ_PENDING;
    TkFlushSyncH(5);
    sync[n++] = TkGetSyncH(5);
    TkRestartSyncH(5);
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
        if (yiArc_readmem(&g_YiRenderWork, h) < 0) {
            return;
        }
    }
    h = yiMapGetSection(p, 2);
    if (h != 0) {
        pppSetFpTex(h);
    }
    yiFree(p);
    g_YiRenderWork.renderFlags &= ~(u32)YI_RENDER_TEXTURES_BUSY;
    g_YiRenderWork.renderFlags &= ~(u32)YI_RENDER_READ_PENDING;
    g_YiRenderWork.loadedTextures = req->user.model.index;
}

int yiObjReadNB(int id, int n, int c)
{
    int file = n * 2 + 1;
    SysVt *vt;
    int size;
    void *buf;
    CdReadArgs req[2]; /* 0: texture (yiTexReadNB), 1: object, as is_object in CdModelArgs */

    vt = GetCD();
    sceGsSyncPath(0, 0);
    yiResetObj();
    yiClearLoadedObjTexIds(0);
    if (id != g_YiLoadedObjGroup || file != g_YiLoadedObjFile) {
        vt->selectGroup(id);
        size = vt->fileSize(file);
        if (size == 0) {
            return -1;
        }
        buf = yiMalloc64(size);
        g_YiRenderWork.renderFlags |= YI_RENDER_OBJECTS_BUSY | YI_RENDER_READ_PENDING;
        req[1].key = 1;
        req[1].kind = c;
        req[1].index = n;
        req[1].value = (sptr)buf;
        vt->selectGroup(id);
        return vt->readFile(file, buf, yiObjReadCallback, &req[1]);
    }
    HOST_ONLY(return 0;) /* already loaded: $v0 holds the upper half of an address */
}

int yiTexReadNB(int id, int n)
{
    int file = n * 2;
    SysVt *vt;
    int size;
    void *buf;
    CdReadArgs req[2]; /* 0: texture, 1: object (yiObjReadNB), as is_object in CdModelArgs */

    vt = GetCD();
    sceGsSyncPath(0, 0);
    yiResetTex();
    yiClearLoadedObjTexIds(0);
    if (id != g_YiLoadedTexGroup || file != g_YiLoadedTexFile) {
        vt->selectGroup(id);
        size = vt->fileSize(file);
        if (size == 0) {
            return -1;
        }
        buf = yiMalloc64(size);
        g_YiRenderWork.renderFlags |= YI_RENDER_TEXTURES_BUSY | YI_RENDER_READ_PENDING;
        req[0].index = n;
        req[0].key = 0;
        req[0].value = (sptr)buf;
        vt->selectGroup(id);
        return vt->readFile(file, buf, yiTexReadCallback, &req[0]);
    }
    HOST_ONLY(return 0;) /* already loaded: $v0 holds the upper half of an address */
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

    g_YiRenderWork.renderFlags |= YI_RENDER_FIELD_MAP;
    return r;
}

int yiBattleObjReadNB(int a, int b)
{
    int r HOST_ONLY(= 0); /* never set; the original returns whatever is in s0 */

    yiObjReadNB(0x1A, a, b);
    g_YiRenderWork.renderFlags |= YI_RENDER_BATTLE_MAP;
    return r;
}

int yiFieldMapRead(int a, int unused) {
    int v = a * 2;
    int r = yiMapReadMaster(0x13, v, 0x13, v | 1, unused);
    g_YiRenderWork.renderFlags |= YI_RENDER_FIELD_MAP;
    return r;
}

int yiBattleMapRead(int a, int unused) {
    int v = a * 2;
    int r = yiMapReadMaster(0x1A, v, 0x1A, v | 1, unused);
    g_YiRenderWork.renderFlags |= YI_RENDER_BATTLE_MAP;
    return r;
}

void yiFieldMapReadNB(int a, int b)
{
    yiObjReadNB(0x13, a, b);
    yiTexReadNB(0x13, a);
    g_YiRenderWork.renderFlags |= YI_RENDER_FIELD_MAP;
}

void yiBattleMapReadNB(int a, int b)
{
    yiObjReadNB(0x1A, a, b);
    yiTexReadNB(0x1A, a);
    g_YiRenderWork.renderFlags |= YI_RENDER_BATTLE_MAP;
}

void yiAnimMain(void) {
    yiAnim_UpdateAll(&g_YiRenderWork);
}

void yiGui_setfogparam(void) {
    func_202F848(5, 5, 0xA0, 0x60, 0xE, yiGui_setfogparam_proc);
}

int yiGetLoadedMapIndex(void) {
    return g_YiRenderWork.loadedObjects;
}

int yiScreff_entryIfEnabled(void) {
    if (g_YiRenderWork.renderFlags & YI_RENDER_SCREEN_EFFECT) {
        yiScreff_entry(&g_YiRenderWork, g_YiRenderWork.rippleArg);
    }
    return 0;
}

int yiScreff_enable(void)
{
    yiRenderEnable(YI_RENDER_SCREEN_EFFECT);
    g_YiRenderWork.rippleArg = 0;
    g_YiRenderWork.rippleFrame = 0;
    NO_RESULT;
}

int yiScreff_disable(void) {
    yiRenderDisable(YI_RENDER_SCREEN_EFFECT);
    g_YiRenderWork.rippleArg = 0;
    NO_RESULT;
}

int yiScreff_setWave(float phaseSpeed, float frequency, float amplitude, int alpha) {
    g_YiRenderWork.ripplePhaseSpeed = phaseSpeed;
    g_YiRenderWork.rippleFrequency = frequency;
    g_YiRenderWork.rippleAmplitude = amplitude;
    g_YiRenderWork.rippleAlpha = alpha;
    NO_RESULT;
}

int yiScreff_setColor(int r, int g, int b) {
    g_YiRenderWork.rippleR = r;
    g_YiRenderWork.rippleG = g;
    g_YiRenderWork.rippleB = b;
    NO_RESULT;
}

void yiScreff_setFadeLine(int a, float x, float y) {
    u32 fl = g_YiRenderWork.rippleFlags;

    g_YiRenderWork.rippleFadeHeight = x;
    g_YiRenderWork.fC0E04 = y;
    g_YiRenderWork.rippleFlags = fl | 1;
    if (a != 0) {
        g_YiRenderWork.rippleFlags = fl | 3;
    }
}

void yiScreff_initParam(void) {
    yiRender_initfog(&g_YiRenderWork);
}

void yiDisp(void) {
    yiGetLightInfo();
    yiRender_draw(&g_YiRenderWork, 0);
}

void yiDisp2(void) {
    yiRender_draw(&g_YiRenderWork, 1);
}

void yiCallFieldParticle(void) {
    if (g_YiRenderWork.particleData != 0 && (g_YiRenderWork.renderFlags & YI_RENDER_ENABLED)) {
        pppFpLoop();
    }
}

void yiTerm(void) {
    Yn_BgEnd();
    yiRender_term(&g_YiRenderWork);
}

void yiSetScreenMatrix(float *m)
{
    if (!(g_YiRenderWork.renderFlags & YI_RENDER_LOCK_MATRICES) && m != 0) {
        sceVu0CopyMatrix(&g_YiRenderWork.screenMatrix, m);
        g_YiRenderWork.screenCenterX = m[8];
        g_YiRenderWork.screenCenterY = m[9];
    }
}

void yiSetCameraMatrix(float *m)
{
    float t[16];

    if (!(g_YiRenderWork.renderFlags & YI_RENDER_LOCK_MATRICES) && m != 0) {
        sceVu0MulMatrix(t, m, &g_YiRenderWork.cameraMulMatrix);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraMatrix, t);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraRotMatrix, t);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraMatrixAlt, t);
        g_YiRenderWork.cameraRotMatrix.m[3][0] = g_YiRenderWork.cameraRotMatrix.m[3][2] =
            g_YiRenderWork.cameraRotMatrix.m[3][1] = 0.0f;
        g_YiRenderWork.screenDepth = MsCameraGetScrDpt();
    }
}

void yiSetScaleFactor(float *p) {
    g_YiRenderWork.scaleFactor[0] = p[0];
    g_YiRenderWork.scaleFactor[1] = p[1];
    g_YiRenderWork.scaleFactor[2] = p[2];
}

void yiSetOverrideMatrix(float *m, float *n)
{
    float t[16];

    if (m != 0) {
        sceVu0CopyMatrix(&g_YiRenderWork.screenMatrix, m);
        g_YiRenderWork.screenCenterX = m[8];
        g_YiRenderWork.screenCenterY = m[9];
    }
    if (n != 0) {
        sceVu0MulMatrix(t, n, &g_YiRenderWork.cameraMulMatrix);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraMatrix, t);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraRotMatrix, t);
        sceVu0CopyMatrix(&g_YiRenderWork.cameraMatrixAlt, t);
        g_YiRenderWork.cameraRotMatrix.m[3][0] = g_YiRenderWork.cameraRotMatrix.m[3][2] =
            g_YiRenderWork.cameraRotMatrix.m[3][1] = 0.0f;
        g_YiRenderWork.screenDepth = MsCameraGetScrDpt();
    }
}

void yiGetBackColor(int *v)
{
    YiRenderWork *s = &g_YiRenderWork;
    float col[4];
    int i;
    int fl = s->renderFlags;

    if ((fl & YI_RENDER_ENABLED) && (s->renderFlags & YI_RENDER_COLOR_TRANSFORM)) {
        col[0] = s->backColor[0].c[0];
        col[1] = s->backColor[0].c[1];
        col[2] = s->backColor[0].c[2];
        col[3] = s->backColor[0].c[3];
        for (i = 0; i < 4; i++) {
            ASM_SET_MIPS3();
            col[i] = col[i] * s->colorMul[i] + s->colorAdd[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
                ASM_SET_MIPS4();
            }
            if (col[i] > 255.0f) {
                col[i] = 255.0f;
            }
            v[i] = col[i];
        }
    } else {
        v[0] = s->backColor[0].c[0];
        v[1] = s->backColor[0].c[1];
        v[2] = s->backColor[0].c[2];
        v[3] = s->backColor[0].c[3];
    }
}

void yiSetBackColor(const int *rgba) {
    g_YiRenderWork.backColor[0].c[0] = rgba[0];
    g_YiRenderWork.backColor[0].c[1] = rgba[1];
    g_YiRenderWork.backColor[0].c[2] = rgba[2];
    g_YiRenderWork.backColor[0].c[3] = rgba[3];
}

void func_00173688(void) {
}

int yiGetMapFlags(void) {
    if (g_YiRenderWork.mapFile == 0) {
        return -1;
    }
    return g_YiRenderWork.mapFile->w04;
}

int yiGetMapFlags2(void) {
    if (g_YiRenderWork.mapFile == 0) {
        return -1;
    }
    return g_YiRenderWork.mapFile->w04;
}

void yiSetDrawMask(int v) {
    g_YiRenderWork.drawMask = v;
}

int yiGetDrawMask(void) {
    return g_YiRenderWork.drawMask;
}

void yiSetColorScale(void *a) {
    sceVu0CopyVector(g_YiColorScale, a);
}

void yiGetColorScale(void *a) {
    sceVu0CopyVector(a, g_YiColorScale);
}

void yiSetColorOffset(int *c)
{
    g_YiRenderWork.colorAdd[0] = c[0] - 0x80;
    g_YiRenderWork.colorAdd[1] = c[1] - 0x80;
    g_YiRenderWork.colorAdd[2] = c[2] - 0x80;
    g_YiRenderWork.colorAdd[3] = c[3] - 0x80;
}

void yiGetColorOffsetInt(int *c)
{
    c[0] = (s32)(g_YiRenderWork.colorAdd[0] + 128.0f);
    c[1] = (s32)(g_YiRenderWork.colorAdd[1] + 128.0f);
    c[2] = (s32)(g_YiRenderWork.colorAdd[2] + 128.0f);
    c[3] = (s32)(g_YiRenderWork.colorAdd[3] + 128.0f);
}

void yiSetColorShift(void *a) {
    sceVu0CopyVector(g_YiColorShift, a);
}

void yiGetColorShift(void *a) {
    sceVu0CopyVector(a, g_YiColorShift);
}

void yiGetFogParam(float *x, float *y, float *z)
{
    *y = g_YiRenderWork.scaleFactor[0] * 0.03125f * 32.0f * g_YiRenderWork.fogFar;
    *x = g_YiRenderWork.scaleFactor[0] * 0.03125f * 32.0f * g_YiRenderWork.fogNear;
    *z = g_YiRenderWork.fogLimit;
}

void yiGetFogColor(int *v)
{
    YiRenderWork *s = &g_YiRenderWork;
    float col[4];
    int i;

    if (s->renderFlags & YI_RENDER_COLOR_TRANSFORM) {
        col[0] = s->fogColor.c[0];
        col[1] = s->fogColor.c[1];
        col[2] = s->fogColor.c[2];
        col[3] = s->fogColor.c[3];
        for (i = 0; i < 4; i++) {
            ASM_SET_MIPS3_NOP_BC1TL();
            col[i] = col[i] * s->colorMul[i] + s->colorAdd[i];
            if (col[i] < 0.0f) {
                col[i] = 0.0f;
                ASM_SET_MIPS4();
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
        v[0] = s->fogColor.c[0];
        v[1] = s->fogColor.c[1];
        v[2] = s->fogColor.c[2];
        v[3] = s->fogColor.c[3];
    }
}

void yiSetFogParam(float x, float y, float z)
{
    float s;

    s = g_YiRenderWork.scaleFactor[0] * 0.03125f * 32.0f;
    g_YiRenderWork.fogFar = y / s;
    g_YiRenderWork.fogNear = x / s;
    g_YiRenderWork.fogLimit = z;
}

void yiGetFogCoef(void *a) {
    sceVu0CopyVector(a, g_YiFogCoef);
}

void yiSetFogColor(int *rgba) {
    g_YiRenderWork.fogColor.c[0] = rgba[0];
    g_YiRenderWork.fogColor.c[1] = rgba[1];
    g_YiRenderWork.fogColor.c[2] = rgba[2];
    g_YiRenderWork.fogColor.c[3] = rgba[3];
}

void yiRenderEnable(int v) {
    g_YiRenderWork.renderFlags |= v;
}

void yiRenderDisable(int v) {
    g_YiRenderWork.renderFlags &= ~v;
}

int yiGetRenderStatus(void) {
    return g_YiRenderWork.renderFlags;
}

int yiGetnDObj(void) {
    return g_YiRenderWork.dobjCount;
}

int yiGetDObjGroup(u32 i) {
    if (i >= g_YiRenderWork.dobjCount) {
        return -1;
    }
    return g_YiRenderWork.ent[i].maskBit;
}

int yiCheckDObj(u32 i)
{
    u8 unused[0x20]; /* DEBT(PADDING): the original frame has 0x20 unused bytes */
    YiPacketNode *node;

    if (i >= g_YiRenderWork.dobjCount) {
        return -1;
    }
    /* DEBT(FAKE): the result is not used and no code comes from this. In the original a statement about ent[i] that left no code
     * stood here, which keeps the branch and the address of the object; which statement it was is not known. This one only reads. */
    node = g_YiRenderWork.ent[i].head;
    if (node != 0) {
        node = node->next;
    }
    return 0;
}

int yiDObjToOMD(sptr buffer, int index) {
    return yiPacketConvToOMD(&g_YiRenderWork, (void *)buffer, index);
}

int yiRectToOMD(void *buf, int size, void *aux, int flags, void *matrix, float *min, float *max, int debug)
{
    if (!FFXIsDebug()) {
        debug = 0;
    }
    return yiOmd_BuildInBounds(&g_YiRenderWork, buf, size, aux, flags, matrix, min, max, debug);
}

void yiRectToOMD_old(void *buf, int size, void *aux, int flags, void *matrix, float *min, float *max)
{
    yiOmd_BuildInBounds(&g_YiRenderWork, buf, size, aux, flags, matrix, min, max, FFXIsDebug() != 0);
}

int yiRectToOMD_maketex(struct YiMesh1854D8 *mesh, float *min, float *max, int height, u64 frame, u64 scissor, float scale) {
    return yiPacketConvToOMD_DRAWACC(&g_YiRenderWork, mesh, min, max, height, frame, scissor, scale);
}

int yiRectToOMD_maketex_old(struct YiMesh1854D8 *mesh, float *min, float *max, u64 frame, u64 scissor, float scale) {
    return yiPacketConvToOMD_DRAWACC(&g_YiRenderWork, mesh, min, max, 0x100, frame, scissor, scale);
}

typedef struct YiVec4 {
    float v[4];
} YiVec4;

void sceVu0RotMatrixX(void *d, void *a, float r);
void sceVu0RotMatrixY(void *d, void *a, float r);
void sceVu0RotMatrixZ(void *d, void *a, float r);

void yiSetRotTransDObj(u32 i, YiVec4 *a, YiVec4 *b)
{
    Blk64 t;
    YiVec4 *rotation;
    YiVec4 *translation;

    if (i < g_YiRenderWork.dobjCount) {
        rotation = (YiVec4 *)g_YiRenderWork.ent[i].rotation;
        *rotation = *a;
        translation = (YiVec4 *)g_YiRenderWork.ent[i].translation;
        *translation = *b;
        sceVu0UnitMatrix(&t);
        yiRotMatrixSeq(&t, rotation->v, g_YiRenderWork.ent[i].rotationOrder);
        sceVu0TransMatrix(&t, &t, translation->v);
        *g_YiRenderWork.ent[i].matrix = t;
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
    for (i = 0; i < g_YiRenderWork.dobjCount; i++) {
        if (g_YiRenderWork.ent[i].maskBit == id) {
            *(YiVec4 *)g_YiRenderWork.ent[i].rotation = *a;
            *(YiVec4 *)g_YiRenderWork.ent[i].translation = *b;
            *g_YiRenderWork.ent[i].matrix = t;
        }
    }
}

void yiAddRotTransDObj(u32 i, float *a, float *b)
{
    Blk64 t;
    float *rotation;
    float *translation;

    if (i < g_YiRenderWork.dobjCount) {
        rotation = g_YiRenderWork.ent[i].rotation;
        sceVu0AddVector(rotation, rotation, a);
        translation = g_YiRenderWork.ent[i].translation;
        sceVu0AddVector(translation, translation, b);
        sceVu0UnitMatrix(&t);
        yiRotMatrixSeq(&t, rotation, g_YiRenderWork.ent[i].rotationOrder);
        sceVu0TransMatrix(&t, &t, translation);
        *g_YiRenderWork.ent[i].matrix = t;
    }
}

void yiAddRotTransGroup(int id, float *a, float *b)
{
    Blk64 unused; /* DEBT(PADDING): the frame has 0x40 bytes more, the size of the matrix in yiSetRotTransGroup */
    u32 i;

    for (i = 0; i < g_YiRenderWork.dobjCount; i++) {
        if (g_YiRenderWork.ent[i].maskBit == id) {
            yiAddRotTransDObj(i, a, b);
        }
    }
}

int yiGetMatrixDObj(u32 i, Blk64 *out)
{
    if (i >= g_YiRenderWork.dobjCount) {
        return -1;
    }
    *out = *g_YiRenderWork.ent[i].matrix;
    return 0;
}

int yiGetMatrixGroup(int id, Blk64 *out)
{
    u32 i;

    for (i = 0; i < g_YiRenderWork.dobjCount; i++) {
        if (g_YiRenderWork.ent[i].maskBit == id) {
            *out = *g_YiRenderWork.ent[i].matrix;
            return 0;
        }
    }
    return -1;
}

int yiSetMatrixDObj(u32 i, Blk64 *in)
{
    if (i >= g_YiRenderWork.dobjCount) {
        return -1;
    }
    *g_YiRenderWork.ent[i].matrix = *in;
    return 0;
}

int yiSetMatrixGroup(int id, Blk64 *in)
{
    u32 i;

    for (i = 0; i < g_YiRenderWork.dobjCount; i++) {
        if (g_YiRenderWork.ent[i].maskBit == id) {
            *g_YiRenderWork.ent[i].matrix = *in;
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

    for (i = 0; i < g_YiRenderWork.texturePageCount; i++) {
        bp = g_YiRenderWork.res[i].bp;
        size = g_YiRenderWork.res[i].w * g_YiRenderWork.res[i].h;
        switch (g_YiRenderWork.res[i].psm) {
        case SCE_GS_PSMT4:
            size /= 8;
            break;
        case SCE_GS_PSMT8:
            size /= 4;
            break;
        case SCE_GS_PSMCT16:
            size /= 2;
            break;
        case SCE_GS_PSMCT32:
        case SCE_GS_PSMCT24:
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

    sceVu0CopyVector(v, g_YiRenderWork.battleCenter);
    for (i = 0; i < 4; i++) {
        v[i] *= g_YiRenderWork.scaleFactor[i];
    }
}

void yiSetBattleCenter(void *input)
{
    int i;

    sceVu0CopyVector(g_YiRenderWork.battleCenter, input);
    for (i = 0; i < 4; i++) {
        g_YiRenderWork.battleCenter[i] /= g_YiRenderWork.scaleFactor[i];
    }
}

void yiSetCameraMulMatrix(YiMatrix *p)
{
    YiMatrix *m = &g_YiRenderWork.cameraMulMatrix;

    *m = *p;
}

void yiGetCameraMulMatrix(YiMatrix *p)
{
    YiMatrix *m = &g_YiRenderWork.cameraMulMatrix;

    *p = *m;
}

int yiAttachAnimDObj(int a, int b, int c) {
    return yiKeyFrame_attachDObj(&g_YiRenderWork, a, b, c);
}

void yiDisposeAnimDObj(int a, int b) {
    if (b < 0) {
        EE_PROTO(int (*)(void *, int, int), yiAnimDetachAll)(&g_YiRenderWork, a, b); /* a plain call at the end becomes a jump */
    } else {
        EE_PROTO(int (*)(void *, int, int), yiAnimDetach)(&g_YiRenderWork, a, b); /* a plain call at the end becomes a jump */
    }
}

u32 yiGetDObjStatus(u32 i) {
    if (i >= g_YiRenderWork.dobjCount) {
        return 0xFFFFFFFF;
    }
    return g_YiRenderWork.ent[i].flags;
}

void yiAttachChrDObj(int a, sptr b, int c) {
    yiKeyFrame_attachChrDObj(&g_YiRenderWork, a, b, c);
}

void yiSetMIMeParamDObj(u32 i, float *v)
{
    if (i < g_YiRenderWork.dobjCount) {
        g_YiRenderWork.ent[i].uvOffset[0] = *v;
    }
}

void yiTexSwapSetFrame(u32 i, u32 v)
{
    if (i < g_YiRenderWork.texSwapCount) {
        if (v < g_YiRenderWork.grp[i].frameCount) {
            g_YiRenderWork.grp[i].flags |= 1;
            g_YiRenderWork.grp[i].frame = v;
        }
    }
}

void yiLoadFieldParticle(char *bin, char *pdt)
{
    void *r;

    if (g_YiRenderWork.particleData != 0) {
        pppFpFree();
        g_YiRenderWork.particleData = 0;
        if (g_YiRenderWork.ownedParticleData != 0) {
            yiFree(g_YiRenderWork.ownedParticleData);
            g_YiRenderWork.ownedParticleData = 0;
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
        g_YiRenderWork.ownedParticleData = r;
        g_YiRenderWork.particleData = r;
        pppSetFpPdt(r);
    }
    yiClearLoadedObjTexIds(0);
}

void yiLoadFieldParticleNo(int n)
{
    char bin[0x100];
    char pdt[0x100];

    sprintf(bin, g_YiFieldParticleBinPathFmt, n);
    sprintf(pdt, g_YiFieldParticlePdtPathFmt, n);
    yiLoadFieldParticle(bin, pdt);
}

void yiLoadBattleFieldParticleNo(int n)
{
    char bin[0x100];
    char pdt[0x100];

    sprintf(bin, g_YiBattleFieldParticleBinPathFmt, n);
    sprintf(pdt, g_YiBattleFieldParticlePdtPathFmt, n);
    yiLoadFieldParticle(bin, pdt);
}

void yiClearLoadedObjTexIds(int c)
{
    switch (c) {
    case 0:
        g_YiLoadedObjGroup = -1;
        g_YiLoadedObjFile = -1;
        g_YiLoadedTexGroup = -1;
        g_YiLoadedTexFile = -1;
        break;
    case 1:
        g_YiLoadedTexGroup = -1;
        g_YiLoadedTexFile = -1;
        break;
    case 2:
        g_YiLoadedObjGroup = -1;
        g_YiLoadedObjFile = -1;
        break;
    }
}

void yiSetPreBgPage(int n)
{
    struct GuideSrc *r;

    if (g_YiRenderWork.mapFile != 0) {
        r = yiMapGetSection(g_YiRenderWork.mapFile, n + 2);
        if (r != 0) {
            Sg_MapSetPtr(r);
            Yn_PreBgChangeStage(n);
        }
    }
}

void yiSetIDPage(int n)
{
    struct GuideSrc *r;

    if (g_YiRenderWork.mapFile != 0) {
        r = yiMapGetSection(g_YiRenderWork.mapFile, n + 2);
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
    sceVu0NormalLightMatrix(g_YiRenderWork.lightMatrix.m[0], axis[0], axis[1], axis[2]);
    sceVu0LightColorMatrix((Vec4 *)&g_YiRenderWork.lightColorMatrix, col[0], col[1], col[2], col[3]);
}

void yiPushRenderState(void)
{
    int i;

    g_YiRenderWork.saved.renderFlags = g_YiRenderWork.renderFlags;
    g_YiRenderWork.saved.fogColor = g_YiRenderWork.fogColor;
    g_YiRenderWork.saved.fogLimit = g_YiRenderWork.fogLimit;
    g_YiRenderWork.saved.fogNear = g_YiRenderWork.fogNear;
    g_YiRenderWork.saved.fogFar = g_YiRenderWork.fogFar;
    sceVu0CopyVector(g_YiRenderWork.saved.fogParams, &g_YiRenderWork.fogSlope);
    sceVu0CopyVector(g_YiRenderWork.saved.colorMul, g_YiRenderWork.colorMul);
    sceVu0CopyVector(g_YiRenderWork.saved.colorAdd, g_YiRenderWork.colorAdd);
    for (i = 0; i < 128; i++) {
        g_YiRenderWork.saved.ent[i].uvOffset = g_YiRenderWork.ent[i].uvOffset[0];
        sceVu0CopyVector(g_YiRenderWork.saved.ent[i].rotation, g_YiRenderWork.ent[i].rotation);
        sceVu0CopyVector(g_YiRenderWork.saved.ent[i].translation, g_YiRenderWork.ent[i].translation);
        *g_YiRenderWork.saved.ent[i].matrix = *g_YiRenderWork.ent[i].matrix;
    }
}

void yiPopRenderState(void)
{
    int i;

    g_YiRenderWork.renderFlags = g_YiRenderWork.saved.renderFlags;
    g_YiRenderWork.fogColor = g_YiRenderWork.saved.fogColor;
    g_YiRenderWork.fogLimit = g_YiRenderWork.saved.fogLimit;
    g_YiRenderWork.fogNear = g_YiRenderWork.saved.fogNear;
    g_YiRenderWork.fogFar = g_YiRenderWork.saved.fogFar;
    sceVu0CopyVector(&g_YiRenderWork.fogSlope, g_YiRenderWork.saved.fogParams);
    sceVu0CopyVector(g_YiRenderWork.colorMul, g_YiRenderWork.saved.colorMul);
    sceVu0CopyVector(g_YiRenderWork.colorAdd, g_YiRenderWork.saved.colorAdd);
    for (i = 0; i < 128; i++) {
        g_YiRenderWork.ent[i].uvOffset[0] = g_YiRenderWork.saved.ent[i].uvOffset;
        sceVu0CopyVector(g_YiRenderWork.ent[i].rotation, g_YiRenderWork.saved.ent[i].rotation);
        sceVu0CopyVector(g_YiRenderWork.ent[i].translation, g_YiRenderWork.saved.ent[i].translation);
        *g_YiRenderWork.ent[i].matrix = *g_YiRenderWork.saved.ent[i].matrix;
    }
}
