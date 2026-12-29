/* tu_033 0x11e2c8-0x11eda0: low; ~Sg (config/tu_map.tsv) */
/* Debug drawing with lines. In debug mode the calls for color, line, box, circle and sphere only write commands into
 * a buffer; the main loop draws them once per frame and empties the buffer. Ch_DrawIcons uses it to show the height
 * and collision radius of a character. The file starts with the last GS packet helpers of sggs_packet.c and ends with a
 * test function that a script can call. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void Sg_GsUV(int x, int y)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.reg.d = 3;
    g_SgGsPacket[i].cmd.data.xyz.x = x << 4;
    g_SgGsPacket[i].cmd.data.xyz.y = y << 4;
    g_SgGsPacket[i].cmd.data.xyz.z = 0;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsUV2(int x, int y)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.reg.d = 3;
    g_SgGsPacket[i].cmd.data.xyz.x = (x << 4) + 0xF;
    g_SgGsPacket[i].cmd.data.xyz.y = (y << 4) + 0xF;
    g_SgGsPacket[i].cmd.data.xyz.z = 0;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsTEXFLUSH(void)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.reg.d = GS_REG_TEXFLUSH;
    g_SgGsPacketIndex = i + 1;
}

void Sg_Gs0(void)
{
    sgClearQword(&g_SgGsPacket[g_SgGsPacketIndex].data.ul128);
}

GsAdEntry *Sg_GsGet(void)
{
    return &g_SgGsPacket[g_SgGsPacketIndex].cmd;
}

void Sg_GsInc(void)
{
    g_SgGsPacketIndex++;
}

void Sg_DbColor(s32 a, s32 b, s32 c)
{
    u8 *p = g_SgDbBufferCur;

    if (ffx_debugmode) {
        p[0] = 2;
        p[1] = a;
        p[2] = b;
        p[3] = c;
        g_SgDbBufferCur += 4;
    }
}

void Sg_DbLine(void)
{
    s16 *p = (s16 *)g_SgDbBufferCur;

    if (ffx_debugmode) {
        p[0] = 1;
        p[1] = 1;
        g_SgDbBufferCur += 4;
    }
}

void Sg_DbLineStrip(void)
{
    s16 *p = (s16 *)g_SgDbBufferCur;

    if (ffx_debugmode) {
        p[0] = 1;
        p[1] = 2;
        g_SgDbBufferCur += 4;
    }
}

void Sg_DbVertex(float *v)
{
    s32 *p = (s32 *)g_SgDbBufferCur;

    if (ffx_debugmode) {
        p[0] = 3;
        ((float *)p)[1] = v[0];
        ((float *)p)[2] = v[1];
        ((float *)p)[3] = v[2];
        g_SgDbBufferCur += 0x10;
    }
}

void Sg_Db2DVertex(s32 a, s32 b)
{
    s16 *p = (s16 *)g_SgDbBufferCur;

    if (ffx_debugmode) {
        p[0] = 4;
        p[1] = a;
        p[2] = b;
        g_SgDbBufferCur += 8;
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

extern float g_SgDbSinTable[];
extern float g_SgDbCosTable[];
extern char g_SgTestSrcFileName[];
extern char g_SgTestMapDirName[];
extern char g_SgTestMapName[];
extern void *g_SgTestBuf;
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
        g_SgDbCosTable[i] = cosf(a);
        g_SgDbSinTable[i] = sinf(a);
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
        p[0] = v[0] + g_SgDbSinTable[i] * r;
        p[2] = v[2] + g_SgDbCosTable[i] * r;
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
        p[0] = v[0] + g_SgDbSinTable[i] * r;
        p[1] = v[1] + g_SgDbCosTable[i] * r;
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
        p[1] = v[1] + g_SgDbSinTable[i] * r;
        p[2] = v[2] + g_SgDbCosTable[i] * r;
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
        g_SgDbBufferStart = g_SgDbBufferCur = user_mallocD(0x10000, MEM_OWNER_SUGI, g_SgDbSrcFileName, 0x209);
        Sg_DbInitTables();
    }
}

#ifdef FFX_TARGET_OPM
extern char g_SgDbErrCodeFmt[], g_SgTestSyncFmt[];
void DebugPrintf(char *fmt, ...);
#endif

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
        p = g_SgDbBufferCur;
        *p = 0;
        Sg_GsSetPacket(Sg_PacketGetPtr());
        Sg_GsStart();
        Sg_GsTEST(1, 1, 0, 0, 0, 0, 0, 0);
        p = g_SgDbBufferStart;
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
#ifdef FFX_TARGET_OPM
            default:
                DebugPrintf(g_SgDbErrCodeFmt, *p);
                break;
#endif
            }
        }
        Sg_GsEnd();
        g_SgDbBufferCur = g_SgDbBufferStart;
    }
}

void Sg_Dmy(void) {
}

int Sg_Test(int cmd)
{
    switch (cmd) {
    case 2:
        g_SgTestBuf = user_malloc(0x10000, MEM_OWNER_SUGI, g_SgTestSrcFileName, 0xB);
        break;
    case 3:
        user_free(g_SgTestBuf, MEM_OWNER_SUGI);
        Ch_MemMoveSetTrigger();
        break;
    case 1:
#ifdef FFX_TARGET_OPM
        DebugPrintf(g_SgTestSyncFmt, g_SgFrameCount);
#endif
        break;
    case 0:
        Sg_MapSetName(g_SgTestMapDirName, 0);
        Sg_MapSetName(g_SgTestMapName, 1);
        Sg_MapInit();
        break;
    }
    return cmd;
}
