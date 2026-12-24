#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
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
} ObjC30_09126_1a20;

typedef struct {
    u8 pad00[0x20];
    u8 sub20[0x100];
    u8 sub120[0x100];
    u8 sub220[0x20];
    Vec4 pos240;
    u8 sub250[0x20];
    Vec4 pos270;
    u8 sub280[0x20];
    Vec4 scale2A0;
    u8 sub2B0[0x20];
    Vec4 scale2D0;
    u8 sub2E0[0x150];
    u8 sub430[0x150];
    float f580;
    u16 state;
} Work9126_09126_1a20;

typedef struct {
    void *w00;
    Work9126_09126_1a20 *work;
} Task9126_09126_1a20;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
} Args16;

extern ObjC30_09126_1a20 g_bg_light;


void fira_multi_task(Task9126_09126_1a20 *a0)
{
    union {
        Args16 args;
        void *m0[10];
    } u;
    void *end_p;
    ObjC30_09126_1a20 *o = &g_bg_light;
    Work9126_09126_1a20 *w = a0->work;
    float t;

    t = w->f580 + (1.0f / 30.0f);
    w->f580 = t;
    switch (w->state) {
    case 0:
        if (t >= 0.25f) {
            u.args.p00 = w->sub250;
            u.args.p04 = g_scene_root;
            EgoVec_init(&u.args);

            u.args.p00 = g_target_ego_chr;
            u.args.p04 = &w->pos270;
            u.args.p08 = (void *)1;
            EgoChr_get_optpos17_grounded_thunk(&u.args);

            {
                float y = w->pos270.y - 0.2f;
                u.args.p00 = w->sub2B0;
                u.args.p04 = g_scene_root;
                w->pos270.y = y;
                EgoVec_init(&u.args);
            }

            {
                float one = 1.0f;
                void *c690 = g_root_mat;
                register void *c940 __asm__("$5") = g_target_ang; /* DEBT(REG): pin to match ee-gcc register allocation */
                u.m0[4] = w->sub430;
                {
                    void **v0 = u.m0 + 4;
                    w->scale2D0.w = one;
                    v0[1] = g_scene_root;
                    v0[2] = c690;
                    u.m0[7] = w->sub250;
                    v0[4] = c940;
                    u.m0[9] = w->sub2B0;
                    w->scale2D0.y = one;
                    w->scale2D0.z = one;
                    w->scale2D0.x = one;
                    EgoStdMat_init(v0);
                }
            }

            {
                struct { void *a, *b, *c; s32 d; void *e; int f; } *b = (void *)&u.args;
                b->a = w->sub120;
                b->b = g_effect_root;
                b->c = w->sub430;
                b->d = g_particle_cfg;
                b->e = g_particle_heap_mgr;
                b->f = 0;
                EgoNdPart_init(b);
            }

            MsSetDamage(g_caster_id, -5, 0);
            w->state++;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            o->f6C = 1.0f;
            o->f68 = 1.0f;
            o->f64 = 1.0f;
            o->f60 = 1.0f;
            o->f38 = 1.0f;
            o->f34 = 1.0f;
            o->f30 = 1.0f;

            u.args.p00 = o;
            u.args.p04 = 0;
            *(float *)&u.args.p08 = 0.05f;
            *(float *)&u.args.p0C = 1.0f;
            EgoBgVal_start_fade_with_threshold(&u.args);

            end_p = a0->w00;
            EgoListItm_unlink(&end_p);
        }
        break;
    }
}
