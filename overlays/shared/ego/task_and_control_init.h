#ifndef FFX_EGO_INIT_H
#define FFX_EGO_INIT_H

#include "ego.h"
#include "shared/ego/character/effect_character.h"
#include "effect_scheduler.h"

/* Calls of the Ego runtime. Each runtime function takes one pointer to a block that holds its arguments; the helpers
 * below build that block. Every overlay links its own copy of the runtime, so the "syms" of a unit give the address of
 * each EgoX_y that it calls.
 *
 * The members have their real pointer types on purpose: the compiler may then reorder their stores, as retail does.
 * For the same reason pass a symbol directly (&D_01B008E8), not through a local variable. */

/* --- tasks --- */

extern void EgoTaskTag_init(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTask_free(void *);

static __inline__ void ego_task_tag_init(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_init(&m);
}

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

static __inline__ void ego_task_free(EgoTask *task)
{
    EgoTask *m = task;
    EgoTask_free(&m);
}

/* --- transforms; `parent` is the node whose ring the object joins --- */

/* Matrix that follows a bone of a model. */
typedef struct EgoBoneMat {
    EgoStdMat base;             /* 0x000 */
    sptr chr;                   /* 0x150 handle, a Chr * */
    int bone;                   /* 0x154 */
} EgoBoneMat;

/* EgoChrPos.flags */
#define EGO_CHR_POS_CENTER 1    /* the centre of the character, not the place it stands on */

/* Position, rotation and scale of a battle character. */
typedef struct EgoChrPos {
    EgoVec base;
    u8 chrId;                   /* 0x30 */
    u8 flags;                   /* 0x31 EGO_CHR_POS_* */
    u8 pad32[14];
} EgoChrPos;

typedef struct EgoChrAng {
    EgoIVec base;
    u8 pad30[4];
    u8 chrId;                   /* 0x34 */
    u8 pad35[11];
} EgoChrAng;

typedef struct EgoChrScl {
    EgoVec base;
    float factor[4];            /* 0x30 */
    u8 chrId;                   /* 0x40 */
    u8 pad41[15];
} EgoChrScl;

extern void EgoCtrl_init(void *);
extern void EgoVec_init(void *);
extern void EgoChrPos_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoChrScl_init(void *);
extern void EgoIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoBoneMat_init(void *);

/* Node that only holds others. */
static __inline__ void ego_ctrl_init(EgoNode *node, EgoNode *parent)
{
    struct { EgoNode *node; EgoNode *parent; } m;
    m.node = node;
    m.parent = parent;
    EgoCtrl_init(&m);
}

static __inline__ void ego_chr_pos_init(EgoChrPos *position, EgoNode *parent)
{
    struct { EgoChrPos *position; EgoNode *parent; } m;
    m.position = position;
    m.parent = parent;
    EgoChrPos_init(&m);
}

static __inline__ void ego_chr_ang_init(EgoChrAng *rotation, EgoNode *parent)
{
    struct { EgoChrAng *rotation; EgoNode *parent; } m;
    m.rotation = rotation;
    m.parent = parent;
    EgoChrAng_init(&m);
}

static __inline__ void ego_chr_scl_init(EgoChrScl *scale, EgoNode *parent)
{
    struct { EgoChrScl *scale; EgoNode *parent; } m;
    m.scale = scale;
    m.parent = parent;
    EgoChrScl_init(&m);
}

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
    m.positionNode = position;
    m.rotationNode = rotation;
    m.scaleNode = scale;
    EgoStdMat_init(&m);
}

