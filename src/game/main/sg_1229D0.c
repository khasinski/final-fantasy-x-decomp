/* tu_040 0x1229d0-0x123844: low; ~Sg (config/tu_map.tsv) */
/* The id map, the triangle mesh of a map with a surface number for each triangle. The file fixes the addresses in a
 * loaded mesh and makes it the current one; the map loader yi_171EF0.c calls this for each new map. In the drawing
 * modes 1 to 3 it draws the mesh over the picture for debugging, colored by triangle, surface or shade. It also loads
 * a map from the host PC by directory and map name, for the test function in sg_11E2C8.c. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/id_map.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/globals.h"
#ifdef FFX_TARGET_OPM
extern char g_SgIdInitName[], g_SgIdVersionError[], g_SgMapShadePathFmt[];
#endif

u32 Sg_IdGetShade(u32 v)
{
    if (Sg_IdExistShade()) {
        return v >> 17;
    }
    return 0x4210;
}

u32 Ch_IdGetShade(Chr *chr)
{
    u32 v = chr->surface;

    if (Sg_IdExistShade()) {
        return v >> 17;
    }
    return 0x4210;
}

s8 Sg_IdExistShade(void)
{
    return g_SgIdShadeFlag;
}

void Sg_IdFixupAndSet(GuideSrc *m)
{
    s32 diff;
    int i;

    if (m == 0) {
        Sg_IdSetPtr(0);
        return;
    }
#ifdef FFX_TARGET_OPM
    if (m->version < 0x723) {
        yiAssert(0, g_SgIdInitName, g_SgIdVersionError);
    }
#endif
    g_SgIdShadeFlag = (m->version >= 0x1203);
    diff = DISC_ADDR(m) - m->base;
    if (diff != 0) {
        u32 grp;

        i = 0;
        grp = m->grp + diff;
        m->base = diff;
        DISC_MOVE(GuideVtx, m->vtx, diff);
        m->grp = grp;
        for (; i < m->ngrp; i++) {
            DISC_MOVE(GuideTri, DISC_GET(GuideGrp, m->grp)[i].tri, diff);
        }
    }
    Sg_IdSetPtr(m);
}

void Sg_MapSetPtr(GuideSrc *map)
{
    Sg_IdFixupAndSet(map);
}

s32 Sg_SwitchDrawId(void)
{
    g_SgIdDrawMode++;
    if (g_SgIdDrawMode >= 4) {
        g_SgIdDrawMode = 0;
    }
    return g_SgIdDrawMode;
}

void Sg_IdInitAll(void)
{
    Sg_IdSetPtr(0);
}

void Sg_MapInitAll(void)
{
    u8 *value0;
    u8 *value1;
    u8 *value2;
    u8 *value3;
    u8 *value4;
    u8 *value5;

    if (ffx_debugmode == 0)
    {
        Sg_SetResource9(1);
        return;
    }
    value0 = Sg_RegGetPtr(5);
    if (value0 != 0)
    {
        strcpy((s8 *) g_SgMapDirNames, (s8 *) value0);
    }
    value1 = Sg_RegGetPtr(7);
    if (value1 != 0)
    {
        strcpy(g_SgMapDirName1, (s8 *) value1);
    }
    value2 = Sg_RegGetPtr(6);
    if (value2 != 0)
    {
        strcpy((s8 *) g_SgMapNames, (s8 *) value2);
    }
    value3 = Sg_RegGetPtr(8);
    if (value3 != 0)
    {
        strcpy(g_SgMapName1, (s8 *) value3);
    }
    value4 = Sg_RegGetPtr(0xC);
    if (value4 != 0)
    {
        strcpy(g_SgMapDirName2, (s8 *) value4);
    }
    value5 = Sg_RegGetPtr(0xD);
    if (value5 != 0)
    {
        strcpy(g_SgMapName2, (s8 *) value5);
    }
    Sg_SetResource9(1 - EE_PROTO(int (*)(int), Sg_RegGetValue)(9 HOST_ONLY(, 0))) /* entry 9 has one byte, so the default is not used */;
}

