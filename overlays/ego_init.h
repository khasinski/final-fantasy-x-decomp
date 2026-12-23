#ifndef FFX_EGO_INIT_H
#define FFX_EGO_INIT_H

#include "ego.h"
#include "effect_character.h"
#include "p6_overlay.h"

/* Calls of the Ego runtime. Each runtime function takes one pointer to a block that holds its arguments; the helpers
 * below build that block. Every overlay links its own copy of the runtime, so the "syms" of a unit give the address of
 * each EgoX_y that it calls.
 *
 * The members have their real pointer types on purpose: the compiler may then reorder their stores, as retail does.
 * For the same reason pass a symbol directly (&D_01B008E8), not through a local variable. */

/* --- tasks --- */

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void ego_task_init(EgoTask *task, void (*func)(EgoTaskCall *), void *context)
{
    EgoTaskInit m;
    m.obj = task;
    m.func = func;
    m.context = context;
    EgoTask_init(&m);
}

static __inline__ void ego_task_push_back(EgoTaskTag *tag, EgoTask *task)
{
    EgoTaskArg m;
    m.task = tag;
    m.link = &task->link;
    EgoTaskTag_push_back(&m);
}

static __inline__ void ego_task_unlink(EgoTask *task)
{
    EgoTask *m = task;
    EgoListItm_unlink(&m);
}

/* --- transforms; `parent` is the node whose ring the object joins --- */

/* Matrix that follows a bone of a model. */
typedef struct EgoBoneMat {
    EgoStdMat base;             /* 0x000 */
    Chr *chr;                   /* 0x150 */
    int bone;                   /* 0x154 */
} EgoBoneMat;

extern void EgoVec_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoBoneMat_init(void *);

static __inline__ void ego_vec_init(EgoVec *vec, EgoNode *parent)
{
    struct { EgoVec *vec; EgoNode *parent; } m;
    m.vec = vec;
    m.parent = parent;
    EgoVec_init(&m);
}

static __inline__ void ego_ivec_init(EgoIVec *vec, EgoNode *parent)
{
    struct { EgoIVec *vec; EgoNode *parent; } m;
    m.vec = vec;
    m.parent = parent;
    EgoIVec_init(&m);
}

static __inline__ void ego_std_mat_init(EgoStdMat *mat, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                        EgoIVec *rotation, EgoVec *scale)
{
    EgoStdMatInit m;
    m.obj = mat;
    m.ringParent = parent;
    m.parent = parentMat;
    m.n0 = position;
    m.n1 = rotation;
    m.n2 = scale;
    EgoStdMat_init(&m);
}

static __inline__ void ego_bone_mat_init(EgoBoneMat *mat, EgoNode *parent, EgoVec *position, EgoIVec *rotation,
                                         EgoVec *scale)
{
    struct { EgoBoneMat *mat; EgoNode *parent; EgoVec *position; EgoIVec *rotation; EgoVec *scale; } m;
    m.mat = mat;
    m.parent = parent;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    EgoBoneMat_init(&m);
}

/* --- particles --- */

extern void EgoNdPart_init(void *);
extern void EgoNdPart_start_color_fade(void *);
extern void EgoNdPart_set_delay(void *);
extern void EgoNdPart_free(void *);
extern void EgoNdPart_stop(void *);

static __inline__ void ego_part_init(EgoNdPart *part, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res,
                                     struct HeapMgr *heap, int index)
{
    EgoPartArg m;
    m.obj = part;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.idx = index;
    EgoNdPart_init(&m);
}

static __inline__ void ego_part_start_color_fade(EgoNdPart *part, EgoFloat4 *color, u16 duration)
{
    struct { EgoNdPart *part; EgoFloat4 *color; u16 duration; } m;
    m.part = part;
    m.color = color;
    m.duration = duration;
    EgoNdPart_start_color_fade(&m);
}

static __inline__ void ego_part_set_delay(EgoNdPart *part, int delay)
{
    EgoPartControl m;
    m.obj = part;
    m.val = delay;
    EgoNdPart_set_delay(&m);
}

static __inline__ void ego_part_free(EgoNdPart *part)
{
    EgoNdPart *m = part;
    EgoNdPart_free(&m);
}

static __inline__ void ego_part_stop(EgoNdPart *part)
{
    EgoNdPart *m = part;
    EgoNdPart_stop(&m);
}

/* --- sounds --- */

extern void EgoSe_init(void *);
extern void EgoSe_start(void *);

