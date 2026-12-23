#include "ffx/oef2.h"
#include "ego_init.h"
#include "ego_objects.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x10];
    s32 timer;
} BlastPunchScene;

typedef struct {
    EgoVec base;
    u8 pad30[0x14];
    u8 mode;
    u8 pad45[0xB];
} ChrPos1050;

typedef struct {
    EgoVec base;
    EgoFloat4 targetPos;
    u8 pad40[0x21];
    u8 arrived;
    u8 pad62[0xE];
} GoTgt11C0;

typedef struct {
    EgoIVec base;
    s32 w30;
    s32 pad34;
    s32 w38;
    s32 w3C;
    u8 pad40[0x10];
} SpinVec1290;

typedef struct {
    EgoNode node;
    u8 pad1C[0x1C];
    s32 w38;
    u8 pad3C[8];
    float f44;
    float f48;
    float f4C;
} LookAng1330;

typedef struct {
    EgoStdMat base;
    u8 pad150[0xA4];
    s32 w1F4;
    u8 pad1F8[0x18];
} OvrMat1A30;

extern struct Oef2Hdr *D_01B005F0;
extern s32 D_01B005F4;
extern s32 D_01B005F8;
extern EgoVec D_01B00720;
extern EgoVec D_01B00750;
extern EgoIVec D_01B00780;
extern EgoStdMat D_01B007B0;
extern EgoNode D_01B009D8;
extern EgoNode D_01B009F8;
extern EgoSe D_01B00A18[3];
extern EgoTgts D_01B00AC0;
extern EgoBonePos D_01B01000;
extern ChrPos1050 D_01B01050;
extern EgoVec D_01B010A0[6];
extern GoTgt11C0 D_01B011C0;
extern EgoIVec D_01B01230[2];
extern SpinVec1290 D_01B01290[2];
extern LookAng1330 D_01B01330;
extern EgoStdMat D_01B01390[3];
extern EgoBoneMat D_01B01780;
extern EgoStdMat D_01B018E0;
extern OvrMat1A30 D_01B01A30;
extern EgoNdPart D_01B01C40[2];
extern EgoNdPart D_01B01E40;
extern EgoNdPart D_01B01F40;
extern struct HeapMgr D_01B106A0;
extern EgoPartRes *D_01B106CC;

extern void Ch_CalcElement(Chr *);
extern void MsEffectEndMotion(s32, s32);
extern void EgoSpinVec_init(void *);
extern void EgoFixMat_init(void *);
extern void EgoFixMat_copy_from(void *);
extern void EgoOvrMat_init(void *);
extern void EgoOvrMat_cleanup(void *);
extern void EgoLookAng_init(void *);
extern void EgoGoTgt_init(void *);
extern void func_01B09658(void *);

static __inline__ void call_fix_mat_init(EgoStdMat *mat, EgoNode *parent, EgoStdMat *src)
{
    struct { EgoStdMat *mat; EgoNode *parent; EgoStdMat *src; } m;
    m.mat = mat;
    m.parent = parent;
    m.src = src;
    EgoFixMat_init(&m);
}

static __inline__ void call_fix_mat_copy_from(EgoStdMat *mat, EgoStdMat *src)
{
    struct { EgoStdMat *mat; EgoStdMat *src; } m;
    m.src = src;
    m.mat = mat;
    EgoFixMat_copy_from(&m);
}

static __inline__ void call_go_tgt_init(GoTgt11C0 *obj, EgoNode *parent, EgoChr *target, float speed, float accel)
{
    struct { GoTgt11C0 *obj; EgoNode *parent; EgoChr *target; float speed; float accel; } m;
    m.obj = obj;
    m.parent = parent;
    m.target = target;
    m.speed = speed;
    m.accel = accel;
    EgoGoTgt_init(&m);
}