void Sg_MapSaveNamesToReg(void)
{
    Sg_RegSetString(5, g_SgMapDirNames[0].text);
    Sg_RegSetString(7, g_SgMapDirNames[1].text);
    Sg_RegSetString(6, g_SgMapNames[0].text);
    Sg_RegSetString(8, g_SgMapNames[1].text);
    Sg_RegSetString(0xC, g_SgMapDirNames[2].text);
    Sg_RegSetString(0xD, g_SgMapNames[2].text);
}

void Sg_MapSetDirSelect(s32 a)
{
    g_SgMapDirSelect = a;
    Sg_RegSetValue(14, a);
}

s32 Sg_MapGetDirSelect(void)
{
    return g_SgMapDirSelect;
}

SgMapName *Sg_MapGetName(s32 which)
{
    if (which != 0) {
        return &g_SgMapNames[g_SgMapDirSelect];
    }
    return &g_SgMapDirNames[g_SgMapDirSelect];
}

void Sg_MapSetName(const char *s, int on)
{
    if (on) {
        strcpy(g_SgMapNames[g_SgMapDirSelect].text, s);
    } else {
        strcpy(g_SgMapDirNames[g_SgMapDirSelect].text, s);
    }
    Sg_MapSaveNamesToReg();
}

void Sg_MapSetEnableShade(s8 v)
{
    g_SgMapEnableShade = v;
}

s8 Sg_MapGetEnableShade(void)
{
    return g_SgMapEnableShade;
}

void Sg_MapInitNop(void) {
}

extern char *g_SgMapCurDirName;
extern char *g_SgMapCurName;
extern char g_SgMapPathSugiDataFmt[];
extern char g_SgMapPathMasterFmt[];
extern char g_SgMapPathBtlMasterFmt[];
extern char g_SgMapObjDataFileFmt[];
extern char g_SgMapTexDataFileFmt[];
extern char g_SgMapIdFileFmt[];

void Sg_MapInit(void)
{
    char path0[0x40];
    char path1[0x40];
    char base[0x50];
    GuideSrc *p;

    Sg_MapInitNop();
    yiReset();
    g_SgStringWorkBuf[0] = 0;
    g_SgMapCurDirName = (char *)g_SgMapDirNames[g_SgMapDirSelect].text;
    g_SgMapCurName = (char *)g_SgMapNames[g_SgMapDirSelect].text;
    switch (Sg_MapGetDirSelect()) {
    case 1:
        if (g_SgMapEnableShade != 0) {
            sprintf(g_SgStringWorkBuf, g_SgMapPathSugiDataFmt, g_SgMapCurDirName, g_SgMapCurName);
            strcpy(path0, g_SgMapCurName);
            strcpy(path1, g_SgMapCurName);
            path0[4] = 0;
            path1[6] = 0;
            sprintf(base, g_SgMapPathMasterFmt, path0, path1);
#ifdef FFX_TARGET_OPM
            DebugPrintf(g_SgMapShadePathFmt, g_SgStringWorkBuf, base);
#endif
        } else {
            sprintf(base, g_SgMapPathSugiDataFmt, g_SgMapCurDirName, g_SgMapCurName);
        }
        break;
    case 0:
        sprintf(base, g_SgMapPathMasterFmt, g_SgMapCurDirName, g_SgMapCurName);
        break;
    case 2:
        sprintf(base, g_SgMapPathBtlMasterFmt, g_SgMapCurDirName, g_SgMapCurName);
        break;
    }
    sprintf(path0, g_SgMapObjDataFileFmt, base);
    sprintf(path1, g_SgMapTexDataFileFmt, base);
    yiMapSetup(path0, path1);
    p = 0;
    if (g_SgStringWorkBuf[0] != 0) {
        sprintf(path0, g_SgMapIdFileFmt, g_SgStringWorkBuf);
        p = Sg_PcRead(path0);
    }
    if (p == 0) {
        sprintf(path0, g_SgMapIdFileFmt, base);
        p = Sg_PcRead(path0);
    }
    Sg_IdFixupAndSet(p);
    Sg_MapSaveNamesToReg();
}


