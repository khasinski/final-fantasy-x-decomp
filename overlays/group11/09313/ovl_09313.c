#include "p8_particle_setup.h"
#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09313 (0x01B007A8..0x01B01750)
 * .text: 10 functions (4,000 bytes)
 */
#include "p8_types.h"
#include "mdc_draw.h"
#include "ffx/model_draw.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
typedef struct Particle9313 {
    float rot[4];     /* 0x00 */
    float rvel[4];    /* 0x10 */
    float pos[4];     /* 0x20 */
    float vel[4];     /* 0x30 */
    float grav;       /* 0x40 */
    float gacc;       /* 0x44 */
    float floorY;     /* 0x48 */
    float drag;       /* 0x4C */
    float bounce;     /* 0x50 */
    float jitter;     /* 0x54 */
    int active;       /* 0x58 */
    int state;        /* 0x5C */
} Particle9313;

typedef struct Spawner9313 {
    int idx;          /* 0x00 */
    int wait;         /* 0x04 */
    int count;        /* 0x08 */
} Spawner9313;

extern u8 D_01B88B40[];
extern u8 *D_01B06378;
extern u8 *D_01B0637C;
extern u8 *D_01B0632C;
extern u8 *D_01B06330;
extern Particle9313 *D_01B06328;
extern P8PppMgr D_01B06338;
struct Oef2Hdr;
extern struct Oef2Hdr D_01B0B6E0;
extern u8 D_01B00040[];
extern u8 D_01B06240[];
extern u8 D_01B062C0[];
extern u8 D_01B00338[];
extern P8Motion D_01B05C88;
extern const P8MotCmd D_01B00350[];
extern OverlayDraw D_01B061D0;
extern P8PObj D_01B05CB0[3];
extern P8PObj D_01B06040;
extern s8 D_01B06320[];
extern Spawner9313 D_01B06170;
extern int D_01B003B0[];
extern void particle_apply_damage(P8PObj *);
extern void effect_task_terminate_after_delay(P8Task *task);

void particle_mgr_init(P8PppMgr *a0, void *a1, void *a2, int a3);
void effect_screen_fade_gray_start(void *a0, float f0, float f1, int a1, int a2);
void effect_set_map_color_mod(int a0);
void particle_obj_pool_init(void *a0, int a1);
void effect_sound_follower_start(void *a0, void *a1, void *a2, int a3);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *t);
void *Sg_PacketGetPtr(void);
extern int effect_motion_seq_update(P8Motion *);
float effect_target_get_yaw(int a0);
P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
void effect_target_get_pos(int a0, void *a1, int a2);
void effect_targets_pick_weighted_hits(void *a0);
int particle_mgr_update(P8PppMgr *a0, void *a1);
int effect_target_get_chr_id(int a0);
void MsEffectEndMotion(int a0, int a1);
void effect_copy_screen_camera_mtx(void *a0, void *a1);
void effect_task_free(P8Task *a0);
void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
P8PObj *particle_obj_pool_alloc(void);

void gatling_gun_shell_draw_init(void);
void gatling_gun_packet_reset_task(P8Task *task);
void gatling_gun_fire_start_task(P8Task *a0);
void gatling_gun_wait_end_task(P8Task *a0);
void gatling_gun_shell_draw(void *a0, u8 a1);
Particle9313 *gatling_gun_particle_alloc(void);
void gatling_gun_shell_spawn_task(P8Task *a0);
void gatling_gun_shell_update_task(P8Task *task);
void gatling_gun_hit_spawner_task(P8Task *a0);

