/* PAL overlay 09307 at 0x01B02F58. */
struct Oef2Hdr;
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 frames; /* 0x28 */
    s32 ticks;  /* 0x2C */
} RegurgitateScene;

typedef struct {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} ChrAng1130;

typedef struct {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
} Rot10A0;

extern struct Oef2Hdr *D_01B00690;
extern s32 D_01B0069C;
extern EgoVec D_01B007C0;
extern void *D_01B007E0;
extern EgoVec D_01B007F0;
extern EgoIVec D_01B00820;
extern EgoStdMat D_01B00850;
extern EgoNode D_01B00A78;
extern EgoNode D_01B00A98;
extern u8 D_01B00AC0[];
extern EgoChr D_01B01000;
extern Rot10A0 D_01B010A0;
extern ChrAng1130 D_01B01130;
extern EgoBoneMat D_01B01170;
extern u8 D_01B012D0[];
extern u8 D_01B01320[];
extern u8 D_01B01360[];
extern EgoVec D_01B013A0[6];
extern EgoVec D_01B01520;
extern EgoStdMat D_01B01580;
extern EgoStdMat D_01B01820[2];
extern EgoNdPart D_01B01C10;
extern EgoNdPart D_01B01D10;
extern EgoNdPart D_01B01E10;
extern EgoSe D_01B02010[2];
extern u8 D_01B02080[];
extern struct HeapMgr D_01B10570;
extern EgoPartRes *D_01B1059C;

extern Chr *MsGetChrHandle(int arg);
extern float Ch_GetDataScale(Chr *);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

extern void ego_regurgitate_spit_start(void *);
extern void effect_calc_target_group_center(void *);
extern void EgoBonePos_init(void *);
extern void func_01B08DE0(void *);
extern void func_01B08ED8(void *);
extern void EgoChrAng_init(void *);
extern void func_01B0A2C8(void *);
extern void func_01B04F68(void *);
extern void func_01B05010(void *);

