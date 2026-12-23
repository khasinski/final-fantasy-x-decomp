#include "p6_overlay.h"
#include "effect_character.h"

extern void fn_ovl_28c8(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_84f8(void *msg);
extern void fn_ovl_9680(void *msg);
extern int ego_chr_is_flying(int);
extern void fn_ovl_4800(void *msg);
extern void fn_ovl_b7e0(void *msg);
extern void fn_ovl_af70(void *msg);
extern void fn_ovl_af38(void *msg);
extern float frnd(void);

extern EgoNode g_ovl_dat_8e0;
extern EgoNode g_ovl_dat_8f8;
extern EgoIVec g_ovl_dat_6a0;
extern EgoStdMat g_ovl_dat_6d0;
extern EgoNode g_ovl_dat_918;
extern EgoPartRes *g_ovl_ptr_dbac;
extern struct HeapMgr g_ovl_dat_db80;
extern void *g_ovl_ptr_500;

typedef struct {
    EgoTask task;               /* 0x000 */
    u8 pad18[8];
    EgoNdPart b20;              /* 0x020 */
    EgoVec position;            /* 0x120 */
    EgoVec scale;               /* 0x150 */
    EgoStdMat transform;        /* 0x180 */
    int w2D0;                   /* 0x2D0 = 720 */
    float f2D4;                 /* 0x2D4 = 724 */
    int w2D8;                   /* 0x2D8 = 728 */
    int w2DC;                   /* 0x2DC = 732 */
    EgoChr *w2E0;               /* 0x2E0 = 736 */
    EgoSe b2E4;                 /* 0x2E4 = 740 */
} Ovl9458Eff;

static __inline__ void call_EgoTask_init(EgoTask *obj, void (*fn)(void), void *work)
{
    struct {
        EgoTask *obj;
        void (*fn)(void);
        void *work;
    } m;
    m.obj = obj;
    m.fn = fn;
    m.work = work;
    EgoTask_init(&m);
}

static __inline__ void call_EgoTaskTag_push_back(EgoNode *tag, EgoTask *task)
{
    struct {
        EgoNode *tag;
        EgoTask *task;
    } m;
    m.tag = tag;
    m.task = task;
    EgoTaskTag_push_back(&m);
}

static __inline__ void call_EgoVec_init(EgoVec *obj, EgoNode *parent)
{
    struct {
        EgoVec *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_84f8(&m);
}

static __inline__ void call_EgoStdMat_init(
    EgoStdMat *obj, EgoNode *ring, EgoStdMat *parent,
    EgoVec *pos, EgoIVec *rot, EgoVec *scl
)
{
    struct {
        EgoStdMat *obj;
        EgoNode *ring;
        EgoStdMat *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scl;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scl = scl;
    fn_ovl_9680(&m);
}

static __inline__ void call_4800(EgoChr *tgt, float *pos, int flag)
{
    struct {
        EgoChr *tgt;
        float *pos;
        int flag;
    } m;
    m.tgt = tgt;
    m.pos = pos;
    m.flag = flag;
    fn_ovl_4800(&m);
}

static __inline__ void call_EgoNdPart_init(
    EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform,
    EgoPartRes *res, struct HeapMgr *heap, void *idx
)
{
    struct {
        EgoNdPart *obj;
        EgoNode *parent;
        EgoStdMat *transform;
        EgoPartRes *res;
        struct HeapMgr *heap;
        void *idx;
    } m;
    m.obj = obj;
    m.parent = parent;
    m.transform = transform;
    m.res = res;
    m.heap = heap;
    m.idx = idx;
    fn_ovl_b7e0(&m);
}

static __inline__ void call_EgoSe_init(
    EgoSe *obj, EgoNode *ring, EgoStdMat *frame, EgoVec *pos, void *se, int idx
)
{
    struct {
        EgoSe *obj;
        EgoNode *ring;
        EgoStdMat *frame;
        EgoVec *pos;
        void *se;
        int idx;
    } m;
    m.obj = obj;
    m.ring = ring;
    m.frame = frame;
    m.pos = pos;
    m.se = se;
    m.idx = idx;
    fn_ovl_af70(&m);
}

static __inline__ void call_EgoSe_play(EgoSe *obj, int val)
{
    struct {
        EgoSe *obj;
        int val;
    } m;
    m.obj = obj;
    m.val = val;
    fn_ovl_af38(&m);
}

void OVL_9458_FUNC(Ovl9458Eff *eff, EgoChr *tgt, float scale)
{
    call_EgoTask_init(&eff->task, fn_ovl_28c8, eff);
    call_EgoTaskTag_push_back(&g_ovl_dat_8e0, &eff->task);

    call_EgoVec_init(&eff->position, &g_ovl_dat_8f8);

    call_EgoVec_init(&eff->scale, &g_ovl_dat_8f8);
    eff->scale.v.x = 1.0f;
    eff->scale.v.y = 1.0f;
    eff->scale.v.z = 1.0f;
#ifdef OVL_9458_UNSCALED
    eff->scale.v.w = scale;
#else
    eff->scale.v.w = scale * 1.1f;
#endif
    call_EgoStdMat_init(
        &eff->transform, &g_ovl_dat_8f8, &g_ovl_dat_6d0,
        &eff->position, &g_ovl_dat_6a0, &eff->scale
    );

    if (ego_chr_is_flying(tgt->id) != 0) {
        call_4800(tgt, &eff->position.v.x, 0);
        call_EgoNdPart_init(
            &eff->b20, &g_ovl_dat_918, &eff->transform,
            g_ovl_ptr_dbac, &g_ovl_dat_db80, OVL_9458_M5
        );
    } else {
        call_4800(tgt, &eff->position.v.x, 1);
        eff->position.v.y -= 0.2f;
        call_EgoNdPart_init(
            &eff->b20, &g_ovl_dat_918, &eff->transform,
            g_ovl_ptr_dbac, &g_ovl_dat_db80, 0
        );
    }

    call_EgoSe_init(&eff->b2E4, &g_ovl_dat_8f8, &g_ovl_dat_6d0, &eff->position, g_ovl_ptr_500, 0);
    call_EgoSe_play(&eff->b2E4, 0);

    eff->position.v.x += (frnd() - 0.99f) * 10.0f + -5.0f;
    eff->position.v.z += (frnd() - 0.99f) * 10.0f + -5.0f;
    eff->f2D4 = scale;
    eff->w2E0 = tgt;
    eff->w2D0 = 0;
    eff->w2D8 = 0;
    eff->w2DC = 0;
}
