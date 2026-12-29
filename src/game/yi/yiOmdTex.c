/* tu_133 0x184ea0-0x187260: low; ~yiPacketConvToOMD (config/tu_map.tsv) */
/* Gives an OMD piece of the map, made by yiOmd.c, a texture of its own: it draws the piece from above into a
 * frame buffer area and then maps that picture onto the piece by its X and Z positions, with all vertex colors set to
 * 0x80. Earthquake (09342), for example, uses it. The file also holds the debug window for fog color, limit, near and
 * far, and the 8x16 font of the debug text and the movie code. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_env.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_values.h"
#include "ffx/dma_channel.h"
#include "ffx/model_work.h"
#include "ffx/model_draw.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_map.h"
#include "ffx/funcs.h"

void yiDrawAcc_SendPacket(void *packet, s32 qwc) {
    DmaChannel *gif;

    Sg_MFIFOSync();
    sceGsSyncPath(0, 0);
    gif = sceDmaGetChan(DMA_CHAN_GIF);
    sceDmaSync(gif, 0, 0x100);
    gif->chcr.bytes[0] |= DMA_CHCR_DIR;
    gif->chcr.bytes[0] |= DMA_CHCR_TTE;
    gif->chcr.bytes[0] &= ~DMA_CHCR_TIE;
    DMA_SET_NORMAL_MODE(gif);
    FlushCache(0);
    sceDmaSendN(gif, packet, qwc);
    sceGsSyncPath(0, 0);
}

typedef struct {
    u64 x0 : 11;
    u64 pad0 : 5;
    u64 x1 : 11;
    u64 pad1 : 5;
    u64 y0 : 11;
    u64 pad2 : 5;
    u64 y1 : 11;
    u64 pad3 : 5;
} YiScissorBits;

typedef union {
    GifTagWords gif;
    GsAdWords ad;
} YiQw;

typedef struct {
    u64 fbp : 9;
    u64 pad0 : 7;
    u64 fbw : 6;
    u64 pad1 : 2;
    u64 psm : 6;
    u64 pad2 : 2;
    u64 fbmsk : 32;
} YiGsFrame;

static inline void yi_qw_reg(GsAdWords *p, u64 val, int reg)
{
    p->dataLo = (u32)(val & 0xFFFFFFFFULL);
    p->dataHi = (u32)(val >> 32);
    p->regLo = reg;
    p->regHi = 0;
}

static inline void yi_qw_scissor(GsAdWords *p, u64 val)
{
    p->dataLo = (u32)(val & 0xFFFFFFFFULL);
    p->dataHi = (u32)(val >> 32);
    p->regLo = GS_REG_SCISSOR_1;
    p->regHi = 0;
}

/* Clear the full display with depth writes masked, then clear the region
 * used as a texture and mask its alpha channel for the map draw. */
void yiDrawAcc_SendClearPacket(u64 frame, u64 scissor, int w, int h)
{
    GsAdWords buf[32];
    GsAdWords *p;
    YiScissorBits *sb;
    GifTagWords *pkt;
    GsAdWords *start;
    int ox, oy;
    int ex, ey;
    int tx, ty;

    start = buf;
    pkt = (GifTagWords *)buf;
    p = buf;
    pkt->tagLo = GIF_TAG_EOP;
    pkt->tagHi = SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1) >> 32;
    pkt->regsLo = GIF_REG_AD;
    pkt->regsHi = 0;
    p++;
    yi_qw_reg(p++, SCE_GS_SET_XYOFFSET(0x8000, 0x8000), GS_REG_XYOFFSET_1);
    yi_qw_reg(p++, SCE_GS_SET_FRAME(0x108, 8, SCE_GS_PSMCT24, 0), GS_REG_FRAME_1);
    yi_qw_reg(p++, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 1), GS_REG_ZBUF_1);
    yi_qw_reg(p++, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    yi_qw_reg(p++, GS_PRIM_SPRITE, GS_REG_PRIM);
    yi_qw_reg(p++, (u64)1 << 32, GS_REG_RGBAQ);
    yi_qw_reg(p++, 0x73007000, GS_REG_XYZ2);
    yi_qw_reg(p++, 0x8D009000, GS_REG_XYZ2);
    if (frame != 0) {
        ((YiGsFrame *)&frame)->fbmsk = 0;
        yi_qw_reg(p++, frame, GS_REG_FRAME_1);
    } else {
        yi_qw_reg(p++, SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16, 0), GS_REG_FRAME_1);
    }
    if (scissor != 0) {
        int cy;
        sb = (YiScissorBits *)&scissor;
        w = sb->x1 - sb->x0 + 1;
        h = sb->y1 - sb->y0 + 1;
        cy = sb->y1 + 1;
        ty = cy;
        tx = sb->x1 + 1;
        ty >>= 1;
        tx >>= 1;
        oy = 0x800 - ty;
        ox = 0x800 - tx;
        yi_qw_scissor(p++, scissor);
        yi_qw_reg(p++, SCE_GS_SET_XYOFFSET(ox << 4, (u32)(oy << 4)), GS_REG_XYOFFSET_1);
        ox += sb->x0;
        oy += sb->y0;
        ex = ox + w;
        ey = oy + h;
    } else {
        oy = 0x800 - h / 2;
        ox = 0x800 - w / 2;
        yi_qw_reg(p++, SCE_GS_SET_XYOFFSET(ox << 4, (u32)(oy << 4)), GS_REG_XYOFFSET_1);
        ex = ox + w;
        ey = oy + h;
    }
    yi_qw_reg(p++, SCE_GS_SET_ZBUF(0x108, SCE_GS_PSMZ24, 0), GS_REG_ZBUF_1);
    yi_qw_reg(p++, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    yi_qw_reg(p++, GS_PRIM_SPRITE, GS_REG_PRIM);
    yi_qw_reg(p++, 0xFF000000 | ((u64)1 << 32), GS_REG_RGBAQ);
    yi_qw_reg(p++, (ox << 4) | ((u64)(oy << 4) << 16), GS_REG_XYZ3);
    yi_qw_reg(p++, (ex << 4) | ((u64)(ey << 4) << 16), GS_REG_XYZ2);
    yi_qw_reg(p++, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3), GS_REG_TEST_1);
    yi_qw_reg(p++, 0, GS_REG_TEXFLUSH);
    if (frame != 0) {
        ((YiGsFrame *)&frame)->fbmsk = 0xFF000000;
        yi_qw_reg(p++, frame, GS_REG_FRAME_1);
    } else {
        yi_qw_reg(p++, SCE_GS_SET_FRAME(0xD0, 8, SCE_GS_PSMCT16, 0xFF000000), GS_REG_FRAME_1);
    }
    pkt->tagLo |= (p - (GsAdWords *)pkt) - 1;
    yiDrawAcc_SendPacket(start, p - start);
}