static __inline__ void call_8de0(void *obj, EgoNode *parent, EgoVec *vec, EgoBoneMat *mat)
{
    struct { void *obj; EgoNode *parent; EgoVec *vec; EgoBoneMat *mat; } m;
    m.obj = obj;
    m.parent = parent;
    m.vec = vec;
    m.mat = mat;
    func_01B08DE0(&m);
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

static __inline__ void call_chr_ang_init(ChrAng1130 *obj, EgoNode *parent)
{
    struct { ChrAng1130 *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoChrAng_init(&m);
}

static __inline__ void call_a2c8(Rot10A0 *obj, EgoNode *parent, ChrAng1130 *ang)
{
    struct { Rot10A0 *obj; EgoNode *parent; ChrAng1130 *ang; } m;
    m.obj = obj;
    m.parent = parent;
    m.ang = ang;
    func_01B0A2C8(&m);
}

static __inline__ void call_target_center(void *tgts, EgoFloat4 *out, void *p7e0)
{
    struct { void *tgts; EgoFloat4 *out; void *p7e0; } m;
    m.tgts = tgts;
    m.out = out;
    m.p7e0 = p7e0;
    effect_calc_target_group_center(&m);
}

static __inline__ void call_4f68(EgoChr *chr, EgoFloat4 *vec, float speed)
{
    struct { EgoChr *chr; EgoFloat4 *vec; float speed; } m;
    m.chr = chr;
    m.vec = vec;
    m.speed = speed;
    func_01B04F68(&m);
}

static __inline__ void call_8ed8(void *obj)
{
    void *m = obj;
    func_01B08ED8(&m);
}

void ego_regurgitate_scene_task(EgoTaskCall *task)
{
    RegurgitateScene *work = task->context;

    switch (work->state) {
    case 0: {
        EgoBoneMat *p1170 = &D_01B01170;
        ChrAng1130 *p1130 = &D_01B01130;
        u8 *p12d0 = D_01B012D0;
        Rot10A0 *p10a0 = &D_01B010A0;
        u8 *p1320 = D_01B01320;
        EgoVec *p1490 = &D_01B013A0[5];
        u8 *p1360 = D_01B01360;
        EgoVec *p1400;
        float scale;

        ego_chr_init(&D_01B01000, &D_01B00A78, D_01B0069C, 0);
        p1400 = &D_01B013A0[2];
        ego_bone_mat_init(p1170, &D_01B00A78, &D_01B007C0, &D_01B00820, &D_01B007F0);
        p1170->bone = 0xC;
        p1170->chr = D_01B01000.chr;
        ego_vec_init(p1490, &D_01B00A78);
        p1490->v.x = 0.0f;
        p1490->v.y = 0.0f;
        p1490->v.z = 15.0f;
        p1490->v.w = 1.0f;
        call_8de0(p1320, &D_01B00A78, p1490, p1170);
        call_bone_pos_init(p12d0, &D_01B00A78, MsGetChrHandle(D_01B0069C), 0xC);
        call_chr_ang_init(p1130, &D_01B00A78);
        p1130->b34 = (u8)D_01B0069C;
        call_a2c8(p10a0, &D_01B00A78, p1130);
        p10a0->w30 = 0x1555;
        p10a0->w34 = 0;
        p10a0->w38 = 0;
        ego_vec_init(p1400, &D_01B00A78);
        p1400->v.x = 0.0f;
        p1400->v.y = 0.0f;
        scale = Ch_GetDataScale(D_01B01000.chr);
        p1400->v.z = -15.0f / scale;
        p1400->v.w = 1.0f;
        call_8de0(p1360, &D_01B00A78, p1400, p1170);
        ego_regurgitate_spit_start(D_01B02080);
        work->state = 10;
    }
        /* fallthrough */

    case 10: {
        struct { EgoChr *chr; float out; EgoFloat4 *pos; s32 w0C; } m0;
        EgoFloat4 v;
        float z;
        MsEffectSetMotion(D_01B0069C, 0xBA);
        call_target_center(D_01B00AC0, &v, &D_01B007E0);
        m0.chr = &D_01B01000;
        m0.pos = &v;
        m0.w0C = -0x71C;
        func_01B05010(&m0);
        z = 0.0f;
        v.w = z;
        v.z = z;
        v.x = z;
        v.y = m0.out;
        call_4f68(m0.chr, &v, 0.02f);
        work->ticks = 0;
        work->state++;
    }
        /* fallthrough */

    case 11:
        if (work->ticks >= 5) {
            EgoVec *p13A0 = &D_01B013A0[0];
            EgoStdMat *p1580 = &D_01B01580;
            EgoNdPart *p1C10 = &D_01B01C10;
            u8 *p12D0 = D_01B012D0;
            Rot10A0 *p10A0 = &D_01B010A0;

            ego_vec_init(p13A0, &D_01B00A78);
            p13A0->v.x = 1.0f;
            p13A0->v.y = 1.0f;
            p13A0->v.z = 1.0f;
            p13A0->v.w = 0.05f;
            ego_std_mat_init(p1580, &D_01B00A78, &D_01B00850, (EgoVec *)p12D0, (EgoIVec *)p10A0, p13A0);
            p1580->order = 1;
            ego_part_init(p1C10, &D_01B00A98, p1580, D_01B1059C, &D_01B10570, 3);
            ego_se_init(&D_01B02010[0], &D_01B00A78, p1580, &D_01B007C0, D_01B00690, 0);
            ego_se_start(&D_01B02010[0], 0);
            ego_se_init(&D_01B02010[1], &D_01B00A78, p1580, &D_01B007C0, D_01B00690, 1);
            ego_se_start(&D_01B02010[1], 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 12:
        if (work->ticks >= 25) {
            work->state = 60;
            work->ticks = 0;
        }
        break;

    case 60:
        if (work->ticks >= 20) {
            EgoVec *p13D0 = &D_01B013A0[1];
            EgoStdMat *p1820 = &D_01B01820[0];
            EgoNdPart *p1D10 = &D_01B01D10;
            u8 *p1360 = D_01B01360;

            ego_vec_init(p13D0, &D_01B00A78);
            p13D0->v.x = 1.0f;
            p13D0->v.y = 1.0f;
            p13D0->v.z = 1.0f;
            p13D0->v.w = 1.0f;
            ego_std_mat_init(p1820, &D_01B00A78, &D_01B00850, (EgoVec *)p1360, &D_01B00820, p13D0);
            p1820->order = 1;
            ego_part_init(p1D10, &D_01B00A98, p1820, D_01B1059C, &D_01B10570, 0);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 61:
        if (work->ticks >= 45) {
            EgoVec *p1430 = &D_01B013A0[3];
            EgoStdMat *p1970 = &D_01B01820[1];
            EgoNdPart *p1E10 = &D_01B01E10;
            u8 *p12D0 = D_01B012D0;
            Rot10A0 *p10A0 = &D_01B010A0;

            ego_vec_init(p1430, &D_01B00A78);
            p1430->v.x = 1.0f;
            p1430->v.y = 1.0f;
            p1430->v.z = 1.0f;
            p1430->v.w = 0.12f;
            ego_std_mat_init(p1970, &D_01B00A78, &D_01B00850, (EgoVec *)p12D0, (EgoIVec *)p10A0, p1430);
            p1970->order = 1;
            ego_part_init(p1E10, &D_01B00A98, p1970, D_01B1059C, &D_01B10570, 1);
            D_01B01820[0].n0 = &D_01B01520;
            call_8ed8(D_01B01360);
            work->ticks = 0;
            work->state++;
        }
        break;

    case 62:
        if (work->ticks >= 12) {
            work->state = 63;
        }
        break;

    case 63:
        if (MsEffectCheckMotion(D_01B0069C)) {
            MsEffectEndMotion(D_01B0069C, 0);
            work->state = 10000;
        }
        break;

    case 10000:
        ego_task_unlink(task->task);
        break;
    }

    work->ticks++;
}