int Sg_IdProject(u_long128 *out, void *a1, void *a2)
{
    s32 tmp[4];

    sceVu0RotTransPers(tmp, a2, a1, 0);
    if (tmp[2] < 0) {
        return 1;
    }
    if (tmp[0] < 0x6600) {
        return 1;
    }
    if (tmp[0] > 0x9A00) {
        return 1;
    }
    if (tmp[1] < 0x7000) {
        return 1;
    }
    if (tmp[1] > 0x9000) {
        return 1;
    }
    tmp[3] = 0;
    *out = *(u_long128 *)tmp;
    return 0;
}

void Sg_IdToggleColorBySurface(void)
{
    g_SgIdColorBySurface = (g_SgIdColorBySurface + 1) & 1;
}

typedef struct {
    s32 r, g, b, a;
} IdRgba;

typedef union {
    u_long128 q;
    u32 w[4];
    s32 s[4];
    u64 d[2];
} PktQ;

extern s32 g_SgIdPacketIndex;
extern GsAdEntry *g_SgIdPacket;

typedef struct {
    u64 NLOOP : 15;
    u64 pad15 : 49;
    u64 regs;
} IdGifTag;

void Sg_IdDrawTriangles(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], GsAdEntry *a3, DmaChannel *a4)
{
    float v[3][4];
    s32 rgba[4];
    GsAdEntry *giftag;
    GuideTri *tri;
    s32 i;
    s32 count;
    GsAdEntry *pkt = a3;

    g_SgIdPacket = pkt;
    g_SgIdPacketIndex = 1;
    *(u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex] = 0;
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x1000000000000001ULL;
    g_SgIdPacket[g_SgIdPacketIndex].reg.d = 0x0000000000EEEEEEULL;
    g_SgIdPacketIndex++;
    *(u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex] = 0;
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x00000000000707FAULL;
    g_SgIdPacket[g_SgIdPacketIndex].reg.d = GS_REG_TEST_1;
    g_SgIdPacketIndex++;
    giftag = &g_SgIdPacket[g_SgIdPacketIndex];
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x6005C00000008000ULL;
    giftag->reg.d = 0x0000000000414141ULL;
    g_SgIdPacketIndex++;
    tri = DISC_PTR(GuideTri, a1->tri);
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < a1->ntri; i++, tri++) {
        {
            GuideVtx *p = (GuideVtx *)(tri->v[0] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 1], v[0], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[1] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 3], v[1], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[2] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 5], v[2], a2) != 0) {
            continue;
        }
        {
            s32 col = Sg_IdGetShade(tri->surface);
            s32 idx = g_SgIdPacketIndex;
            IdRgba *q = (IdRgba *)((idx << 4) + (uptr)g_SgIdPacket);
            IdRgba *q2 = q + 2;
            IdRgba *q4 = q + 4;
            count++;
            q[0].r = q[0].g = q[0].b = (col << 3) & 0xF8;
            q[0].a = 0x80;
            q[2].r = q2->g = q2->b = (col >> 2) & 0xF8;
            q2->a = 0x80;
            q[4].r = q4->g = q4->b = (col >> 7) & 0xF8;
            q4->a = 0x80;
            g_SgIdPacketIndex = idx + 6;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)g_SgIdPacket)[0].q = 0;
    ((PktQ *)g_SgIdPacket)[0].w[0] = (g_SgIdPacketIndex - 1) | 0x70000000;
}

