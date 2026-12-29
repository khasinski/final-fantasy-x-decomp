#include "ffx/gs_regs.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "vu0.h"

#include "ribbon.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

#ifndef RIBBON_DRAW
#define RIBBON_DRAW ribbon_trail_draw
#define RIBBON_MATRICES effect_copy_screen_camera_mtx
#define RIBBON_PREPARE_SPLINE cubic_spline_3d_init
#define RIBBON_SAMPLE_SPLINE cubic_spline_3d_eval
#endif

#define RIBBON_POINTS 9     /* pairs of points that a ribbon remembers */
#define RIBBON_STEPS 16     /* quads between two of them */

typedef struct {
    float x[12], y[12], z[12];
} RibbonSpline;

extern void *Sg_PacketGetPtr(void);
extern void RIBBON_PREPARE_SPLINE(float *, RibbonVector *, float *, float *, float *, float *, int);
extern void RIBBON_SAMPLE_SPLINE(RibbonVector *, RibbonVector *, float *, float *, float *, float *, int, float);
extern int sceVu0ClipScreen3(RibbonVector *, RibbonVector *, RibbonVector *);

/* Copy one quadword. */
static __inline__ void copyQuad(RibbonVector *dst, RibbonVector *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

/* Transform a homogeneous point and divide xyz by its projected w. */
static __inline__ void projectPoint(RibbonVector *dst, RibbonVector *m, RibbonVector *src)
{
    OVL_PROJECT_POINT(dst, m, src);
}

/* Convert projected coordinates to GS XYZ fixed-point representation. */
static __inline__ void packXyz(RibbonVector *dst, RibbonVector *src)
{
    OVL_FTOI4XY(dst, src);
}

void RIBBON_DRAW(Ribbon *ribbon, RibbonVector *left, RibbonVector *right)
{
    RibbonVector matrix[4], screenMatrix[4], cameraMatrix[4];
    RibbonVector prevLeft, prevRight, nextLeft, nextRight, screen0, screen1, screen2, screen3;
    RibbonVector leftPoints[RIBBON_POINTS], rightPoints[RIBBON_POINTS], leftColor, rightColor;
    float leftKnots[12], rightKnots[12];
    RibbonSpline leftSpline, rightSpline;
    DmaChannel *dma;
    float *work;
    RibbonVector *p, *packet;
    int i, newest, steps, segments, submitted;

    dma = sceDmaGetChan(2);
    p = (RibbonVector *)SCRATCHPAD_BANK(0);
    p->quad = 0;
    p->i[0] = DMA_TAG_END(2);
    p++;
    p->quad = 0;
    p->halves[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    p->halves[1] = GIF_REG_AD;
    p++;
    p->halves[0] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 128);     /* added to the picture */
    p->halves[1] = GS_REG_ALPHA_1;
    sceDmaSend(dma, DMA_SCRATCHPAD_CHAIN(SCRATCHPAD_BANK(0)));
    sceGsSyncPath(0, 0);
    copyQuad(&ribbon->left[ribbon->next], left);
    copyQuad(&ribbon->right[ribbon->next], right);
    newest = ribbon->next;
    if (++ribbon->next >= RIBBON_POINTS) ribbon->next = 0;
    if (ribbon->count < RIBBON_POINTS) ++ribbon->count;
    if (ribbon->count < 3) return;
    for (i = 0; i < 2; ++i) {
        p = (RibbonVector *)SCRATCHPAD_BANK(i & 1);
        p->quad = 0;
        p->i[0] = DMA_TAG_END(9);
        p++;
        p->quad = 0;
        p->halves[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE_STRIP, 1, 0, 0, 1, 0, 0, 0, 0), 0, 2);
        p->halves[1] = GIF_REGS2(GIF_REG_RGBAQ, GIF_REG_XYZ2);
    }
    RIBBON_MATRICES(screenMatrix, cameraMatrix);
    sceVu0UnitMatrix(matrix);
    sceVu0MulMatrix(matrix, cameraMatrix, matrix);
    sceVu0MulMatrix(matrix, screenMatrix, matrix);
    leftColor.i[0] = ribbon->colors[0].channel[0];
    leftColor.i[1] = ribbon->colors[0].channel[1];
    leftColor.i[2] = ribbon->colors[0].channel[2];
    leftColor.i[3] = ribbon->colors[0].channel[3];
    rightColor.i[0] = ribbon->colors[1].channel[0];
    rightColor.i[1] = ribbon->colors[1].channel[1];
    rightColor.i[2] = ribbon->colors[1].channel[2];
    for (i = 0; i < ribbon->count; ++i) {
        copyQuad(&leftPoints[i], &ribbon->left[newest]);
        copyQuad(&rightPoints[i], &ribbon->right[newest]);
        if (--newest < 0) newest = RIBBON_POINTS - 1;
    }
    work = Sg_PacketGetPtr();
    RIBBON_PREPARE_SPLINE(work, leftPoints, leftKnots, leftSpline.x, leftSpline.y, leftSpline.z, ribbon->count);
    submitted = 0;
    RIBBON_PREPARE_SPLINE(work, rightPoints, rightKnots, rightSpline.x, rightSpline.y, rightSpline.z, ribbon->count);
    steps = RIBBON_STEPS * ribbon->count;
    segments = steps - RIBBON_STEPS;
    RIBBON_SAMPLE_SPLINE(&prevLeft, leftPoints, leftKnots, leftSpline.x, leftSpline.y, leftSpline.z, ribbon->count, 0);
    RIBBON_SAMPLE_SPLINE(&prevRight, rightPoints, rightKnots, rightSpline.x, rightSpline.y, rightSpline.z, ribbon->count, 0);
    for (i = 0; i < segments; ++i) {
        float position = (float)(i + 1) / steps;
        rightColor.i[3] = ribbon->colors[1].channel[3] * (segments - i) / segments;
        RIBBON_SAMPLE_SPLINE(&nextLeft, leftPoints, leftKnots, leftSpline.x, leftSpline.y, leftSpline.z, ribbon->count, position);
        RIBBON_SAMPLE_SPLINE(&nextRight, rightPoints, rightKnots, rightSpline.x, rightSpline.y, rightSpline.z, ribbon->count, position);
        p = (RibbonVector *)SCRATCHPAD_BANK(submitted & 1);
        packet = p;
        p += 2;
        copyQuad(p, &leftColor);
        p++;
        projectPoint(&screen0, matrix, &prevLeft);
        packXyz(p, &screen0);
        p++;
        copyQuad(p, &rightColor);
        p++;
        projectPoint(&screen1, matrix, &prevRight);
        packXyz(p, &screen1);
        p++;
        copyQuad(p, &leftColor);
        p++;
        projectPoint(&screen2, matrix, &nextLeft);
        packXyz(p, &screen2);
        p++;
        copyQuad(p, &rightColor);
        p++;
        projectPoint(&screen3, matrix, &nextRight);
        packXyz(p, &screen3);
        if (!sceVu0ClipScreen3(&screen0, &screen1, &screen2) &&
            !sceVu0ClipScreen3(&screen1, &screen2, &screen3)) {
            sceGsSyncPath(0, 0);
            ++submitted;
            sceDmaSend(dma, DMA_SCRATCHPAD_CHAIN(packet));
        }
        copyQuad(&prevLeft, &nextLeft);
        copyQuad(&prevRight, &nextRight);
    }
    sceGsSyncPath(0, 0);
}
