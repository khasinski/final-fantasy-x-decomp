#include "paired_effect.h"
#include "p6_messages.h"
#include "p6_fade_model.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *task;
    struct WorkC0B8 *work;
} TaskArgC0B8;

typedef struct {
    s32 v[3];
} Arr3;

typedef struct WorkC0B8 {
    u8 pad00[0x18];
    u32 state;          /* 0x0018 */
    u8 pad1C[4];
    s32 timer;          /* 0x0020 */
    u8 pad24[0x0C];
    EgoPairActor lead, actors[2];
    EgoVec origins[2], position, scale;
    EgoIVec rotation;
    EgoStdMat transform;
    struct {
        u8 pad00[0x20];
        float rgba[4], secondary[4];
        u8 pad40[0x20];
    } color_09622_01b0c0b8;
    EgoPair9622 sequences[2];
    PairedEffect effects[2];
    EgoFadeModel fade;
    u8 pad9BA0[0x10];
    u16 ids[32];        /* 0x9BB0 */
    u16 id_count;       /* 0x9BF0 */
    u16 pad9BF2;
    u8 obj9BF4[0x10];   /* 0x9BF4 */
} WorkC0B8;

extern Arr3 D_01B18A20;
extern Arr3 D_01B18A30;
extern u8 D_01B18A70[];

extern void func_01B0EF90(void *);
extern void func_01B0E698(void *);
extern void power_wave_caster_motion_start(EgoPair9622 *, EgoPairActor *, s32, EgoVec *);
extern void func_01B15CB8(void *);
extern void func_01B15C80(void *);
extern int MsSetChrTransparent(s32, s32, float);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern int MsGetMotionNum(s32);
extern void power_wave_chr_glow_start(EgoFadeModel *, EgoPairActor *, EgoStdMat *, void *, s32);
extern void func_01B0F138(void *);
extern void func_01B0F030(void *);
extern void EgoListItm_unlink(void *);

static inline void call_01B0F138(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B0F138(m);
}

static inline void call_01B0F030(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B0F030(m);
}

static inline void call_01B17580(void *p)
{
    void *m[1];
    m[0] = p;
    EgoListItm_unlink(m);
}

