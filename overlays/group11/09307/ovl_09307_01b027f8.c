struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 ticks; /* 0x2C */
} SpitTaskWork;

typedef struct {
    EgoVec base;
    EgoFloat4 startPos; /* 0x30 */
    u8 pad40[8];
    float speed;        /* 0x48 */
    float accel;        /* 0x4C */
    float f50;          /* 0x50 */
} EgoMoveVec;

typedef struct {
    EgoIVec base;
    s32 angle[3];       /* 0x30 */
    s32 speed[3];       /* 0x3C */
} EgoSpinAng;

extern EgoChr *D_01B00694;
extern s32 D_01B0069C;
extern u8 D_01B007C0[];
extern EgoIVec D_01B00820;
extern EgoStdMat D_01B00850;
extern EgoNode D_01B00A78;
extern EgoNode D_01B00A98;
extern u8 D_01B00AC0[];
extern EgoChr D_01B01000;
extern EgoSpinAng D_01B010E0;
extern EgoIVec D_01B01130;
extern EgoVec D_01B012D0;
extern EgoVec D_01B01320;
extern EgoVec D_01B01360;
extern EgoVec D_01B013D0;
extern EgoVec D_01B01460;
extern EgoVec D_01B014C0[2];
extern EgoMoveVec D_01B01520;
extern EgoStdMat D_01B016D0;
extern EgoStdMat D_01B01AC0;
extern EgoNdPart D_01B01F10;
extern struct HeapMgr D_01B10570;
extern EgoPartRes *D_01B1059C;

extern void MsSetBindToElem(s32, s32, s32);
extern void EgoSpinAng_init(void *);
extern void EgoMoveVec_rebind(void *);
extern void EgoMoveVec_init(void *);
extern void effect_calc_target_group_center(void *);
extern void func_01B04120(void *);
extern void func_01B05198(void *);
extern void func_01B05278(void *);

static __inline__ void call_move_vec_init(EgoMoveVec *obj, EgoNode *parent, EgoVec *target)
{
    struct { EgoMoveVec *obj; EgoNode *parent; EgoVec *target; } m;
    m.obj = obj;
    m.parent = parent;
    m.target = target;
    EgoMoveVec_init(&m);
}

static __inline__ void call_move_vec_rebind(EgoMoveVec *obj, EgoVec *target)
{
    struct { EgoMoveVec *obj; EgoVec *target; } m;
    m.obj = obj;
    m.target = target;
    EgoMoveVec_rebind(&m);
}

static __inline__ void call_spin_ang_init(EgoSpinAng *obj, EgoNode *parent, float damping)
{
    struct { EgoSpinAng *obj; EgoNode *parent; float damping; } m;
    m.obj = obj;
    m.parent = parent;
    m.damping = damping;
    EgoSpinAng_init(&m);
}

static __inline__ void call_5278(EgoChr *chr, int bone, EgoFloat4 *out)
{
    struct { EgoChr *chr; int bone; EgoFloat4 *out; } m;
    m.chr = chr;
    m.bone = bone;
    m.out = out;
    func_01B05278(&m);
}

static __inline__ void call_5198(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    func_01B05198(&m);
}

