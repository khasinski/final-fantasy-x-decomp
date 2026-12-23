struct Oef2Hdr;
#include "ego_init.h"

typedef struct HeaveChrs {
    u8 pad00[0x20];
    EgoChr entries[8];
    s32 count;
} HeaveChrs;

typedef struct HeaveScene {
    EgoTask task;
    u32 state; /* 0x18 */
    EgoChr *target; /* 0x1C */
    u8 pad20[0x10];
    s32 timer; /* 0x30 */
    u8 pad34[0x0C];
    EgoIVec rot; /* 0x40 */
    u8 sub70[0x10]; /* 0x70 */
} HeaveScene;

extern struct Oef2Hdr *D_01B00668;
extern s32 D_01B00670;
extern u8 D_01B00680;
extern EgoStdMat D_01B00820;
extern EgoNode D_01B00A48;
extern EgoNode D_01B00A68;
extern HeaveChrs D_01B00A90;
extern u8 D_01B00FC0[];
extern EgoIVec D_01B01090;
extern EgoIVec D_01B010F0;
extern EgoChr D_01B01120;
extern EgoVec D_01B01320[2];
extern EgoVec D_01B01380[2];
extern EgoVec D_01B013E0;
extern EgoVec D_01B01410[2];
extern EgoStdMat D_01B01860;
extern EgoStdMat D_01B019B0;
extern EgoStdMat D_01B01B00;
extern EgoNdPart D_01B01C50;
extern EgoNdPart D_01B01D50;
extern EgoSe D_01B02078;
extern u8 D_01B020E8[];
extern struct HeapMgr D_01B0E390;
extern EgoPartRes *D_01B0E3BC;

void MsSetChrShadow(u8, s32);
int MsCheckChrDisableJump(s32);
int MsSetDamage(int a, int v, int z);

void heave_build_ground_omd(void *, EgoVec *, EgoIVec *);
void heave_launch_start(void *, EgoChr *, HeaveChrs *, EgoChr *);
void EgoShake_start(void *);
void EgoShake_init(void *);
void effect_clear_screen_offset(void *);
void EgoNode_detach(void *);
void EgoChrs_init(void *);
void func_01B05A08(void *);
void func_01B05AE8(void *);
void func_01B05C38(void *);
void func_01B05D18(void *);
void func_01B05DC0(void *);
void func_01B05DF8(void *);
void func_01B05E30(void *);
void func_01B05E68(void *);
void func_01B05ED8(void *);
void func_01B05FE8(void *);
void func_01B060F0(void *);

static __inline__ void call_node_detach(void *p)
{
    void *m = p;
    EgoNode_detach(&m);
}

static __inline__ void call_clear_screen_offset(void *p)
{
    void *m = p;
    effect_clear_screen_offset(&m);
}

static __inline__ void call_60f0(EgoChr *p)
{
    EgoChr *m = p;
    func_01B060F0(&m);
}

static __inline__ void call_5fe8(EgoChr *p)
{
    EgoChr *m = p;
    func_01B05FE8(&m);
}

static __inline__ void call_chrs_init(HeaveChrs *chrs, EgoNode *parent, s32 id, s32 flags)
{
    struct { HeaveChrs *chrs; EgoNode *parent; s32 id; s32 flags; } m;
    m.parent = parent;
    m.id = id;
    m.flags = flags;
    m.chrs = chrs;
    EgoChrs_init(&m);
}

static __inline__ void call_shake_init(void *shake, EgoNode *parent)
{
    struct { void *shake; EgoNode *parent; } m;
    m.shake = shake;
    m.parent = parent;
    EgoShake_init(&m);
}

static __inline__ void call_shake_start(void *shake, float a, float b, float c, float d, float e, s32 f)
{
    struct { void *shake; float a; float b; float c; float d; float e; s32 f; } m;
    m.shake = shake;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    m.e = e;
    m.f = f;
    EgoShake_start(&m);
}

static __inline__ void call_5ae8(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    func_01B05AE8(&m);
}

static __inline__ void call_5c38(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05C38(&m);
}