int gatling_gun_scene_init(void)
{
    u8 *base = D_01B88B40;
    P8PppMgr *s0 = &D_01B06338;
    int i;
    P8Task *t;

    D_01B0637C = base + 0x40000;
    D_01B0632C = base + 0x140000;
    D_01B06328 = (Particle9313 *)(base + 0x165000);
    D_01B06378 = base;
    s0->cfg = P8ParticleConfig(&D_01B0B6E0, 0);
    particle_mgr_init(s0, D_01B00040, D_01B06378, 0x40000);
    effect_screen_fade_gray_start(D_01B06240, 1.0f, 0.75f, 0x10, 0);
    effect_screen_fade_gray_start(D_01B06240 + 0x40, 0.75f, 1.0f, 0x10, 0xBD);
    effect_set_map_color_mod(1);
    gatling_gun_shell_draw_init();
    for (i = 0x7F; i >= 0; i--) {
        D_01B06328[i].active = 0;
    }
    particle_obj_pool_init(base + 0x160000, 0x40);
    effect_sound_follower_start(D_01B062C0, &D_01B0B6E0, D_01B00338, 1);
    *(int *)(D_01B062C0 + 0x54) = -1;
    effect_motion_seq_init(-1, &D_01B05C88, D_01B00350);
    t = effect_task_alloc(gatling_gun_packet_reset_task);
    t->group = 1;
    effect_task_enqueue(t);
    t = effect_task_alloc(gatling_gun_fire_start_task);
    t->arg.value = 0x55;
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void gatling_gun_shell_draw_init(void)
{
    OverlayDraw *p = &D_01B061D0;

    p->flags = 0x80;
    p->packetStart = Sg_PacketGetPtr();
    p->drawIdHi = 0x80;
    p->red = 0x80;
    p->green = 0x80;
    p->blue = 0x80;
    p->alpha = 0x80;
    p->drawIdLo = 0x44;
    p->x42 = 9;
    p->x0A = 0;
    p->x0C = 0;
    p->x0E = 0;
    p->u = 0;
    p->v = 0;
    p->x1C = 0;
    p->x1D = 0;
    p->x1E = 0;
    p->x1F = 0;
    p->matrix = 0;
    mdcRequest(p)->packet = 0;
    mdcRequest(p)->geometry.tables.points = 0;
    mdcRequest(p)->geometry.tables.normals = 0;
    p->x40 = 0;
    mdcRequest(p)->secondMatrix = 0;
    mdcRequest(p)->x48 = 0;
}

void gatling_gun_packet_reset_task(P8Task *task)
{
    D_01B06330 = D_01B0632C;
}

void gatling_gun_fire_start_task(P8Task *a0)
{
    P8PppMgr *s0;
    float ang;
    P8PObj *s1;
    P8Task *t;

    effect_motion_seq_update(&D_01B05C88);
    if (--a0->arg.value > 0) {
        return;
    }
    s0 = &D_01B06338;
    ang = effect_target_get_yaw(-1);
    s1 = D_01B05CB0;
    particle_mgr_start(s0, s1, 3, 0.12f, 0, 0, 0);
    effect_target_get_pos(-1, s1->trans.f, 0);
    s1->rot.v.y = ang;
    s1->trans.v.y -= 21.6f;
    s1->offset.v.z = -19.2f;
    s1++;

    particle_mgr_start(s0, s1, 3, 0.07f, 0, 0, 0);
    effect_target_get_pos(-1, s1->trans.f, 0);
    s1->rot.v.y = ang;
    s1->trans.v.y -= 19.2f;
    s1->offset.v.x = -8.4f;
    s1->offset.v.z = -10.8f;
    s1++;

    particle_mgr_start(s0, s1, 3, 0.07f, 0, 0, 0);
    effect_target_get_pos(-1, s1->trans.f, 0);
    s1->rot.v.y = ang;
    s1->trans.v.y -= 19.2f;
    s1->offset.v.x = 8.4f;
    s1->offset.v.z = -10.8f;

    s1 = &D_01B06040;
    particle_mgr_start(s0, s1, 0, 0.2f, 0, 0, 0);
    effect_target_get_pos(-1, s1->trans.f, 3);
    s1->rot.v.y = ang;
    s1->trans.v.y -= 1.0f;
    s1->offset.v.z = -19.2f;

    effect_targets_pick_weighted_hits(D_01B06320);
    D_01B06170.idx = 0;
    D_01B06170.wait = func_002EFD78() % 7;
    D_01B06170.count = 8;

    t = effect_task_alloc(gatling_gun_hit_spawner_task);
    t->arg.work = &D_01B06170;
    effect_task_enqueue(t);

    t = effect_task_alloc(gatling_gun_shell_spawn_task);
    t->arg.value = 0x68;
    effect_task_enqueue(t);

    t = effect_task_alloc(gatling_gun_shell_update_task);
    effect_task_enqueue(t);

    a0->top->fn = gatling_gun_wait_end_task;
}

void gatling_gun_wait_end_task(P8Task *a0)
{
    int r0 = effect_motion_seq_update(&D_01B05C88);
    int r1 = particle_mgr_update(&D_01B06338, D_01B0637C);
    int i;

    if (r1 == 1 && r0 == 1) {
        for (i = 0; i < D_01B003B0[1]; i++) {
            MsEffectEndMotion(effect_target_get_chr_id(i), 0);
        }
        a0->arg.value = 3;
        a0->top->fn = effect_task_terminate_after_delay;
    }
}

void gatling_gun_shell_draw(void *a0, u8 a1)
{
    float m0[16];
    float m1[16];
    float m2[16];
    OmdH *h = op_oef2_a_get(&D_01B0B6E0, 4, 0);
    OpMdDrawReq *p;

    effect_copy_screen_camera_mtx(m1, m2);
    sceVu0MulMatrix(m0, m2, a0);
    sceVu0MulMatrix(m0, m1, m0);
    p = mdcRequest(&D_01B061D0);
    p->color.channel[3] = a1;
    p->packet = D_01B06330;
    p->matrix = m0;
    p->secondMatrix = m0;
    D_01B06330 = op1_md_draw(h, p);
}

Particle9313 *gatling_gun_particle_alloc(void)
{
    Particle9313 *p = D_01B06328;
    int i;

    for (i = 0; i < 0x80; i++, p++) {
        if (p->active == 0) {
            return p;
        }
    }
    return 0;
}

void gatling_gun_shell_spawn_task(P8Task *a0)
{
    float m[16];
    float v[4];
    float rot[4];
    Particle9313 *p;

    if (--a0->arg.value <= 0) {
        effect_task_free(a0);
        return;
    }
    p = gatling_gun_particle_alloc();
    if (p == 0) {
        return;
    }
    p->rot[0] = 0.0f;
    p->rot[1] = effect_target_get_yaw(-1);
    p->rot[2] = 0.0f;
    p->rot[3] = 0.0f;
    p->rvel[0] = op_random(0.1f);
    p->rvel[1] = op_random(0.1f);
    p->rvel[2] = op_random(0.1f);
    p->rvel[3] = 0.0f;

    effect_target_get_pos(-1, p->pos, 0);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    v[0] = 2.4f;
    v[1] = 0.0f;
    v[2] = -9.6f;
    v[3] = 1.0f;
    vec3_add_rotated_offset(rot, p->pos, v);

    p->pos[1] -= 22.0f;
    {
        float ry = rot[1] + op_random(0.15f);
        if (ry > 3.1415927f) {
            ry -= 6.2831855f;
        } else if (ry < -3.1415927f) {
            ry += 6.2831855f;
        }
        rot[1] = ry;
    }

    v[0] = op_random(0.15f) + 3.6f;
    v[2] = 0.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, rot[1]);
    sceVu0ApplyMatrix(v, m, v);

    p->vel[0] = v[0];
    p->vel[1] = -op_random_p(1.0f);
    p->vel[2] = v[2];
    p->vel[3] = 0.0f;
    p->grav = 0.0f;
    p->gacc = 0.2f;
    p->floorY = 0.0f;
    p->drag = 0.85f;
    p->bounce = 0.6f;
    p->jitter = op_random_p(2.0f);
    p->active = 0x14;
    p->state = 0;
}

