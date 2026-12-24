#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern u32 g_damage_motion_kinds[];
extern u8 g_screen_shake[];

extern void EgoNdPart_free(void *);
extern void EgoNdPart_stop_thunk(void *);
extern void EgoVec_detach_thunk(void *);
extern void EgoVec_free(void *);
extern void EgoIVec_detach_thunk(void *);
extern void EgoIVec_free_thunk(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoStdMat_free_thunk(void *);

void meteor_rock_task(EgoTaskCall *arg) {
    union {
        struct {
            void *f0;
            void *f4;
            void *f8;
            void *fC;
            void *f10;
            void *f14;
        } p6;
        struct {
            void *f0;
            float f4;
            float f8;
            float fC;
            float f10;
            float f14;
            s32 f18;
        } p7;
    } u;
    void *sp20;
    void *sp24;
    void *sp28;
    void *sp2C;
    void *sp30;
    void *sp34;
    void *sp38;
    void *sp3C;
    void *sp40;
    void *sp44;
    void *sp48;
    void *sp4C;
    void *sp50;
    void *sp54;
    void *sp58;
    MeteorRock *s = arg->context;

loop:
    switch (s->state) {
    case 0:
        s->s020.v.y += s->f494;
        s->f494 += 0.2f;
        if (s->s020.v.y >= 0.0f) {
            s32 i;
            s32 rnd;
            float f;
            s->s0B0.v.z = 0;
            s->s020.v.y = 0.1f;

            sp20 = &s->s380;
            EgoNdPart_free(&sp20);
            sp24 = &s->s380;
            EgoNdPart_stop_thunk(&sp24);

            u.p6.f0 = &s->s380;
            u.p6.f4 = g_effect_root;
            u.p6.f8 = &s->s0E0;
            u.p6.fC = g_particle_cfg;
            u.p6.f10 = g_particle_heap_mgr;
            u.p6.f14 = (void *)3;
            func_01B0D3B0(&u.p6);

            f = s->f488;
            u.p7.f0 = g_screen_shake;
            u.p7.f4 = 1.0f;
            u.p7.f8 = f * 4.0f + 2.0f;
            u.p7.fC = 0.2f;
            u.p7.f10 = f * 8.0f + 4.0f;
            u.p7.f14 = 30.0f;
            u.p7.f18 = 0;
            EgoShake_start(&u.p7);

            rnd = MsRnd();
            for (i = 0; i < s->targetCount; i++) {
                if ((rnd >> i) & 1) {
                    EgoChr *tgt = s->targets[i];
                    s32 r2 = MsRnd();
                    MsDamageSetMotion(tgt->id, g_damage_motion_kinds[r2 & 1], 1);
                }
            }
            s->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        if (s->s380.flags & 4) {
            sp28 = &s->s020;
            EgoVec_detach_thunk(&sp28);
            sp2C = &s->s020;
            EgoVec_free(&sp2C);

            sp30 = &s->s050;
            EgoVec_detach_thunk(&sp30);
            sp34 = &s->s050;
            EgoVec_free(&sp34);

            sp38 = &s->s0B0;
            EgoIVec_detach_thunk(&sp38);
            sp3C = &s->s0B0;
            EgoIVec_free_thunk(&sp3C);

            sp40 = &s->s080;
            EgoVec_detach_thunk(&sp40);
            sp44 = &s->s080;
            EgoVec_free(&sp44);

            sp48 = &s->s0E0;
            EgoStdMat_detach_thunk(&sp48);
            sp4C = &s->s0E0;
            EgoStdMat_free_thunk(&sp4C);

            sp50 = &s->s230;
            EgoStdMat_detach_thunk(&sp50);
            sp54 = &s->s230;
            EgoStdMat_free_thunk(&sp54);

            s->state = 20000;
            sp58 = arg->task;
            EgoListItm_unlink(&sp58);
        }
        break;
    }
    s->timer += 1;
}