/* Computes the matrix now; objects that carry `mark` were visited already. */
static __inline__ void ego_std_mat_visit(EgoStdMat *mat, u8 mark)
{
    struct { EgoStdMat *mat; u8 done, mark; } m;
    m.mat = mat;
    m.mark = mark;
    EgoStdMat_visit_thunk(&m);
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

/* --- end of an object: leave the ring of the parent, then free --- */

extern void EgoNode_detach(void *);
extern void EgoNode_free(void *);
extern void EgoVec_detach_thunk(void *);
extern void EgoIVec_detach_thunk(void *);
extern void EgoIVec_free_thunk(void *);
extern void EgoVec_free(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoStdMat_free_thunk(void *);

static __inline__ void ego_node_detach(EgoNode *node)
{
    EgoNode *m = node;
    EgoNode_detach(&m);
}

static __inline__ void ego_node_free(EgoNode *node)
{
    EgoNode *m = node;
    EgoNode_free(&m);
}

static __inline__ void ego_vec_detach(EgoVec *vec)
{
    EgoVec *m = vec;
    EgoVec_detach_thunk(&m);
}

static __inline__ void ego_vec_free(EgoVec *vec)
{
    EgoVec *m = vec;
    EgoVec_free(&m);
}

static __inline__ void ego_ivec_detach(EgoIVec *vec)
{
    EgoIVec *m = vec;
    EgoIVec_detach_thunk(&m);
}

static __inline__ void ego_ivec_free(EgoIVec *vec)
{
    EgoIVec *m = vec;
    EgoIVec_free_thunk(&m);
}

static __inline__ void ego_std_mat_detach(EgoStdMat *mat)
{
    EgoStdMat *m = mat;
    EgoStdMat_detach_thunk(&m);
}

static __inline__ void ego_std_mat_free(EgoStdMat *mat)
{
    EgoStdMat *m = mat;
    EgoStdMat_free_thunk(&m);
}

/* --- particles --- */

extern void EgoNdPart_init(void *);
extern void EgoNdPart_start_color_fade_thunk(void *);
extern void EgoNdPart_set_delay_thunk(void *);
extern void EgoNdPart_free(void *);
extern void EgoNdPart_stop_thunk(void *);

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

static __inline__ void ego_part_start_color_fade(EgoNdPart *part, EgoFloat4 *color, s16 duration)
{
    struct { EgoNdPart *part; EgoFloat4 *color; s16 duration; } m;
    m.part = part;
    m.color = color;
    m.duration = duration;
    EgoNdPart_start_color_fade_thunk(&m);
}

static __inline__ void ego_part_set_delay(EgoNdPart *part, int delay)
{
    EgoPartControl m;
    m.obj = part;
    m.val = delay;
    EgoNdPart_set_delay_thunk(&m);
}

static __inline__ void ego_part_free(EgoNdPart *part)
{
    EgoNdPart *m = part;
    EgoNdPart_free(&m);
}

static __inline__ void ego_part_stop(EgoNdPart *part)
{
    EgoNdPart *m = part;
    EgoNdPart_stop_thunk(&m);
}

/* --- meshes --- */

/* Mesh that is drawn under a matrix. */
typedef struct EgoOmd {
    EgoNode node;
    EgoStdMat *transform;       /* 0x1C */
    void *mesh;                 /* 0x20 */
    u8 red, green, blue, alpha; /* 0x24 0x80 = unchanged */
} EgoOmd;

extern void EgoOmd_init(void *);
extern void EgoOmd_detach(void *);
extern void EgoOmd_detach_thunk(void *);
extern void EgoOmd_free(void *);

static __inline__ void ego_omd_init(EgoOmd *omd, EgoNode *parent, EgoStdMat *transform, void *mesh)
{
    struct { EgoOmd *omd; EgoNode *parent; EgoStdMat *transform; void *mesh; } m;
    m.omd = omd;
    m.parent = parent;
    m.transform = transform;
    m.mesh = mesh;
    EgoOmd_init(&m);
}

static __inline__ void ego_omd_detach(EgoOmd *omd)
{
    EgoOmd *m = omd;
    EgoOmd_detach(&m);
}

static __inline__ void ego_omd_detach_thunk(EgoOmd *omd)
{
    EgoOmd *m = omd;
    EgoOmd_detach_thunk(&m);
}

static __inline__ void ego_omd_free(EgoOmd *omd)
{
    EgoOmd *m = omd;
    EgoOmd_free(&m);
}

/* --- sounds --- */

extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);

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
    EgoSe_start_thunk(&m);
}

/* --- characters --- */

extern void EgoChr_init(void *);
extern void EgoChr_init_from_handle(void *);
extern void EgoChr_restore_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_get_pos_thunk(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoChr_get_btl_pos_thunk(void *);
extern void EgoChr_get_optpos17_thunk(void *);
extern void EgoChr_get_optpos17_grounded_thunk(void *);
extern void EgoChr_get_bone_pos_thunk(void *);
extern void EgoChr_get_scale_thunk(void *);
extern void EgoChr_get_clamped_width_thunk(void *);
extern void EgoChr_get_yaw16_thunk(void *);
extern void EgoChr_get_root_mtx_thunk(void *);
extern void EgoChr_get_bone_mtx(void *);
extern void EgoChr_set_hide(void *);
extern void EgoChr_set_clip(void *);
extern void EgoChr_set_org_mtx_thunk(void *);
extern void EgoChr_clear_org_mtx_thunk(void *);
extern void EgoChr_set_transparent_thunk(void *);
extern void EgoChr_set_draw_situation_thunk(void *);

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

/* The same for a model that is allocated already. */
static __inline__ void ego_chr_init_from_handle(EgoChr *chr, EgoNode *parent, Chr *handle, u8 flags)
{
    struct { EgoChr *chr; EgoNode *parent; Chr *handle; u8 flags; } m;
    m.chr = chr;
    m.parent = parent;
    m.handle = handle;
    m.flags = flags;
    EgoChr_init_from_handle(&m);
}

static __inline__ void ego_chr_restore(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_restore_thunk(&m);
}

static __inline__ void ego_chr_detach(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_detach_thunk(&m);
}

static __inline__ void ego_chr_get_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_pos_thunk(&m);
}