static __inline__ void ego_se_init(EgoSe *se, EgoNode *parent, EgoStdMat *frame, EgoVec *position, struct Oef2Hdr *res,
                                   int index)
{
    struct { EgoSe *se; EgoNode *parent; EgoStdMat *frame; EgoVec *position; struct Oef2Hdr *res; int index; } m;
    m.se = se;
    m.parent = parent;
    m.frame = frame;
    m.position = position;
    m.res = res;
    m.index = index;
    EgoSe_init(&m);
}

static __inline__ void ego_se_start(EgoSe *se, int delay)
{
    struct { EgoSe *se; int delay; } m;
    m.se = se;
    m.delay = delay;
    EgoSe_start(&m);
}

/* --- characters --- */

extern void EgoChr_init(void *);
extern void EgoChr_restore(void *);
extern void EgoChr_detach(void *);
extern void EgoChr_get_pos(void *);
extern void EgoChr_get_btl_pos(void *);
extern void EgoChr_get_optpos17_grounded(void *);
extern void EgoChr_get_scale(void *);
extern void EgoChr_get_clamped_width(void *);
extern void EgoChr_get_yaw16(void *);
extern void EgoChr_get_root_mtx(void *);
extern void EgoChr_set_org_mtx(void *);
extern void EgoChr_clear_org_mtx(void *);
extern void EgoChr_set_transparent(void *);
extern void EgoChr_set_draw_situation(void *);

/* A block of a character and the place for the result. */
typedef struct EgoChrQuery {
    EgoChr *chr;
    EgoFloat4 *out;
} EgoChrQuery;

static __inline__ void ego_chr_init(EgoChr *chr, EgoNode *parent, int id, u8 flags)
{
    struct { EgoChr *chr; EgoNode *parent; int id; u8 flags; } m;
    m.chr = chr;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    EgoChr_init(&m);
}

static __inline__ void ego_chr_restore(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_restore(&m);
}

static __inline__ void ego_chr_detach(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_detach(&m);
}

static __inline__ void ego_chr_get_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_pos(&m);
}

static __inline__ void ego_chr_get_btl_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_btl_pos(&m);
}

/* Position of the point that is aimed at, or the ground below it. */
static __inline__ void ego_chr_get_optpos17_grounded(EgoChr *chr, EgoFloat4 *out, int ground)
{
    struct { EgoChr *chr; EgoFloat4 *out; int ground; } m;
    m.chr = chr;
    m.out = out;
    m.ground = ground;
    EgoChr_get_optpos17_grounded(&m);
}

static __inline__ void ego_chr_get_scale(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_scale(&m);
}

/* Scale 1 with the width of the character, held between `min` and `max`, as the uniform factor w. */
static __inline__ void ego_chr_get_clamped_width(EgoChr *chr, EgoFloat4 *out, float min, float max)
{
    struct { EgoChr *chr; EgoFloat4 *out; float min, max; } m;
    m.chr = chr;
    m.out = out;
    m.min = min;
    m.max = max;
    EgoChr_get_clamped_width(&m);
}

static __inline__ void ego_chr_get_yaw16(EgoChr *chr, EgoInt4 *out)
{
    struct { EgoChr *chr; EgoInt4 *out; } m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_yaw16(&m);
}

static __inline__ void ego_chr_get_root_mtx(EgoChr *chr, EgoFloat4 *matrix)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = matrix;
    EgoChr_get_root_mtx(&m);
}

/* Lets the character follow a matrix. */
static __inline__ void ego_chr_set_org_mtx(EgoChr *chr, EgoStdMat *mat)
{
    struct { EgoChr *chr; EgoStdMat *mat; } m;
    m.chr = chr;
    m.mat = mat;
    EgoChr_set_org_mtx(&m);
}

static __inline__ void ego_chr_clear_org_mtx(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_clear_org_mtx(&m);
}

static __inline__ void ego_chr_set_transparent(EgoChr *chr, float level, int frames)
{
    struct { EgoChr *chr; float level; int frames; } m;
    m.chr = chr;
    m.level = level;
    m.frames = frames;
    EgoChr_set_transparent(&m);
}

static __inline__ void ego_chr_set_draw_situation(EgoChr *chr, u8 situation)
{
    struct { EgoChr *chr; u8 situation; } m;
    m.chr = chr;
    m.situation = situation;
    EgoChr_set_draw_situation(&m);
}

#endif
