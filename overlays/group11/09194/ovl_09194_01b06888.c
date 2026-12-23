#include "p6_overlay.h"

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
    EgoListItm *task;
    Work6888 *work;
} TaskArg6888;

extern void *D_01B00668;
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
extern void func_01B0C990(void *);
extern void func_01B0CA98(void *);
extern void func_01B10EB0(void *);
extern void func_01B12740(void *);
extern void func_01B14E70(void *);
extern void func_01B14EA8(void *);
extern void func_01B15718(void *);

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B10348(&m);
}
static __inline__ void init_ivec(EgoIVec *obj, EgoNode *parent) {
    struct { EgoIVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B10EB0(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B12740(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B15718(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B14EA8(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B14E70(&m);
}
static __inline__ void init_lookang(Ovl6888LookAng *obj, EgoIVec *rot, void *a2, EgoVec *pos) {
    struct { Ovl6888LookAng *obj; EgoIVec *rot; void *a2; EgoVec *pos; } m;
    m.obj = obj; m.rot = rot; m.a2 = a2; m.pos = pos;
    EgoLookAng_init(&m);
}

void energy_ray_scene_task(TaskArg6888 *s2)
{
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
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
            init_vec(&s5->scl390, (EgoNode *)D_01B00A78);
            s5->scl390.v.x = 1.0f;
            s5->scl390.v.y = 1.0f;
            s5->scl390.v.z = 1.0f;
            s5->scl390.v.w = 0.6f;
            init_mat(&s5->mat3C0, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &D_01B00F80, (EgoIVec *)D_01B00800, &s5->scl390);
            init_part(&s5->part510, (EgoNode *)D_01B00AB8, &s5->mat3C0, (EgoPartRes *)D_01B17B84, &D_01B17B58, 3);
            s5->state = 3;

            init_se(&D_01B01420, (EgoNode *)D_01B00A78, &s5->mat3C0, (EgoVec *)D_01B007A0, D_01B00668, 0);
            play_se(&D_01B01420, 0);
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
        init_ivec(&s5->rot110, (EgoNode *)D_01B00A78);
        init_vec(&s5->sclE0, (EgoNode *)D_01B00A78);
        s5->sclE0.v.x = 1.0f;
        s5->sclE0.v.y = 1.0f;
        s5->sclE0.v.z = 1.0f;
        s5->sclE0.v.w = 0.13f;

        init_mat(&s5->mat140, (EgoNode *)D_01B00A78, (EgoStdMat *)D_01B00830, &D_01B01000, &s5->rot110, &s5->sclE0);
        s5->mat140.order = 1;
        init_part(&s5->part290, (EgoNode *)D_01B00AB8, &s5->mat140, (EgoPartRes *)D_01B17B84, &D_01B17B58, 0);

        init_lookang(&s5->look80, &s5->rot110, D_01B00CB0, &D_01B01000);
        s5->look80.f44 = 1.0f;
        s5->look80.f48 = 1.0f;
        s5->look80.f4C = 1.0f;

        init_se(&D_01B01458, (EgoNode *)D_01B00A78, &s5->mat140, (EgoVec *)D_01B007A0, D_01B00668, 1);
        play_se(&D_01B01458, 0);
        s5->state = 5;
        break;
    case 5:
        if (s5->time < 4.5f) {
            break;
        }
        energy_ray_beam_start(s5->beam620, &s5->mat140);
        init_se(&D_01B01490, (EgoNode *)D_01B00A78, &s5->mat140, (EgoVec *)D_01B007A0, D_01B00668, 2);
        play_se(&D_01B01490, 0);
        s5->state += 1;
        break;
    case 6: {
        u8 *p0;
        u8 *p1;
        if (MsEffectCheckMotion(D_01B00680) == 0) {
            break;
        }
        MsEffectEndMotion(D_01B00680, 0);
        p0 = D_01B012E0;
        p1 = p0 + 0xA0;
        m30[0] = p0;
        func_01B0CA98(m30);
        m34[0] = p0;
        func_01B0C990(m34);
        m38[0] = p1;
        func_01B0CA98(m38);
        m3C[0] = p1;
        func_01B0C990(m3C);
        m40[0] = s2->task;
        EgoListItm_unlink(m40);
        break;
    }
    }
}