void yiDrawAcc_SendFramePacket(void)
{
    YiQw pkt[16];
    int dbuff;
    u32 fbp;
    u64 frame;
    GsAdWords *frameReg, *scissorReg, *offsetReg;

    Sg_GetDBuffDC(&dbuff);
    if (dbuff & 1) {
        fbp = 0;
    } else {
        fbp = OP_FRAME_BLOCKS * 64;
    }
    frame = SCE_GS_SET_FRAME(fbp >> 11, 8, SCE_GS_PSMCT24, 0);

    pkt->gif.tagLo = GIF_TAG_EOP | 3;
    pkt->gif.tagHi = SCE_GIF_SET_TAG(0, 0, 0, 0, 0, 1) >> 32;
    pkt->gif.regsLo = GIF_REG_AD;
    pkt->gif.regsHi = 0;

    frameReg = &pkt[1].ad;
    frameReg->dataLo = (int)frame;
    frameReg->dataHi = (int)(frame >> 32);
    frameReg->regLo = GS_REG_FRAME_1;
    frameReg->regHi = 0;

    scissorReg = &pkt[2].ad;
    scissorReg->dataLo = 512 << 16;
    scissorReg->regHi = 0;
    scissorReg->regLo = GS_REG_SCISSOR_1;
    scissorReg->dataHi = 416 << 16;

    offsetReg = &pkt[3].ad;
    offsetReg->dataLo = 0x7000;
    offsetReg->regHi = 0;
    offsetReg->regLo = GS_REG_XYOFFSET_1;
    offsetReg->dataHi = 0x7300;

    yiDrawAcc_SendPacket(pkt, 4);
}

extern float g_YiBoundsMinInit;
extern float g_YiBoundsMaxInit;

int yiBoundsMinMax(OmdH *mesh, float *min, float *max)
{
    int i;
    int j;
    float *v;

    v = (float *)omdVertices(mesh);
    for (i = 0; i < 3; i++) {
        min[i] = g_YiBoundsMinInit;
        max[i] = g_YiBoundsMaxInit;
    }
    min[3] = 1.0f;
    max[3] = 1.0f;
    for (i = 0; i < mesh->vc; i++) {
        for (j = 0; j < 3; j++) {
            if (min[j] > v[j]) {
                min[j] = v[j];
            }
            if (max[j] < v[j]) {
                max[j] = v[j];
            }
        }
        v += 4;
    }
    NO_RESULT;
}

static inline int yi_log2_16(int v)
{
    int r = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((v >> i) & 1) {
            r = i;
        }
    }
    return r;
}