static __inline__ void call_5d18(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05D18(&m);
}

static __inline__ void call_5dc0(EgoChr *chr, EgoFloat4 *out)
{
    struct { EgoChr *chr; EgoFloat4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05DC0(&m);
}

static __inline__ void call_5df8(EgoChr *chr, s32 motion, EgoFloat4 *pos, s32 flags)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; s32 flags; } m;
    m.chr = chr;
    m.motion = motion;
    m.pos = pos;
    m.flags = flags;
    func_01B05DF8(&m);
}

static __inline__ void call_5e30(EgoChr *chr, s32 motion, EgoFloat4 *pos, float dist, s32 frames)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; float dist; s32 frames; } m;
    m.motion = motion;
    m.chr = chr;
    m.pos = pos;
    m.dist = dist;
    m.frames = frames;
    func_01B05E30(&m);
}

static __inline__ void call_5e68(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    func_01B05E68(&m);
}

static __inline__ void call_5ed8(EgoChr *chr, EgoInt4 *out)
{
    struct { EgoChr *chr; EgoInt4 *out; } m;
    m.chr = chr;
    m.out = out;
    func_01B05ED8(&m);
}

void heave_scene_task(EgoTaskCall *arg)
{
    HeaveScene *ctx = arg->context;
    HeaveChrs *pA90 = &D_01B00A90;
    s32 i;

retry:
    switch (ctx->state) {
    case 0: {
        s32 count;

        call_chrs_init(pA90, &D_01B00A48, D_01B00670, 0x10);
        count = pA90->count;
        for (i = 0; i < count; i++) {
            if (pA90->entries[i].id == D_01B00680) {
                ctx->target = &pA90->entries[i];
                break;
            }
        }
        {
            EgoStdMat *p1B00;
            EgoVec *p1410a;
            EgoVec *p1410b;

            ego_chr_init(&D_01B01120, &D_01B00A48, D_01B00670, 0);
            p1B00 = &D_01B01B00;
            p1410a = &D_01B01410[0];
            p1410b = &D_01B01410[1];

            ego_vec_init(p1410a, &D_01B00A48);
            call_5dc0(ctx->target, &p1410a->v);
            p1410a->v.w = 1.0f;

            ego_ivec_init(&ctx->rot, &D_01B00A48);
            call_5ed8(&D_01B01120, &ctx->rot.v);

            ego_vec_init(p1410b, &D_01B00A48);
            p1410b->v.x = 1.0f;
            p1410b->v.y = 1.0f;
            p1410b->v.z = 1.0f;
            p1410b->v.w = 1.4f;

            ego_std_mat_init(p1B00, &D_01B00A48, &D_01B00820, p1410a, &ctx->rot, p1410b);
            p1B00->order = 1;
            heave_build_ground_omd(ctx->sub70, p1410a, &ctx->rot);

            call_shake_init(D_01B00FC0, &D_01B00A68);
            ctx->state = 10;
        }
        break;
    }

    case 10: {
        EgoChr *p1120 = &D_01B01120;
        EgoVec *p13E0 = &D_01B013E0;
        ego_vec_init(p13E0, &D_01B00A48);
        call_5d18(ctx->target, &p13E0->v);
        p13E0->v.y -= 0.1f;
        call_5e68(p1120, &p13E0->v);
        ctx->state++;
        break;
    }

    case 11: {
        EgoVec *p13E0 = &D_01B013E0;
        call_5e30(&D_01B01120, 186, &p13E0->v, 44.0f, 11);
        ctx->state = 50;
        break;
    }

    case 50: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &D_01B01120;
        func_01B05A08(&m);
        if (m.ret == 0) {
            break;
        }
        call_5ae8(&D_01B01120, 187);
        ctx->timer = 0;
        ctx->state++;
    }
        /* fallthrough */

    case 51:
        if (ctx->timer < 2) {
            break;
        }
        {
            EgoIVec *p10F0 = &D_01B010F0;
            EgoStdMat *p19B0 = &D_01B019B0;
            EgoVec *p13B0 = &D_01B01380[1];
            EgoNdPart *p1D50 = &D_01B01D50;
            EgoChr *p1120 = &D_01B01120;
            EgoVec *p1380;
            EgoSe *p2078;

            ego_ivec_init(p10F0, &D_01B00A48);
            call_5ed8(p1120, &p10F0->v);

            p1380 = &D_01B01380[0];
            ego_vec_init(p13B0, &D_01B00A48);
            call_5c38(ctx->target, &p13B0->v);
            p13B0->v.w = 1.0f;

            ego_vec_init(p1380, &D_01B00A48);
            p1380->v.x = 1.0f;
            p1380->v.y = 1.0f;
            p1380->v.z = 1.0f;
            p1380->v.w = 2.2f;

            ego_std_mat_init(p19B0, &D_01B00A48, &D_01B00820, p13B0, p10F0, p1380);
            p19B0->order = 1;
            ego_part_init(p1D50, &D_01B00A68, p19B0, D_01B0E3BC, &D_01B0E390, 1);

            p2078 = &D_01B02078;
            ego_se_init(p2078, &D_01B00A48, &D_01B00820, p13B0, D_01B00668, 0);
            ego_se_start(p2078, 0);

            call_5ae8(ctx->target, 56);
            ctx->state = 20;
        }
        break;

    case 20:
        ctx->state = 21;
        break;

    case 21:
        if (ctx->timer < 17) {
            break;
        }
        {
            EgoVec *p1320 = &D_01B01320[0];
            EgoVec *p1350 = &D_01B01320[1];
            EgoStdMat *p1860 = &D_01B01860;
            EgoNdPart *p1C50 = &D_01B01C50;
            EgoIVec *p1090 = &D_01B01090;
            EgoChr *p1120 = &D_01B01120;

            if (MsCheckChrDisableJump(ctx->target->id) == 0) {
                ego_vec_init(p1320, &D_01B00A48);
                call_5dc0(ctx->target, &p1320->v);
                p1320->v.w = 1.0f;
                p1320->v.y -= 0.1f;

                ego_ivec_init(p1090, &D_01B00A48);
                call_5ed8(p1120, &p1090->v);

                ego_vec_init(p1350, &D_01B00A48);
                p1350->v.x = 1.0f;
                p1350->v.y = 1.0f;
                p1350->v.z = 1.0f;
                p1350->v.w = 3.0f;

                ego_std_mat_init(p1860, &D_01B00A48, &D_01B00820, p1320, p1090, p1350);
                p1860->order = 1;
                ego_part_init(p1C50, &D_01B00A68, p1860, D_01B0E3BC, &D_01B0E390, 2);
                call_shake_start(D_01B00FC0, 0.0f, 1.0f, 0.3f, 10.0f, 10.0f, 0);
                heave_launch_start(D_01B020E8, ctx->target, pA90, p1120);
                MsSetChrShadow(D_01B00680, 0);
            } else {
                MsSetDamage(D_01B00670, -5, 0);
                call_node_detach(D_01B00FC0);
                call_clear_screen_offset(D_01B00FC0);
            }
            ctx->state++;
        }
        break;

    case 22: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &D_01B01120;
        func_01B05A08(&m);
        if (m.ret != 0) {
            ctx->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 30: {
        EgoFloat4 vec;
        call_5d18(&D_01B01120, &vec);
        call_5df8(&D_01B01120, 188, &vec, 0);
        ctx->state++;
        break;
    }

    case 31: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &D_01B01120;
        func_01B05A08(&m);
        if (m.ret != 0) {
            call_5ae8(&D_01B01120, 189);
            ctx->state++;
        }
        break;
    }

    case 32: {
        struct { EgoChr *chr; s32 ret; } m;
        m.chr = &D_01B01120;
        func_01B05A08(&m);
        if (m.ret != 0) {
            ctx->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 10000:
        call_60f0(&D_01B01120);
        call_5fe8(&D_01B01120);
        ego_task_unlink(arg->task);
        break;
    }

    ctx->timer++;
}
