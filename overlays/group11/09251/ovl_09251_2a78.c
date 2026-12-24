/* PAL 0x01B02A78, matched. Recovered Antigravity effect dispatcher. */
#include "../transform_copy.h"

#include "ovl_resident.h"
typedef struct GravityEffect {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} GravityEffect;

typedef struct GravityTask {
    EgoTask *task;
    GravityEffect *effect;
} GravityTask;

typedef struct Msg3E58 {
    struct Sub0AD0 *pool;
    EgoNode *parent;
    void *source;
    s32 w0C;
    u8 b10;
    u8 pad11[3];
} Msg3E58;

typedef struct Msg5408 {
    void *node;
    EgoNode *parent;
    s32 actor;
    u8 flags;
    u8 pad0D[3];
} Msg5408;

typedef struct Sub0AD0 {
    u8 pad00[0x20];
    u8 sub20[0x54]; /* 0x20 */
    s32 w74;        /* 0x74 */
} Sub0AD0;

typedef struct Sub10E0 {
    u8 pad00[0x34];
    s32 w34; /* 0x34 */
    u8 pad38[0xC];
    u8 b44; /* 0x44 */
} Sub10E0;

typedef struct Sub09A0 {
    u8 pad00[0x30];
    float f30; /* 0x30 */
    float f34; /* 0x34 */
    float f38; /* 0x38 */
    u8 pad3C[0x24];
    float f60; /* 0x60 */
    float f64; /* 0x64 */
    float f68; /* 0x68 */
    float f6C; /* 0x6C */
} Sub09A0;

typedef struct Sub0A60 {
    u8 data[0x38];
} Sub0A60;

typedef struct Sub10A0 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub10A0;

struct Chr;

typedef struct {
    EgoStdMat transform;
    struct Chr *character;
    s32 w154;
    u8 pad158[8];
} CharacterTransform;

extern void *g_effect_oef2;
extern void *g_effect_id;
extern s32 D_01B00580;
extern s32 D_01B00580_b;
extern u8 g_root_mat[];
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern Sub09A0 g_bg_light;
extern Sub0A60 g_scene_ses[2];
extern Sub0AD0 g_target_group;
extern EgoIVec g_caster_bone_rot;
extern EgoIVec g_caster_bone_offset_rot_1;
extern Sub10A0 g_caster_ang;
extern Sub10E0 g_target_pos;
extern u8 g_caster_ego_chr[];
extern EgoVec g_hit_part_scale;
extern EgoVec g_caster_bone_vecs[3];
extern EgoStdMat g_hit_part_mat;
extern EgoStdMat D_01B015C0;
extern EgoStdMat D_01B015C0_b;
extern EgoStdMat g_caster_bone_fixed_mat_0;
extern u8 g_caster_bone_fixed_mat_1[];
extern CharacterTransform g_caster_bone_mats[2];
extern CharacterTransform D_01B01B10;
extern CharacterTransform D_01B01B10_d;
extern u8 g_hit_part[];
extern EgoNdPart g_caster_bone_parts[4];
extern u8 g_caster_bone_offset_parts[];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern struct Chr *MsGetChrHandle(int arg);
extern s32 MsEffectCheckMotion(s32 a0);
extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
                      float offset, float scale, float z, float accel);

extern void EgoTgts_init(void *msg);
extern void EgoChr_init(void *msg);
extern void EgoBgVal_init(void *msg);
extern void EgoBgVal_start_fade(void *msg);
extern void EgoBgVal_start_fade_with_threshold(void *msg);
extern void EgoVec_init(void *msg);
extern void EgoChrPos2_init(void *msg);
extern void EgoIVec_init(void *msg);
extern void EgoChrAng_init(void *msg);
extern void EgoStdMat_init(void *msg);
extern void EgoBoneMat_init(void *msg);
extern void EgoSe_start_thunk(void *msg);
extern void EgoSe_init(void *msg);
extern void EgoNdPart_init(void *msg);
extern void EgoListItm_unlink(void *msg);

static __inline__ void call_f2f0(void *p)
{
    void *m = p;
    EgoListItm_unlink(&m);
}

