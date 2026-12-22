/*
 * DEBT(REG): Uses register-pinned locals, empty __asm__ barriers,
 * stores, strict-aliasing casts, and symbol aliases to match ee-gcc
 * 2.9 register allocation and scheduling for func_01B089B8 (4264 B).
 */
#include "common.h"
#include "effect_resource_nodes.h"
#include "transform_node_init.h"
#include "vector_ops.h"
#include "ovl_resident.h"

typedef float Vec[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode_09621_89b8;

typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2C[4];
} RotationNode_09621_89b8;

typedef struct {
    u8 pad00[0x20];
    Vec position;
    Vec offset;
    u8 pad40[0x10];
} PositionNode_09621_89b8;

typedef struct {
    u8 pad00[0x150];
    s32 source;
    s32 mode;
    u8 pad158[8];
} LinkNode;

typedef struct {
    u8 pad00[0xE8];
    u32 flags;
    u8 padEC[0x14];
} EffectNode_09621_89b8;

typedef struct {
    u8 pad00[0x30];
    float color[4];
    u8 pad40[0x20];
    float scale[4];
    u8 pad70[0x80];
} Blur_09621_89b8;

typedef struct {
    u8 pad00[0x20];
    float color[4];
    float target[4];
    u8 pad40[0x20];
} Fade;

typedef struct {
    u8 pad00[0x28];
    s32 state;
    u8 pad2C[0x24];
} Follower;

typedef struct {
    u8 pad00[0x60];
    s32 state;
    u8 pad64[0x1FEC];
} Spawner;

typedef struct {
    u8 pad00[0x1C];
    s32 delay;
    u8 pad20[4];
} Spark;

typedef struct {
    u8 pad00[0x58];
    s32 source;
} Actor;

typedef struct {
    u8 pad00[0x18];
    u32 stage;
    s32 tick;
    s32 delay;
    u8 pad24[0xC];
    u8 camera[0x20];
    u8 beams[8][0xA0];
    s32 beamCount;
    u8 pad554[0x1C];
    Actor *actor;
    u8 pad574[0xC];
    VectorNode_09621_89b8 position;
    VectorNode_09621_89b8 scale;
    VectorNode_09621_89b8 glowScale;
    VectorNode_09621_89b8 bodyPosition;
    VectorNode_09621_89b8 bodyScale;
    RotationNode_09621_89b8 bodyRotation;
    LinkNode leftLink;
    LinkNode rightLink;
    PositionNode_09621_89b8 left;
    PositionNode_09621_89b8 right;
    EffectNode_09621_89b8 leftEffect;
    EffectNode_09621_89b8 rightEffect;
    EffectNode_09621_89b8 bodyEffect;
    ComponentTransformNode leftTransform;
    ComponentTransformNode rightTransform;
    ComponentTransformNode effectTransform;
    ComponentTransformNode bodyTransform;
    Blur_09621_89b8 blur;
    Fade fade;
    ResourceNode sound;
    ResourceNode chime;
    void *pulseTarget;
    u8 pad1404[0xC];
    Follower follower;
    Spawner spawner;
    u8 burst[0x520];
    Spark sparks[1];
} Work_09621_89b8;

typedef struct {
    void *task;
    Work_09621_89b8 *work;
} Task_09621_89b8;

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs_09621_89b8;

typedef union {
    struct { void *object; void *parent; void *source; void *link; u8 active; } camera;
    struct { void *object; void *parent; } init;
    struct { void *object; void *value; } pair;
    struct { void *object; int value; } word;
    struct { void *object; float rate; int mode; } fade;
    struct { void *object; int mode; float rate; float scale; } blur;
    struct { void *object; void *color; float rate; int mode; } tint;
    struct { void *object; void *parent; void *a; void *b; void *c; } link;
    ComponentTransformInit transform;
    AnimationNodeInit effect;
    ResourceNodeInit resource;
    struct { Vec position; Vec sum; Vec origin; } center;
    struct { Vec pad[2]; PulseArgs_09621_89b8 args; } pulse;
} Args;

extern u8 D_01B00BB0[], D_01B00BF0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B008E0[],
    D_01B007C8[];
extern u8 D_01B00C60[];
extern void *D_01B007BC;
extern void *D_01B17EB4;
extern u8 D_01B17E88[];
extern u8 D_01B00BF0_g1[] __asm__("D_01B00BF0");
extern u8 D_01B17E88_g1[] __asm__("D_01B17E88");
extern u8 D_01B00BF0_g2[] __asm__("D_01B00BF0");
extern u8 D_01B17E88_g2[] __asm__("D_01B17E88");
extern void *D_01B17EB4_g2 __asm__("D_01B17EB4");
extern struct Oef2Hdr *D_01B0070C, *D_01B00708;
extern int D_01B007C0;
extern u32 D_01B00D38;
extern Vec D_01B00900, D_01B00D10;