/* Project the XZ coordinates to texel centers in the captured region. */
void yiPolyTexMapXZ(OmdH *mesh, float *min, float *max, int height, float scale, u64 frame, u64 scissor)
{
    float uv[3][4];
    float size[4];
    u64 clamp;
    YiGsFrame *fb;
    int tw;
    int th;
    float u_off;
    float v_off;
    float u_scale;
    float v_scale;
    float du;
    float dv;
    u64 tex0;
    int i;
    int j;
    float *verts;
    u8 *cur;
    int blk_cnt;

    fb = (YiGsFrame *)&frame;
    if (scissor == 0) {
        tw = 0x100;
        th = 0x100;
        clamp = SCE_GS_SET_CLAMP(2, 2, 0, 255, 0, 255);
        u_off = 0.0f;
        v_off = 0.0f;
        u_scale = 1.0f;
        v_scale = 1.0f;
    } else {
        YiScissorBits *sb = (YiScissorBits *)&scissor;
        int sw = (int)((float)sb->x1 - (float)sb->x0 + 1.0f);
        int sh = (int)((float)sb->y1 - (float)sb->y0 + 1.0f);

        tw = (u32)fb->fbw << 6;
        /* Group the lower bounds together before appending each upper
         * bound. Building CLAMP in field order changes the EE shifts. */
        clamp = ((((u64)(u32)sb->x0 << 4) | ((u64)(u32)sb->y0 << 24)) |
                 (((u64)(u32)sb->x1 << 14) | SCE_GS_SET_CLAMP(2, 2, 0, 0, 0, 0))) |
                ((u64)(u32)sb->y1 << 34);
        th = height;
        u_off = (float)sb->x0 / (float)tw;
        v_off = (float)sb->y0 / (float)th;
        u_scale = (float)sw / (float)tw;
        v_scale = (float)sh / (float)th;
    }

    du = 0.5f / (float)tw;
    dv = 0.5f / (float)th;

    if (frame == 0) {
        int lw = yi_log2_16(tw);
        int lh = yi_log2_16(th);
        u64 width = ((u64)lw << 26) | ((u64)SCE_GS_PSMCT16 << 51);
        u64 page = ((u64)lh << 30) | SCE_GS_SET_TEX0(0x1A00, 8, SCE_GS_PSMCT16, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        tex0 = (width | page) | SCE_GS_SET_TEX0(0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 3);
    } else {
        int lh = yi_log2_16(th);
        int lw = yi_log2_16(tw);
        u32 tbp = (u32)fb->fbp * GS_BLOCKS_PER_PAGE;
        u32 tbw = (u32)fb->fbw << 14;
        u32 psm = (u32)fb->psm << 20;
        u64 page = (u64)(psm | (tbp | tbw)) | ((u64)SCE_GS_PSMCT16 << 51);
        u64 sizeBits = ((u64)lh << 30) | ((u64)lw << 26);
        tex0 = (page | sizeBits) | SCE_GS_SET_TEX0(0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 3);
    }

    for (j = 0; j < 3; j++) {
        size[j] = max[j] - min[j];
    }

    verts = (float *)omdVertices(mesh);
    {
        s16 count = mesh->pc;
        OmdH *header;
        cur = (u8 *)mesh;
        header = (OmdH *)cur;
        cur += offsetof(OmdH, prim);
        if (count > 0) {
            OmdExtendedGroup *blk;
            blk = (OmdExtendedGroup *)cur;
            blk_cnt = 1;
            cur += sizeof(*blk);
            while (blk->header.ptype != OMD_PRIM_END) {
                blk->header.tex0.words[0] = tex0 & 0xFFFFFFFFULL;
                blk->header.tex0.words[1] = tex0 >> 32;
                ((u32 *)&blk->tex0)[0] = tex0 & 0xFFFFFFFFULL;
                ((u32 *)&blk->tex0)[1] = tex0 >> 32;
                blk->clamp = clamp;
                for (i = 0; i < blk->header.pc; i++) {
                    switch (blk->header.ptype) {
                    case OMD_EXTENDED_G3:
                        {
                            u8 *colors = (u8 *)((OmdG3 *)cur)->col;
                            colors[0] = colors[1] = colors[2] = colors[3] =
                            colors[4] = colors[5] = colors[6] = colors[7] =
                            colors[8] = colors[9] = colors[10] = colors[11] = 0x80;
                            cur += sizeof(OmdG3);
                            blk_cnt++;
                        }
                        break;
                    case OMD_EXTENDED_GT3:
                        {
                            OmdTriangle20 *t = (OmdTriangle20 *)cur;
                            u8 *colors = (u8 *)t->face.col;
                            cur += sizeof(*t);
                            colors[0] = colors[1] = colors[2] = colors[3] =
                            colors[4] = colors[5] = colors[6] = colors[7] =
                            colors[8] = colors[9] = colors[10] = colors[11] = 0x80;
                            uv[0][0] = (verts[t->face.v[0] * 4 + 0] - min[0]) / size[0];
                            uv[0][1] = (-verts[t->face.v[0] * 4 + 2] - min[2]) / size[2];
                            uv[1][0] = (verts[t->face.v[1] * 4 + 0] - min[0]) / size[0];
                            uv[1][1] = (-verts[t->face.v[1] * 4 + 2] - min[2]) / size[2];
                            uv[2][0] = (verts[t->face.v[2] * 4 + 0] - min[0]) / size[0];
                            uv[2][1] = (-verts[t->face.v[2] * 4 + 2] - min[2]) / size[2];
                            for (j = 0; j < 3; j++) {
                                float *p = uv[j];
                                p[0] = p[0] * u_scale + u_off + du;
                                p[1] = p[1] * v_scale + v_off + dv;
                            }
                            t->st[0][0] = (s16)(uv[0][0] * 4096.0f);
                            t->st[0][1] = (s16)(uv[0][1] * 4096.0f);
                            t->st[1][0] = (s16)(uv[1][0] * 4096.0f);
                            t->st[1][1] = (s16)(uv[1][1] * 4096.0f);
                            t->st[2][0] = (s16)(uv[2][0] * 4096.0f);
                            t->st[2][1] = (s16)(uv[2][1] * 4096.0f);
                            blk_cnt++;
                        }
                        break;
                    }
                }
                if (blk_cnt >= header->pc) {
                    break;
                }
                blk = (OmdExtendedGroup *)cur;
                blk_cnt++;
                cur += sizeof(*blk);
            }
        }
    }
}

void op_gs1_transfer(void);
void yiSendTexPacket(sptr work);
void yiSendClutPacket(YiRenderWork *ctx);

int yiPacketConvToOMD_DRAWACC(YiRenderWork *work, struct YiMesh1854D8 *model, float *cornerA, float *cornerB,
                              int height, u64 frame, u64 scissor, float scale)
{
    OmdH *mesh = (OmdH *)model;
    float min[4];
    float max[4];
    float sc[4];
    Matrix4 mat;
    YiScissorBits *sc_bits;
    int w;
    int h;
    int i;
    int j;
    float dx;
    float dz;
    float sx;
    float sz;
    float cx;
    float cz;
    float negMinZ;
    float negMaxZ;

    float fw;
    float fh;

    if (scissor != 0) {
        sc_bits = (YiScissorBits *)&scissor;
        w = (int)sc_bits->x1 - (int)sc_bits->x0 + 1;
        h = (int)sc_bits->y1 - (int)sc_bits->y0 + 1;
    } else {
        w = 0x100;
        h = 0x100;
    }

    if (cornerA == 0 || cornerB == 0) {
        yiBoundsMinMax(mesh, min, max);
    } else {
        yiBoundsMinMax(mesh, min, max);
        if (cornerA[0] < cornerB[0]) {
            min[0] = cornerA[0];
            max[0] = cornerB[0];
        } else {
            min[0] = cornerB[0];
            max[0] = cornerA[0];
        }
        if (cornerA[2] < cornerB[2]) {
            min[2] = cornerA[2];
            max[2] = cornerB[2];
        } else {
            min[2] = cornerB[2];
            max[2] = cornerA[2];
        }
    }

    fw = (float)w;
    fh = (float)h;
    negMinZ = -min[2];
    negMaxZ = -max[2];
    max[2] = negMinZ;
    min[2] = negMaxZ;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mat.m[i][j] = 0.0f;
        }
    }

    dz = max[2] - min[2];
    dx = max[0] - min[0];
    sz = (fh / dz) * scale;
    sx = (fw / dx) * scale;
    cz = (dz * 0.5f + min[2]) * sz;
    cx = (dx * 0.5f + min[0]) * sx;

    mat.m[0][0] = sx;
    mat.m[1][2] = -1.0f;
    mat.m[2][1] = -sz;
    sc[2] = sz;
    sc[0] = sx;
    mat.m[3][0] = (float)(((int)sc_bits->x0 >> 1) + 0x800) - cx;
    mat.m[3][1] = (float)(((int)sc_bits->y0 >> 1) + 0x800) - cz;
    mat.m[3][2] = 1000.0f - min[1];
    mat.m[3][3] = 1.0f;

    sceGsSyncPath(0, 0);
    op_gs1_transfer();
    sceGsSyncPath(0, 0);
    yiDrawAcc_SendClearPacket(frame, scissor, w, h);
    yiSendTexPacket((sptr)work);
    yiSendClutPacket(work);
    op_md_draw_map_test(mesh, &mat, Sg_PacketGetPtr());
    sceGsSyncPath(0, 0);
    yiDrawAcc_SendFramePacket();
    yiPolyTexMapXZ(mesh, min, max, height, scale, frame, scissor);
    return 0;
}