void Sg_IdDrawLines(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], GsAdEntry *a3, DmaChannel *a4)
{
    float v[3][4];
    s32 rgba[4];
    GsAdEntry *giftag;
    GuideTri *tri;
    s32 i;
    s32 count;
    GsAdEntry *pkt = a3;

    g_SgIdColorBySurface = 0;
    switch (g_SgIdDrawMode) {
    case 1:
        break;
    case 2:
        g_SgIdColorBySurface = 1;
        break;
    case 3:
        if (Sg_IdExistShade() != 0) {
            Sg_IdDrawTriangles(vertices, a1, a2, a3, a4);
            return;
        }
        break;
    }
    g_SgIdPacketIndex = 1;
    g_SgIdPacket = pkt;
    *(u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex] = 0;
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x1000000000000001ULL;
    g_SgIdPacket[g_SgIdPacketIndex].reg.d = 0x0000000000EEEEEEULL;
    g_SgIdPacketIndex++;
    *(u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex] = 0;
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x00000000000707FAULL;
    g_SgIdPacket[g_SgIdPacketIndex].reg.d = GS_REG_TEST_1;
    g_SgIdPacketIndex++;
    giftag = &g_SgIdPacket[g_SgIdPacketIndex];
    g_SgIdPacket[g_SgIdPacketIndex].data.raw = 0x4001C00000008000ULL;
    giftag->reg.d = 0x0000000000004441ULL;
    g_SgIdPacketIndex++;
    tri = DISC_PTR(GuideTri, a1->tri);
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < a1->ntri; i++, tri++) {
        {
            GuideVtx *p = (GuideVtx *)(tri->v[0] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 1], v[0], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[1] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 2], v[1], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[2] * sizeof(*p) + (uptr)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (Sg_IdProject((u_long128 *)&g_SgIdPacket[g_SgIdPacketIndex + 3], v[2], a2) != 0) {
            continue;
        }
        {
            u32 c = (g_SgIdColorBySurface != 0) ? (tri->surface & 0x3F) : (i & 0x3F);
            PktQ *q = (PktQ *)((g_SgIdPacketIndex << 4) + (uptr)g_SgIdPacket);
            q[0].s[0] = (c & 3) << 6;
            q[0].s[1] = (c << 4) & 0xC0;
            q[0].s[2] = (c >> 4) << 6;
            q[0].s[3] = 0x80;
            g_SgIdPacketIndex += 4;
            count++;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)g_SgIdPacket)[0].q = 0;
    ((PktQ *)g_SgIdPacket)[0].w[0] = (g_SgIdPacketIndex - 1) | 0x70000000;
}

void Sg_IdDrawLines(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], GsAdEntry *a3, DmaChannel *a4);

void Sg_IdDrawMain(void)
{
    GsAdEntry *pkt = Sg_PacketGetPtr();
    GuideSrc *m = Sg_IdGetPtr();
    s32 i;
    Blk64 *b2;
    Blk64 *b1;
    float m1[4][4];
    float m2[4][4];

    if (m != 0 && g_SgIdDrawMode != 0) {
        i = 0;
        b2 = Ch_SysGetScreenMatrixPtr();
        b1 = Ch_SysGetCameraMatrixPtr();
        memset(m2, 0, sizeof(m2));
        sceVu0UnitMatrix(m2);
        m2[0][0] = m2[1][1] = m2[2][2] = dptofp(dpdiv(1.0, fptodp(Sg_IdGetZoom())));
        sceVu0MulMatrix(m1, b1, b2);
        sceVu0MulMatrix(m1, m1, m2);
        for (; i < m->ngrp; i++) {
            Sg_IdDrawLines(DISC_PTR(GuideVtx, m->vtx), &DISC_PTR(GuideGrp, m->grp)[i], m1, pkt, dmaGif);
            FlushCache(0);
            sceDmaSend(dmaGif, pkt);
            sceGsSyncPath(0, 0);
        }
    }
}

#ifndef FFX_PARTIAL_EE
s32 g_SgMapDirSelect PAL_DATA("sg_map_dir") = 1;
#endif