static inline void wrap_angle(float *dst, float delta)
{
    float r = *dst + delta;
    if (r > 3.1415927f) {
        r -= 6.2831855f;
    } else if (r < -3.1415927f) {
        r += 6.2831855f;
    }
    *dst = r;
}

void gatling_gun_shell_update_task(P8Task *task)
{
    float base[16];
    float mat[16];
    Particle9313 *p = D_01B06328;
    int max_life = 0x14;
    int i;
    float *mat3;

    sceVu0UnitMatrix(base);
    mat3 = &mat[12];
    base[10] = 0.4f;
    base[5] = 0.4f;
    base[0] = 0.4f;
    for (i = 0x7F; i >= 0; i--, p++) {
        u8 alpha;
        if (p->active == 0) {
            continue;
        }
        if (p->state == 1) {
            p->active--;
            alpha = (p->active << 7) / max_life;
        } else {
            alpha = 0x80;
        }
        wrap_angle(&p->rot[0], p->rvel[0]);
        wrap_angle(&p->rot[1], p->rvel[1]);
        wrap_angle(&p->rot[2], p->rvel[2]);

        {
            float vy = p->vel[1];
            float g = p->grav + p->gacc;
            float nvy = vy + g;
            p->grav = g;
            p->pos[0] += p->vel[0];
            p->pos[1] += nvy;
            p->pos[2] += p->vel[2];
            p->vel[0] *= p->drag;
            p->vel[2] *= p->drag;
            if (p->pos[1] >= p->floorY) {
                if (vy != 0.0f && nvy != 0.0f) {
                    double d0 = p->pos[1] - p->floorY;
                    double d1;
                    float t;
                    if (d0 < 0.0) d0 = -d0;
                    d1 = nvy;
                    if (d1 < 0.0) d1 = -d1;
                    t = (float)(1.0 - (d0 / d1));
                    p->pos[0] -= p->vel[0] * t;
                    p->pos[2] -= p->vel[2] * t;
                }
                p->pos[1] = p->floorY;
                {
                    double dj = p->jitter;
                    if (dj < 0.0) dj = -dj;
                    if (dj > 0.01) {
                        p->vel[0] += op_random(p->jitter);
                        p->vel[2] += op_random(p->jitter);
                        p->jitter *= 0.5f;
                    }
                }
                p->rvel[0] = op_random(0.47123894f);
                p->rvel[1] = op_random(0.47123894f);
                p->rvel[2] = op_random(0.47123894f);
                p->vel[1] = -nvy * p->bounce;
                {
                    double dv = p->vel[1];
                    if (dv < 0.0) dv = -dv;
                    if (dv < (double)p->gacc) {
                        p->vel[0] *= 0.5f;
                        p->vel[2] *= 0.5f;
                        p->vel[1] = 0.0f;
                        p->gacc = 0.0f;
                    }
                    p->grav = 0.0f;
                    p->state = 1;
                }
            }
        }

        sceVu0RotMatrixX(mat, base, p->rot[0]);
        sceVu0RotMatrixY(mat, mat, p->rot[1]);
        sceVu0RotMatrixZ(mat, mat, p->rot[2]);
        OVL_COPY_VEC_A3_IN3(mat3, p->pos, mat);
        gatling_gun_shell_draw(mat, alpha);
    }
}

void gatling_gun_hit_spawner_task(P8Task *a0)
{
    Spawner9313 *sp = a0->arg.work;
    s8 id;
    P8PObj *s0;

    if (sp->wait > 0) {
        sp->wait--;
        return;
    }
    if (sp->count == 0) {
        effect_task_free(a0);
        return;
    }
    id = D_01B06320[sp->idx];
    {
        P8PObj *r = particle_obj_pool_alloc();
        if (r != 0) {
            s0 = r;
            particle_mgr_start(&D_01B06338, s0, 1, 0.2f, 0, 0, particle_apply_damage);
            effect_target_get_pos(id, s0->trans.f, 1);
            s0->rot.v.y = effect_target_get_yaw(id);
            s0->param.chr = effect_target_get_chr_id(id);
        }
        r = particle_obj_pool_alloc();
        if (r != 0) {
            s0 = r;
            particle_mgr_start(&D_01B06338, s0, 2, 0.15f, 2, 0, 0);
            effect_target_get_pos(id, s0->trans.f, 3);
            s0->rot.v.y = effect_target_get_yaw(id);
            s0->trans.v.y -= 1.0f;
        }
    }
    sp->idx++;
    sp->wait = (func_002EFD78() % 7) + 7;
    sp->count--;
}