extern void op_et_tex_load_triger(int);
extern int op_oef2_tex_clut_cue_check(int);
extern void func_01B06C08(void *, void *, void *);
extern void func_01B06F40(void *, void *);
extern void func_01B07438(void *, void *, void *);
extern void func_01B08700(void *, void *, void *, void *);
extern void func_01B0A090(void *);
extern void func_01B0A660(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B0AA80(void *);
extern void func_01B0ABA0(void *);
extern void func_01B0B1A0(void *);
extern void func_01B0B220(void *);
extern void func_01B0B758(void *);
extern void EgoTgts_init(void *);
extern void func_01B0BBD8(void *);
extern void func_01B0BD18(void *);
extern void func_01B0D4C0(void *);
extern void func_01B0D6B8(void *);
extern void func_01B0DA00(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B143C8(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15A40(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void EgoNdPart_free(void *);
extern void EgoListItm_unlink(void *);

enum { SLOT_TASK = 13, SLOT_SOUND, SLOT_RIGHT, SLOT_LEFT_TRANSFORM, SLOT_RESULT, SLOT_RELEASE, SLOT_BLUR, SLOT_POSITION, SLOT_COUNT };
/* DEBT(FAKE): read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define SEQ() __asm__("")
/* DEBT(ORDER): makes x opaque so the compiler keeps it in its own register */
#define HIDE(x) __asm__("" : "+r"(x))

typedef union {
    void *p;
    u8 *b;
    s32 i;
    u32 u;
} Reg89B8; /* DEBT(TYPE): splitting pinned $2/$4/$5/$6/$19 into separate locals causes GCSE hoisting and $20-$23 swaps */

void func_01B089B8(Task_09621_89b8 *task)
{
    register void *r2_7_1 __asm__("$7");
    register Reg89B8 a2_reg __asm__("$6");
    register Reg89B8 r2_4_1 __asm__("$4");
    register Reg89B8 r2_2_1 __asm__("$2");
    register void *r2_3_1 __asm__("$3"); /* DEBT(TYPE): union on $3 moves s.s $f0,2456($fp) before s.s $f20,2452($fp) via alias-set-0 edge on SLOT_RIGHT */
    register Reg89B8 r_5_1 __asm__("$5");
    ComponentTransformNode *exf;
    register EffectNode_09621_89b8 *s7_effect __asm__("$23");
    register void *s4_reg __asm__("$20");
    register void *s2_reg __asm__("$18");
    register Reg89B8 s3_reg __asm__("$19");
    Vec v;
    Args a;
    void *r[SLOT_COUNT];
    Work_09621_89b8 *w;
    int i;

    *(Task_09621_89b8 *volatile *)&r[SLOT_TASK] = task;
    w = *(Work_09621_89b8 *volatile *)&task->work; /* DEBT(FAKE): volatile read steers load order */

again:
    switch (w->stage) {
    case 0: {
        Args *p;
        u8 *parent;
        VectorNode_09621_89b8 *bodyPosition;
        VectorNode_09621_89b8 *bodyScale;
        u8 *componentData;
        void *source;
        u32 stage;

        parent = D_01B00BB0;
        p = &a;
        p->camera.parent = parent;
        a.camera.object = w->camera;
        a.camera.source = D_01B007BC;
        a.camera.link = 0;
        a.camera.active = 0;
        bodyPosition = &w->bodyPosition;
        s2_reg = &w->bodyRotation;
        bodyScale = &w->bodyScale;
        s4_reg = &w->bodyTransform;
        EgoTgts_init(p);
        {
            r2_3_1 = &w->sound;
            a.init.object = bodyPosition;
            r[SLOT_SOUND] = r2_3_1;
            p->init.parent = parent;
            func_01B10B58(p);
        }
        a.pair.object = w->actor;
        a.pair.value = w->bodyPosition.value;
        func_01B0DA00(p);
        a.init.object = s2_reg;
        w->bodyPosition.value[3] = 1.0f;
        p->init.parent = parent;
        func_01B116C0(p);
        {
            s32 v = 0x10000;
            Args *a0p;
            w->bodyRotation.angles[0] = 0;
            w->bodyRotation.angles[2] = 0;
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__ volatile("" : "+r"(a0p));
            w->bodyRotation.angles[1] = v;
            a.init.object = bodyScale;
            p->init.parent = parent;
            func_01B10B58(a0p);
        }
        a.pair.object = w->actor;
        a.pair.value = w->bodyScale.value;
        func_01B0D4C0(p);
        componentData = D_01B00970;
        a.transform.rotation = s2_reg;
        a.transform.object = s4_reg;
        a.transform.position = bodyPosition;
        a.transform.scale = bodyScale;
        p->transform.parent = parent;
        p->transform.componentData = componentData;
        func_01B12B10(p);
        a.pair.object = w->actor;
        a.pair.value = s4_reg;
        func_01B0D6B8(p);
        {
            u8 *lb = D_01B00940;
            LinkNode *rl = &w->rightLink;
            u8 *lc;
            SEQ();
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(lb), "+r"(rl) : "r"(bodyPosition), "r"(bodyScale));
            s2_reg = D_01B008E0;
            *(u8 *volatile *)&p->link.b = lb;
            lc = D_01B00910;
            *(LinkNode**)&a.link.object = rl;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(lc) : "r"(s2_reg) : "memory");
            *(u8 *volatile *)&p->link.c = lc;
            *(u8 *volatile *)&p->link.parent = parent;
            p->link.a = s2_reg;
            func_01B143C8(p);
        }
        {
            Actor *actor = w->actor;
            Fade *fp = &w->fade;
            u8 *pBF0;
            s32 asrc;
            r2_3_1 = (void *)70;
            pBF0 = D_01B00BF0;
            asrc = actor->source;

            w->rightLink.mode = (sptr)r2_3_1;
            w->rightLink.source = asrc;
            a.init.object = fp;
            p->init.parent = pBF0;
            EgoFlash_init(p);
        }
        func_01B07438(&w->follower, w->actor, s4_reg);
        {
            struct Oef2Hdr *res = D_01B0070C;
            r2_4_1.u = 10;
            w->stage = r2_4_1.u;
            p->resource.parent = parent;
            p->resource.source = componentData;
            p->resource.target = s2_reg;
            a.resource.resource = res;
            r_5_1.p = r[SLOT_SOUND];
            a.resource.object = r_5_1.p;
            a.resource.index = 0;
            func_01B15278(p);
        }
        {
            u32 f = w->sound.flags;
            ResourceNode *so = r[SLOT_SOUND];
            *(ResourceNode *volatile *)&a.word.object = so;
            *(volatile u32 *)&w->sound.flags = f | 6;
            a.word.value = 0;
            func_01B15240(p);
        }
        break;
    }
    case 10: {
        Args *p = &a;
        LinkNode *link;
        PositionNode_09621_89b8 *left;
        ComponentTransformNode *rightTransform;
        VectorNode_09621_89b8 *glowScale;
        EffectNode_09621_89b8 *leftEffect;

        {
            u8 *la = D_01B008E0;
            u8 *lc = D_01B00910;
            Args *a0p;
            /* DEBT(ORDER): Keep la, lc, p live at this point. */
            __asm__("" : "+r"(la), "+r"(lc), "=r"(link) : "m"(p->link.a));
            *(u8**)&p->link.a = la;
            link = &w->leftLink;
            *(u8**)&p->link.c = lc;
            /* DEBT(ORDER): Keep the field access before the next operation. */
            __asm__("");
            r_5_1.p = &w->right;
            s2_reg = D_01B00BB0;
            s3_reg.b = D_01B00940;
            *(LinkNode**)&a.link.object = link;
            r[SLOT_RIGHT] = r_5_1.p;
            {
                ComponentTransformNode *lt;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" :  : "r"(r_5_1));
                lt = &w->leftTransform;
                *(u8**)&p->link.parent = s2_reg;
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__ volatile("" : "+r"(a0p), "=r"(left));
                *(u8**)&p->link.b = s3_reg.b;
                left = &w->left;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" :  : "r"(left));
                r[SLOT_LEFT_TRANSFORM] = lt;
                glowScale = &w->glowScale;
                func_01B143C8(a0p);
            }
        }
        {
            float f165;
            float fm14;
            f165 = 1.65f;
            __asm__ volatile("" : "=r"(leftEffect), "=r"(rightTransform));
            {
                Actor *act = *(Actor**)&w->actor;
                r_5_1.i = 12;
                a.init.object = left;
                p->init.parent = s2_reg;
                leftEffect = &w->leftEffect;
                {
                    r2_3_1 = (void *)(sptr)act->source;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(r2_3_1), "=r"(rightTransform));
                    rightTransform = &w->rightTransform;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(rightTransform), "+r"(r_5_1) : : "memory");
                    w->leftLink.mode = r_5_1.i;
                    w->leftLink.source = (sptr)r2_3_1;
                }
                a.link.a = link;
                func_01B11028(p);
            }
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__("");
            fm14 = -0.14f;
            {
                float fm04 = -0.4f;
                Args *a0p;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(fm14), "=r"(a0p));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(volatile float *)&w->left.offset[0] = f165;
                *(volatile float *)&w->left.offset[1] = fm14;
                *(float *)&w->left.offset[2] = fm04;
                *(LinkNode**)&a.link.a = link;
                {
                    /* DEBT(REG): Keep rp available for the object store. */
                    r2_3_1 = ACD_V(PositionNode_09621_89b8 *, r[SLOT_RIGHT]);
                    p->init.object = r2_3_1;
                }
                p->init.parent = s2_reg;
                func_01B11028(a0p);
            }
            w->right.offset[0] = f165;
            w->right.offset[1] = fm14;
            w->right.offset[2] = 0.4f;
        }
        a.init.object = glowScale;
        p->init.parent = s2_reg;
        func_01B10B58(p);
        {
            float f1 = 1.0f;
            float f05 = 0.05f;
            Args *a0p;
            r2_4_1.p = r[SLOT_LEFT_TRANSFORM];
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(r2_4_1) : "f"(f1));
            p->transform.object = r2_4_1.p;
            w->glowScale.value[2] = f1;
            /* DEBT(FAKE): Model a partial store to preserve field ordering. */
            __asm__("" : "=m"(((u8 *)&w->glowScale.value[3])[0]) : "m"(w->glowScale.value[2]));
            a0p = p;
            w->glowScale.value[3] = f05;
            a.transform.position = left;
            w->glowScale.value[1] = f1;
            w->glowScale.value[0] = f1;
            p->transform.parent = s2_reg;
            p->transform.componentData = D_01B00970;
            p->transform.rotation = s3_reg.p;
            a.transform.scale = glowScale;
            func_01B12B10(a0p);
        }
        {
            u8 *par;
            u8 *dat;
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__ volatile("" : "=r"(r2_4_1));
            r2_3_1 = r[SLOT_LEFT_TRANSFORM];
            r2_2_1.p = D_01B17EB4;
            r2_4_1.p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" :  : "r"(r2_4_1));
            *(ComponentTransformNode *volatile *)&a.effect.transform = (ComponentTransformNode *)r2_3_1;
            *(AnimationPrograms *volatile *)&a.effect.resource = (AnimationPrograms *)r2_2_1.p;
            par = D_01B00BF0_g1;
            dat = D_01B17E88_g1;
            *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)leftEffect;
            r2_3_1 = (void *)6;
            *(u8**)&p->effect.parent = par;
            *(u8**)&p->effect.data = dat;
            p->effect.index = (sptr)r2_3_1;
            func_01B15AE8(r2_4_1.p);
        }
        a.transform.object = rightTransform;
        p->transform.parent = s2_reg;
        p->transform.componentData = D_01B00970;
        {
            r_5_1.p = r[SLOT_RIGHT];
            a.transform.position = r_5_1.p;
        }
        p->transform.rotation = s3_reg.p;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        {
            Args *a0p;
            u8 *par;
            u8 *dat;
            r2_3_1 = D_01B17EB4_g2;
            par = D_01B00BF0_g2;
            r2_2_1.p = &w->rightEffect;
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__ volatile("" : "+r"(r2_2_1), "+r"(a0p));
            a.effect.object = (AnimationNode *)r2_2_1.p;
            *(u8 *volatile *)&p->effect.parent = par;
            *(AnimationPrograms *volatile *)&a.effect.resource = r2_3_1;
            dat = D_01B17E88_g2;
            *(ComponentTransformNode *volatile *)&a.effect.transform = rightTransform;
            r2_3_1 = (AnimationPrograms *)6;
            p->effect.index = (sptr)r2_3_1;
            p->effect.data = dat;
            func_01B15AE8(a0p);
        }
        w->stage = 20;
        goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    }
    case 20:
        w->delay = 110;
        w->stage = 21;
    case 21:
        if (w->delay <= 0) {
            Args *p = &a;
            VectorNode_09621_89b8 *sc;
            u8 *pBF0;
            EffectNode_09621_89b8 *be;
            float f1_0;
            u8 *pBB0;

            {
                Args *a0p;
                r2_4_1.p = &w->position;
                /* DEBT(ORDER): Keep r2_4_1 live at this point. */
                __asm__("" : "+r"(r2_4_1));
                pBB0 = D_01B00BB0;
                /* DEBT(ORDER): Keep r2_4_1, pBB0, p live at this point. */
                __asm__("" : "+r"(pBB0), "=r"(sc) : "r"(p), "r"(r2_4_1));
                r[SLOT_POSITION] = r2_4_1.p;
                sc = &w->scale;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(r2_4_1), "=r"(exf));
                *(VectorNode_09621_89b8**)&a.init.object = r2_4_1.p;
                exf = &w->effectTransform;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(exf) :  : "memory");
                a0p = p;
                p->init.parent = pBB0;
                func_01B10B58(a0p);
            }
            {
                float f0;
                Blur_09621_89b8 *bl;
                float f1;
                float f2;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("");
                f1_0 = 1.0f;
                f0 = -15.0f;
                /* DEBT(ORDER): Keep f0 live at this point. */
                __asm__("");
                bl = &w->blur;
                f1 = 19.7f;
                {
                    /* DEBT(REG): Reserve scratch space during address setup. */
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__ volatile("" : "+f"(f0), "+r"(bl), "=r"(pBF0), "=r"(r2_4_1), "=r"(r2_3_1) : "f"(f1));
                    f2 = -57.0f;
                    pBF0 = D_01B00BF0;
                }
                {
                    Args *a0p;
                    w->position.value[3] = f1_0;
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__ volatile("" : "+r"(a0p));
                    w->position.value[0] = f0;
                    be = &w->bodyEffect;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("");
                    *(volatile float *)&w->position.value[1] = f1;
                    *(volatile float *)&w->position.value[2] = f2;
                    *(VectorNode_09621_89b8 *volatile *)&a.init.object = sc;
                    *(void *volatile *)&r[SLOT_BLUR] = bl;
                    p->init.parent = pBB0;
                    func_01B10B58(a0p);
                }
            }
            {
                float f6 = 6.0f;
                void *rot;
                r2_3_1 = &w->bodyTransform;
                /* DEBT(ORDER): Keep f6 live at this point. */
                __asm__("");
                *(volatile float *)&w->scale.value[0] = f1_0;
                rot = D_01B00940;
                *(volatile float *)&w->scale.value[1] = f1_0;
                *(volatile float *)&w->scale.value[2] = f1_0;
                {
                    Args *a0p;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&w->scale.value[3])[0]) : "m"(w->scale.value[2]));
                    a0p = p;
                    w->scale.value[3] = f6;
                    p->transform.parent = pBB0;
                    a.transform.componentData = r2_3_1;
                    {
                        r2_3_1 = r[SLOT_POSITION];
                        a.transform.position = r2_3_1;
                    }
                    p->transform.rotation = rot;
                    a.transform.scale = sc;
                    a.transform.object = exf;
                    func_01B12B10(a0p);
                }
            }
            {
                AnimationPrograms *res;
                u8 *dat;
                {
                    r2_4_1.b = (u8 *)0x01B10000;
                    r_5_1.b = (u8 *)0x01B10000;
                    /* DEBT(ORDER): Keep r2_4_1, r_5_1 live at this point. */
                    __asm__("" : "+r"(r2_4_1), "+r"(r_5_1));
                    res = *(AnimationPrograms **)(r2_4_1.b + 32436);
                    dat = r_5_1.b + 32392;
                }
                a.effect.object = (AnimationNode *)be;
                r_5_1.i = 7;
                a.effect.transform = exf;
                a.effect.resource = res;
                *(u8**)&p->effect.data = dat;
                p->effect.index = r_5_1.i;
                p->effect.parent = pBF0;
                func_01B15AE8(p);
            }
            a.init.object = r[SLOT_BLUR];
            p->init.parent = pBF0;
            func_01B0ABA0(p);
            {
                float f8 = 8.0f;
                float f2;
                PulseArgs_09621_89b8 *a0q;
                float f4;
                void *tgt;
                float f15;
                s2_reg = &a.pulse.args;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=f"(f2) : "r"(s2_reg));
                f2 = 2.0f;
                a0q = s2_reg;
                f4 = 4.0f;
                __asm__ volatile("" : "+r"(a0q));
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->finalY = f8;
                tgt = *(void *volatile *)&w->pulseTarget; /* DEBT(FAKE): volatile read steers load order */
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->finalX = f2;
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->initialY = f4;
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->initialGain = f1_0;
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->initialX = f1_0;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.pulse.args.finalGain)[0]), "=f"(f15));
                f15 = 15.0f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f15) : : "memory");
                *(volatile s32 *)&a.pulse.args.finalGain = 0;
                *(void *volatile *)&a.pulse.args.target = tgt;
                *(volatile float *)&((PulseArgs_09621_89b8 *)s2_reg)->duration = f15;
                a.pulse.args.flags = 0;
                func_01B0B758(a0q);
            }
            w->stage = 40;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 40:
        w->delay = 60;
        w->stage = 41;
    case 41:
        w->stage++;
        break;
    case 42:
        if (w->delay <= 0) {
            w->position.value[0] = 5.0f;
            w->position.value[1] = -30.0f;
            w->position.value[2] = -3.0f;
            w->position.value[3] = 1.0f;
            func_01B06C08(w->burst, &w->bodyTransform, &w->position);
            w->stage = 30;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 30:
        w->delay = 177;
        w->stage = 31;
    case 31:
        if (w->delay <= 0) {
            Args *p = &a;

            {
                float f0 = 0.0f;
                float f255 = 255.0f;
                int m1;
                float rate;
                Args *a0p;
                r2_3_1 = &w->fade;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f0), "+r"(r2_3_1), "+f"(f255), "=r"(m1));
                w->fade.color[0] = f0;
                m1 = 1;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "=m"(((u8 *)&w->fade.color[3])[0]), "=r"(a0p) :  : "memory");
                w->fade.target[0] = f255;
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p), "=f"(rate), "=m"(((u8 *)&a.fade.object)[0]));
                *(volatile float *)&w->fade.color[3] = f0;
                *(volatile float *)&w->fade.color[2] = f0;
                *(volatile float *)&w->fade.color[1] = f0;
                *(volatile float *)&w->fade.target[3] = f255;
                *(volatile float *)&w->fade.target[2] = f255;
                *(volatile float *)&w->fade.target[1] = f255;
                rate = 0.2f;
                a.fade.object = r2_3_1;
                p->fade.mode = m1;
                p->fade.rate = rate;
                EgoFlash_start_fade(a0p);
            }
            w->delay = 4;
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            Args *p;

            MsSetChrVisible(21, 0);
            MsSetChrVisible(22, 0);
            w->fade.target[0] = w->fade.target[1] = w->fade.target[2] = w->fade.target[3] = 0.0f;
            r[SLOT_BLUR] = &w->blur;
            p = &a;
            a.fade.object = &w->fade;
            p->fade.rate = 1.0f / 15.0f;
            p->fade.mode = 1;
            EgoFlash_start_fade_and_detach(p);
            *(volatile float *)&w->blur.color[0] = 0.0f;
            *(volatile float *)&w->blur.scale[3] = 0.0f;
            *(volatile float *)&w->blur.scale[2] = 0.0f;
            *(volatile float *)&w->blur.scale[1] = 0.0f;
            *(volatile float *)&w->blur.scale[0] = 0.0f;
            *(volatile float *)&w->blur.color[2] = 0.0f;
            w->blur.color[1] = 0.0f;
            a.blur.mode = 0;
            p->blur.object = ACD_V(Blur_09621_89b8 *, r[SLOT_BLUR]);
            p->blur.rate = 1.0f;
            func_01B0B1A0(p);
            *(volatile float *)&w->scale.value[2] = 1.0f;
            *(volatile float *)&w->scale.value[3] = 0.36f;
            w->effectTransform.componentData = D_01B00970;
            w->effectTransform.position = D_01B008E0;
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            if (!(w->bodyEffect.flags & 4)) {
                r[0] = &w->bodyEffect;
                EgoNdPart_free(&r[0]);
            }
            r[1] = &w->bodyEffect;
            func_01B15B38(&r[1]);
            {
                AnimationPrograms *res;
                exf = &w->effectTransform;
                /* DEBT(REG): Pass the message without a late move into a0. */
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=r"(r2_2_1) : "r"(exf));
                res = D_01B17EB4;
                /* DEBT(ORDER): Keep res, r2_2_1 live at this point. */
                __asm__("" : "+r"(res) : "r"(r2_2_1) : "memory");
                r2_2_1.p = D_01B00BF0;
                {
                    s4_reg = &w->bodyEffect;
                    *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)s4_reg;
                }
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("");
                r_5_1.p = D_01B17E88;
                /* DEBT(ORDER): Keep r_5_1, r2_4_1 live at this point. */
                __asm__("");
                *(u8**)&p->effect.parent = r2_2_1.p;
                a.effect.transform = exf;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.resource)[0]), "=r"(r2_3_1));
                r2_3_1 = (void *)3;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(r2_4_1));
                a.effect.resource = res;
                r2_4_1.p = p;
                p->effect.data = r_5_1.p;
                p->effect.index = (sptr)r2_3_1;
                func_01B15AE8(r2_4_1.p);
            }
            func_01B08700(&w->spawner, &w->rightLink, &w->bodyTransform, w->pulseTarget);
            w->stage = 50;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 50:
        if (D_01B00D38 >= 170) {
            a.word.value = 0;
            a.word.object = &w->bodyEffect;
            func_01B15A40(&a);
            w->stage++;
        }
        break;
    case 51:
        if (D_01B00D38 >= 410) {
            {
                int one;
                s4_reg = &w->bodyEffect;
                r2_4_1.p = &a;
                one = 1;
                /* DEBT(ORDER): Keep one, s4_reg live at this point. */
                __asm__("" :  : "r"(r2_4_1), "r"(one));
                a.word.object = s4_reg;
                ((Args *)r2_4_1.p)->word.value = one;
                func_01B15A40(r2_4_1.p);
            }
            w->stage = 60;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 60:
        w->delay = 125;
        w->stage = 61;
    case 61:
        if (w->delay < 11)
            w->stage++;
        break;
    case 62:
        if (w->delay <= 0) {
            Args *p;
            float *origin;
            float *sum;
            /* DEBT(REG): Keep s3_reg in a saved register across the call sequence. */
            /* DEBT(REG): Keep n in a saved register across the call sequence. */
            register int n __asm__("$21");
            /* DEBT(REG): Address the centre buffers relative to sp. */
            register u8 *stack __asm__("$29");
            float *result, *position;
            float inverse;
            float *pv;

            p = &a;
            HIDE(p);
            sceVu0CopyVector(a.center.origin, D_01B00900);
            s3_reg.i = 0;
            {
                float f1 = 1.0f;
                pv = w->position.value;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f1) : "r"(s3_reg));
                a.center.sum[0] = 0.0f;
                *(void *volatile *)&r[SLOT_RESULT] = pv;
                n = 0;
                a.center.sum[1] = 0.0f;
                a.center.sum[2] = 0.0f;
                p->center.sum[3] = f1;
            }
            /* DEBT(FAKE): the original computes these loop-invariant pointers on both paths around the loop */
            if (0 < D_01B007C0) {
                /* DEBT(ORDER): Keep pv live at this point. */
                __asm__("" : : "r"(pv));
                r[SLOT_POSITION] = &w->position;
                r[SLOT_BLUR] = &w->blur;
                r[SLOT_RELEASE] = &r[3];
                exf = &w->effectTransform;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__ volatile("" : "=r"(r2_3_1), "=r"(pv) : "r"(exf));
                s4_reg = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
            /* DEBT(FAKE): a goto loop, so the loop optimizer does not hoist the stack addresses */
            next:
                {
                    u8 *ptr = &D_01B007C8[s3_reg.i];
                    /* DEBT(ORDER): Keep ptr, r2_3_1, pv live at this point. */
                    __asm__("" :  : "r"(r2_3_1), "r"(pv));
                    if (MsEffectGetTargetFlag(*ptr)) {
                        float *pv0;
                        float *pv1;
                        MsGetChrBtlPos(*ptr, a.center.position);
                        pv0 = a.center.position;
                        OVL_VEC3_OP("vsub", pv0, pv0, origin);
                        pv1 = pv0;
                        OVL_VEC3_OP("vadd", sum, sum, pv1);
                        n++;
                    }
                }
                {
                    s3_reg.i++;
                    r2_2_1.i = D_01B007C0;
                    __asm__("" : "+r"(r2_2_1), "=r"(pv) : "r"(r2_3_1));
                    if (s3_reg.i < r2_2_1.i)
                        goto next; /* DEBT(GOTO): goto loop prevents loop-invariant hoisting; for/do-while likely original */
                }
            } else {
                Blur_09621_89b8 *b2;
                void **r3;
                r_5_1.p = &w->position;
                b2 = &w->blur;
                r3 = &r[3];
                r[SLOT_POSITION] = r_5_1.p;
                r[SLOT_BLUR] = b2;
                r[SLOT_RELEASE] = r3;
                exf = &w->effectTransform;
                s4_reg = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
            }
            inverse = 1.0f / n;
            {
                float *pos_v0;
                float f25;
                r2_4_1.p = a.center.position;
                __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                                 "lqc2     $vf29, 0(%1)"
                                 :
                                 : "r"(sum), "r"(r2_4_1)
                                 : "memory");
                __asm__ volatile("qmtc2    %0, $vf30\n"
                                 "vmulx.xyz $vf29, $vf31, $vf30x\n"
                                 "sqc2     $vf29, 0(%1)"
                                 :
                                 : "r"(inverse), "r"(r2_4_1)
                                 : "memory", "$5");
                r_5_1.p = r[SLOT_RESULT];
                pos_v0 = r2_4_1.p;
                /* DEBT(ORDER): Keep pos_v0 live at this point. */
                __asm__("" : "+r"(r_5_1), "+r"(pos_v0));
                OVL_VEC3_OP("vadd", r_5_1.p, origin, pos_v0);
                f25 = 0.7f / 25.0f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("");
                ((float *)r_5_1.p)[3] = 1.0f;
                *(volatile float *)&w->scale.value[2] = 1.0f;
                *(volatile float *)&w->scale.value[3] = f25;
            }
            {
                u32 flg = w->bodyEffect.flags & 4;
                VectorNode_09621_89b8 *vp = ACD_V(VectorNode_09621_89b8 *, r[SLOT_POSITION]);
                w->scale.value[1] = 1.0f;
                w->effectTransform.position = vp;
                w->scale.value[0] = 1.0f;
                if (!flg) {
                    r[2] = s4_reg;
                    EgoNdPart_free(&r[2]);
                }
            }
            r[3] = s4_reg;
            i = 0;
            func_01B15B38(r[SLOT_RELEASE]);
            {
                AnimationPrograms *res;
                Args *a0p;
                {
                    u8 *h1 = (u8 *)0x01B10000;
                    r_5_1.b = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep h1, r_5_1 live at this point. */
                    __asm__("" : "=r"(r2_3_1), "=r"(r2_2_1), "+r"(h1), "+r"(r_5_1));
                    res = *(AnimationPrograms **)(h1 + 32436);
                    r2_2_1.b = r_5_1.b + 3056;
                }
                r2_3_1 = D_01B17E88;
                a.effect.object = (AnimationNode *)s4_reg;
                *(u8**)&p->effect.parent = r2_2_1.b;
                a.effect.transform = exf;
                r_5_1.i = 8;
                a.effect.resource = res;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(a0p));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                p->effect.data = r2_3_1;
                p->effect.index = r_5_1.i;
                func_01B15AE8(a0p);
            }
            op_oef2_tex_clut_cue_multi(D_01B0070C, 21, 25, 2);
            {
                float f200 = 200.0f;
                Blur_09621_89b8 *bl;
                float f128;
                float f02;
                r2_4_1.p = p;
                bl = r[SLOT_BLUR];
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "+f"(f200), "+r"(r2_4_1), "+r"(bl), "=f"(f02));
                f128 = 128.0f;
                f02 = 0.02f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f128), "+f"(f02));
                *(volatile float *)&v[2] = f200;
                *(volatile float *)&v[3] = f128;
                *(volatile float *)&v[0] = f200;
                v[1] = f200;
                *(Blur_09621_89b8 *volatile *)&a.tint.object = bl;
                p->tint.rate = f02;
                a.tint.color = v;
                a.tint.mode = 0;
                func_01B0AA80(r2_4_1.p);
            }
            if (0 < w->beamCount) for (; i < w->beamCount; i++)
                func_01B06F40(&w->sparks[i], w->beams[i]);
            w->delay = 90;
            w->stage++;
        }
        break;
    case 63:
        if (w->delay <= 0) {
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                Args *p;
                ResourceNode *chime;

                {
                    float f1 = 1.0f;
                    r2_3_1 = (void *)1;
                    p = &a;
                    a.tint.object = &w->blur;
                    p->tint.mode = (sptr)r2_3_1;
                    a.tint.color = v;
                    p->tint.rate = f1;
                    func_01B0AA80(p);
                    w->leftTransform.position = &w->position;
                    w->glowScale.value[2] = f1;
                    *(volatile float *)&w->glowScale.value[3] = 0.07f;
                    *(volatile float *)&w->glowScale.value[0] = f1;
                    *(volatile float *)&w->glowScale.value[1] = f1;
                }
                ((VectorNode_09621_89b8 *)w->leftTransform.scale)->value[3] *= 0.9f * 0.8f;
                if (!(w->leftEffect.flags & 4)) {
                    s7_effect = &w->leftEffect;
                    r[4] = s7_effect;
                    EgoNdPart_free(&r[4]);
                } else {
                    s7_effect = &w->leftEffect;
                }
                r[5] = s7_effect;
                func_01B15B38(&r[5]);
                {
                    u8 *par;
                    Args *a0p;
                    chime = &w->chime;
                    r2_7_1 = D_01B17EB4;
                    par = D_01B00BF0;
                    a.effect.object = (AnimationNode *)s7_effect;
                    r2_2_1.p = &w->leftTransform;
                    p->effect.parent = par;
                    r_5_1.p = D_01B17E88;
                    a.effect.transform = r2_2_1.p;
                    a.effect.resource = r2_7_1;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(a2_reg), "=r"(a0p));
                    a2_reg.i = 12;
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(a0p) : "r"(a2_reg) : "memory");
                    *(u8**)&p->effect.data = r_5_1.p;
                    p->effect.index = a2_reg.i;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&a.effect.index)[1]), "=r"(i));
                    i = 0;
                    func_01B15AE8(a0p);
                }
                {
                    u8 *par = D_01B00BB0;
                    ((ResourceNodeInit *)p)->parent = par;
                    ((ResourceNodeInit *)p)->source = D_01B00970;
                    ((ResourceNodeInit *)p)->target = D_01B008E0;
                    *(struct Oef2Hdr **)&a.resource.resource = D_01B0070C;
                    ((ResourceNodeInit *)p)->index = 3;
                    *(ResourceNode **)&a.resource.object = chime;
                    func_01B15278(p);
                }
                {
                    u32 cf = w->chime.flags;
                    Args *a0p = p;
                    a.word.object = chime;
                    w->chime.flags = cf | 6;
                    a.word.value = 0;
                    func_01B15240(a0p);
                }
                for (; i < w->beamCount; i++)
                    w->sparks[i].delay = 50;
                w->delay = 62;
                w->stage++;
            }
        }
        break;
    case 64:
        if (w->delay <= 0) {

            if (!(w->leftEffect.flags & 4)) {
                s7_effect = &w->leftEffect;
                r[6] = s7_effect;
                EgoNdPart_free(&r[6]);
            } else {
                s7_effect = &w->leftEffect;
            }
            r[7] = s7_effect;
            func_01B15B38(&r[7]);
            op_oef2_tex_clut_cue_multi(D_01B00708, 0, 1, 2);
            {
                u32 st = w->stage + 1;
                w->stage = st;
            }
        }
        break;
    case 65:
        if (op_oef2_tex_clut_cue_check(2) == 0) {
            {
                register AnimationPrograms *res __asm__("$8") = D_01B17EB4;
                Args *p;
                w->glowScale.value[3] = 0.05f;
                a2_reg.p = &w->leftEffect;
                a.effect.object = a2_reg.p;
                r2_3_1 = D_01B00BF0;
                p = &a;
                p->effect.parent = r2_3_1;
                r2_7_1 = &w->leftTransform;
                r_5_1.p = D_01B17E88;
                a.effect.transform = r2_7_1;
                a.effect.resource = res;
                p->effect.data = r_5_1.p;
                a.effect.index = 0;
                i = 0;
                func_01B15AE8(p);
            }
            if (w->beamCount > 0) {
                do {
                    w->sparks[i].delay = 10000;
                    i++;
                } while (i < w->beamCount);
            }
            w->delay = 90;
            w->stage++;
        }
        break;
    case 66:
        if (w->delay <= 0) {
            w->stage = 10000;
            goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000: {
        Args *p = &a;

        w->blur.scale[2] = 1.0f;
        w->blur.scale[1] = 1.0f;
        w->blur.scale[0] = 1.0f;
        w->blur.color[2] = 1.0f;
        w->blur.color[1] = 1.0f;
        w->blur.color[0] = 1.0f;
        w->blur.scale[3] = 1.0f;
        w->blur.color[3] = 1.0f;
        a.blur.object = &w->blur;
        p->blur.rate = 0.05f;
        p->blur.scale = 1.0f;
        a.blur.mode = 0;
        func_01B0B220(p);
        w->stage++;
        break;
    }
    case 10001:
        if (w->follower.state == 20000 && w->spawner.state == 20000 && (w->leftEffect.flags & 4)) {
            r[8] = w->camera;
            func_01B0BD18(&r[8]);
            r[9] = w->camera;
            func_01B0BBD8(&r[9]);
            r2_4_1 = *(Reg89B8 *)&r[SLOT_TASK];
            r[10] = ((Task_09621_89b8 *)r2_4_1.p)->task;
            EgoListItm_unlink(&r[10]);
            op_et_tex_load_triger(1);
            r[11] = D_01B00C60;
            func_01B0A660(&r[11]);
            r[12] = D_01B00C60;
            func_01B0A090(&r[12]);
        }
        break;
    }
    if (w->stage >= 60 && w->stage < 10000)
        sceVu0CopyVector(w->position.value, D_01B00D10);
    w->tick++;
    w->delay--;
}
