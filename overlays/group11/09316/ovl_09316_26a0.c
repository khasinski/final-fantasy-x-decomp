/* PAL 0x01B026A0, container 09316. Effect state dispatcher. */
#include "ego.h"
#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x54];
    s32 actor;
    u8 pad58[0x48];
} Entry0950;

typedef struct {
    u8 pad00[0x20];
    Entry0950 entries[8];
    s32 count;
} Obj0950;

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x0C];
    s32 counter28;
    s32 counter2C;
    Entry0950 *node;
    u8 pad34[0x0C];
    u8 sub40[0x40];
} State_09316_26a0;

extern int g_caster_id;
extern u8 g_target_ids[];
extern u8 g_root_rot[];
extern u8 g_ego_visit_mark[];
extern Obj0950 g_battle_chrs;
extern u8 g_chr_draw[];
extern u8 g_scene_se[];
extern u8 g_caster_ang[];
typedef struct { u8 pad00[0x34]; s32 w34; u8 pad38[0x0C]; u8 b44; } Obj1460;
extern Obj1460 g_target_pos;
extern u8 g_target_part_scale[];
extern u8 g_caster_btl_pos[];
extern u8 g_target_part_mat[];
extern u8 g_caster_part_mat[];
extern u8 g_target_part[];
extern u8 g_caster_part[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern int g_target_part_flags;

extern void ego_build_ground_omd_256(void *, void *, void *);
extern void EgoChrs_init(void *);
extern void EgoChrDraw_mark_done(void *);
extern void EgoChrDraw_init(void *);
extern void EgoChr_set_draw_situation_thunk(void *);
extern void EgoChrPos2_init(void *);
extern void EgoChrPos2_visit_thunk(void *);
extern void EgoChrAng_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);

extern void MsSetMove(int, int, int, int, int, int, float, float, float, float, float);
extern void MsEffectEndMotion(int, int);

typedef struct EgoChrDraw316 EgoChrDraw316;
typedef struct EgoSe316 EgoSe316;
typedef struct EgoChrAng316 {
    u8 pad00[0x34];
    u8 chrId;
} EgoChrAng316;
struct Oef2Hdr;
extern struct Oef2Hdr *g_effect_oef2;

static __inline__ void call_chrs_init(Obj0950 *obj, EgoNode *parent, int actor, int flags)
{
    struct { Obj0950 *obj; EgoNode *parent; int actor; int flags; } m;
    m.obj = obj;
    m.parent = parent;
    m.actor = actor;
    m.flags = flags;
    EgoChrs_init(&m);
}

static __inline__ void call_chr_alpha(Entry0950 *chr, u8 alpha)
{
    struct { Entry0950 *chr; u8 alpha; } m;
    m.chr = chr;
    m.alpha = alpha;
    EgoChr_set_draw_situation_thunk(&m);
}

static __inline__ void call_chr_draw_init(EgoChrDraw316 *obj, EgoNode *parent, Obj0950 *chrs, int alpha)
{
    struct { EgoChrDraw316 *obj; EgoNode *parent; Obj0950 *chrs; int alpha; } m;
    m.obj = obj;
    m.parent = parent;
    m.chrs = chrs;
    m.alpha = alpha;
    EgoChrDraw_init(&m);
}

