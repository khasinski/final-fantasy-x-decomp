/* PAL 0x01B02500, container 09306 (1,292 B). */
struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} SwallowScene;

typedef struct {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} ChrAng1040;

typedef struct {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
} Rot0FB0;

extern struct Oef2Hdr *D_01B005A0;
extern s32 D_01B005A8;
extern EgoVec D_01B006D0;
extern EgoVec D_01B00700;
extern EgoIVec D_01B00730;
extern EgoStdMat D_01B00760;
extern EgoNode D_01B00988;
extern EgoNode D_01B009A8;
extern void *D_01B00A44;
extern EgoChr D_01B00F10;
extern Rot0FB0 D_01B00FB0;
extern ChrAng1040 D_01B01040;
extern EgoBoneMat D_01B01080;
extern u8 D_01B011E0[];
extern u8 D_01B01270[];
extern EgoVec D_01B012B0;
extern EgoVec D_01B01310;
extern EgoStdMat D_01B013A0;
extern EgoNdPart D_01B01640;
extern EgoSe D_01B01740[2];
extern u8 D_01B017B0[];
extern struct HeapMgr D_01B0FDF0;
extern EgoPartRes *D_01B0FE1C;

extern Chr *MsGetChrHandle(int arg);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

extern void ego_swallow_pull_start(void *);
extern void func_01B041E0(void *);
extern void func_01B04250(void *);
extern void func_01B042C0(void *);
extern void EgoBonePos_init(void *);
extern void func_01B08658(void *);
extern void EgoChrAng_init(void *);
extern void func_01B09B40(void *);

static __inline__ void call_8658(void *obj, EgoNode *parent, EgoVec *vec, EgoBoneMat *mat)
{
    struct { void *obj; EgoNode *parent; EgoVec *vec; EgoBoneMat *mat; } m;
    m.obj = obj;
    m.parent = parent;
    m.vec = vec;
    m.mat = mat;
    func_01B08658(&m);
}

static __inline__ void call_bone_pos_init(void *obj, EgoNode *parent, Chr *chr, int bone)
{
    struct { void *obj; EgoNode *parent; Chr *chr; int bone; } m;
    m.obj = obj;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_chr_ang_init(ChrAng1040 *obj, EgoNode *parent)
{
    struct { ChrAng1040 *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoChrAng_init(&m);
}

static __inline__ void call_9b40(Rot0FB0 *obj, EgoNode *parent, ChrAng1040 *ang)
{
    struct { Rot0FB0 *obj; EgoNode *parent; ChrAng1040 *ang; } m;
    m.obj = obj;
    m.parent = parent;
    m.ang = ang;
    func_01B09B40(&m);
}

static __inline__ void call_4250(EgoChr *chr, EgoFloat4 *vec, float speed)
{
    struct { EgoChr *chr; EgoFloat4 *vec; float speed; } m;
    m.chr = chr;
    m.vec = vec;
    m.speed = speed;
    func_01B04250(&m);
}

static __inline__ void call_41e0(EgoChr *chr, float speed)
{
    struct { EgoChr *chr; float speed; } m;
    m.chr = chr;
    m.speed = speed;
    func_01B041E0(&m);
}

void ego_swallow_scene_task(EgoTaskCall *task)
{
    SwallowScene *work = task->context;

    switch (work->state) {
    case 0: {
        EgoBoneMat *p1080 = &D_01B01080;
        ChrAng1040 *p1040 = &D_01B01040;
        u8 *p11e0 = D_01B011E0;
        Rot0FB0 *p0fb0 = &D_01B00FB0;
        u8 *p1270 = D_01B01270;
        EgoVec *p1310 = &D_01B01310;

        ego_chr_init(&D_01B00F10, &D_01B00988, D_01B005A8, 0);
        ego_bone_mat_init(p1080, &D_01B00988, &D_01B006D0, &D_01B00730, &D_01B00700);
        p1080->bone = 0xC;
        p1080->chr = D_01B00F10.chr;
        ego_vec_init(p1310, &D_01B00988);
        p1310->v.x = 0.0f;
        p1310->v.y = 0.0f;
        p1310->v.z = 15.0f;
        p1310->v.w = 1.0f;
        call_8658(p1270, &D_01B00988, p1310, p1080);
        call_bone_pos_init(p11e0, &D_01B00988, MsGetChrHandle(D_01B005A8), 0xC);
        call_chr_ang_init(p1040, &D_01B00988);
        p1040->b34 = (u8)D_01B005A8;
        call_9b40(p0fb0, &D_01B00988, p1040);
        p0fb0->w30 = 0x1555;
        p0fb0->w34 = 0;
        p0fb0->w38 = 0;
        ego_swallow_pull_start(D_01B017B0);
        work->state = 10;
    }
        /* fallthrough */

    case 10: {
        struct { EgoChr *chr; float out; void *pos; s32 w0C; } m0;
        EgoFloat4 v;
        float z;
        MsEffectSetMotion(D_01B005A8, 0xB2);
        m0.chr = &D_01B00F10;
        m0.pos = D_01B00A44;
        m0.w0C = -0x71C;
        func_01B042C0(&m0);
        z = 0.0f;
        v.w = z;
        v.z = z;
        v.x = z;
        v.y = m0.out;
        call_4250(m0.chr, &v, 0.02f);
        work->timer = 0;
        work->state++;
    }
        /* fallthrough */

    case 11:
        if (work->timer >= 0x19) {
            EgoVec *p12b0 = &D_01B012B0;
            EgoStdMat *p13a0 = &D_01B013A0;
            EgoNdPart *p1640 = &D_01B01640;
            u8 *p11e0 = D_01B011E0;
            Rot0FB0 *p0fb0 = &D_01B00FB0;

            ego_vec_init(p12b0, &D_01B00988);
            p12b0->v.x = 1.0f;
            p12b0->v.y = 1.0f;
            p12b0->v.z = 1.0f;
            p12b0->v.w = 0.15f;
            ego_std_mat_init(p13a0, &D_01B00988, &D_01B00760, (EgoVec *)p11e0, (EgoIVec *)p0fb0, p12b0);
            p13a0->order = 1;
            ego_part_init(p1640, &D_01B009A8, p13a0, D_01B0FE1C, &D_01B0FDF0, 0);
            ego_se_init(&D_01B01740[0], &D_01B00988, p13a0, &D_01B006D0, D_01B005A0, 0);
            ego_se_start(&D_01B01740[0], 0);
            ego_se_init(&D_01B01740[1], &D_01B00988, p13a0, &D_01B006D0, D_01B005A0, 1);
            ego_se_start(&D_01B01740[1], 0);
            work->timer = 0;
            work->state++;
        }
        break;

    case 12:
        if (work->timer >= 5) {
            work->timer = 0;
            work->state = 60;
        }
        break;

    case 60:
        if (work->timer >= 0x87) {
            call_41e0(&D_01B00F10, 0.01f);
            work->state++;
        }
        break;

    case 61:
        if (MsEffectCheckMotion(D_01B005A8) != 0) {
            MsEffectEndMotion(D_01B005A8, 0);
            work->state = 10000;
        }
        break;

    case 10000:
        ego_task_unlink(task->task);
        break;
    }

    work->timer++;
}