void power_wave_scene_task(TaskArgC0B8 *arg)
{
    /* DEBT(PADDING): Reserve the quadword before the color_09622_01b0c0b8 message. */
    u8 pad00[16];
    s32 k;
    WorkC0B8 *w = arg->work;

loop:
    switch (w->state) {
    case 0:
    {
        Arr3 a1 = D_01B18A20;
        Arr3 a2 = D_01B18A30;
        void *ptrs[3] = { &w->lead, &w->actors[0], &w->actors[1] };
        EgoMessages6 args;
        s32 cnt70;
        s32 i, j;
        u8 *p;
        void **mp = args;

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                if (MsGetChrModelID(a1.v[j]) == a2.v[i]) {
                    void **mp0 = args;
                    args[0] = ptrs[i];
                    mp0[1] = D_01B00978;
                    ((struct { void *p0, *p1; s32 id; u8 flags; } *)args)->id = a1.v[j];
                    ((struct { void *p0, *p1; s32 id; u8 flags; } *)args)->flags = 0;
                    func_01B0EF90(mp0);
                    break;
                }
            }
        }

        args[0] = &w->position;
        mp[1] = D_01B00978;
        func_01B11D30(mp);

        args[0] = &w->lead;
        args[1] = &w->position.v;
        func_01B0EBD8(mp);
        w->position.v.w = 1.0f;

        args[0] = &w->rotation;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B12898(mp);

        args[0] = &w->lead;
        args[1] = &w->rotation.v;
        func_01B0EF20(mp);

        args[0] = &w->scale;
        mp[1] = D_01B00978;
        func_01B11D30(mp);

        args[0] = &w->lead;
        args[1] = &w->scale.v;
        func_01B0E698(mp);

        {
            void **p5 = &args[P6_SECOND];
            args[P6_SECOND] = &w->transform;
            p5[2] = D_01B00750;
            *(volatile void **)&p5[1] = D_01B00978;
            args[P6_SECOND + 3] = &w->position;
            args[P6_SECOND + 4] = &w->rotation;
            args[P6_SECOND + 5] = &w->scale;
            func_01B13550(p5);
        }

        args[0] = &w->origins[0];
        mp[1] = D_01B00978;
        func_01B11D30(mp);

        args[0] = &w->actors[0];
        args[1] = &w->origins[0].v;
        func_01B0EBD8(mp);
        w->origins[0].v.x -= -12.0f;
        w->origins[0].v.y -= 5.0f;
        w->origins[0].v.z -= 0.0f;
        w->origins[0].v.w = 1.0f;

        args[0] = &w->origins[1];
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B11D30(mp);

        args[0] = &w->actors[1];
        args[1] = &w->origins[1].v;
        func_01B0EBD8(mp);
        w->origins[1].v.x -= 12.0f;
        w->origins[1].v.y -= 5.0f;
        w->origins[1].v.z -= 0.0f;
        w->origins[1].v.w = 1.0f;

        power_wave_caster_motion_start(&w->sequences[0], &w->actors[0], 0, &w->origins[0]);
        power_wave_caster_motion_start(&w->sequences[1], &w->actors[1], 1, &w->origins[1]);

        args[0] = w->obj9BF4;
        *(volatile void **)&mp[1] = D_01B00978;
        args[2] = &w->transform;
        *(volatile void **)&mp[3] = D_01B006C0;
        args[P6_SECOND] = D_01B004D8;
        args[P6_SECOND + 1] = 0;
        func_01B15CB8(mp);

        args[0] = w->obj9BF4;
        args[1] = 0;
        func_01B15C80(mp);

        w->id_count = 0;
        p = MsGetBattleList(0x10, &cnt70);
        for (k = 0; k < cnt70; k++, p++) {
            if (*p == 20 || *p == 21 || *p == 22) {
                continue;
            }
            MsSetChrTransparent(*p, 10, 0.0f);
            w->ids[w->id_count] = *p;
            w->id_count++;
        }

        w->timer = 15;
        w->state++;
        break;
    }
    case 1:
        if (w->timer <= 0) {
            void *m10[3];
            void **mp = m10;
            m10[0] = &w->color_09622_01b0c0b8;
            *(volatile void **)&mp[1] = D_01B00998;
            EgoFlash_init(mp);
            w->color_09622_01b0c0b8.rgba[0] = w->color_09622_01b0c0b8.rgba[1] = w->color_09622_01b0c0b8.rgba[2] = 255.0f;
            w->color_09622_01b0c0b8.rgba[3] = 64.0f;
            w->color_09622_01b0c0b8.secondary[3] = w->color_09622_01b0c0b8.secondary[0] = w->color_09622_01b0c0b8.secondary[1] = w->color_09622_01b0c0b8.secondary[2] = 0.0f;
            m10[0] = &w->color_09622_01b0c0b8;
            *(float *)&mp[1] = 0.05f;
            *(volatile void **)&mp[2] = (void *)1;
            EgoFlash_start_fade_and_detach(mp);
            w->state = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10:
        w->state = 11;
        w->timer = 38;
        break;
    case 11:
        if (w->timer <= 0) {
            if (MsGetMotionNum(w->lead.animation) == 16) {
                MsEffectSetMotion(w->lead.animation, 176);
            } else {
                MsEffectSetMotion(w->lead.animation, 184);
            }
            power_wave_dual_beam_start(&w->effects[0], &w->lead, &w->actors[0], 0, &w->origins[0]);
            power_wave_dual_beam_start(&w->effects[1], &w->lead, &w->actors[1], 1, &w->origins[1]);
            w->timer = 40;
            w->state++;
        }
        break;
    case 12:
        if (w->timer <= 0) {
            power_wave_chr_glow_start(&w->fade, &w->lead, &w->transform, D_01B18A70, 0x60000);
            w->state++;
        }
        break;
    case 13:
        if (MsEffectCheckMotion(w->lead.animation) != 0) {
            s32 i;
            MsEffectEndMotion(w->lead.animation, 0);
            for (i = 0; i < w->id_count; i++) {
                MsSetChrVisible(w->ids[i], 1);
                MsSetChrTransparent(w->ids[i], 15, 1.0f);
            }
            w->state = 10000;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
    {
        u32 ok = 20000;
        ok &= w->sequences[0].common.state & 20000;
        ok &= w->sequences[1].common.state & 20000;
        ok &= w->effects[0].state & 20000;
        ok &= w->effects[1].state & 20000;
        if (ok != 0) {
            call_01B0F138(&w->actors[0]);
            call_01B0F030(&w->actors[0]);
            call_01B0F138(&w->actors[1]);
            call_01B0F030(&w->actors[1]);
            call_01B17580(arg->task);
        }
        break;
    }
    }

    w->timer--;
}