static __inline__ void ego_chr_get_ground_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_ground_pos_thunk(&m);
}

static __inline__ void ego_chr_get_btl_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_btl_pos_thunk(&m);
}

/* Position of the point that is aimed at. */
static __inline__ void ego_chr_get_optpos17(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_optpos17_thunk(&m);
}

/* Position of the point that is aimed at, or the ground below it. */
static __inline__ void ego_chr_get_optpos17_grounded(EgoChr *chr, EgoFloat4 *out, int ground)
{
    struct { EgoChr *chr; EgoFloat4 *out; int ground; } m;
    m.chr = chr;
    m.out = out;
    m.ground = ground;
    EgoChr_get_optpos17_grounded_thunk(&m);
}

static __inline__ void ego_chr_get_bone_pos(EgoChr *chr, int bone, EgoFloat4 *out)
{
    struct { EgoChr *chr; int bone; EgoFloat4 *out; } m;
    m.chr = chr;
    m.bone = bone;
    m.out = out;
    EgoChr_get_bone_pos_thunk(&m);
}

static __inline__ void ego_chr_get_scale(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_scale_thunk(&m);
}

/* Scale 1 with the width of the character, held between `min` and `max`, as the uniform factor w. */
static __inline__ void ego_chr_get_clamped_width(EgoChr *chr, EgoFloat4 *out, float min, float max)
{
    struct { EgoChr *chr; EgoFloat4 *out; float min, max; } m;
    m.chr = chr;
    m.out = out;
    m.min = min;
    m.max = max;
    EgoChr_get_clamped_width_thunk(&m);
}

static __inline__ void ego_chr_get_yaw16(EgoChr *chr, EgoInt4 *out)
{
    struct { EgoChr *chr; EgoInt4 *out; } m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_yaw16_thunk(&m);
}

static __inline__ void ego_chr_get_root_mtx(EgoChr *chr, EgoFloat4 *matrix)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = matrix;
    EgoChr_get_root_mtx_thunk(&m);
}

static __inline__ void ego_chr_get_bone_mtx(EgoChr *chr, int bone, EgoFloat4 *matrix)
{
    struct { EgoChr *chr; int bone; EgoFloat4 *matrix; } m;
    m.chr = chr;
    m.bone = bone;
    m.matrix = matrix;
    EgoChr_get_bone_mtx(&m);
}

static __inline__ void ego_chr_set_hide(EgoChr *chr, int hide)
{
    struct { EgoChr *chr; int hide; } m;
    m.chr = chr;
    m.hide = hide;
    EgoChr_set_hide(&m);
}

static __inline__ void ego_chr_set_clip(EgoChr *chr, int clip)
{
    struct { EgoChr *chr; int clip; } m;
    m.chr = chr;
    m.clip = clip;
    EgoChr_set_clip(&m);
}

/* Lets the character follow a matrix. */
static __inline__ void ego_chr_set_org_mtx(EgoChr *chr, EgoStdMat *mat)
{
    struct { EgoChr *chr; EgoStdMat *mat; } m;
    m.chr = chr;
    m.mat = mat;
    EgoChr_set_org_mtx_thunk(&m);
}

static __inline__ void ego_chr_clear_org_mtx(EgoChr *chr)
{
    EgoChr *m = chr;
    EgoChr_clear_org_mtx_thunk(&m);
}

static __inline__ void ego_chr_set_transparent(EgoChr *chr, float level, int frames)
{
    struct { EgoChr *chr; float level; int frames; } m;
    m.chr = chr;
    m.level = level;
    m.frames = frames;
    EgoChr_set_transparent_thunk(&m);
}

static __inline__ void ego_chr_set_draw_situation(EgoChr *chr, u8 situation)
{
    struct { EgoChr *chr; u8 situation; } m;
    m.chr = chr;
    m.situation = situation;
    EgoChr_set_draw_situation_thunk(&m);
}

#endif
