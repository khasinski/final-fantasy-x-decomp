/* PAL 0x01B021B0, container 09464 (1,040 B). */
#include "effect.h"
#include "ovl_resident.h"
#include "externs.h"

extern void ronso_seed_cannon_shot_task(EgoTaskCall *);
extern float Ch_GetJimen(void *);

extern void EgoAddIVec_init(void *);
extern void EgoTrwGdHit_init(void *);

/* Adds `add` to `vec` every frame. */
static __inline__ void ego_add_ivec_init(EgoIVec *add, EgoIVec *vec)
{
    struct { EgoIVec *add; EgoIVec *vec; } m;
    m.add = add;
    m.vec = vec;
    EgoAddIVec_init(&m);
}

/* Throws `position` at `target`; `speed` receives the speed that reaches it. */
static __inline__ void ego_trw_gd_hit_init(EffectMotion *motion, EgoVec *position, EgoFloat4 *target, float ground,
                                           float gravity, int unk14, float maxTime, float *speed)
{
    struct { EffectMotion *motion; EgoVec *position; EgoFloat4 *target; float ground, gravity; int unk14; float maxTime; float *speed; } m;
    m.motion = motion;
    m.position = position;
    m.target = target;
    m.ground = ground;
    m.gravity = gravity;
    m.unk14 = unk14;
    m.maxTime = maxTime;
    m.speed = speed;
    EgoTrwGdHit_init(&m);
}

void ronso_seed_cannon_shot_start(Work09464 *work)
{
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

    ego_vec_init(&work->position, &D_01B007F8);
    ego_chr_get_bone_pos(&D_01B00CA0[0], 11, &work->position.v);
    work->position.v.w = 1.0f;
    ego_vec_init(&work->scale, &D_01B007F8);
    work->scale.v.x = 1.0f;
    work->scale.v.y = 1.0f;
    work->scale.v.z = 1.0f;
    work->scale.v.w = 0.6f;
    ego_std_mat_init(&work->transform, &D_01B007F8, &D_01B005D0, &work->position, &D_01B00880.base, &work->scale);
    ego_part_init(&work->trail, &D_01B00818, &work->transform, D_01B0F7A4, &D_01B0F778, 1);
    TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00410, 5, 0));

    ego_vec_init(&work->meshPosition, &D_01B007F8);
    *(u_long128 *)&work->meshPosition.v = *(u_long128 *)&work->position.v;
    ego_vec_init(&work->meshScale, &D_01B007F8);
    work->meshScale.v.x = 1.0f;
    work->meshScale.v.y = 1.0f;
    work->meshScale.v.z = 1.0f;
    work->meshScale.v.w = 0.0015f;
    ego_ivec_init(&work->meshRotation, &D_01B007F8);
    ((long *)&work->meshRotation.v)[0] = 0;
    ((long *)&work->meshRotation.v)[1] = 0;
    ego_add_ivec_init(&work->spin, &work->meshRotation);
    work->spin.v.x = 0x2000;
    work->spin.v.y = 0x1000;
    ((long *)&work->spin.v)[1] = 0;
    ego_std_mat_init(&work->meshTransform, &D_01B007F8, &D_01B005D0, &work->meshPosition, &work->meshRotation, &work->meshScale);

    sceVu0CopyVector(&work->target, &D_01B00A60.v);
    ego_trw_gd_hit_init(&work->motion, &work->meshPosition, &work->target, Ch_GetJimen(MsGetChrHandle(D_01B00428)), 0.63f, 0,
                        3.0f, &work->speed);
    work->motion.factors[0] = 0.5f;
    work->motion.factors[1] = 0.5f;
    ego_omd_init(&work->mesh, &D_01B00818, &work->meshTransform, op_oef2_a_get(D_01B00410, 4, 0));

    ego_task_init(&work->task, ronso_seed_cannon_shot_task, work);
    ego_task_push_back(&D_01B007E0, &work->task);
    work->phase = 0;

    ego_se_init(&D_01B00DE0[1], &D_01B007F8, &D_01B00B20, &D_01B00540, D_01B00410, 0);
    ego_se_start(&D_01B00DE0[1], 0);
    ego_se_init(&D_01B00DE0[0], &D_01B007F8, &work->transform, &D_01B00540, D_01B00410, 2);
    ego_se_start(&D_01B00DE0[0], 0);
    work->elapsed = 0.0f;
}
