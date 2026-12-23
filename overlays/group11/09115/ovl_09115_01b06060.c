/* PAL 0x01B06060 (1880 B): effect script state machine (task->work->state). */
#include "ffx/oef2.h"
#include "script.h"
#include "sprite_emitter.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1c[0xc];
    s32 frames;
    s32 ticks;
} SceneWork_09115;

typedef struct {
    EgoTask *self;
    SceneWork_09115 *work;
} SceneTask_09115;

typedef struct {
    u8 pad00[0x58];
    s32 w58;
    u8 pad5C[0x44];
} ObjA0;

typedef struct {
    u8 pad00[0x20];
    float v20[4];
    s32 w30;
    s32 w34;
    s32 w38;
    float f3C;
    u8 pad40[0x10];
} Obj50;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    s32 w3C;
} Obj60;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fade_09115;

typedef struct {
    u8 pad00[0x150];
    s32 w150;
    s32 w154;
} Obj158;

extern u8 D_01B006B8;
extern EgoNode D_01B00AA8;
extern Fade_09115 D_01B00AD0;
extern EgoAncBld D_01B00B90;
extern ObjA0 D_01B02C00[2];
extern Obj50 D_01B02D40;
extern Obj60 D_01B02D90;
extern EgoVec D_01B02DF0[3];
extern EgoVec D_01B02E80[2];
extern Obj158 D_01B030C0;
extern EgoStdMat D_01B03280[2];
extern u8 D_01B040F0[];
extern u8 D_01B041F0[];
extern u8 D_01B04E40[];

