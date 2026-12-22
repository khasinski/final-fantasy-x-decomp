/* tu_033 0x11e2c8-0x11eda0: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Sg_GsUV(int x, int y)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.id.d = 3;
    D_00580928[i].cmd.q.v.x = x << 4;
    D_00580928[i].cmd.q.v.y = y << 4;
    D_00580928[i].cmd.q.v.z = 0;
    D_00580920 = i + 1;
}

void Sg_GsUV2(int x, int y)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.id.d = 3;
    D_00580928[i].cmd.q.v.x = (x << 4) + 0xF;
    D_00580928[i].cmd.q.v.y = (y << 4) + 0xF;
    D_00580928[i].cmd.q.v.z = 0;
    D_00580920 = i + 1;
}

void Sg_GsTEXFLUSH(void)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.id.d = 0x3F;
    D_00580920 = i + 1;
}

void Sg_Gs0(void)
{
    sgClearQword(&D_00580928[D_00580920].data.ul128);
}

Cmd16 *Sg_GsGet(void)
{
    return &D_00580928[D_00580920].cmd;
}

void Sg_GsInc(void)
{
    D_00580920++;
}

void Sg_DbColor(s32 a, s32 b, s32 c)
{
    u8 *p = D_00580934;

    if (ffx_debugmode) {
        p[0] = 2;
        p[1] = a;
        p[2] = b;
        p[3] = c;
        D_00580934 += 4;
    }
}

void Sg_DbLine(void)
{
    u8 *p = D_00580934;

    if (ffx_debugmode) {
        *(s16 *)(p + 2) = 1; /* DEBT(CAST): s16 stores through the byte cursor (a union/s16 member does not reload the cursor like the original); DEBT(ORDER): scheduler flips these two stores */
        *(s16 *)p = 1;
        D_00580934 += 4;
    }
}

void Sg_DbLineStrip(void)
{
    u8 *p = D_00580934;

    if (ffx_debugmode) {
        *(s16 *)(p + 2) = 2; /* DEBT(CAST), DEBT(ORDER): see Sg_DbLine */
        *(s16 *)p = 1;
        D_00580934 += 4;
    }
}

void Sg_DbVertex(float *v)
{
    s32 *p = (s32 *)D_00580934;

    if (ffx_debugmode) {
        p[0] = 3;
        ((float *)p)[1] = v[0];
        ((float *)p)[2] = v[1];
        ((float *)p)[3] = v[2];
        D_00580934 += 0x10;
    }
}

void Sg_Db2DVertex(s32 a, s32 b)
{
    u8 *p = D_00580934;

    if (ffx_debugmode) {
        *(s16 *)p = 4; /* DEBT(CAST): see Sg_DbLine */
        *(s16 *)(p + 2) = a;
        *(s16 *)(p + 4) = b;
        D_00580934 += 8;
    }
}

void Sg_DbBox(s32 x, s32 y, s32 width, s32 height)
{
    s32 right;
    s32 bottom;

    Sg_DbLineStrip();
    right = x + width;
    Sg_Db2DVertex(x, y);
    bottom = y + height;
    Sg_Db2DVertex(right, y);
    Sg_Db2DVertex(right, bottom);
    Sg_Db2DVertex(x, bottom);
    Sg_Db2DVertex(x, y);
}

void Sg_DbBoxX(s32 left, s32 top, s32 right, s32 bottom)
{
    Sg_DbLineStrip();
    Sg_Db2DVertex(left, top);
    Sg_Db2DVertex(right, top);
    Sg_Db2DVertex(right, bottom);
    Sg_Db2DVertex(left, bottom);
    Sg_Db2DVertex(left, top);
}

extern float D_00580938[];
extern float D_00580970[];
extern char D_00569D58[];
extern char D_00569D60[];
extern char D_00569D70[];
extern void *D_005809A4;
void Ch_MemMoveSetTrigger(void);
void Sg_MapSetName(char *, int);
void Sg_MapInit(void);
void Sg_GsXYZF2L(int arg0, int arg1, int arg2);


void Sg_DbInitTables(void)
{
    int i;
    float a;

    for (i = 0; i < 13; i++) {
        a = (float)i * (3.141592f * 2.0f) / 12.0f;
        D_00580970[i] = func_002E8648(a);
        D_00580938[i] = func_002E89C0(a);
    }
}

