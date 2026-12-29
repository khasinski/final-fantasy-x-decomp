#ifndef FFX_P6_BEAM_H
#define FFX_P6_BEAM_H

#include "task_and_control_init.h"
#include "paired_effects.h"

/* Runtime calls of the paired beams (09622 and 09693), see task_and_control_init.h. */

/* Numbers of the marked points of a model (Ch_OptposGet). */
enum ChrOptPoint { CHR_OPT_POINT_BODY = 17 };

/* Colored flash of the whole screen. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 color;            /* 0x20 */
    EgoFloat4 targetColor;      /* 0x30 */
    u8 pad40[0x20];
} PairFlash;

extern void EgoOptpos_init(void *);
extern void EgoRtPos_init(void *);
extern void EgoRtPos2_init(void *);
extern void EgoThTgt_init(void *);
extern void EgoThCst_init(void *);
extern void EgoThLine_init(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);

/* Position that follows a marked point of a model. */
static __inline__ void ego_optpos_init(EgoVec *position, EgoNode *parent, Chr *chr, enum ChrOptPoint point)
{
    struct { EgoVec *position; EgoNode *parent; Chr *chr; enum ChrOptPoint point; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    m.point = point;
    EgoOptpos_init(&m);
}

/* Position of `local` under a matrix. */
static __inline__ void ego_rt_pos_init(EgoVec *position, EgoNode *parent, EgoVec *local, EgoStdMat *mat)
{
    struct { EgoVec *position; EgoNode *parent; EgoVec *local; EgoStdMat *mat; } m;
    m.position = position;
    m.parent = parent;
    m.local = local;
    m.mat = mat;
    EgoRtPos_init(&m);
}

/* Position of the point's own offset under a matrix. */
static __inline__ void ego_rt_pos2_init(PairOrigin *position, EgoNode *parent, EgoStdMat *mat)
{
    struct { PairOrigin *position; EgoNode *parent; EgoStdMat *mat; } m;
    m.position = position;
    m.parent = parent;
    m.mat = mat;
    EgoRtPos2_init(&m);
}

static __inline__ void ego_th_tgt_init(PairOrigin *target, EgoNode *parent, EgoVec *position, int mode)
{
    struct { PairOrigin *target; EgoNode *parent; EgoVec *position; int mode; } m;
    m.target = target;
    m.parent = parent;
    m.position = position;
    m.mode = mode;
    EgoThTgt_init(&m);
}

static __inline__ void ego_th_cst_init(PairEmitter *emitter, EgoNode *parent, PairOrigin *target, EgoVec *origin,
                                       u8 *buffer, PairPalette *palette, EgoStdMat *transform)
{
    struct {
        PairEmitter *emitter;
        EgoNode *parent;
        PairOrigin *target;
        EgoVec *origin;
        u8 *buffer;
        PairPalette *palette;
        EgoStdMat *transform;
    } m;
    m.emitter = emitter;
    m.parent = parent;
    m.target = target;
    m.origin = origin;
    m.buffer = buffer;
    m.palette = palette;
    m.transform = transform;
    EgoThCst_init(&m);
}

static __inline__ void ego_th_line_init(EgoVec *position, EgoNode *parent, EgoVec *target)
{
    struct { EgoVec *position; EgoNode *parent; EgoVec *target; } m;
    m.position = position;
    m.parent = parent;
    m.target = target;
    EgoThLine_init(&m);
}

static __inline__ void ego_flash_init(PairFlash *flash, EgoNode *parent)
{
    struct { PairFlash *flash; EgoNode *parent; } m;
    m.flash = flash;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void ego_flash_start_fade_and_detach(PairFlash *flash, float rate, int detach)
{
    struct { PairFlash *flash; float rate; int detach; } m;
    m.flash = flash;
    m.rate = rate;
    m.detach = detach;
    EgoFlash_start_fade_and_detach(&m);
}

#endif