/* DEBT(FAKE): Some overlay addresses in cases 20-22 are split into 0x01B00000/0x01B10000
 * bases plus offsets to prevent ee-gcc CSE/GCSE from hoisting repeated addresses into
 * callee-saved registers across calls. */
void electrocute_scene_task(GravityTask *a0)
{
    register u8 *r_16_1 __asm__("$16");   /* DEBT(REG): pin $s0 for D_01B01290 base in case 22 so addiu s0 schedules after swc1 $f0,100(v0) */
    register union { void *p; s32 i; } r_2_1 __asm__("$2"); /* DEBT(TYPE): unpinned int/ptr causes GCSE hoist (-8B) on pinned $v0 */
    register u8 *hs1 __asm__("$17");      /* DEBT(REG): pin $s1 across cases 20-22 to match callee-saved register assignment and prevent spilling */
    register u8 *hv1_1 __asm__("$3");     /* DEBT(REG): pin $v1 across cases 20/22 address setups to match ee-gcc register selection */
    register union { u8 *p; s32 i; } r_5_1 __asm__("$5"); /* DEBT(TYPE): unpinned int/ptr causes GCSE hoist (-8B) on pinned $a1 */
    union {
        void *w[6];
        float f[6];
        Msg3E58 m3e58;
        Msg5408 m5408;
        TransformCopy copy;
        EgoPartArg part;
        struct {
            CharacterTransform *target;
            EgoNode *parent;
            EgoVec *position;
            EgoIVec *rotation;
            EgoVec *scale;
        } bind;
    } msg;       /* sp+0x00 */
    GravityEffect *fp = a0->effect;

retry:
    switch (fp->state) {
    case 0: {
        Sub0AD0 *s0 = &g_target_group;
        EgoNode *s3 = &g_scene_root;
        Sub10E0 *s2 = &g_target_pos;
        s32 s5 = 1;

        msg.m3e58.pool = s0;
        msg.m3e58.parent = s3;
        msg.m3e58.source = g_effect_id;
        msg.m3e58.w0C = 0;
        msg.m3e58.b10 = s5;
        EgoTgts_init(&msg);

        msg.m5408.node = g_caster_ego_chr;
        msg.m5408.parent = s3;
        msg.m5408.actor = D_01B00580;
        msg.m5408.flags = 0;
        EgoChr_init(&msg);

        msg.w[0] = s2;
        msg.w[1] = s3;
        msg.w[2] = s0->sub20;
        EgoChrPos2_init(&msg);

        msg.w[0] = &g_bg_light;
        s2->b44 = 3;
        msg.w[1] = &g_effect_root;
        s2->w34 = 0;
        EgoBgVal_init(&msg);

        {
            Sub0A60 *a = g_scene_ses;
            u8 *s1 = g_root_mat;

            msg.w[0] = &a[0];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = g_effect_oef2;
            msg.w[5] = 0;
            EgoSe_init(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = g_effect_oef2;
            ((struct { void *p[5]; s32 mode; } *)&msg)->mode = s5;
            EgoSe_init(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = 0;
            EgoSe_start_thunk(&msg);
        }

        fp->state = 10;
    } break;

    case 10: {
        Sub0AD0 *s0 = &g_target_group;
        s32 r = MsEffectSetMotion(D_01B00580, 0xB2);
        MsSetMove(D_01B00580, 2, s0->w74, 0.0f, r, 0, 0, 10.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 11:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20: {
        u8 *hs2 = (u8 *)0x01B00000;
        Sub0A60 *pv0 = &g_scene_ses[0];
        EgoVec *s0;
        EgoIVec *s3;
        CharacterTransform *s2;
        EgoVec *s4;
        EgoVec *s5;
        float f1_20;
        float fm2000;
        __asm__ volatile("" : "+r"(hs2)); /* DEBT(ORDER): keep lui s2,0x1b0 at case 20 entry ahead of s0/s3 bases */
        s0 = &g_caster_bone_vecs[0];
        s3 = &g_caster_bone_rot;
        s2 = (CharacterTransform *)(hs2 + 0x19B0);
        __asm__("" :  : "r"(s2), "r"(s0), "r"(s3)); /* DEBT(ORDER): preserve s2/s4/s5 callee-saved coloring and addiu order before D9F0 */
        s4 = &s0[1];

        msg.w[0] = pv0;
        msg.w[1] = 0;
        EgoSe_start_thunk(&msg);

        f1_20 = 1.0f;
        hs1 = (u8 *)&g_scene_root;
        msg.w[0] = s3;
        msg.w[1] = (EgoNode *)hs1;
        s5 = &s0[2];
        EgoIVec_init(&msg);

        fm2000 = -2000.0f;
        s3->v.x = 0;
        s3->v.y = -0x4000;
        s3->v.z = 0;

        msg.w[0] = s0;
        msg.w[1] = (EgoNode *)hs1;
        EgoVec_init(&msg);

        s0->v.x = f1_20;
        s0->v.y = 0.6f;
        s0->v.z = f1_20;
        s0->v.w = 0.1f;

        msg.w[0] = s4;
        msg.w[1] = (EgoNode *)hs1;
        EgoVec_init(&msg);

        {
            float f1200 = 1200.0f;
            void *a0p;
            a0p = &msg;
            msg.bind.position = s4;
            s4->v.z = f1200;
            s4->v.x = fm2000;
            s4->v.y = 0.0f;
            s4->v.w = f1_20;
            msg.bind.target = s2;
            msg.bind.parent = (EgoNode *)hs1;
            msg.bind.rotation = s3;
            msg.bind.scale = s0;
            EgoBoneMat_init(a0p);
        }

        {
            s32 arg = D_01B00580_b;
            s32 one = 1;
            s2->transform.order = one;
            s2->character = MsGetChrHandle(arg);
        }
        s2->w154 = 0x16;

        msg.w[0] = s5;
        msg.w[1] = (EgoNode *)hs1;
        EgoVec_init(&msg);

        {
            float fm1200 = -1200.0f;
            void *a0p;
            s5->v.x = fm2000;
            r_5_1.p = (u8 *)&D_01B01B10;
            s5->v.z = fm1200;
            a0p = &msg;
            s5->v.w = f1_20;
            msg.bind.parent = (EgoNode *)hs1;
            msg.bind.position = s5;
            __asm__ volatile("" : "+r"(a0p) : "r"(s4)); /* DEBT(ORDER): extend s4 live range and keep move a0,sp ahead of bind.rotation/scale stores */
            msg.bind.rotation = s3;
            msg.bind.scale = s0;
            s5->v.y = 0.0f;
            msg.bind.target = (CharacterTransform *)r_5_1.p;
            EgoBoneMat_init(a0p);
        }

        {
            s32 arg1 = D_01B00580;
            CharacterTransform *p1;
            struct Chr *h;
            hv1_1 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1_1)); /* DEBT(ORDER): keep lui v1,0x1b0 for D_01B01B10 ahead of li a1,1 */
            r_5_1.i = 1;
            p1 = (CharacterTransform *)(hv1_1 + 0x1B10);
            __asm__("" :  : "r"(p1)); /* DEBT(ORDER): prevent CSE from merging D_01B01B10 across MsGetChrHandle */
            p1->transform.order = r_5_1.i;
            h = MsGetChrHandle(arg1);
            {
                u8 *hv1 = (u8 *)0x01B00000;
                CharacterTransform *p2;
                CharacterTransform *p3;
                s32 arg2;
                s32 cb3;
                r_5_1.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep separate lui a1,0x1b0 for D_01B01B10.w154 after MsGetChrHandle */
                arg2 = *(s32 *)(hv1 + 0x0580);
                p2 = (CharacterTransform *)(r_5_1.p + 0x1B10);
                p2->w154 = 0x36;
                __asm__("" : : "m"(p2->w154)); /* DEBT(ORDER): emit D_01B01B10.w154 store before D_01B01B10_d.character store */
                p3 = &D_01B01B10_d;
                cb3 = 0xB3;
                __asm__("" :  : "r"(cb3)); /* DEBT(ORDER): keep li a1,179 ahead of addiu v1,v1,6928 and jal MsEffectSetMotion */
                p3->character = h;
                MsEffectSetMotion(arg2, cb3);
            }
        }
        fp->state++;
        fp->timer = 0;
    } break;

    case 21:
        if (fp->timer >= 3) {
            EgoNdPart *s0;
            void *v0_0;
            EgoNode *s4;
            struct HeapMgr *s5;
            EgoNdPart *s6;
            EgoStdMat *s2;
            CharacterTransform *s7;
            EgoNode *s3;

            {
                void *a0p;
                r_5_1.p = (u8 *)0x01B10000;
                __asm__(""); /* DEBT(ORDER): keep lui a1,0x1b1 ahead of lui s0,0x1b0 at case 21 entry */
                s0 = g_caster_bone_parts;
                __asm__ volatile("" : "+r"(s0)); /* DEBT(ORDER): keep g_caster_bone_parts in s0 before loading g_particle_cfg */
                v0_0 = *(void **)(r_5_1.p + 0x065C);
                __asm__(""); /* DEBT(ORDER): keep lw v0,1628(a1) ahead of s1/s4/s5 materializations */
                hs1 = (u8 *)&g_caster_bone_mats[0];
                s4 = &g_effect_root;
                s5 = &g_particle_heap_mgr;
                __asm__ volatile("" : "+r"(hs1)); /* DEBT(ORDER): preserve s1/s4/s5 addiu order ahead of s6/s2 setup */
                s6 = &s0[2];
                msg.part.obj = s0;
                s2 = &g_caster_bone_fixed_mat_0;
                s0 = &s0[3];
                __asm__("" : "+r"(s0)); /* DEBT(ORDER): keep addiu s2,s2,5904 ahead of sw v0,12(sp) */
                msg.part.res = v0_0;
                msg.part.parent = s4;
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of transform/heap/idx stores */
                msg.part.transform = &((CharacterTransform *)hs1)->transform;
                s7 = &((CharacterTransform *)hs1)[1];
                msg.part.heap = s5;
                msg.part.idx = 0;
                EgoNdPart_init(a0p);
            }

            s3 = &g_scene_root;

            msg.copy.target = s2;
            msg.copy.parent = s3;
            msg.copy.source = &((CharacterTransform *)hs1)->transform;
            EgoFixMat_init(&msg.copy);

            {
                void *res = g_particle_cfg;
                void *a0p = &msg;
                r_5_1.i = 3;
                msg.part.obj = s6;
                msg.part.transform = s2;
                msg.part.res = res;
                msg.part.parent = s4;
                msg.part.heap = s5;
                msg.part.idx = r_5_1.i;
                EgoNdPart_init(a0p);
            }

            {
                void *v0;
                EgoNdPart *a1;
                void *a0p;
                r_5_1.p = (u8 *)0x01B00000;
                v0 = g_particle_cfg;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep lui a1,0x1b0 paired with g_particle_cfg load before addiu 0x1E70 */
                a1 = (EgoNdPart *)(r_5_1.p + 0x1E70);
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and sw a1,0(sp) ahead of sw v0,12(sp) */
                msg.part.obj = a1;
                msg.part.res = v0;
                msg.part.parent = s4;
                msg.part.transform = &s7->transform;
                msg.part.heap = s5;
                msg.part.idx = 0;
                EgoNdPart_init(a0p);
            }

            {
                EgoStdMat *p1860 = (EgoStdMat *)g_caster_bone_fixed_mat_1;
                TransformCopy *a0p = &msg.copy;
                msg.copy.parent = s3;
                __asm__("" : "+r"(a0p) : "m"(msg.copy.parent)); /* DEBT(ORDER): keep sw v0,0(sp) in jal EgoFixMat_init delay slot */
                msg.copy.source = &s7->transform;
                msg.copy.target = p1860;
                EgoFixMat_init(a0p);
            }

            {
                EgoStdMat *p1860;
                void *a0p;
                r_2_1.p = g_particle_cfg;
                r_5_1.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): prevent CSE from hoisting g_caster_bone_fixed_mat_1 across EgoFixMat_init */
                p1860 = (EgoStdMat *)(r_5_1.p + 0x1860);
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of msg.part.obj store */
                msg.part.obj = s0;
                __asm__(""); /* DEBT(ORDER): keep sw s0,0(sp) ahead of sw v0,12(sp) and li v0,3 */
                msg.part.res = r_2_1.p;
                r_2_1.i = 3;
                msg.part.parent = s4;
                msg.part.transform = p1860;
                msg.part.heap = s5;
                msg.part.idx = r_2_1.i;
                EgoNdPart_init(a0p);
            }

            fp->state++;
        }
        break;

    case 22: {
        hv1_1 = (u8 *)0x01B00000;
        __asm__("" :  : "r"(hv1_1)); /* DEBT(ORDER): keep lui v1,0x1b0 for D_01B00580 before MsEffectCheckMotion */
        if (MsEffectCheckMotion(*(s32 *)(hv1_1 + 0x0580)) != 0) {
            CharacterTransform *s4;
            EgoIVec *s1;
            EgoVec *s0;
            EgoStdMat *s5;
            EgoVec *s3;
            EgoNode *s2;
            float f21;
            float f20;

            {
                Sub09A0 *p9a0 = &g_bg_light;
                float f0 = 0.5f;
                register u8 *hs4 __asm__("$20"); /* DEBT(REG): pin $s4 for g_caster_bone_mats base so lui s4 precedes s1/s0/s5 while addiu s4 follows s5 */
                register u8 *hs5 __asm__("$21"); /* DEBT(REG): pin $s5 for D_01B01470 base so lui s5 follows s0 while addiu s5 precedes s4 */
                void *a0p;
                f21 = 0.3f;
                p9a0->f30 = f0;
                hs4 = (u8 *)0x01B00000;
                msg.w[0] = p9a0;
                hs1 = (u8 *)0x01B00000;
                p9a0->f6C = f0;
                r_16_1 = (u8 *)0x01B00000;
                p9a0->f68 = f0;
                hs5 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(hs4), "+r"(hs1), "+r"(r_16_1), "+r"(hs5)); /* DEBT(ORDER): pair lui s4/s1/s0/s5 with p9a0 float stores ahead of addiu offsets */
                p9a0->f64 = f0;
                s0 = (EgoVec *)(r_16_1 + 0x1290);
                p9a0->f60 = f0;
                s1 = (EgoIVec *)(hs1 + 0x1040);
                p9a0->f38 = f0;
                s5 = (EgoStdMat *)(hs5 + 0x1470);
                __asm__ volatile("" : "+r"(s0) : "r"(s1), "r"(s5)); /* DEBT(ORDER): keep addiu s0/s1/s5 ahead of p9a0->f34 and addiu s4 */
                p9a0->f34 = f0;
                s4 = (CharacterTransform *)(hs4 + 0x19B0);

                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of msg.w[1]/msg.f[2] stores */
                msg.w[1] = 0;
                __asm__(""); /* DEBT(ORDER): keep sw zero,4(sp) ahead of swc1 $f21,8(sp) */
                msg.f[2] = f21;
                EgoBgVal_start_fade(a0p);
            }

            s3 = &s0[2];
            f20 = 1.0f;
            s2 = &g_scene_root;
            msg.w[0] = s3;
            msg.w[1] = s2;
            EgoVec_init(&msg);

            s3->v.w = f21;
            {
                void *a0p = &msg;
                s3->v.x = f20;
                s3->v.y = f20;
                s3->v.z = f20;
                msg.w[0] = s1;
                msg.w[1] = s2;
                EgoIVec_init(a0p);
            }

            s1->v.x = 0;
            s1->v.z = 0x8BB8;
            s1->v.y = 0;

            msg.w[0] = s0;
            msg.w[1] = s2;
            EgoVec_init(&msg);

            {
                float fm15 = -1.5f;
                void *a0p;
                a0p = &msg;
                msg.w[2] = s4;
                s0->v.x = fm15;
                msg.w[3] = s0;
                msg.w[4] = s1;
                s0->v.z = 0.0f;
                s0->v.w = f20;
                s0->v.y = f20;
                msg.w[0] = s5;
                msg.w[1] = s2;
                msg.w[5] = s3;
                EgoStdMat_init(a0p);
            }

            {
                EgoNode *s0b;
                struct HeapMgr *s1b;
                {
                    u8 *hs0;
                    void *v0;
                    void *a0p;
                    r_5_1.p = (u8 *)0x01B10000;
                    hs0 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(hs0)); /* DEBT(ORDER): keep s0/s1 base setup ahead of g_particle_cfg load and prevent GCSE hoisting of constant 1 */
                    v0 = *(void **)(r_5_1.p + 0x065C);
                    s0b = (EgoNode *)(hs0 + 0x0978);
                    s1b = &g_particle_heap_mgr;
                    hv1_1 = g_caster_bone_offset_parts;
                    r_5_1.i = 1;
                    __asm__(""); /* DEBT(ORDER): keep li a1,1 ahead of msg.part.obj store */
                    msg.part.obj = (EgoNdPart *)hv1_1;
                    __asm__(""); /* DEBT(ORDER): keep sw v1,0(sp) ahead of sw s5,8(sp) */
                    msg.part.transform = s5;
                    a0p = &msg;
                    msg.part.res = v0;
                    msg.part.parent = s0b;
                    msg.part.heap = s1b;
                    msg.part.idx = r_5_1.i;
                    EgoNdPart_init(a0p);
                }

                {
                    u8 *hv0 = (u8 *)0x01B00000;
                    void *a0p = &msg;
                    EgoIVec *p1070;
                    __asm__ volatile("" : "+r"(hv0), "+r"(a0p)); /* DEBT(ORDER): prevent CSE from hoisting g_caster_bone_offset_rot_1 into s0 across EgoIVec_init */
                    p1070 = (EgoIVec *)(hv0 + 0x1070);
                    msg.w[1] = s2;
                    msg.w[0] = p1070;
                    EgoIVec_init(a0p);
                }

                {
                    s32 v0_m3000;
                    void *a0p;
                    hv1_1 = (u8 *)&g_caster_bone_offset_rot_1;
                    v0_m3000 = -0xBB8;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__("" : "+r"(r_5_1.p) : "r"(hv1_1), "r"(v0_m3000)); /* DEBT(ORDER): keep lui a1,0x1b0 and li v0,-3000 ahead of g_caster_bone_offset_rot_1 stores */
                    ((EgoIVec *)hv1_1)->v.x = 0;
                    r_5_1.p += 0x12C0;
                    __asm__(""); /* DEBT(ORDER): keep addiu a1,a1,4800 between v.x and v.z stores */
                    ((EgoIVec *)hv1_1)->v.z = v0_m3000;
                    a0p = &msg;
                    ((EgoIVec *)hv1_1)->v.y = 0;
                    msg.w[0] = (EgoVec *)r_5_1.p;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep sw s2,4(sp) in jal EgoVec_init delay slot */
                    msg.w[1] = s2;
                    EgoVec_init(a0p);
                }

                {
                    float f1 = 1.5f;
                    u8 *hv0 = (u8 *)0x01B00000;
                    float f0 = -1.0f;
                    EgoVec *p12c0;
                    u8 *hv1;
                    CharacterTransform *p1b10;
                    EgoIVec *p1070;
                    void *a0p;
                    __asm__ volatile("" : "+r"(hv0) : "f"(f0)); /* DEBT(ORDER): keep 1.5f/$f1, lui v0, -1.0f/$f0 ordered ahead of D_01B012C0 addiu */
                    p12c0 = (EgoVec *)(hv0 + 0x12C0);
                    hv1 = (u8 *)0x01B00000;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(hv1), "+r"(r_5_1.p)); /* DEBT(ORDER): prevent CSE from merging D_01B01B10/D_01B01070 bases with earlier uses */
                    p12c0->v.x = f1;
                    p1b10 = (CharacterTransform *)(hv1 + 0x1B10);
                    p12c0->v.y = f0;
                    p1070 = (EgoIVec *)(r_5_1.p + 0x1070);
                    p12c0->v.w = f20;
                    a0p = &msg;
                    msg.w[3] = p12c0;
                    msg.w[1] = s2;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and msg.w[3]/[1] ahead of msg.w[2]/[4]/[5] stores */
                    msg.w[2] = p1b10;
                    msg.w[4] = p1070;
                    msg.w[5] = s3;
                    p12c0->v.z = 0.0f;
                    __asm__(""); /* DEBT(ORDER): keep sw zero,40(v0) ahead of D_01B015C0 materialization in v0 */
                    r_2_1.p = &D_01B015C0;
                    msg.w[0] = r_2_1.p;
                    EgoStdMat_init(a0p);
                }

                {
                    u8 *hv1 = (u8 *)0x01B10000;
                    EgoNdPart *a1;
                    EgoStdMat *p15c0;
                    s32 one;
                    void *a0p;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep lui a1,0x1b0 for D_01B02270 paired with g_particle_cfg load */
                    r_2_1.p = *(void **)(hv1 + 0x065C);
                    a1 = (EgoNdPart *)(r_5_1.p + 0x2270);
                    msg.part.obj = a1;
                    p15c0 = &D_01B015C0_b;
                    one = 1;
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and li a1,1 ahead of msg.part.parent/transform/res stores */
                    msg.part.parent = s0b;
                    msg.part.transform = p15c0;
                    msg.part.res = r_2_1.p;
                    msg.part.heap = s1b;
                    msg.part.idx = one;
                    EgoNdPart_init(a0p);
                }
            }

            MsEffectSetMotion(D_01B00580_b, 0xB4);
            fp->state++;
            fp->timer = 0;
        }
        break;
    }

    case 23:
        if (fp->timer >= 4) {
            Sub10A0 *s2 = &g_caster_ang;
            EgoNode *s1 = &g_scene_root;
            EgoStdMat *s4 = &g_hit_part_mat;
            Sub10E0 *s3 = &g_target_pos;
            EgoVec *s0 = &g_hit_part_scale;
            EgoNdPart *s5 = (EgoNdPart *)g_hit_part;

            msg.w[0] = s2;
            msg.w[1] = s1;
            EgoChrAng_init(&msg);

            {
                u8 b = *(u8 *)&D_01B00580;
                msg.w[0] = s0;
                s2->b34 = b;
                msg.w[1] = s1;
                EgoVec_init(&msg);
            }

            {
                float f0 = 1.0f;
                float f1 = 0.6f;
                u8 *p730 = g_root_mat;
                s0->v.x = f0;
                s0->v.y = f0;
                s0->v.z = f0;
                s0->v.w = f1;
                msg.w[1] = s1;
                msg.w[2] = p730;
                msg.w[3] = s3;
                msg.w[4] = s2;
                msg.w[5] = s0;
                msg.w[0] = s4;
                EgoStdMat_init(&msg);
            }

            {
                void *a3 = g_particle_cfg;
                EgoNode *p978 = &g_effect_root;
                struct HeapMgr *p630 = &g_particle_heap_mgr;
                s4->order = 1;
                msg.part.obj = s5;
                msg.part.parent = p978;
                msg.part.transform = s4;
                msg.part.res = a3;
                msg.part.heap = p630;
                msg.part.idx = 2;
                EgoNdPart_init(&msg);
            }

            MsSetDamage(D_01B00580, -5, 0);
            {
                u32 st = fp->state;
                fp->timer = 0;
                fp->state = st + 1;
            }
        }
        break;

    case 24:
        if (fp->timer >= 16) {
            g_bg_light.f6C = 1.0f;
            g_bg_light.f68 = 1.0f;
            g_bg_light.f64 = 1.0f;
            g_bg_light.f60 = 1.0f;
            g_bg_light.f38 = 1.0f;
            g_bg_light.f34 = 1.0f;
            g_bg_light.f30 = 1.0f;

            msg.w[0] = &g_bg_light;
            msg.w[1] = 0;
            msg.f[2] = 0.05f;
            msg.f[3] = 1.0f;
            EgoBgVal_start_fade_with_threshold(&msg);

            MsEffectSetMotion(D_01B00580, 0xB5);
            fp->state++;
        }
        break;

    case 25:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30: {
        Sub0AD0 *s0 = &g_target_group;
        s32 r = MsEffectSetMotion(D_01B00580, 0xB6);
        MsSetMove(D_01B00580, 1, s0->w74, 0.0f, r, 0, 0, 0.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 31:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            MsEffectSetMotion(D_01B00580, 0xB7);
            fp->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        MsEffectEndMotion(D_01B00580, 0);
        call_f2f0(a0->task);
        break;
    }

    fp->timer++;
}