void Sg_DbNull(float *v, float r)
{
    float p[4];

    Sg_DbLine();
    p[0] = v[0] - r;
    p[1] = v[1];
    p[2] = v[2];
    Sg_DbVertex(p);
    p[0] = v[0] + r;
    Sg_DbVertex(p);
    p[1] = v[1] - r;
    p[0] = v[0];
    Sg_DbVertex(p);
    p[1] = v[1] + r;
    Sg_DbVertex(p);
    p[2] = v[2] - r;
    p[1] = v[1];
    Sg_DbVertex(p);
    p[2] = v[2] + r;
    Sg_DbVertex(p);
}

void Sg_DbCircle(float *v, float r)
{
    int i;
    float p[4];

    Sg_DbLineStrip();
    for (i = 0; i < 13; i++) {
        p[0] = v[0] + D_00580938[i] * r;
        p[2] = v[2] + D_00580970[i] * r;
        p[1] = v[1];
        Sg_DbVertex(p);
    }
}

void Sg_DbCircleXY(float *v, float r)
{
    int i;
    float p[4];

    Sg_DbLineStrip();
    for (i = 0; i < 13; i++) {
        p[0] = v[0] + D_00580938[i] * r;
        p[1] = v[1] + D_00580970[i] * r;
        p[2] = v[2];
        Sg_DbVertex(p);
    }
}

void Sg_DbCircleYZ(float *v, float r)
{
    int i;
    float p[4];

    Sg_DbLineStrip();
    for (i = 0; i < 13; i++) {
        p[1] = v[1] + D_00580938[i] * r;
        p[2] = v[2] + D_00580970[i] * r;
        p[0] = v[0];
        Sg_DbVertex(p);
    }
}

void Sg_DbSphere(float *v, float r)
{
    float p[4];
    float r2;
    float h;
    float nr;

    Sg_DbCircle(v, r);
    Sg_DbCircleXY(v, r);
    Sg_DbCircleYZ(v, r);
    r2 = r * r;
    h = r * 0.5f;
    nr = sqrtf((r2 * r2 - r2 * (h * h)) / r2);
    p[0] = v[0];
    p[1] = v[1] - h;
    p[2] = v[2];
    Sg_DbCircle(p, nr);
    p[1] = v[1] + h;
    Sg_DbCircle(p, nr);
}

void Sg_DbColor8(s32 f)
{
    Sg_DbColor((f & 2) ? 0xFF : 0, (f & 4) ? 0xFF : 0, (f & 1) ? 0xFF : 0);
}

void Sg_DbInitAll(void)
{
    if (ffx_debugmode) {
        D_00580930 = D_00580934 = func_0011D420(0x10000, 6, D_00569D50, 0x209);
        Sg_DbInitTables();
    }
}

void Sg_DbDraw(void)
{
    float v[4];
    int out[4];
    float m[16];
    u8 *p;

    if (ffx_debugmode) {
        sceVu0UnitMatrix(m);
        p = (u8 *)Ch_SysGetCameraMatrixPtr();
        sceVu0MulMatrix(m, p, Ch_SysGetScreenMatrixPtr());
        p = D_00580934;
        *p = 0;
        Sg_GsSetPacket(Sg_PacketGetPtr());
        Sg_GsStart();
        Sg_GsTEST(1, 1, 0, 0, 0, 0, 0, 0);
        p = D_00580930;
        while (*p != 0) {
            switch (*p) {
            case 1:
                Sg_GsPRIM(*(u16 *)(p + 2));
                p += 4;
                break;
            case 2:
                Sg_GsRGBAQ(p[1], p[2], p[3], 0x80);
                p += 4;
                break;
            case 4:
                Sg_GsXYZF2L(*(u16 *)(p + 2), *(u16 *)(p + 4), 0);
                p += 8;
                break;
            case 3:
                v[0] = *(float *)(p + 4);
                v[1] = *(float *)(p + 8);
                v[2] = *(float *)(p + 12);
                v[3] = 1.0f;
                p += 0x10;
                sceVu0RotTransPers(out, m, v, 0);
                Sg_GsXYZF2L(out[0], out[1], out[2]);
                break;
            }
        }
        Sg_GsEnd();
        D_00580934 = D_00580930;
    }
}

void func_0011ECC8(void) {
}

int Sg_Test(int cmd)
{
    switch (cmd) {
    case 2:
        D_005809A4 = user_malloc(0x10000, 6, D_00569D58, 0xB);
        break;
    case 3:
        user_free(D_005809A4, 6);
        Ch_MemMoveSetTrigger();
        break;
    case 0:
        Sg_MapSetName(D_00569D60, 0);
        Sg_MapSetName(D_00569D70, 1);
        Sg_MapInit();
        break;
    case 1:
        break;
    }
    return cmd;
}