static __inline__ void call_7ca8(Obj1460 *obj, EgoNode *parent, Entry0950 *chr)
{
    struct { Obj1460 *obj; EgoNode *parent; Entry0950 *chr; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_7d30(Obj1460 *obj, u8 v)
{
    struct { Obj1460 *obj; u8 pad; u8 v; } m;
    m.obj = obj;
    m.v = v;
    EgoChrPos2_visit_thunk(&m);
}

static __inline__ void call_chr_ang_init(EgoChrAng316 *obj, EgoNode *parent)
{
    struct { EgoChrAng316 *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoChrAng_init(&m);
}

static __inline__ void call_se_init(EgoSe316 *obj, EgoNode *parent, EgoStdMat *frame, Obj1460 *pos, struct Oef2Hdr *res, int idx)
{
    struct { EgoSe316 *obj; EgoNode *parent; EgoStdMat *frame; Obj1460 *pos; struct Oef2Hdr *res; int idx; } m;
    m.obj = obj;
    m.parent = parent;
    m.frame = frame;
    m.pos = pos;
    m.res = res;
    m.idx = idx;
    EgoSe_init(&m);
}

static __inline__ void call_se_start(void *obj, int delay)
{
    struct { void *obj; int delay; } m;
    m.obj = obj;
    m.delay = delay;
    EgoSe_start_thunk(&m);
}

static __inline__ void call_vec_init(void *obj, void *parent)
{
    struct { void *obj; void *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoVec_init(&m);
}

static __inline__ void call_std_mat_init(void *obj, void *parent, void *parentMat, void *pos, void *rot, void *scale)
{
    struct { void *obj; void *parent; void *parentMat; void *pos; void *rot; void *scale; } m;
    m.obj = obj;
    m.parent = parent;
    m.parentMat = parentMat;
    m.pos = pos;
    m.rot = rot;
    m.scale = scale;
    EgoStdMat_init(&m);
}

static __inline__ void call_part_init(void *obj, void *parent, void *xf, void *res, void *data, int idx)
{
    struct { void *obj; void *parent; void *xf; void *res; void *data; int idx; } m;
    m.obj = obj;
    m.parent = parent;
    m.xf = xf;
    m.res = res;
    m.data = data;
    m.idx = idx;
    EgoNdPart_init(&m);
}

void leaping_swing_scene_task(EgoTaskCall *arg0)
{
    State_09316_26a0 *st = arg0->context;
    Obj0950 *p950 = &g_battle_chrs;

again:
    switch (st->state) {
    case 0: {
        s32 i;
        Obj1460 *p1460 = &g_target_pos;
        EgoChrAng316 *chrAng = (EgoChrAng316 *)g_caster_ang;
        call_chrs_init(p950, (EgoNode *)g_scene_root, g_caster_id, 0x10);
        for (i = 0; i < p950->count; i++) {
            if (p950->entries[i].actor == *g_target_ids) {
                st->node = &p950->entries[i];
                break;
            }
        }
        for (i = 0; i < p950->count; i++) {
            call_chr_alpha(&p950->entries[i], 255);
        }
        call_chr_draw_init((EgoChrDraw316 *)g_chr_draw, (EgoNode *)g_effect_root, p950, 0xFF);
        call_7ca8(p1460, (EgoNode *)g_scene_root, st->node);
        p1460->b44 = 0;
        p1460->w34 = 0;
        call_7d30(p1460, (*g_ego_visit_mark + 2) & 0xFF);
        call_chr_ang_init(chrAng, (EgoNode *)g_scene_root);
        chrAng->chrId = g_caster_id;
        call_se_init((EgoSe316 *)g_scene_se, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, p1460, g_effect_oef2, 0);
        ego_build_ground_omd_256(st->sub40, p1460, chrAng);
        st->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        MsEffectSetMotion(g_caster_id, 0xB8);
        call_se_start(g_scene_se, 0);
        st->state++;
        break;

    case 11:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            u8 *p1690 = g_caster_part_mat;
            u8 *p1510 = g_caster_btl_pos;
            u8 *p18e0 = g_caster_part;
            u8 *p14e0;
            u8 *p908;
            int r = MsEffectSetMotion(g_caster_id, 0xB9);
            float f1 = 1.0f;
            MsSetMove(g_caster_id, 2, st->node->actor,
                      r, 0, 0, 0.0f, 0.0f, f1, 0.0f, 0.0f);
            p14e0 = p1510 - 0x30;
            p908 = g_scene_root;
            call_vec_init(p1510, p908);
            MsGetChrBtlPos(g_caster_id, (float *)(p1510 + 0x20));
            *(float *)(p1510 + 0x2C) = f1;
            call_vec_init(p14e0, p908);
            *(float *)(p14e0 + 0x20) = f1;
            *(float *)(p14e0 + 0x24) = f1;
            *(float *)(p14e0 + 0x28) = f1;
            *(float *)(p14e0 + 0x2C) = f1;
            call_std_mat_init(p1690, p908, g_root_mat, p1510, g_root_rot, p14e0);
            *(u8 *)(p1690 + 0x14C) = 1;
            call_part_init(p18e0, g_effect_root, p1690, g_particle_cfg, g_particle_heap_mgr, 1);
            st->state++;
        }
        break;

    case 12:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            st->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        MsEffectSetMotion(g_caster_id, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            u8 *p14b0 = g_target_part_scale;
            u8 *p908 = g_scene_root;
            u8 *p1540 = g_target_part_mat;
            Obj1460 *p1460 = &g_target_pos;
            u8 *p17e0 = g_target_part;
            u8 *p1420 = g_caster_ang;
            call_vec_init(p14b0, p908);
            {
                float f1 = 1.0f;
                *(float *)(p14b0 + 0x20) = f1;
                *(float *)(p14b0 + 0x24) = f1;
                *(float *)(p14b0 + 0x28) = f1;
                *(float *)(p14b0 + 0x2C) = 0.08f;
                call_std_mat_init(p1540, p908, g_root_mat, p1460, p1420, p14b0);
            }
            *(u8 *)(p1540 + 0x14C) = 1;
            call_part_init(p17e0, g_effect_root, p1540, g_particle_cfg, g_particle_heap_mgr, 0);
            MsSetDamage(g_caster_id, -5, 0);
            st->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        {
            int r = MsEffectSetMotion(g_caster_id, 0xBB);
            MsSetMove(g_caster_id, 1, st->node->actor,
                      r, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        st->state++;
        break;

    case 31:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0xBC);
            st->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (g_target_part_flags & 4) {
            void *detach = g_chr_draw;
            EgoListItm *release;
            EgoChrDraw_mark_done(&detach);
            MsEffectEndMotion(g_caster_id, 0);
            release = &arg0->task->link;
            EgoListItm_unlink(&release);
        }
        break;
    }

    st->counter2C++;
}