extern char g_YiGuiFogTitleStr[];
extern char g_YiGuiFogRedLabel[];
extern char g_YiGuiFogDecButtonLabel[];
extern char g_YiGuiFogIncButtonLabel[];
extern char g_YiGuiFogGreenLabel[];
extern char g_YiGuiFogBlueLabel[];
extern char g_YiGuiFogLimitStr[];
extern char g_YiGuiFogNearStr[];
extern char g_YiGuiFogFarStr[];
extern char g_YiGuiFogToggleEmptyLabel[];
extern char g_YiGuiFogDisableStr[];
extern char g_YiGuiFogEnableStr[];
extern char g_YiGuiFogColorFmt[];
extern char g_YiGuiFogRangeValueFmt[];

extern void *Sg_MemGetTmp(int size);
extern void *memset(void *dst, int value, int count);
extern void yiRender_setfogparam(YiRenderWork *work);
extern void yiRender_setupparamGS(YiRenderWork *work);
extern void *func_202F3B0(void *w);
extern void func_202F3A8(void *w, void *p);
extern void func_202F3F0(void *w, const char *s);
extern void func_202F768(void *w, int id, const char *s, int x, int y, int cw, int ch);
extern void func_202F740(void *w, int id, const char *s, int x, int y, int cw, int ch);
extern void func_202EEE0(void *w, int id, const char *s);
extern void func_20324F0(int y);
extern void func_20324B8(int x);
extern void func_2032970(const char *fmt, int v);

enum {
    FOG_WINDOW_INIT = 0x8001,
    FOG_WINDOW_STEP = 0x8005,
    FOG_WINDOW_CLICK = 0x8006,
    FOG_WINDOW_STEP_TEN = 0x8009,
    FOG_WINDOW_DRAW = 0x8011
};

enum {
    FOG_RED = 1, FOG_RED_DEC, FOG_RED_INC,
    FOG_GREEN = 5, FOG_GREEN_DEC, FOG_GREEN_INC,
    FOG_BLUE = 9, FOG_BLUE_DEC, FOG_BLUE_INC,
    FOG_LIMIT = 13, FOG_LIMIT_DEC, FOG_LIMIT_INC,
    FOG_NEAR = 17, FOG_NEAR_DEC, FOG_NEAR_INC,
    FOG_FAR = 21, FOG_FAR_DEC, FOG_FAR_INC,
    FOG_TOGGLE = 25
};

