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
} ObjC30_09126_1918;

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
} Work9126_09126_1918;

typedef struct {
    void *w00;
    Work9126_09126_1918 *work;
} Task9126_09126_1918;

extern ObjC30_09126_1918 g_bg_light;



void fira_single_task(Task9126_09126_1918 *a0)
{
    ObjC30_09126_1918 *o = &g_bg_light;
    Work9126_09126_1918 *w = a0->work;
    float t;
    void *p[5];

    t = w->f580 + (1.0f / 30.0f);
    w->f580 = t;
    switch (w->state) {
    case 0:
        if (t >= 0.25f) {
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

            p[0] = o;
            p[1] = 0;
            *(float *)&p[2] = 0.05f;
            *(float *)&p[3] = 1.0f;
            EgoBgVal_start_fade_with_threshold(p);

            p[4] = a0->w00;
            EgoListItm_unlink(&p[4]);
        }
        break;
    }
}
