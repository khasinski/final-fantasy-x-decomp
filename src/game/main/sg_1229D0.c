/* tu_040 0x1229d0-0x123844: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/id_map.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/globals.h"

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
    return D_00580C50;
}

void Sg_IdFixupAndSet(GuideSrc *m)
{
    s32 diff;
    int i;

    if (m == 0) {
        Sg_IdSetPtr(0);
        return;
    }
    D_00580C50 = (m->version >= 0x1203);
    diff = (s32)m - m->base;
    if (diff != 0) {
        GuideGrp *p;

        i = 0;
        p = (GuideGrp *)((u8 *)m->grp + diff);
        m->base = diff;
        m->vtx = (GuideVtx *)((u8 *)m->vtx + diff);
        m->grp = p;
        for (; i < m->ngrp; i++) {
            m->grp[i].tri = (GuideTri *)((u8 *)m->grp[i].tri + diff);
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
    D_0030890C++;
    if (D_0030890C >= 4) {
        D_0030890C = 0;
    }
    return D_0030890C;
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
        func_0011AAB8(1);
        return;
    }
    value0 = Sg_RegGetPtr(5);
    if (value0 != 0)
    {
        func_002F072C((s8 *) D_00580D18, (s8 *) value0);
    }
    value1 = Sg_RegGetPtr(7);
    if (value1 != 0)
    {
        func_002F072C(D_00580D58, (s8 *) value1);
    }
    value2 = Sg_RegGetPtr(6);
    if (value2 != 0)
    {
        func_002F072C((s8 *) D_00580C58, (s8 *) value2);
    }
    value3 = Sg_RegGetPtr(8);
    if (value3 != 0)
    {
        func_002F072C(D_00580C98, (s8 *) value3);
    }
    value4 = Sg_RegGetPtr(0xC);
    if (value4 != 0)
    {
        func_002F072C(D_00580D98, (s8 *) value4);
    }
    value5 = Sg_RegGetPtr(0xD);
    if (value5 != 0)
    {
        func_002F072C(D_00580CD8, (s8 *) value5);
    }
    func_0011AAB8(1 - Sg_RegGetValue(9));
}

void func_00122BF0(void)
{
    Sg_RegSetString(5, D_00580D18[0].b);
    Sg_RegSetString(7, D_00580D18[1].b);
    Sg_RegSetString(6, D_00580C58[0].b);
    Sg_RegSetString(8, D_00580C58[1].b);
    Sg_RegSetString(0xC, D_00580D18[2].b);
    Sg_RegSetString(0xD, D_00580C58[2].b);
}

void Sg_MapSetDirSelect(s32 a)
{
    D_00308910 = a;
    Sg_RegSetValue(14, a);
}

s32 Sg_MapGetDirSelect(void)
{
    return D_00308910;
}

Rec64 *Sg_MapGetName(s32 which)
{
    if (which != 0) {
        return &D_00580C58[D_00308910];
    }
    return &D_00580D18[D_00308910];
}

void Sg_MapSetName(const char *s, int on)
{
    if (on) {
        func_002F072C(D_00580C58[D_00308910].b, s);
    } else {
        func_002F072C(D_00580D18[D_00308910].b, s);
    }
    func_00122BF0();
}

void Sg_MapSetEnableShade(s8 v)
{
    D_00580DE0 = v;
}

s8 Sg_MapGetEnableShade(void)
{
    return D_00580DE0;
}

void func_00122D50(void) {
}

extern char *D_00580DD8;
extern char *D_00580DDC;
extern char D_00569FD0[];
extern char D_00569FF8[];
extern char D_0056A018[];
extern char D_0056A040[];
extern char D_0056A058[];
extern char D_0056A070[];

void Sg_MapInit(void)
{
    char path0[0x40];
    char path1[0x40];
    char base[0x50];
    GuideSrc *p;

    func_00122D50();
    yiReset();
    D_00308100[0] = 0;
    D_00580DD8 = (char *)D_00580D18[D_00308910].b;
    D_00580DDC = (char *)D_00580C58[D_00308910].b;
    switch (Sg_MapGetDirSelect()) {
    case 1:
        if (D_00580DE0 != 0) {
            func_002F0008(D_00308100, D_00569FD0, D_00580DD8, D_00580DDC);
            func_002F072C(path0, D_00580DDC);
            func_002F072C(path1, D_00580DDC);
            path0[4] = 0;
            path1[6] = 0;
            func_002F0008(base, D_00569FF8, path0, path1);
        } else {
            func_002F0008(base, D_00569FD0, D_00580DD8, D_00580DDC);
        }
        break;
    case 0:
        func_002F0008(base, D_00569FF8, D_00580DD8, D_00580DDC);
        break;
    case 2:
        func_002F0008(base, D_0056A018, D_00580DD8, D_00580DDC);
        break;
    }
    func_002F0008(path0, D_0056A040, base);
    func_002F0008(path1, D_0056A058, base);
    yiMapSetup(path0, path1);
    p = 0;
    if (D_00308100[0] != 0) {
        func_002F0008(path0, D_0056A070, D_00308100);
        p = Sg_PcRead(path0);
    }
    if (p == 0) {
        func_002F0008(path0, D_0056A070, base);
        p = Sg_PcRead(path0);
    }
    Sg_IdFixupAndSet(p);
    func_00122BF0();
}

void sceVu0RotTransPers(void *out, void *a, void *b, int c);

int Sg_IdProject(Quad *out, void *a1, void *a2)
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
    *out = *(Quad *)tmp;
    return 0;
}

void func_00123010(void)
{
    D_00308914 = (D_00308914 + 1) & 1;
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

extern s32 D_00580DE4;
extern Cmd16 *D_00580DE8;

typedef struct {
    u64 NLOOP : 15;
    u64 pad15 : 49;
    u64 regs;
} IdGifTag;

void Sg_IdDrawTriangles(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], Cmd16 *a3, DmaChannel *a4)
{
    float v[3][4];
    s32 rgba[4];
    Cmd16 *giftag;
    GuideTri *tri;
    s32 i;
    s32 count;
    Cmd16 *pkt = a3;

    D_00580DE8 = pkt;
    D_00580DE4 = 1;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x1000000000000001ULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000EEEEEEULL;
    D_00580DE4++;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x00000000000707FAULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000000047ULL;
    D_00580DE4++;
    giftag = &D_00580DE8[D_00580DE4];
    D_00580DE8[D_00580DE4].q.raw = 0x6005C00000008000ULL;
    giftag->id.d = 0x0000000000414141ULL;
    D_00580DE4++;
    tri = a1->tri;
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < a1->ntri; i++, tri++) {
        {
            GuideVtx *p = (GuideVtx *)(tri->v[0] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 1], v[0], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[1] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 3], v[1], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[2] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 5], v[2], a2) != 0) {
            continue;
        }
        {
            s32 col = Sg_IdGetShade(tri->surface);
            s32 idx = D_00580DE4;
            IdRgba *q = (IdRgba *)((idx << 4) + (u32)D_00580DE8);
            IdRgba *q2 = q + 2;
            IdRgba *q4 = q + 4;
            count++;
            q[0].r = q[0].g = q[0].b = (col << 3) & 0xF8;
            q[0].a = 0x80;
            q[2].r = q2->g = q2->b = (col >> 2) & 0xF8;
            q2->a = 0x80;
            q[4].r = q4->g = q4->b = (col >> 7) & 0xF8;
            q4->a = 0x80;
            D_00580DE4 = idx + 6;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)D_00580DE8)[0].q = 0;
    ((PktQ *)D_00580DE8)[0].w[0] = (D_00580DE4 - 1) | 0x70000000;
}

void Sg_IdDrawLines(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], Cmd16 *a3, DmaChannel *a4)
{
    float v[3][4];
    s32 rgba[4];
    Cmd16 *giftag;
    GuideTri *tri;
    s32 i;
    s32 count;
    Cmd16 *pkt = a3;

    D_00308914 = 0;
    switch (D_0030890C) {
    case 1:
        break;
    case 2:
        D_00308914 = 1;
        break;
    case 3:
        if (Sg_IdExistShade() != 0) {
            Sg_IdDrawTriangles(vertices, a1, a2, a3, a4);
            return;
        }
        break;
    }
    D_00580DE4 = 1;
    D_00580DE8 = pkt;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x1000000000000001ULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000EEEEEEULL;
    D_00580DE4++;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x00000000000707FAULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000000047ULL;
    D_00580DE4++;
    giftag = &D_00580DE8[D_00580DE4];
    D_00580DE8[D_00580DE4].q.raw = 0x4001C00000008000ULL;
    giftag->id.d = 0x0000000000004441ULL;
    D_00580DE4++;
    tri = a1->tri;
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < a1->ntri; i++, tri++) {
        {
            GuideVtx *p = (GuideVtx *)(tri->v[0] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 1], v[0], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[1] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 2], v[1], a2) != 0) {
            continue;
        }
        {
            GuideVtx *p = (GuideVtx *)(tri->v[2] * sizeof(*p) + (u32)vertices);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (Sg_IdProject((Quad *)&D_00580DE8[D_00580DE4 + 3], v[2], a2) != 0) {
            continue;
        }
        {
            u32 c = (D_00308914 != 0) ? (tri->surface & 0x3F) : (i & 0x3F);
            PktQ *q = (PktQ *)((D_00580DE4 << 4) + (u32)D_00580DE8);
            q[0].s[0] = (c & 3) << 6;
            q[0].s[1] = (c << 4) & 0xC0;
            q[0].s[2] = (c >> 4) << 6;
            q[0].s[3] = 0x80;
            D_00580DE4 += 4;
            count++;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)D_00580DE8)[0].q = 0;
    ((PktQ *)D_00580DE8)[0].w[0] = (D_00580DE4 - 1) | 0x70000000;
}

void Sg_IdDrawLines(GuideVtx *vertices, GuideGrp *a1, float (*a2)[4], Cmd16 *a3, DmaChannel *a4);

void Sg_IdDrawMain(void)
{
    Cmd16 *pkt = Sg_PacketGetPtr();
    GuideSrc *m = Sg_IdGetPtr();
    s32 i;
    Blk64 *b2;
    Blk64 *b1;
    float m1[4][4];
    float m2[4][4];

    if (m != 0 && D_0030890C != 0) {
        i = 0;
        b2 = Ch_SysGetScreenMatrixPtr();
        b1 = Ch_SysGetCameraMatrixPtr();
        func_002EF0D0(m2, 0, sizeof(m2));
        sceVu0UnitMatrix(m2);
        m2[0][0] = m2[1][1] = m2[2][2] = func_002EC440(func_002EBF18(1.0, func_002ED038(Sg_IdGetZoom())));
        sceVu0MulMatrix(m1, b1, b2);
        sceVu0MulMatrix(m1, m1, m2);
        for (; i < m->ngrp; i++) {
            Sg_IdDrawLines(m->vtx, &m->grp[i], m1, pkt, dmaGif);
            FlushCache(0);
            sceDmaSend(dmaGif, pkt);
            func_002DA610(0, 0);
        }
    }
}
