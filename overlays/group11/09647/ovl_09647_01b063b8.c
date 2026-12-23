#include "ego_init.h"
#include "scene_translation.h"
#include "ffx/oef2.h"
#include "ovl_resident.h"

/* Rotation that makes an object look from one point to another. */
typedef struct EgoLookAng {
    EgoNode node;
    u8 pad1C[0x14];
    EgoVec *to;                 /* 0x30 */
    EgoVec *from;               /* 0x34 */
    int offset[3];              /* 0x38 */
    float weight[3];            /* 0x44 */
    u8 flags[3];                /* 0x50 */
    u8 pad53[0x0D];
} EgoLookAng;

typedef struct {
    EgoTask task;
    float time;                 /* 0x018 */
    u8 state;                   /* 0x01C */
    u8 pad1D[0x47];
    float speed;                /* 0x064 */
    u8 pad68[0x18];
    EgoLookAng look;            /* 0x080 */
    EgoVec beamScale;           /* 0x0E0 */
    EgoIVec beamRotation;       /* 0x110 */
    EgoStdMat beamTransform;    /* 0x140 */
    u8 pad290[0x100];
    EgoVec glowScale;           /* 0x390 */
    EgoStdMat glowTransform;    /* 0x3C0 */
    u8 pad510[0x110];
    u8 beam[1];                 /* 0x620 */
} EnergyRayScene;

extern struct Oef2Hdr *D_01B00668;
extern EgoVec D_01B007A0;               /* origin */
extern EgoIVec D_01B00800;              /* no rotation */
extern EgoStdMat D_01B00830;            /* world */
extern EgoNode D_01B00A78;
extern EgoVec D_01B00B00;               /* position of the caster */
extern EgoVec D_01B00CB0;               /* center of the targets */
extern EgoVec D_01B00F80;
extern SceneTranslation D_01B01000;     /* mouth of the caster */
extern EgoChr D_01B012E0[2];
extern EgoSe D_01B01490;

extern void EgoLookAng_init(void *);
extern void energy_ray_short_beam_start(void *beam, EgoStdMat *transform);

static __inline__ void ego_look_ang_init(EgoLookAng *look, EgoIVec *rotation, EgoVec *to, EgoVec *from)
{
    struct { EgoLookAng *look; EgoIVec *rotation; EgoVec *to, *from; } m;
    m.look = look;
    m.rotation = rotation;
    m.to = to;
    m.from = from;
    EgoLookAng_init(&m);
}

void energy_ray_short_scene_task(EgoTaskCall *call)
{
    EnergyRayScene *scene = call->context;

    scene->time += 1.0f / 30.0f;
    switch (scene->state) {
    case 0:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00668, 5, 0));
        scene->time = 0.0f;
        scene->state = 1;
        /* fallthrough */
    case 1:
        scene->state = 2;
        /* fallthrough */
    case 2:
        ego_vec_init(&scene->glowScale, &D_01B00A78);
        scene->glowScale.v.x = 1.0f;
        scene->glowScale.v.y = 1.0f;
        scene->glowScale.v.z = 1.0f;
        scene->glowScale.v.w = 0.6f;
        ego_std_mat_init(&scene->glowTransform, &D_01B00A78, &D_01B00830, &D_01B00F80, &D_01B00800, &scene->glowScale);
        scene->state = 3;
        /* fallthrough */
    case 3:
        D_01B00B00.v.y -= 76.0f;
        scene->speed = 0.1f;
        scene->state = 4;
        /* fallthrough */
    case 4:
        ego_ivec_init(&scene->beamRotation, &D_01B00A78);
        ego_vec_init(&scene->beamScale, &D_01B00A78);
        scene->beamScale.v.x = 1.0f;
        scene->beamScale.v.y = 1.0f;
        scene->beamScale.v.z = 1.0f;
        scene->beamScale.v.w = 0.13f;
        ego_std_mat_init(&scene->beamTransform, &D_01B00A78, &D_01B00830, &D_01B01000.node, &scene->beamRotation,
                         &scene->beamScale);
        scene->beamTransform.order = 1;
        ego_look_ang_init(&scene->look, &scene->beamRotation, &D_01B00CB0, &D_01B01000.node);
        scene->look.weight[0] = 1.0f;
        scene->look.weight[1] = 1.0f;
        scene->look.weight[2] = 1.0f;
        scene->state = 5;
        break;
    case 5:
        energy_ray_short_beam_start(scene->beam, &scene->beamTransform);
        ego_se_init(&D_01B01490, &D_01B00A78, &scene->beamTransform, &D_01B007A0, D_01B00668, 2);
        ego_se_start(&D_01B01490, 0);
        scene->state++;
        break;
    case 6:
        ego_chr_detach(&D_01B012E0[0]);
        ego_chr_restore(&D_01B012E0[0]);
        ego_chr_detach(&D_01B012E0[1]);
        ego_chr_restore(&D_01B012E0[1]);
        ego_task_unlink(call->task);
        break;
    }
}
