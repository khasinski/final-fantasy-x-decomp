#include "shared/ego/node/short_visit.h"
#include "shared/ego/camera/screen_blur.h"
#include "ffx/types.h"
#include "ffx/gs_env.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

typedef struct {
    float x;
    float y;
} BlurVec2;

typedef struct BlurPktParams {
    u32 color[4];       /* 0x00 */
    BlurVec2 center;    /* 0x10 the point that keeps its place, in pixels */
    float pad18[2];     /* 0x18 */
    u64 dispfb;         /* 0x20 DISPFB of the frame buffer that the picture is taken from */
    u64 alpha;          /* 0x28 */
    u64 xyoffset;       /* 0x30 */
    float zoom;         /* 0x38 part of the picture that fills the screen */
    u32 pad3C;          /* 0x3C */
    u8 *packet;         /* 0x40 */
    u8 pad44[28];       /* 0x44 */
    u8 context;         /* 0x60 0 or 1, added to the addresses of the registers of the first context */
    u8 pad61[15];       /* 0x61 */
} BlurPktParams;

/* A doubleword of the packet: a register, two coordinates in 1/16 pixel or two texture coordinates. */
typedef union {
    u64 value;
    u32 xy[2];
    float st[2];
} BlurDword;

typedef struct {
    BlurDword data, reg;
} BlurRegister;

/* A strip of four corners with one color, and the TEST register as it was before. */
typedef struct {
    BlurDword tag[2];
    BlurDword texTopLeft, q;
    u_long128 color;
    BlurDword topLeft, topLeftZ;
    BlurDword texTopRight, padTopRight, topRight, topRightZ;
    BlurDword texBottomLeft, padBottomLeft, bottomLeft, bottomLeftZ;
    BlurDword texBottomRight, padBottomRight, bottomRight, bottomRightZ;
    GsEnvEntry restoreTest;
} BlurStrip;

typedef struct {
    BlurDword tag[2];
    BlurRegister tex0, test, alpha, tex1, clamp;
    BlurStrip strip;
} BlurPacket;

#define BLUR_SCREEN_WIDTH 512
#define BLUR_SCREEN_HEIGHT 416
#define BLUR_TEXTURE_SIZE 1024.0f

extern u_long128 g_GsEnvTestEntry;
extern u8 *g_ego_packet_ptr;

SgDBuffDc *Sg_GetDBuffDC(s32 *index);
void op_packet_add_ot_after_ppp(void *pkt, u32 qwc, s32 pri, s32 flag);

/* Reads a register value through a plain pointer. Read as a member of the environment, the compiler orders the loads around it differently. */
static inline u64 read_register(const u64 *value) {
    return *value;
}

static inline void copy_xy(float *d, float *s) {
    d[0] = s[0];
    d[1] = s[1];
}

