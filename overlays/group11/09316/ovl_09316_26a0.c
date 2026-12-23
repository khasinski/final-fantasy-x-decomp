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

extern int D_01B00530;
extern u8 D_01B00540[];
extern u8 D_01B006B0[];
extern u8 D_01B00904[];
extern Obj0950 D_01B00950;
extern u8 D_01B00E80[];
extern u8 D_01B00EA8[];
extern u8 D_01B01420[];
typedef struct { u8 pad00[0x34]; s32 w34; u8 pad38[0x0C]; u8 b44; } Obj1460;
extern Obj1460 D_01B01460;
extern u8 D_01B014B0[];
extern u8 D_01B01510[];
extern u8 D_01B01540[];
extern u8 D_01B01690[];
extern u8 D_01B017E0[];
extern u8 D_01B018E0[];
extern u8 D_01B0E130[];
extern void *D_01B0E15C;
extern int D_01B018C8;

extern void ego_build_ground_omd_256(void *, void *, void *);
extern void EgoChrs_init(void *);
extern void EgoChrDraw_mark_done(void *);
extern void EgoChrDraw_init(void *);
extern void func_01B04258(void *);
extern void func_01B07CA8(void *);
extern void func_01B07D30(void *);
extern void EgoChrAng_init(void *);
extern void func_01B0B4F0(void *);
extern void func_01B0B528(void *);
extern void func_01B0BD98(void *);

extern void MsSetMove(int, int, int, int, int, int, float, float, float, float, float);
extern void MsEffectEndMotion(int, int);

typedef struct EgoChrDraw316 EgoChrDraw316;
typedef struct EgoSe316 EgoSe316;
typedef struct EgoChrAng316 {
    u8 pad00[0x34];
    u8 chrId;
} EgoChrAng316;
struct Oef2Hdr;
extern struct Oef2Hdr *D_01B00528;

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
    func_01B04258(&m);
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
    func_01B07CA8(&m);
}

static __inline__ void call_7d30(Obj1460 *obj, u8 v)
{
    struct { Obj1460 *obj; u8 pad; u8 v; } m;
    m.obj = obj;
    m.v = v;
    func_01B07D30(&m);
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
    func_01B0B528(&m);
}

static __inline__ void call_se_start(void *obj, int delay)
{
    struct { void *obj; int delay; } m;
    m.obj = obj;
    m.delay = delay;
    func_01B0B4F0(&m);
}

static __inline__ void call_vec_init(void *obj, void *parent)
{
    struct { void *obj; void *parent; } m;
    m.obj = obj;
    m.parent = parent;
    func_01B077D8(&m);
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
    func_01B09C38(&m);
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
    func_01B0BD98(&m);
}

void leaping_swing_scene_task(EgoTaskCall *arg0)
{
    State_09316_26a0 *st = arg0->context;
    Obj0950 *p950 = &D_01B00950;

again:
    switch (st->state) {
    case 0: {
        s32 i;
        Obj1460 *p1460 = &D_01B01460;
        EgoChrAng316 *chrAng = (EgoChrAng316 *)D_01B01420;
        call_chrs_init(p950, (EgoNode *)D_01B00908, D_01B00530, 0x10);
        for (i = 0; i < p950->count; i++) {
            if (p950->entries[i].actor == *D_01B00540) {
                st->node = &p950->entries[i];
                break;
            }
        }
        for (i = 0; i < p950->count; i++) {
            call_chr_alpha(&p950->entries[i], 255);
        }
        call_chr_draw_init((EgoChrDraw316 *)D_01B00E80, (EgoNode *)D_01B00928, p950, 0xFF);
        call_7ca8(p1460, (EgoNode *)D_01B00908, st->node);
        p1460->b44 = 0;
        p1460->w34 = 0;
        call_7d30(p1460, (*D_01B00904 + 2) & 0xFF);
        call_chr_ang_init(chrAng, (EgoNode *)D_01B00908);
        chrAng->chrId = D_01B00530;
        call_se_init((EgoSe316 *)D_01B00EA8, (EgoNode *)D_01B00908, (EgoStdMat *)D_01B006E0, p1460, D_01B00528, 0);
        ego_build_ground_omd_256(st->sub40, p1460, chrAng);
        st->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        MsEffectSetMotion(D_01B00530, 0xB8);
        call_se_start(D_01B00EA8, 0);
        st->state++;
        break;

    case 11:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            u8 *p1690 = D_01B01690;
            u8 *p1510 = D_01B01510;
            u8 *p18e0 = D_01B018E0;
            u8 *p14e0;
            u8 *p908;
            int r = MsEffectSetMotion(D_01B00530, 0xB9);
            float f1 = 1.0f;
            MsSetMove(D_01B00530, 2, st->node->actor,
                      r, 0, 0, 0.0f, 0.0f, f1, 0.0f, 0.0f);
            p14e0 = p1510 - 0x30;
            p908 = D_01B00908;
            call_vec_init(p1510, p908);
            MsGetChrBtlPos(D_01B00530, (float *)(p1510 + 0x20));
            *(float *)(p1510 + 0x2C) = f1;
            call_vec_init(p14e0, p908);
            *(float *)(p14e0 + 0x20) = f1;
            *(float *)(p14e0 + 0x24) = f1;
            *(float *)(p14e0 + 0x28) = f1;
            *(float *)(p14e0 + 0x2C) = f1;
            call_std_mat_init(p1690, p908, D_01B006E0, p1510, D_01B006B0, p14e0);
            *(u8 *)(p1690 + 0x14C) = 1;
            call_part_init(p18e0, D_01B00928, p1690, D_01B0E15C, D_01B0E130, 1);
            st->state++;
        }
        break;

    case 12:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            st->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        MsEffectSetMotion(D_01B00530, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            u8 *p14b0 = D_01B014B0;
            u8 *p908 = D_01B00908;
            u8 *p1540 = D_01B01540;
            Obj1460 *p1460 = &D_01B01460;
            u8 *p17e0 = D_01B017E0;
            u8 *p1420 = D_01B01420;
            call_vec_init(p14b0, p908);
            {
                float f1 = 1.0f;
                *(float *)(p14b0 + 0x20) = f1;
                *(float *)(p14b0 + 0x24) = f1;
                *(float *)(p14b0 + 0x28) = f1;
                *(float *)(p14b0 + 0x2C) = 0.08f;
                call_std_mat_init(p1540, p908, D_01B006E0, p1460, p1420, p14b0);
            }
            *(u8 *)(p1540 + 0x14C) = 1;
            call_part_init(p17e0, D_01B00928, p1540, D_01B0E15C, D_01B0E130, 0);
            MsSetDamage(D_01B00530, -5, 0);
            st->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        {
            int r = MsEffectSetMotion(D_01B00530, 0xBB);
            MsSetMove(D_01B00530, 1, st->node->actor,
                      r, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        st->state++;
        break;

    case 31:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            MsEffectSetMotion(D_01B00530, 0xBC);
            st->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            MsEffectEndMotion(D_01B00530, 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (D_01B018C8 & 4) {
            void *detach = D_01B00E80;
            EgoListItm *release;
            EgoChrDraw_mark_done(&detach);
            MsEffectEndMotion(D_01B00530, 0);
            release = &arg0->task->link;
            EgoListItm_unlink(&release);
        }
        break;
    }

    st->counter2C++;
}