int yiGui_setfogparam_proc(void *win, int msg, int param)
{
    char buf[0x100];
    int v;

    func_202F3B0(win);
    switch (msg) {
    case FOG_WINDOW_INIT: {
        void *p = Sg_MemGetTmp(0x54);
        memset(p, 0, 0x54);
        func_202F3A8(win, p);
        func_202F3F0(win, g_YiGuiFogTitleStr);
        func_202F768(win, FOG_RED, g_YiGuiFogRedLabel, 0, 0, 0x30, 0xA);
        func_202F740(win, FOG_RED_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0, 0x10, 0xA);
        func_202F740(win, FOG_RED_INC, g_YiGuiFogIncButtonLabel, 0x80, 0, 0x10, 0xA);
        func_202F768(win, FOG_GREEN, g_YiGuiFogGreenLabel, 0, 0xB, 0x30, 0xA);
        func_202F740(win, FOG_GREEN_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0xB, 0x10, 0xA);
        func_202F740(win, FOG_GREEN_INC, g_YiGuiFogIncButtonLabel, 0x80, 0xB, 0x10, 0xA);
        func_202F768(win, FOG_BLUE, g_YiGuiFogBlueLabel, 0, 0x16, 0x30, 0xA);
        func_202F740(win, FOG_BLUE_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0x16, 0x10, 0xA);
        func_202F740(win, FOG_BLUE_INC, g_YiGuiFogIncButtonLabel, 0x80, 0x16, 0x10, 0xA);
        func_202F768(win, FOG_LIMIT, g_YiGuiFogLimitStr, 0, 0x21, 0x30, 0xA);
        func_202F740(win, FOG_LIMIT_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0x21, 0x10, 0xA);
        func_202F740(win, FOG_LIMIT_INC, g_YiGuiFogIncButtonLabel, 0x80, 0x21, 0x10, 0xA);
        func_202F768(win, FOG_NEAR, g_YiGuiFogNearStr, 0, 0x2C, 0x30, 0xA);
        func_202F740(win, FOG_NEAR_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0x2C, 0x10, 0xA);
        func_202F740(win, FOG_NEAR_INC, g_YiGuiFogIncButtonLabel, 0x80, 0x2C, 0x10, 0xA);
        func_202F768(win, FOG_FAR, g_YiGuiFogFarStr, 0, 0x37, 0x30, 0xA);
        func_202F740(win, FOG_FAR_DEC, g_YiGuiFogDecButtonLabel, 0x40, 0x37, 0x10, 0xA);
        func_202F740(win, FOG_FAR_INC, g_YiGuiFogIncButtonLabel, 0x80, 0x37, 0x10, 0xA);
        func_202F740(win, FOG_TOGGLE, g_YiGuiFogToggleEmptyLabel, 0, 0x42, 0x80, 0xA);
        if (g_YiRenderWork.renderFlags & YI_RENDER_IGNORE_FOG_LIMIT) {
            func_202EEE0(win, FOG_TOGGLE, g_YiGuiFogDisableStr);
        } else {
            func_202EEE0(win, FOG_TOGGLE, g_YiGuiFogEnableStr);
        }
        break;
    }
    case FOG_WINDOW_CLICK:
        if (param == FOG_TOGGLE) {
            if (g_YiRenderWork.renderFlags & YI_RENDER_IGNORE_FOG_LIMIT) {
                g_YiRenderWork.renderFlags ^= YI_RENDER_IGNORE_FOG_LIMIT;
            } else {
                g_YiRenderWork.renderFlags |= YI_RENDER_IGNORE_FOG_LIMIT;
            }
        }
        if (g_YiRenderWork.renderFlags & YI_RENDER_IGNORE_FOG_LIMIT) {
            func_202EEE0(win, FOG_TOGGLE, g_YiGuiFogDisableStr);
        } else {
            func_202EEE0(win, FOG_TOGGLE, g_YiGuiFogEnableStr);
        }
        break;
    case FOG_WINDOW_STEP:
        switch (param) {
        case FOG_RED_DEC:
            if (g_YiRenderWork.fogColor.c[0] != 0) {
                g_YiRenderWork.fogColor.c[0]--;
            }
            break;
        case FOG_RED_INC:
            if (g_YiRenderWork.fogColor.c[0] < 0xFF) {
                g_YiRenderWork.fogColor.c[0]++;
            }
            break;
        case FOG_GREEN_DEC:
            if (g_YiRenderWork.fogColor.c[1] != 0) {
                g_YiRenderWork.fogColor.c[1]--;
            }
            break;
        case FOG_GREEN_INC:
            if (g_YiRenderWork.fogColor.c[1] < 0xFF) {
                g_YiRenderWork.fogColor.c[1]++;
            }
            break;
        case FOG_BLUE_DEC:
            if (g_YiRenderWork.fogColor.c[2] != 0) {
                g_YiRenderWork.fogColor.c[2]--;
            }
            break;
        case FOG_BLUE_INC:
            if (g_YiRenderWork.fogColor.c[2] < 0xFF) {
                g_YiRenderWork.fogColor.c[2]++;
            }
            break;
        case FOG_LIMIT_DEC:
            v = (int)g_YiRenderWork.fogLimit;
            if (v > 0) {
                v--;
            }
            g_YiRenderWork.fogLimit = (float)v;
            break;
        case FOG_LIMIT_INC:
            v = (int)g_YiRenderWork.fogLimit;
            if (v < 0xFF) {
                v++;
            }
            g_YiRenderWork.fogLimit = (float)v;
            break;
        case FOG_NEAR_DEC:
            v = (int)g_YiRenderWork.fogNear;
            if (v > 0) {
                v--;
            }
            g_YiRenderWork.fogNear = (float)v;
            break;
        case FOG_NEAR_INC:
            v = (int)g_YiRenderWork.fogNear;
            if (v < 9999) {
                v++;
            }
            g_YiRenderWork.fogNear = (float)v;
            break;
        case FOG_FAR_DEC:
            v = (int)g_YiRenderWork.fogFar;
            if (v > 0) {
                v--;
            }
            g_YiRenderWork.fogFar = (float)v;
            break;
        case FOG_FAR_INC:
            v = (int)g_YiRenderWork.fogFar;
            if (v < 9999) {
                v++;
            }
            g_YiRenderWork.fogFar = (float)v;
            break;
        }
        yiRender_setfogparam(&g_YiRenderWork);
        yiRender_setupparamGS(&g_YiRenderWork);
        break;
    case FOG_WINDOW_STEP_TEN:
        switch (param) {
        case FOG_RED_DEC:
            if (g_YiRenderWork.fogColor.c[0] > 10) {
                g_YiRenderWork.fogColor.c[0] -= 10;
            } else {
                g_YiRenderWork.fogColor.c[0] = 0;
            }
            break;
        case FOG_RED_INC:
            if (g_YiRenderWork.fogColor.c[0] < 255 - 10) {
                g_YiRenderWork.fogColor.c[0] += 10;
            } else {
                g_YiRenderWork.fogColor.c[0] = 255;
            }
            break;
        case FOG_GREEN_DEC:
            if (g_YiRenderWork.fogColor.c[1] > 10) {
                g_YiRenderWork.fogColor.c[1] -= 10;
            } else {
                g_YiRenderWork.fogColor.c[1] = 0;
            }
            break;
        case FOG_GREEN_INC:
            if (g_YiRenderWork.fogColor.c[1] < 255 - 10) {
                g_YiRenderWork.fogColor.c[1] += 10;
            } else {
                g_YiRenderWork.fogColor.c[1] = 255;
            }
            break;
        case FOG_BLUE_DEC:
            if (g_YiRenderWork.fogColor.c[2] > 10) {
                g_YiRenderWork.fogColor.c[2] -= 10;
            } else {
                g_YiRenderWork.fogColor.c[2] = 0;
            }
            break;
        case FOG_BLUE_INC:
            if (g_YiRenderWork.fogColor.c[2] < 255 - 10) {
                g_YiRenderWork.fogColor.c[2] += 10;
            } else {
                g_YiRenderWork.fogColor.c[2] = 255;
            }
            break;
        case FOG_LIMIT_DEC:
            v = (int)g_YiRenderWork.fogLimit;
            if (v > 10) {
                v -= 10;
            } else {
                v = 0;
            }
            g_YiRenderWork.fogLimit = (float)v;
            break;
        case FOG_LIMIT_INC:
            v = (int)g_YiRenderWork.fogLimit;
            if (v < 255 - 10) {
                v += 10;
            } else {
                v = 255;
            }
            g_YiRenderWork.fogLimit = (float)v;
            break;
        case FOG_NEAR_DEC:
            v = (int)g_YiRenderWork.fogNear;
            if (v > 10) {
                v -= 10;
            } else {
                v = 0;
            }
            g_YiRenderWork.fogNear = (float)v;
            break;
        case FOG_NEAR_INC:
            v = (int)g_YiRenderWork.fogNear;
            if (v < 9999 - 10) {
                v += 10;
            } else {
                v = 9999;
            }
            g_YiRenderWork.fogNear = (float)v;
            break;
        case FOG_FAR_DEC:
            v = (int)g_YiRenderWork.fogFar;
            if (v > 10) {
                v -= 10;
            } else {
                v = 0;
            }
            g_YiRenderWork.fogFar = (float)v;
            break;
        case FOG_FAR_INC:
            v = (int)g_YiRenderWork.fogFar;
            if (v < 9999 - 10) {
                v += 10;
            } else {
                v = 9999;
            }
            g_YiRenderWork.fogFar = (float)v;
            break;
        }
        yiRender_setfogparam(&g_YiRenderWork);
        yiRender_setupparamGS(&g_YiRenderWork);
        break;
    case FOG_WINDOW_DRAW: {
        int val;
        func_20324F0(2);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogColorFmt, g_YiRenderWork.fogColor.c[0]);
        func_20324F0(0xD);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogColorFmt, g_YiRenderWork.fogColor.c[1]);
        func_20324F0(0x18);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogColorFmt, g_YiRenderWork.fogColor.c[2]);
        val = (int)g_YiRenderWork.fogLimit;
        func_20324F0(0x23);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogRangeValueFmt, val);
        val = (int)g_YiRenderWork.fogNear;
        func_20324F0(0x2E);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogRangeValueFmt, val);
        val = (int)g_YiRenderWork.fogFar;
        func_20324F0(0x39);
        func_20324B8(0x54);
        func_2032970(g_YiGuiFogRangeValueFmt, val);
        break;
    }
    }
    return 0;
}

