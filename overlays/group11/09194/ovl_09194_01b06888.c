#include "ego_init.h"

#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x44];
    float f44;
    float f48;
    float f4C;
    u8 pad50[0x10];
} Ovl6888LookAng;

typedef struct {
    EgoTask task;           /* 0x000 */
    float time;             /* 0x018 */
    u8 state;               /* 0x01C */
    u8 pad1D[0x47];
    float f64;              /* 0x064 */
    u8 pad68[0x18];
    Ovl6888LookAng look80;  /* 0x080 */
    EgoVec sclE0;           /* 0x0E0 */
    EgoIVec rot110;         /* 0x110 */
    EgoStdMat mat140;       /* 0x140 */
    EgoNdPart part290;      /* 0x290 */
    EgoVec scl390;          /* 0x390 */
    EgoStdMat mat3C0;       /* 0x3C0 */
    EgoNdPart part510;      /* 0x510 */
    EgoFloat4 vel610;       /* 0x610 */
    u8 beam620[4];          /* 0x620 */
} Work6888;

typedef struct {
    EgoTask *task;
    Work6888 *work;
} TaskArg6888;

extern struct Oef2Hdr *D_01B00668;
extern s32 D_01B00680;
extern u8 D_01B00B20[];
extern u8 D_01B00CB0[];
extern EgoVec D_01B00F80;
extern EgoVec D_01B01000;
extern EgoSe D_01B01420;
extern EgoSe D_01B01458;
extern EgoSe D_01B01490;
extern struct HeapMgr D_01B17B58;

extern void MsEffectEndMotion(s32, s32);
extern void energy_ray_beam_start(void *, void *);
extern void EgoLookAng_init(void *);

static __inline__ void init_lookang(Ovl6888LookAng *obj, EgoIVec *rot, void *a2, EgoVec *pos) {
    struct { Ovl6888LookAng *obj; EgoIVec *rot; void *a2; EgoVec *pos; } m;
    m.obj = obj; m.rot = rot; m.a2 = a2; m.pos = pos;
    EgoLookAng_init(&m);
}

void energy_ray_scene_task(TaskArg6888 *s2)
{
    Work6888 *s5 = s2->work;

    s5->time += 1.0f / 30.0f;
    switch (s5->state) {
    case 0:
        if (D_01B011E0 == 1) {
            if (D_01B011E4 == 0x1071) {
                TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 1));
            } else {
                TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 2));
            }
        } else {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00668, 5, 0));
        }
        s5->time = 0.0f;
        s5->state = 1;
        /* fall through */
    case 1:
        if (s5->time < 0.6f) {
            break;
        }
        s5->state = 2;
        /* fall through */
    case 2:
        if (s5->time > 0.75f) {
            ego_vec_init(&s5->scl390, (EgoNode *)D_01B00A78);
            s5->scl390.v.x = 1.0f;
            s5->scl390.v.y = 1.0f;
            s5->scl390.v.z = 1.0f;
            s5->scl390.v.w = 0.6f;
            ego_std_mat_init(&s5->mat3C0, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &D_01B00F80, (EgoIVec *)D_01B00800, &s5->scl390);
            ego_part_init(&s5->part510, (EgoNode *)D_01B00AB8, &s5->mat3C0, (EgoPartRes *)D_01B17B84, &D_01B17B58, 3);
            s5->state = 3;

            ego_se_init(&D_01B01420, (EgoNode *)D_01B00A78, &s5->mat3C0, (EgoVec *)D_01B007A0, D_01B00668, 0);
            ego_se_start(&D_01B01420, 0);
        }
        /* fall through */
    case 3:
        sceVu0AddVector(D_01B00B20, D_01B00B20, &s5->vel610);
        s5->vel610.y += 0.120000005f;
        if (s5->vel610.y < 0.0f) {
            break;
        }
        s5->state = 4;
        s5->f64 = 0.1f;
        /* fall through */
    case 4:
        if (s5->time < 1.75f) {
            break;
        }
        ego_ivec_init(&s5->rot110, (EgoNode *)D_01B00A78);
        ego_vec_init(&s5->sclE0, (EgoNode *)D_01B00A78);
        s5->sclE0.v.x = 1.0f;
        s5->sclE0.v.y = 1.0f;
        s5->sclE0.v.z = 1.0f;
        s5->sclE0.v.w = 0.13f;

        ego_std_mat_init(&s5->mat140, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &D_01B01000, &s5->rot110, &s5->sclE0);
        s5->mat140.order = 1;
        ego_part_init(&s5->part290, (EgoNode *)D_01B00AB8, &s5->mat140, (EgoPartRes *)D_01B17B84, &D_01B17B58, 0);

        init_lookang(&s5->look80, &s5->rot110, D_01B00CB0, &D_01B01000);
        s5->look80.f44 = 1.0f;
        s5->look80.f48 = 1.0f;
        s5->look80.f4C = 1.0f;

        ego_se_init(&D_01B01458, (EgoNode *)D_01B00A78, &s5->mat140, (EgoVec *)D_01B007A0, D_01B00668, 1);
        ego_se_start(&D_01B01458, 0);
        s5->state = 5;
        break;
    case 5:
        if (s5->time < 4.5f) {
            break;
        }
        energy_ray_beam_start(s5->beam620, &s5->mat140);
        ego_se_init(&D_01B01490, (EgoNode *)D_01B00A78, &s5->mat140, (EgoVec *)D_01B007A0, D_01B00668, 2);
        ego_se_start(&D_01B01490, 0);
        s5->state += 1;
        break;
    case 6: {
        EgoChr *p0;
        EgoChr *p1;
        if (MsEffectCheckMotion(D_01B00680) == 0) {
            break;
        }
        MsEffectEndMotion(D_01B00680, 0);
        p0 = (EgoChr *)D_01B012E0;
        p1 = p0 + 1;
        ego_chr_detach(p0);
        ego_chr_restore(p0);
        ego_chr_detach(p1);
        ego_chr_restore(p1);
        ego_task_unlink(s2->task);
        break;
    }
    }
}
