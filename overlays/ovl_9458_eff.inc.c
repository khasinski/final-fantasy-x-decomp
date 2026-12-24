#include "ego_init.h"

extern void ego_multi_hit_strike_damage_task(EgoTaskCall *);
extern void fn_ovl_84f8(void *msg);
extern void fn_ovl_9680(void *msg);
extern int ego_chr_is_flying(int);
extern void fn_ovl_4800(void *msg);
extern void fn_ovl_b7e0(void *msg);
extern void fn_ovl_af70(void *msg);
extern void fn_ovl_af38(void *msg);
extern float frnd(void);

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_effect_root;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_effect_oef2;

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
    ego_task_init(&eff->task, ego_multi_hit_strike_damage_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    call_EgoVec_init(&eff->position, &g_scene_root);

    call_EgoVec_init(&eff->scale, &g_scene_root);
    eff->scale.v.x = 1.0f;
    eff->scale.v.y = 1.0f;
    eff->scale.v.z = 1.0f;
#ifdef OVL_9458_UNSCALED
    eff->scale.v.w = scale;
#else
    eff->scale.v.w = scale * 1.1f;
#endif
    call_EgoStdMat_init(
        &eff->transform, &g_scene_root, &g_root_mat,
        &eff->position, &g_root_rot, &eff->scale
    );

    if (ego_chr_is_flying(tgt->id) != 0) {
        call_4800(tgt, &eff->position.v.x, 0);
        call_EgoNdPart_init(
            &eff->b20, &g_effect_root, &eff->transform,
            g_particle_cfg, &g_particle_heap_mgr, OVL_9458_M5
        );
    } else {
        call_4800(tgt, &eff->position.v.x, 1);
        eff->position.v.y -= 0.2f;
        call_EgoNdPart_init(
            &eff->b20, &g_effect_root, &eff->transform,
            g_particle_cfg, &g_particle_heap_mgr, 0
        );
    }

    call_EgoSe_init(&eff->b2E4, &g_scene_root, &g_root_mat, &eff->position, g_effect_oef2, 0);
    call_EgoSe_play(&eff->b2E4, 0);

    eff->position.v.x += (frnd() - 0.99f) * 10.0f + -5.0f;
    eff->position.v.z += (frnd() - 0.99f) * 10.0f + -5.0f;
    eff->f2D4 = scale;
    eff->w2E0 = tgt;
    eff->w2D0 = 0;
    eff->w2D8 = 0;
    eff->w2DC = 0;
}