TEXT_PADDING(0xAC);
#ifdef FFX_TARGET_JP
#define YI_FONT_ALIGN 16
#else
#define YI_FONT_ALIGN 8
#endif
/* 8x16 ASCII bitmap font (102 glyphs x 16 bytes, embedded in .text). */
const u8 g_YiAsciiFont8x16[0x660] TEXT_SECTION __attribute__((aligned(YI_FONT_ALIGN))) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /*   */
    0x00, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00, 0x10, 0x38, 0x10, /* ! */
    0x6C, 0x6C, 0x24, 0x24, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* " */
    0x00, 0x12, 0x12, 0x12, 0x7F, 0x24, 0x24, 0x24, 0x24, 0x24, 0xFE, 0x48, 0x48, 0x48, 0x48, 0x00, /* # */
    0x10, 0x38, 0x54, 0x92, 0x96, 0x90, 0x50, 0x38, 0x14, 0x12, 0xD2, 0x92, 0x94, 0x78, 0x10, 0x10, /* $ */
    0x02, 0x62, 0x94, 0x94, 0x94, 0x98, 0x68, 0x10, 0x10, 0x2C, 0x32, 0x52, 0x52, 0x52, 0x8C, 0x80, /* % */
    0x00, 0x30, 0x48, 0x48, 0x48, 0x50, 0x20, 0x2E, 0x54, 0x54, 0x94, 0x88, 0x8C, 0x72, 0x00, 0x00, /* & */
    0xE0, 0xE0, 0x20, 0x20, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* ' */
    0x02, 0x04, 0x08, 0x08, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x08, 0x08, 0x04, 0x02, /* ( */
    0x80, 0x40, 0x20, 0x20, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x20, 0x20, 0x40, 0x80, /* ) */
    0x00, 0x00, 0x00, 0x10, 0x38, 0x92, 0xD6, 0x38, 0xD6, 0x92, 0x38, 0x10, 0x00, 0x00, 0x00, 0x00, /* * */
    0x00, 0x00, 0x00, 0x10, 0x10, 0x10, 0x10, 0xFE, 0x10, 0x10, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00, /* + */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0xE0, 0x20, 0x20, 0xC0, /* , */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* - */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xE0, 0xE0, 0x40, 0x00, /* . */
    0x02, 0x02, 0x04, 0x04, 0x08, 0x08, 0x08, 0x10, 0x10, 0x10, 0x20, 0x20, 0x40, 0x40, 0x80, 0x80, /* / */
    0x00, 0x18, 0x24, 0x24, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x00, /* 0 */
    0x00, 0x10, 0x70, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x7C, 0x00, 0x00, /* 1 */
    0x00, 0x18, 0x24, 0x42, 0x62, 0x02, 0x04, 0x08, 0x08, 0x10, 0x20, 0x22, 0x42, 0x7E, 0x00, 0x00, /* 2 */
    0x00, 0x38, 0x44, 0x82, 0x82, 0x02, 0x04, 0x38, 0x04, 0x02, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* 3 */
    0x00, 0x08, 0x18, 0x28, 0x28, 0x48, 0x48, 0x88, 0x88, 0xFE, 0x08, 0x08, 0x08, 0x3C, 0x00, 0x00, /* 4 */
    0x00, 0xFC, 0x80, 0x80, 0x80, 0xB8, 0xC4, 0x82, 0x02, 0x02, 0xC2, 0x82, 0x44, 0x38, 0x00, 0x00, /* 5 */
    0x00, 0x3C, 0x42, 0x46, 0x80, 0x80, 0xB8, 0xC4, 0x82, 0x82, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* 6 */
    0x00, 0xFE, 0x82, 0x82, 0x04, 0x04, 0x04, 0x08, 0x08, 0x08, 0x08, 0x10, 0x10, 0x10, 0x10, 0x00, /* 7 */
    0x00, 0x38, 0x44, 0x82, 0x82, 0x82, 0x44, 0x38, 0x44, 0x82, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* 8 */
    0x00, 0x38, 0x44, 0x82, 0x82, 0x82, 0x82, 0x46, 0x3A, 0x02, 0x02, 0x82, 0x44, 0x38, 0x00, 0x00, /* 9 */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, /* : */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x38, 0x00, 0x00, 0x00, 0x00, 0x38, 0x38, 0x18, 0x10, 0x30, /* ; */
    0x02, 0x04, 0x04, 0x08, 0x08, 0x10, 0x10, 0x20, 0x20, 0x10, 0x10, 0x08, 0x08, 0x04, 0x04, 0x02, /* < */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* = */
    0x80, 0x40, 0x40, 0x20, 0x20, 0x10, 0x10, 0x08, 0x08, 0x10, 0x10, 0x20, 0x20, 0x40, 0x40, 0x80, /* > */
    0x00, 0x38, 0x44, 0x82, 0xC2, 0x02, 0x04, 0x04, 0x08, 0x10, 0x10, 0x00, 0x00, 0x10, 0x38, 0x10, /* ? */
    0x00, 0x3C, 0x42, 0x82, 0x9A, 0xA6, 0xA2, 0xA2, 0xA2, 0xA6, 0x9A, 0x80, 0x42, 0x3C, 0x00, 0x00, /* @ */
    0x00, 0x10, 0x28, 0x28, 0x28, 0x44, 0x44, 0x44, 0x44, 0x7C, 0x82, 0x82, 0x82, 0xC6, 0x00, 0x00, /* A */
    0x00, 0xF8, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0xFC, 0x00, 0x00, /* B */
    0x00, 0x3A, 0x46, 0x42, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x82, 0x42, 0x42, 0x3C, 0x00, 0x00, /* C */
    0x00, 0xF8, 0x44, 0x44, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x44, 0x44, 0xF8, 0x00, 0x00, /* D */
    0x00, 0xFE, 0x42, 0x42, 0x40, 0x48, 0x48, 0x78, 0x48, 0x48, 0x42, 0x42, 0x42, 0xFE, 0x00, 0x00, /* E */
    0x00, 0xFE, 0x42, 0x42, 0x40, 0x48, 0x48, 0x78, 0x48, 0x48, 0x40, 0x40, 0x40, 0xF0, 0x00, 0x00, /* F */
    0x00, 0x1A, 0x26, 0x42, 0x40, 0x80, 0x80, 0x8F, 0x82, 0x82, 0x82, 0x42, 0x66, 0x1A, 0x00, 0x00, /* G */
    0x00, 0xE7, 0x42, 0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0xE7, 0x00, 0x00, /* H */
    0x00, 0xFE, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0xFE, 0x00, 0x00, /* I */
    0x00, 0x1F, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x82, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* J */
    0x00, 0xE6, 0x44, 0x44, 0x48, 0x48, 0x70, 0x50, 0x48, 0x48, 0x44, 0x44, 0x42, 0xE3, 0x00, 0x00, /* K */
    0x00, 0xF0, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x42, 0x42, 0x42, 0xFE, 0x00, 0x00, /* L */
    0x00, 0x82, 0xC6, 0xAA, 0xAA, 0xAA, 0x92, 0x92, 0x92, 0x82, 0x82, 0x82, 0x82, 0xC6, 0x00, 0x00, /* M */
    0x00, 0x87, 0xC2, 0xA2, 0xA2, 0xA2, 0x92, 0x92, 0x92, 0x8A, 0x8A, 0x8A, 0x86, 0xC2, 0x00, 0x00, /* N */
    0x00, 0x38, 0x44, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* O */
    0x00, 0xF8, 0x44, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x40, 0x40, 0x40, 0x40, 0xF0, 0x00, 0x00, /* P */
    0x00, 0x38, 0x44, 0x44, 0x82, 0x82, 0x82, 0x82, 0x82, 0x82, 0xBA, 0x44, 0x44, 0x38, 0x08, 0x06, /* Q */
    0x00, 0xF8, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x48, 0x44, 0x44, 0x44, 0x42, 0xE3, 0x00, 0x00, /* R */
    0x00, 0x34, 0x4C, 0x84, 0x80, 0x80, 0x60, 0x18, 0x04, 0x82, 0x82, 0x82, 0xC4, 0xB8, 0x00, 0x00, /* S */
    0x00, 0xFE, 0x92, 0x92, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x7C, 0x00, 0x00, /* T */
    0x00, 0xE7, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00, 0x00, /* U */
    0x00, 0xC6, 0x82, 0x82, 0x82, 0x82, 0x44, 0x44, 0x44, 0x44, 0x28, 0x28, 0x10, 0x10, 0x00, 0x00, /* V */
    0x00, 0xC6, 0x82, 0x82, 0x82, 0x92, 0x92, 0x92, 0xAA, 0xAA, 0xAA, 0x44, 0x44, 0x44, 0x00, 0x00, /* W */
    0x00, 0xEE, 0x44, 0x44, 0x28, 0x28, 0x10, 0x28, 0x28, 0x28, 0x44, 0x44, 0x82, 0xC6, 0x00, 0x00, /* X */
    0x00, 0xC6, 0x82, 0x44, 0x44, 0x44, 0x28, 0x28, 0x10, 0x10, 0x10, 0x10, 0x10, 0x7C, 0x00, 0x00, /* Y */
    0x00, 0xFE, 0x84, 0x88, 0x08, 0x10, 0x10, 0x10, 0x20, 0x20, 0x42, 0x42, 0x82, 0xFE, 0x00, 0x00, /* Z */
    0x1E, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1E, /* [ */
    0x82, 0x82, 0x44, 0x44, 0xFE, 0x28, 0x10, 0xFE, 0x10, 0x10, 0x10, 0x10, 0x10, 0x38, 0x00, 0x00, /* \ */
    0xF0, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0xF0, /* ] */
    0x10, 0x28, 0x44, 0x82, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* ^ */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFE, /* _ */
    0x30, 0x30, 0x20, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* ` */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x42, 0x02, 0x3E, 0x42, 0x82, 0x82, 0x86, 0x7B, 0x00, 0x00, /* a */
    0x00, 0xC0, 0x40, 0x40, 0x40, 0x78, 0x44, 0x42, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00, 0x00, /* b */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3A, 0x46, 0x82, 0x80, 0x80, 0x80, 0x82, 0x42, 0x3C, 0x00, 0x00, /* c */
    0x00, 0x06, 0x04, 0x04, 0x04, 0x3C, 0x44, 0x84, 0x84, 0x84, 0x84, 0x84, 0x44, 0x3E, 0x00, 0x00, /* d */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x44, 0x82, 0xFE, 0x80, 0x80, 0x82, 0x42, 0x3C, 0x00, 0x00, /* e */
    0x00, 0x0E, 0x11, 0x10, 0x10, 0xFE, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x7C, 0x00, 0x00, /* f */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3B, 0x44, 0x44, 0x44, 0x38, 0x40, 0x78, 0x84, 0x82, 0x82, 0x7C, /* g */
    0x00, 0xC0, 0x40, 0x40, 0x40, 0x5C, 0x62, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0xE7, 0x00, 0x00, /* h */
    0x18, 0x18, 0x00, 0x00, 0x00, 0x78, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0xFF, 0x00, 0x00, /* i */
    0x06, 0x06, 0x00, 0x00, 0x00, 0x3E, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x82, 0x82, 0x44, 0x38, /* j */
    0x00, 0xC0, 0x40, 0x40, 0x40, 0x42, 0x44, 0x48, 0x58, 0x64, 0x44, 0x42, 0x42, 0xE3, 0x00, 0x00, /* k */
    0x00, 0x78, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0xFF, 0x00, 0x00, /* l */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x6C, 0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0x92, 0xDB, 0x00, 0x00, /* m */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xDC, 0x62, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0xE7, 0x00, 0x00, /* n */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x44, 0x82, 0x82, 0x82, 0x82, 0x82, 0x44, 0x38, 0x00, 0x00, /* o */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x44, 0x42, 0x42, 0x42, 0x42, 0x44, 0x78, 0x40, 0x40, 0xF0, /* p */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x44, 0x84, 0x84, 0x84, 0x84, 0x44, 0x3C, 0x04, 0x04, 0x1E, /* q */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xEC, 0x32, 0x22, 0x20, 0x20, 0x20, 0x20, 0x20, 0xFC, 0x00, 0x00, /* r */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3A, 0x46, 0x42, 0x40, 0x3C, 0x02, 0x82, 0xC2, 0xBC, 0x00, 0x00, /* s */
    0x00, 0x00, 0x20, 0x20, 0x20, 0xFC, 0x20, 0x20, 0x20, 0x20, 0x20, 0x22, 0x22, 0x1C, 0x00, 0x00, /* t */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xC6, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x46, 0x39, 0x00, 0x00, /* u */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xC6, 0x82, 0x82, 0x44, 0x44, 0x44, 0x28, 0x28, 0x10, 0x00, 0x00, /* v */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x92, 0x92, 0x92, 0x92, 0xAA, 0xAA, 0x44, 0x44, 0x44, 0x00, 0x00, /* w */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xEE, 0x44, 0x28, 0x28, 0x10, 0x28, 0x28, 0x44, 0xEE, 0x00, 0x00, /* x */
    0x00, 0x00, 0x00, 0x00, 0x00, 0xE7, 0x42, 0x22, 0x24, 0x14, 0x08, 0x08, 0x10, 0x90, 0xA0, 0x40, /* y */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x7E, 0x44, 0x08, 0x08, 0x10, 0x10, 0x22, 0x42, 0xFE, 0x00, 0x00, /* z */
    0x06, 0x08, 0x08, 0x08, 0x08, 0x08, 0x10, 0x20, 0x10, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x06, /* { */
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, /* | */
    0xC0, 0x20, 0x20, 0x20, 0x20, 0x20, 0x10, 0x08, 0x10, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0xC0, /* } */
    0x60, 0x92, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* ~ */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /* 0x7F */
    0x80, 0x3F, 0x01, 0x3C, 0x00, 0x20, 0x81, 0x44, 0xC0, 0x60, 0x0C, 0x46, 0x40, 0x40, 0x01, 0x3C, /* 0x80 */
    0x00, 0x00, 0x81, 0x44, 0x82, 0x61, 0x0C, 0x46, 0x41, 0x61, 0x04, 0x46, 0x01, 0x00, 0x03, 0x46, /* 0x81 */
    0x41, 0x20, 0x0C, 0x46, 0x82, 0x28, 0x05, 0x46, 0xC0, 0x18, 0x04, 0x46, 0x02, 0x30, 0x00, 0x46, /* 0x82 */
    0x42, 0x08, 0x01, 0x46, 0x82, 0x10, 0x03, 0x46, 0x82, 0x73, 0x00, 0x46, 0x42, 0x08, 0x0C, 0x46, /* 0x83 */
    0x02, 0x68, 0x02, 0x46, 0x42, 0x29, 0x06, 0x46, 0xC2, 0x7B, 0x01, 0x46, 0x00, 0x00, 0x0E, 0x46, /* 0x84 */
    0x02, 0x84, 0x05, 0x46, 0x00, 0x00, 0x0F, 0x46, 0x08, 0x00, 0xE0, 0x03, 0x00, 0x00, 0x10, 0x46, /* 0x85 */
};