static inline void build_blur_pkt(BlurPktParams *p) {
    BlurPacket *packet = (BlurPacket *)p->packet;
    BlurStrip *strip = &packet->strip;
    u64 dispfb, texture, format;
    u16 left = p->xyoffset & 0xFFFF;
    u16 top = (p->xyoffset >> 32) & 0xFFFF;
    u32 right = left + BLUR_SCREEN_WIDTH * 16;
    u32 bottom;
    float center[2];
    float s0, t0, s1, t1;

    packet->tag[0].value = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 5);
    packet->tag[1].value = 0xEEEEE;     /* address and data, five times */

    dispfb = p->dispfb;
    texture = SCE_GS_SET_TEX0((dispfb & 0x1FF) << 5, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0);
    format = (((dispfb >> 15) & 0x1F) << 20) | ((dispfb & 0x7E00) << 5);    /* the format and the width of the frame buffer */
    packet->tex0.data.value = texture | format | SCE_GS_SET_TEX0(0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0);
    packet->tex0.reg.value = p->context + GS_REG_TEX0_1;
    packet->test.data.value = SCE_GS_SET_TEST(1, 0, 0, 3, 0, 0, 0, 0);   /* the alpha test always fails: only the color is written */
    packet->test.reg.value = p->context + GS_REG_TEST_1;
    packet->alpha.data.value = p->alpha;
    packet->alpha.reg.value = p->context + GS_REG_ALPHA_1;
    packet->tex1.data.value = SCE_GS_SET_TEX1(1, 0, 1, 1, 0, 0, 0);
    packet->tex1.reg.value = p->context + GS_REG_TEX1_1;
    packet->clamp.data.value = SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415);
    packet->clamp.reg.value = p->context + GS_REG_CLAMP_1;

    copy_xy(center, &p->center.x);

    strip->tag[0].value = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE_STRIP, 1, 1, 0, 1, 0, 0, p->context, 0), 0, 10);
    strip->tag[1].value = GIF_REGS4(GIF_REG_ST, GIF_REG_RGBAQ, GIF_REG_XYZF2, GIF_REG_ST) |
                          (GIF_REGS4(GIF_REG_XYZF2, GIF_REG_ST, GIF_REG_XYZF2, GIF_REG_ST) << 16) |
                          (GIF_REGS2(GIF_REG_XYZF2, GIF_REG_AD) << 32);

    s0 = (center[0] - center[0] * p->zoom) * (1.0f / BLUR_TEXTURE_SIZE);
    strip->texTopLeft.st[0] = s0;
    t0 = (center[1] - center[1] * p->zoom) * (1.0f / BLUR_TEXTURE_SIZE);
    strip->q.st[0] = 1.0f;
    strip->texTopLeft.st[1] = t0;

    strip->color = *(u_long128 *)p->color;
    strip->topLeft.xy[0] = left;
    strip->topLeft.xy[1] = top;
    strip->topLeftZ.value = 0;

    s1 = (center[0] + (BLUR_SCREEN_WIDTH - center[0]) * p->zoom) * (1.0f / BLUR_TEXTURE_SIZE);
    strip->texTopRight.st[0] = s1;
    strip->texTopRight.st[1] = t0;
    strip->texBottomLeft.st[0] = s0;
    strip->topRight.xy[0] = right;
    strip->topRight.xy[1] = top;
    strip->topRightZ.value = 0;

    t1 = (center[1] + (BLUR_SCREEN_HEIGHT - center[1]) * p->zoom) * (1.0f / BLUR_TEXTURE_SIZE);
    strip->texBottomLeft.st[1] = t1;
    bottom = top + BLUR_SCREEN_HEIGHT * 16;
    strip->bottomLeft.xy[0] = left;
    strip->bottomLeft.xy[1] = bottom;
    strip->bottomLeftZ.value = 0;

    strip->texBottomRight.st[0] = s1;
    strip->texBottomRight.st[1] = t1;
    strip->bottomRight.xy[0] = right;
    strip->bottomRight.xy[1] = bottom;
    strip->bottomRightZ.value = 0;

    strip->restoreTest.quad = g_GsEnvTestEntry;

    p->packet += sizeof(BlurPacket);
}

void EgdBlur_visit(EgoShortVisit *visit)
{
    BlurPktParams p;
    s32 bufferIndex;
    SgDBuffDc *drawBuffers;
    u8 *packet;

    EgoVisitShortChildren(visit);

    if (((EgdBlur *)visit->cur)->alpha != 0) {
        EgdBlur *blur;
        drawBuffers = Sg_GetDBuffDC(&bufferIndex);
        packet = g_ego_packet_ptr;
        p.dispfb = read_register(&drawBuffers->disp[bufferIndex & 1].dispfb.value);
        p.packet = packet + sizeof(OpChain10);
        p.xyoffset = read_register(&drawBuffers->page[0].draw[0].ad.xyoffset.data);
        p.context = 0;
        p.alpha = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        p.center.x = 255.5f;
        p.center.y = 111.5f;
        p.color[0] = 128;
        p.color[1] = 128;
        p.color[2] = 128;
        blur = (EgdBlur *)visit->cur;
        p.color[3] = blur->alpha;
        p.zoom = blur->zoom;
        build_blur_pkt(&p);
        op_packet_add_ot_after_ppp(packet, (u32)(p.packet - packet) >> 4, 0, 0);
        g_ego_packet_ptr = p.packet;
    }
}