static __inline__ void call_spin_vec_init(SpinVec1290 *obj, EgoNode *parent)
{
    struct { SpinVec1290 *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoSpinVec_init(&m);
}

static __inline__ void call_ovr_mat_init(OvrMat1A30 *mat, EgoNode *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scale,
                                         Chr *chr, int bone, int mode)
{
    struct {
        OvrMat1A30 *mat;
        EgoNode *parent;
        EgoVec *pos;
        EgoIVec *rot;
        EgoVec *scale;
        Chr *chr;
        int bone;
        int mode;
    } m;
    m.mat = mat;
    m.parent = parent;
    m.pos = pos;
    m.rot = rot;
    m.scale = scale;
    m.chr = chr;
    m.bone = bone;
    m.mode = mode;
    EgoOvrMat_init(&m);
}

static __inline__ void call_ovr_mat_cleanup(OvrMat1A30 *mat)
{
    OvrMat1A30 *m = mat;
    EgoOvrMat_cleanup(&m);
}

static __inline__ void call_bone_pos_init(EgoBonePos *pos, EgoNode *parent, Chr *chr, int bone)
{
    struct { EgoBonePos *pos; EgoNode *parent; Chr *chr; int bone; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_chr_pos_init(ChrPos1050 *pos, EgoNode *parent, EgoChr *chr)
{
    struct { ChrPos1050 *pos; EgoNode *parent; EgoChr *chr; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    func_01B09658(&m);
}

static __inline__ void call_look_ang_init(LookAng1330 *ang, EgoIVec *rot, ChrPos1050 *from, EgoBonePos *to)
{
    struct { LookAng1330 *ang; EgoIVec *rot; ChrPos1050 *from; EgoBonePos *to; } m;
    m.ang = ang;
    m.rot = rot;
    m.from = from;
    m.to = to;
    EgoLookAng_init(&m);
}

void blast_punch_scene_task(EgoTaskCall *ctx)
{
    BlastPunchScene *st = ctx->context;

again:
    switch (st->state) {
    case 0:
        ego_tgts_init(&D_01B00AC0, &D_01B009D8, D_01B005F4, 0, 1);
        st->state = 10;
        /* fallthrough */

    case 10: {
        EgoVec *scale = &D_01B010A0[0];
        EgoVec *pos = &D_01B010A0[1];
        EgoBoneMat *boneMat = &D_01B01780;
        EgoIVec *rot = &D_01B01230[0];
        EgoNdPart *part = &D_01B01C40[0];

        ego_vec_init(pos, &D_01B009D8);
        pos->v.z = 0.0f;
        pos->v.x = 1500.0f;
        pos->v.y = 0.0f;
        pos->v.w = 1.0f;
        ego_vec_init(scale, &D_01B009D8);
        scale->v.x = 1.0f;
        scale->v.y = 1.0f;
        scale->v.z = 1.0f;
        scale->v.w = 0.03f;
        ego_ivec_init(rot, &D_01B009D8);
        rot->v.x = 0;
        rot->v.y = -0x4000;
        rot->v.z = 0;
        ego_bone_mat_init(boneMat, &D_01B009D8, pos, rot, scale);
        boneMat->base.order = 1;
        boneMat->chr = MsGetChrHandle(D_01B005F8);
        boneMat->bone = 0x63;
        ego_part_init(part, &D_01B009F8, &boneMat->base, D_01B106CC, &D_01B106A0, 0);
        ego_se_init(&D_01B00A18[1], &D_01B009D8, &boneMat->base, &D_01B00720, D_01B005F0, 0);
        ego_se_start(&D_01B00A18[1], 0);
        st->timer = 0;
        st->state++;
        break;
    }

    case 11:
        if (st->timer >= 24) {
            GoTgt11C0 *goTgt = &D_01B011C0;
            EgoBoneMat *boneMat = &D_01B01780;
            EgoStdMat *fixMat = &D_01B018E0;
            EgoNdPart *part1;
            EgoNdPart *part0;

            MsEffectSetMotion(D_01B005F8, 0xBA);
            part1 = &D_01B01C40[1];
            call_fix_mat_init(fixMat, &D_01B009D8, &boneMat->base);
            part0 = &D_01B01C40[0];
            ego_part_init(part1, &D_01B009F8, fixMat, D_01B106CC, &D_01B106A0, 3);
            part0->transform = fixMat;
            {
                EgoTgts *tgts = &D_01B00AC0;
                EgoVec *scale = &D_01B010A0[2];
                SpinVec1290 *spin1 = &D_01B01290[1];
                SpinVec1290 *spin0 = &D_01B01290[0];
                EgoStdMat *mat = &D_01B01390[0];
                OvrMat1A30 *ovrMat = &D_01B01A30;
                EgoNdPart *part2 = &D_01B01E40;

                call_go_tgt_init(goTgt, &D_01B009D8, &tgts->chrs[0], 10.0f, 0.5f);
                sceVu0CopyVector(&goTgt->targetPos, &boneMat->base.mA0[3]);
                call_spin_vec_init(spin0, &D_01B009D8);
                spin0->w30 = 0x1555;
                call_ovr_mat_init(ovrMat, &D_01B009D8, &goTgt->base, &spin0->base, &D_01B00750,
                                  MsGetChrHandle(D_01B005F8), 0x63, 0);
                ovrMat->base.order = 1;
                ego_vec_init(scale, &D_01B009D8);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 0.05f;
                call_spin_vec_init(spin1, &D_01B009D8);
                spin1->base.v.y = -0x4000;
                spin1->w38 = spin0->w30;
                ego_std_mat_init(mat, &D_01B009D8, &ovrMat->base, &D_01B00720, &spin1->base, scale);
                ego_part_init(part2, &D_01B009F8, mat, D_01B106CC, &D_01B106A0, 2);
                ego_se_init(&D_01B00A18[0], &D_01B009D8, fixMat, &D_01B00720, D_01B005F0, 2);
                ego_se_start(&D_01B00A18[0], 0);
            }
            st->state = 20;
        }
        break;

    case 20:
        if (D_01B011C0.arrived) {
            EgoTgts *tgts = &D_01B00AC0;
            LookAng1330 *lookAng = &D_01B01330;
            EgoIVec *rot = &D_01B01230[1];
            EgoStdMat *mat = &D_01B01390[1];
            EgoVec *scale = &D_01B010A0[3];
            ChrPos1050 *chrPos = &D_01B01050;
            EgoBonePos *bonePos = &D_01B01000;
            EgoNdPart *part = &D_01B01F40;

            call_bone_pos_init(bonePos, &D_01B009D8, MsGetChrHandle(D_01B005F8), 0x63);
            call_chr_pos_init(chrPos, &D_01B009D8, &tgts->chrs[0]);
            chrPos->mode = 3;
            ego_ivec_init(rot, &D_01B009D8);
            call_look_ang_init(lookAng, rot, chrPos, bonePos);
            lookAng->w38 = -0x4000;
            lookAng->f48 = 1.0f;
            lookAng->f4C = 1.0f;
            lookAng->f44 = 1.0f;
            ego_vec_init(scale, &D_01B009D8);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            ego_std_mat_init(mat, &D_01B009D8, &D_01B007B0, &chrPos->base, rot, scale);
            mat->order = 1;
            ego_part_init(part, &D_01B009F8, mat, D_01B106CC, &D_01B106A0, 1);
            MsSetDamage(D_01B005F8, -5, 0);
            st->timer = 0;
            st->state++;
        }
        break;

    case 21:
        if (MsEffectCheckMotion(D_01B005F8)) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30: {
        EgoStdMat *mat = &D_01B01390[0];
        EgoNdPart *part = &D_01B01E40;
        OvrMat1A30 *ovrMat = &D_01B01A30;

        ego_std_mat_detach(mat);
        ego_std_mat_free(mat);
        if (!(part->flags & 4)) {
            ego_part_free(part);
        }
        ego_part_stop(part);
        ego_node_detach(&ovrMat->base.node);
        call_ovr_mat_cleanup(ovrMat);
        MsEffectEndMotion(D_01B005F8, 0);
        st->timer = 0;
        st->state++;
        /* fallthrough */
    }

    case 31: {
        EgoVec *pos = &D_01B010A0[4];
        SpinVec1290 *spin = &D_01B01290[0];
        OvrMat1A30 *ovrMat = &D_01B01A30;

        ego_vec_init(pos, &D_01B009D8);
        pos->v.x = 0.05f;
        pos->v.y = 0.0f;
        pos->v.z = 0.012f;
        pos->v.w = 1.0f;
        Ch_CalcElement(MsGetChrHandle(D_01B005F8));
        call_ovr_mat_init(ovrMat, &D_01B009D8, pos, &spin->base, &D_01B00750,
                          MsGetChrHandle(D_01B005F8), 0x63, 0);
        ovrMat->base.order = 1;
        ovrMat->w1F4 = 1;
        spin->base.v.x = 0xAAAB;
        spin->w30 = 0xCCC;
        spin->w3C = -0xB6;
        st->timer = 0;
        st->state++;
        break;
    }

    case 32: {
        EgoVec *pos = &D_01B010A0[4];
        if (pos->v.x <= 0.0f) {
            EgoVec *scale = &D_01B010A0[5];
            OvrMat1A30 *ovrMat = &D_01B01A30;
            EgoNdPart *part = &D_01B01C40[1];
            EgoStdMat *mat = &D_01B01390[2];
            EgoStdMat *srcMat = &D_01B01780.base;
            EgoStdMat *fixMat = &D_01B018E0;

            call_fix_mat_copy_from(fixMat, srcMat);
            ego_vec_init(scale, &D_01B009D8);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 5.0f;
            ego_std_mat_init(mat, &D_01B009D8, fixMat, &D_01B00720, &D_01B00780, scale);
            ego_part_stop(part);
            ego_part_init(part, &D_01B009F8, mat, D_01B106CC, &D_01B106A0, 4);
            ego_node_detach(&ovrMat->base.node);
            call_ovr_mat_cleanup(ovrMat);
            ego_se_init(&D_01B00A18[2], &D_01B009D8, mat, &D_01B00720, D_01B005F0, 1);
            ego_se_start(&D_01B00A18[2], 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        pos->v.x -= 0.005f;
        break;
    }

    case 10000:
        if (st->timer < 60) {
            break;
        }
        ego_task_unlink(ctx->task);
        break;
    }

    st->timer++;
}