extern void func_01B0C2E8(void *);
extern void EgoBgVal_start_fade(void *);
extern void func_01B0D470(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B09040(void *);
extern void func_01B09548(void *);
extern void func_01B10078(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B095E8(void *);
extern void func_01B096F0(void *);
extern void EgoFlash_init(void *);
extern s32 MsEffectCheckMotion(s32);

void aerospark_scene_task(SceneTask_09115 *task)
{
    /* The position query writes the first four words as the starting point. */
    union {
        Word words[20];
        struct {
            Word prefix[12];
            EgoAncBldInit init;
        } emitter;
        float start[4];
    } scratch;
    void *t0;
    void *t1;
    void *t2;
    SceneWork_09115 *work;
    EgoVec *o0;
    EgoVec *o1;
    EgoVec *o2;
    Word *p;

    work = task->work;

again:
    switch (work->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00690, 5, 0));
        scratch.words[0].p = &D_01B02C00[0];
        scratch.words[1].p = D_01B00A88;
        scratch.words[2].i = D_01B006A8;
        scratch.words[3].b[0] = 0;
        func_01B09548(scratch.words);
        scratch.words[0].p = &D_01B02C00[1];
        scratch.words[1].p = D_01B00A88;
        scratch.words[2].i = D_01B006B8;
        scratch.words[3].b[0] = 0;
        func_01B09548(scratch.words);
        scratch.words[1].p = &D_01B00AA8;
        scratch.words[0].p = &D_01B02D90;
        EgoFlash_init(scratch.words);
        scratch.words[1].p = &D_01B00AA8;
        scratch.words[0].p = &D_01B00AD0;
        func_01B0C2E8(scratch.words);
        work->state = 10;
        /* fall through */
    case 10:
    {
        Obj158 *p30c0 = &D_01B030C0;
        ObjA0 *p2c00 = &D_01B02C00[0];
        Obj50 *p2d40;
        EgoStdMat *p3280;
        void *p40f0;
        /* DEBT(REG): Keep p830 in $22 across argument setup for pair creation. */
        register u8 *p830 __asm__("$22");

        D_01B00AD0.f6C = 0.5f;
        D_01B00AD0.f68 = 0.5f;
        D_01B00AD0.f64 = 0.5f;
        D_01B00AD0.f60 = 0.5f;
        D_01B00AD0.f38 = 0.5f;
        D_01B00AD0.f34 = 0.5f;
        D_01B00AD0.f30 = 0.5f;
        scratch.words[0].p = &D_01B00AD0;
        scratch.words[2].f = 0.03f;
        scratch.words[1].i = 0;
        EgoBgVal_start_fade(scratch.words);
        o0 = &D_01B02DF0[0];
        o1 = &D_01B02DF0[1];
        o2 = &D_01B02DF0[2];
        scratch.words[1].p = D_01B00A88;
        scratch.words[0].p = o0;
        func_01B0CFA0(scratch.words);
        o0->v.x = 500.0f;
        o0->v.y = 5000.0f;
        o0->v.z = 0.0f;
        o0->v.w = 1.0f;
        scratch.words[0].p = o1;
        scratch.words[1].p = D_01B00A88;
        func_01B0CFA0(scratch.words);
        {
            float f02 = 0.2f;
            Word *q;
            /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
            register Word *a0 __asm__("$4");
            q = &scratch.words[4];
            /* DEBT(ORDER): Keep q, f02 live during pair creation. */
            __asm__ volatile("" : "+r"(q));
            p830 = (u8 *)0x01B00000;
            /* DEBT(ORDER): Keep p830 live during pair creation. */
            __asm__("" : "+r"(p830));
            a0 = q;
            /* DEBT(ORDER): Keep a0 live during pair creation. */
            __asm__ volatile("" : "+r"(a0));
            o1->v.w = f02;
            p830 += 0x830;
            o1->v.x = 1.0f;
            o1->v.y = 1.0f;
            o1->v.z = 1.0f;
            scratch.words[8].p = o1;
            scratch.words[4].p = p30c0;
            q[1].p = D_01B00A88;
            scratch.words[6].p = o0;
            q[3].p = p830;
            func_01B10078(a0);
        }
        {
            void *d690;
            p30c0->w150 = p2c00->w58;
            p30c0->w154 = 0x72;
            d690 = D_01B00690;
            scratch.words[0].p = D_01B04E40;
            scratch.words[3].p = D_01B007D0;
            scratch.words[4].p = d690;
            scratch.words[1].p = D_01B00A88;
            scratch.words[2].p = p30c0;
            scratch.words[5].i = 0;
            func_01B10F28(scratch.words);
        }
        scratch.words[0].p = D_01B04E40;
        scratch.words[1].i = 0;
        func_01B10EF0(scratch.words);
        p2d40 = &D_01B02D40;
        p3280 = &D_01B03280[0];
        p40f0 = D_01B040F0;
        scratch.words[2].p = p30c0;
        scratch.words[0].p = p2d40;
        scratch.words[1].p = D_01B00A88;
        func_01B0D470(scratch.words);
        p2d40->w30 = 0;
        p2d40->w34 = 0;
        p2d40->w38 = 0;
        p2d40->f3C = 1.0f;
        scratch.words[0].p = o2;
        scratch.words[1].p = D_01B00A88;
        func_01B0CFA0(scratch.words);
        o2->v.x = 1.0f;
        o2->v.y = 1.0f;
        o2->v.z = 1.0f;
        o2->v.w = 0.9f;
        scratch.words[1].p = D_01B00A88;
        scratch.words[2].p = D_01B00860;
        scratch.words[3].p = p2d40;
        scratch.words[4].p = p830;
        scratch.words[5].p = o2;
        scratch.words[0].p = p3280;
        func_01B0E7C0(scratch.words);
        p3280->order = 1;
        scratch.words[0].p = p40f0;
        scratch.words[1].p = &D_01B00AA8;
        scratch.words[2].p = p3280;
        scratch.words[3].p = D_01B13B5C;
        scratch.words[4].p = D_01B13B30;
        scratch.words[5].i = 6;
        func_01B11798(scratch.words);
        work->ticks = 0;
        work->state++;
        break;
    }
    case 11:
        if (work->ticks >= 40) {
            MsEffectSetMotion(D_01B006A8, 0x58);
            work->state = 20;
            work->ticks = 0;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        if (work->ticks >= 20) {
            Obj50 *d;
            float f01;
            {
                Word *q;
                void *c1 = &D_01B02C00[1];
                d = &D_01B02D40;
                scratch.words[4].p = c1;
                q = &scratch.words[4];
                /* DEBT(ORDER): Keep q, c1 live during orbit creation. */
                __asm__ volatile("" : "+r"(q));
                scratch.words[5].p = scratch.words;
                func_01B09270(q);
            }
            {
                float *v20 = d->v20;
                f01 = 0.1f;
                aerospark_orbit_streams_start(&D_01B04EB0, v20, scratch.start);
            }
            {
                s32 one = 1;
                p = &scratch.words[4];
                D_01B02D90.f2C = 64.0f;
                scratch.words[4].p = &D_01B02D90;
                D_01B02D90.f24 = 96.0f;
                D_01B02D90.f20 = 96.0f;
                D_01B02D90.f28 = 200.0f;
                D_01B02D90.f34 = 96.0f;
                D_01B02D90.w3C = 0;
                D_01B02D90.f38 = 200.0f;
                D_01B02D90.f30 = 96.0f;
                p[1].f = f01;
                p[2].i = one;
                EgoFlash_start_fade_and_detach(p);
                {
                    EgoVec *e0 = &D_01B02E80[0];
                    EgoVec *e1 = &D_01B02E80[1];
                    EgoStdMat *p33d0 = &D_01B03280[1];
                    void *p41f0 = D_01B041F0;
                    scratch.words[4].p = e0;
                    p[1].p = D_01B00A88;
                    func_01B0CFA0(p);
                    sceVu0CopyVector(&e0->v.x, d->v20);
                    e0->v.w = 1.0f;
                    scratch.words[4].p = e1;
                    p[1].p = D_01B00A88;
                    func_01B0CFA0(p);
                    e1->v.w = f01;
                    p[1].p = D_01B00A88;
                    p[2].p = D_01B00860;
                    scratch.words[7].p = e0;
                    p[4].p = D_01B00830;
                    e1->v.x = 1.0f;
                    e1->v.y = 1.0f;
                    e1->v.z = 1.0f;
                    scratch.words[9].p = e1;
                    scratch.words[4].p = p33d0;
                    func_01B0E7C0(p);
                    p33d0->order = one;
                    scratch.words[4].p = p41f0;
                    p[1].p = &D_01B00AA8;
                    scratch.words[6].p = p33d0;
                    scratch.words[7].p = D_01B13B5C;
                    p[4].p = D_01B13B30;
                    scratch.words[9].i = 0;
                    func_01B11798(p);
                }
            }
            D_01B00AD0.f6C = 1.0f;
            D_01B00AD0.f68 = 1.0f;
            D_01B00AD0.f64 = 1.0f;
            D_01B00AD0.f60 = 1.0f;
            D_01B00AD0.f38 = 1.0f;
            D_01B00AD0.f34 = 1.0f;
            D_01B00AD0.f30 = 1.0f;
            scratch.words[4].p = &D_01B00AD0;
            p[2].f = 0.02f;
            p[3].f = 1.0f;
            scratch.words[5].i = 0;
            EgoBgVal_start_fade_with_threshold(p);
            work->state++;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 21:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            EgoAncBld *pB90;
            MsEffectSetMotion(D_01B006A8, 0x59);
            pB90 = &D_01B00B90;
            {
                Word *q = &scratch.words[8];
                void *p2c = &D_01B02C00[0];
                /* DEBT(REG): Load the effect ID in the first argument register before the call. */
                register s32 c __asm__("$4") = 0x122;
                scratch.words[8].p = p2c;
                q[1].i = c;
                q[2].p = &scratch.words[4];
                func_01B09040(q);
            }
            {
                EgoAncBldInit *init = &scratch.emitter.init;
                init->direction = &scratch.words[4];
                init->parent = &D_01B00AA8;
                init->node = pB90;
                scratch.emitter.init.storage = 0;
                scratch.emitter.init.capacity = 0;
                scratch.emitter.init.stride = 0;
                EgoAncBld_init(init);
            }
            pB90->anims[0] = op_oef2_a_get(D_01B00690, 9, 0);
            pB90->anims[1] = op_oef2_a_get(D_01B00690, 9, 0);
            work->state = 60;
        }
        break;
    case 60:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            u32 st;
            MsEffectSetMotion(D_01B006A8, 0x5A);
            st = work->state;
            work->state = st + 1;
        }
        break;
    case 61:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            u32 st;
            MsEffectSetMotion(D_01B006A8, 0x5B);
            st = 10000;
            work->state = st;
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            t0 = &D_01B02C00[0];
            func_01B096F0(&t0);
            t1 = &D_01B02C00[0];
            func_01B095E8(&t1);
            t2 = task->self;
            EgoListItm_unlink(&t2);
        }
        break;
    }
    work->ticks++;
    work->frames++;
}