static __inline__ void call_target_center(void *tgts, EgoFloat4 *out, void *p7c0)
{
    struct { void *tgts; EgoFloat4 *out; void *p7c0; } m;
    m.tgts = tgts;
    m.out = out;
    m.p7c0 = p7c0;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_4120(void *tgts)
{
    void *m = tgts;
    func_01B04120(&m);
}

void ego_regurgitate_spit_task(EgoTaskCall *task)
{
    SpitTaskWork *work = task->context;

    switch (work->state) {
    case 0:
        work->ticks = 0;
        work->state = 1;
        break;

    case 1:
        if (work->ticks >= 30) {
            work->state = 10;
        }
        break;

    case 10:
        if (work->ticks >= 45) {
            EgoMoveVec *obj1520 = &D_01B01520;
            EgoVec *first = &D_01B01320;
            EgoStdMat *obj16D0 = &D_01B016D0;
            EgoVec *obj1460 = &D_01B01460;
            EgoIVec *obj1130 = &D_01B01130;
            EgoChr *obj1000 = &D_01B01000;

            call_move_vec_init(obj1520, &D_01B00A78, first);
            call_5278(obj1000, 0xF, &obj1520->startPos);
            obj1520->accel = 0.02f;
            ego_vec_init(obj1460, &D_01B00A78);
            obj1460->v.x = 0.001f;
            obj1460->v.y = 0.001f;
            obj1460->v.z = 0.001f;
            obj1460->v.w = 1.0f;
            ego_std_mat_init(obj16D0, &D_01B00A78, &D_01B00850, &obj1520->base, obj1130, obj1460);
            obj16D0->order = 1;
            MsSetBindToElem(D_01B00694->id, -1, 0xF);
            ego_chr_set_org_mtx(D_01B00694, obj16D0);
            work->state++;
            work->ticks = 0;
        }
        break;

    case 11:
        D_01B01460.v.w -= 1.0f / 15.0f;
        if (work->ticks >= 15) {
            work->state = 20;
        }
        break;

    case 20: {
        EgoMoveVec *obj1520 = &D_01B01520;
        EgoVec *source = &D_01B012D0;
        EgoVec *obj1360 = &D_01B01360;
        EgoStdMat *obj16D0 = &D_01B016D0;
        EgoSpinAng *obj10E0 = &D_01B010E0;
        EgoIVec *obj1130 = &D_01B01130;
        float zero;

        sceVu0CopyVector(&obj1520->startPos, &source->v);
        call_move_vec_rebind(obj1520, obj1360);
        zero = 0.0f;
        obj1520->f50 = zero;
        obj1520->speed = 0.4f;
        obj1520->accel = zero;
        call_spin_ang_init(obj10E0, &D_01B00A78, 0.95f);
        obj10E0->angle[0] = obj1130->v.x;
        obj10E0->angle[1] = obj1130->v.y;
        obj10E0->angle[2] = obj1130->v.z;
        obj10E0->speed[0] = (1 - (MsRnd() & 2)) * 0x40000;
        obj10E0->speed[1] = -((1 - (MsRnd() & 2)) * 0x20000);
        obj10E0->speed[2] = (1 - (MsRnd() & 2)) * 0x10000;
        obj16D0->n1 = &obj10E0->base;
        call_5198(D_01B00694, 16);
        work->state++;
        work->ticks = 0;
        break;
    }

    case 21:
        D_01B01460.v.w += 0.1f;
        if (D_01B01460.v.w >= 1.0f) {
            D_01B01460.v.w = 1.0f;
        }
        if (work->ticks >= 10) {
            work->ticks = 0;
            work->state = 22;
        }
        break;

    case 22:
        if (work->ticks >= 25) {
            work->ticks = 0;
            work->state = 30;
        }
        break;

    case 30: {
        EgoVec *obj14C0 = &D_01B014C0[0];
        void *obj0AC0 = D_01B00AC0;
        EgoMoveVec *obj1520 = &D_01B01520;

        ego_vec_init(obj14C0, &D_01B00A78);
        call_target_center(obj0AC0, &obj14C0->v, D_01B007C0);
        sceVu0CopyVector(&obj1520->startPos, &obj1520->base.v);
        call_move_vec_rebind(obj1520, obj14C0);
        obj1520->speed = 0.4f;
        obj1520->accel = -0.001f;
        obj1520->f50 = 0.0f;
        work->state = 50;
        work->ticks = 0;
        break;
    }

    case 50:
        if (work->ticks >= 6) {
            EgoVec *obj14C0 = &D_01B014C0[0];
            EgoNode *obj0A78 = &D_01B00A78;
            EgoVec *obj14F0 = &obj14C0[1];
            EgoNdPart *obj1F10 = &D_01B01F10;
            EgoStdMat *obj1AC0 = &D_01B01AC0;

            ego_vec_init(obj14F0, obj0A78);
            obj14F0->v.x = 1.0f;
            obj14F0->v.y = 1.0f;
            obj14F0->v.z = 1.0f;
            obj14F0->v.w = 0.28f;
            ego_std_mat_init(obj1AC0, obj0A78, &D_01B00850, obj14C0, &D_01B00820, obj14F0);
            ego_part_init(obj1F10, &D_01B00A98, obj1AC0, D_01B1059C, &D_01B10570, 2);
            ego_chr_clear_org_mtx(D_01B00694);
            work->state++;
            work->ticks = 0;
        }
        break;

    case 51:
        if (work->ticks >= 5) {
            MsSetDamage(D_01B0069C, -5, 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 52:
        D_01B013D0.v.w *= 0.5f;
        if (work->ticks >= 30) {
            work->state = 10000;
        }
        break;

    case 10000:
        ego_chr_restore(D_01B00694);
        ego_chr_detach(D_01B00694);
        call_4120(D_01B00AC0);
        ego_task_unlink(task->task);
        break;
    }

    work->ticks++;
}
