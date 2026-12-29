/* Effect 09313 (Gatling Gun): the caster fires at its targets while the screen is darker than normal. The firing
 * starts after 85 frames with particles in front of the caster, and one small shell model per frame flies out
 * sideways, bounces on the ground and fades. Eight hits follow at random intervals of 8 to 14 frames, each on the
 * next entry of a weighted random target list; each hit applies damage to that one target. */
#include "shared/math/effect_interpolation.h"
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/draw/mdc_draw.h"
#include "ffx/model_draw.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/battle/effect_api.h"
/* Shell.state */
enum { SHELL_FLYING, SHELL_FADING };

/* An ejected shell */
typedef struct Shell {
    float rotation[4];  /* 0x00 */
    float spin[4];      /* 0x10 added to rotation */
    float position[4];  /* 0x20 */
    float velocity[4];  /* 0x30 */
    float fallSpeed;    /* 0x40 */
    float gravity;      /* 0x44 added to fallSpeed */
    float ground;       /* 0x48 height of the ground */
    float drag;         /* 0x4C */
    float bounce;       /* 0x50 share of the speed that a bounce keeps */
    float scatter;      /* 0x54 random change of the direction at a bounce */
    int life;           /* 0x58 frames left once it fades, 0: free slot */
    int state;          /* 0x5C */
} Shell;

typedef struct HitSequence {
    int next;           /* 0x00 index into g_hit_target_indices */
    int wait;           /* 0x04 frames until the next hit */
    int remaining;      /* 0x08 */
} HitSequence;

extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shell_packet_buf;
extern u8 *g_shell_packet_ptr;
extern Shell *g_shell_particles;
extern P8PppMgr g_particle_mgr;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern u8 g_particle_prop_ops[];
extern P8Fade g_screen_fades[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern OverlayDraw g_shell_draw_req;
extern P8PObj g_muzzle_flash_particles[3];
extern P8PObj g_caster_ground_particle;
extern s8 g_hit_target_indices[];
extern HitSequence g_hit_spawner;
extern P8Targets g_targets;


void gatling_gun_shell_draw_init(void);
void gatling_gun_packet_reset_task(P8Task *task);
void gatling_gun_fire_start_task(P8Task *task);
void gatling_gun_wait_end_task(P8Task *task);
void gatling_gun_shell_draw(void *matrix, u8 alpha);
Shell *gatling_gun_particle_alloc(void);
void gatling_gun_shell_spawn_task(P8Task *task);
void gatling_gun_shell_update_task(P8Task *task);
void gatling_gun_hit_spawner_task(P8Task *task);

int gatling_gun_scene_init(void)
{
    u8 *base = g_work_mem;
    P8PppMgr *particles = &g_particle_mgr;
    int i;
    P8Task *t;

    g_ppp_packet_buf = base + 0x40000;
    g_shell_packet_buf = base + 0x140000;
    g_shell_particles = (Shell *)(base + 0x165000);
    g_particle_heap_buf = base;
    particles->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(particles, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    effect_screen_fade_gray_start(g_screen_fades, 1.0f, 0.75f, 0x10, 0);
    effect_screen_fade_gray_start(g_screen_fades + 1, 0.75f, 1.0f, 0x10, 0xBD);
    effect_set_map_color_mod(1);
    gatling_gun_shell_draw_init();
    for (i = 0x7F; i >= 0; i--) {
        g_shell_particles[i].life = 0;
    }
    particle_obj_pool_init(base + 0x160000, 0x40);
    effect_sound_follower_start(&g_caster_sound_follower, &g_effect_oef2_data, g_caster_sound_cmds, 1);
    g_caster_sound_follower.target = -1;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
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
    OverlayDraw *p = &g_shell_draw_req;

    p->flags = 0x80;
    p->packetStart = Sg_PacketGetPtr();
    p->alphaFix = 0x80;
    p->red = 0x80;
    p->green = 0x80;
    p->blue = 0x80;
    p->alpha = 0x80;
    p->alphaMode = 0x44;
    p->depthBias = 9;
    p->unused0A = 0;
    p->textureOffset = 0;
    p->paletteOffset = 0;
    p->u = 0;
    p->v = 0;
    p->specularRed = 0;
    p->specularGreen = 0;
    p->specularBlue = 0;
    p->specularAlpha = 0;
    p->matrix = 0;
    mdcRequest(p)->packet = 0;
    mdcRequest(p)->geometry.points = 0;
    mdcRequest(p)->geometry.normals = 0;
    p->otIndex = 0;
    mdcRequest(p)->secondMatrix = 0;
    mdcRequest(p)->unused48 = 0;
}

void gatling_gun_packet_reset_task(P8Task *task)
{
    g_shell_packet_ptr = g_shell_packet_buf;
}

void gatling_gun_fire_start_task(P8Task *task)
{
    P8PppMgr *particles;
    float yaw;
    P8PObj *flash;
    P8Task *t;

    effect_motion_seq_update(&g_caster_motion_seq);
    if (--task->arg.value > 0) {
        return;
    }
    particles = &g_particle_mgr;
    yaw = effect_target_get_yaw(-1);
    flash = g_muzzle_flash_particles;
    particle_mgr_start(particles, flash, 3, 0.12f, 0, 0, 0);
    effect_target_get_pos(-1, flash->trans.f, 0);
    flash->rot.v.y = yaw;
    flash->trans.v.y -= 21.6f;
    flash->offset.v.z = -19.2f;
    flash++;

    particle_mgr_start(particles, flash, 3, 0.07f, 0, 0, 0);
    effect_target_get_pos(-1, flash->trans.f, 0);
    flash->rot.v.y = yaw;
    flash->trans.v.y -= 19.2f;
    flash->offset.v.x = -8.4f;
    flash->offset.v.z = -10.8f;
    flash++;

    particle_mgr_start(particles, flash, 3, 0.07f, 0, 0, 0);
    effect_target_get_pos(-1, flash->trans.f, 0);
    flash->rot.v.y = yaw;
    flash->trans.v.y -= 19.2f;
    flash->offset.v.x = 8.4f;
    flash->offset.v.z = -10.8f;

    flash = &g_caster_ground_particle;
    particle_mgr_start(particles, flash, 0, 0.2f, 0, 0, 0);
    effect_target_get_pos(-1, flash->trans.f, 3);
    flash->rot.v.y = yaw;
    flash->trans.v.y -= 1.0f;
    flash->offset.v.z = -19.2f;

    effect_targets_pick_weighted_hits(g_hit_target_indices);
    g_hit_spawner.next = 0;
    g_hit_spawner.wait = rand() % 7;
    g_hit_spawner.remaining = 8;

    t = effect_task_alloc(gatling_gun_hit_spawner_task);
    t->arg.work = &g_hit_spawner;
    effect_task_enqueue(t);

    t = effect_task_alloc(gatling_gun_shell_spawn_task);
    t->arg.value = 0x68;
    effect_task_enqueue(t);

    t = effect_task_alloc(gatling_gun_shell_update_task);
    effect_task_enqueue(t);

    task->top->fn = gatling_gun_wait_end_task;
}

void gatling_gun_wait_end_task(P8Task *task)
{
    int motionDone = effect_motion_seq_update(&g_caster_motion_seq);
    int particlesDone = particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf);
    int i;

    if (particlesDone == 1 && motionDone == 1) {
        for (i = 0; i < g_targets.count; i++) {
            MsEffectEndMotion(effect_target_get_chr_id(i), 0);
        }
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}

void gatling_gun_shell_draw(void *matrix, u8 alpha)
{
    float drawMatrix[16];
    float screenMatrix[16];
    float cameraMatrix[16];
    OmdH *mesh = op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_MODELS, 0);
    OpMdDrawReq *request;

    effect_copy_screen_camera_mtx(screenMatrix, cameraMatrix);
    sceVu0MulMatrix(drawMatrix, cameraMatrix, matrix);
    sceVu0MulMatrix(drawMatrix, screenMatrix, drawMatrix);
    request = mdcRequest(&g_shell_draw_req);
    request->color.channel[3] = alpha;
    request->packet = g_shell_packet_ptr;
    request->matrix = drawMatrix;
    request->secondMatrix = drawMatrix;
    g_shell_packet_ptr = op1_md_draw(mesh, request);
}

Shell *gatling_gun_particle_alloc(void)
{
    Shell *p = g_shell_particles;
    int i;

    for (i = 0; i < 0x80; i++, p++) {
        if (p->life == 0) {
            return p;
        }
    }
    return 0;
}

void gatling_gun_shell_spawn_task(P8Task *task)
{
    float m[16];
    float v[4];
    float rot[4];
    Shell *p;

    if (--task->arg.value <= 0) {
        effect_task_free(task);
        return;
    }
    p = gatling_gun_particle_alloc();
    if (p == 0) {
        return;
    }
    p->rotation[0] = 0.0f;
    p->rotation[1] = effect_target_get_yaw(-1);
    p->rotation[2] = 0.0f;
    p->rotation[3] = 0.0f;
    p->spin[0] = op_random(0.1f);
    p->spin[1] = op_random(0.1f);
    p->spin[2] = op_random(0.1f);
    p->spin[3] = 0.0f;

    effect_target_get_pos(-1, p->position, 0);
    rot[0] = 0.0f;
    rot[1] = effect_target_get_yaw(-1);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    v[0] = 2.4f;
    v[1] = 0.0f;
    v[2] = -9.6f;
    v[3] = 1.0f;
    vec3_add_rotated_offset(rot, p->position, v);

    p->position[1] -= 22.0f;
    rot[1] = wrapped_angle(rot[1] + op_random(0.15f));

    v[0] = op_random(0.15f) + 3.6f;
    v[2] = 0.0f;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, rot[1]);
    sceVu0ApplyMatrix(v, m, v);

    p->velocity[0] = v[0];
    p->velocity[1] = -op_random_p(1.0f);
    p->velocity[2] = v[2];
    p->velocity[3] = 0.0f;
    p->fallSpeed = 0.0f;
    p->gravity = 0.2f;
    p->ground = 0.0f;
    p->drag = 0.85f;
    p->bounce = 0.6f;
    p->scatter = op_random_p(2.0f);
    p->life = 0x14;
    p->state = SHELL_FLYING;
}

void gatling_gun_shell_update_task(P8Task *task)
{
    float base[16];
    float mat[16];
    Shell *p = g_shell_particles;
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
        if (p->life == 0) {
            continue;
        }
        if (p->state == SHELL_FADING) {
            p->life--;
            alpha = (p->life << 7) / max_life;
        } else {
            alpha = 0x80;
        }
        wrap_angle(&p->rotation[0], p->spin[0]);
        wrap_angle(&p->rotation[1], p->spin[1]);
        wrap_angle(&p->rotation[2], p->spin[2]);

        {
            float vy = p->velocity[1];
            float g = p->fallSpeed + p->gravity;
            float nvy = vy + g;
            p->fallSpeed = g;
            p->position[0] += p->velocity[0];
            p->position[1] += nvy;
            p->position[2] += p->velocity[2];
            p->velocity[0] *= p->drag;
            p->velocity[2] *= p->drag;
            if (p->position[1] >= p->ground) {
                if (vy != 0.0f && nvy != 0.0f) {
                    double d0 = p->position[1] - p->ground;
                    double d1;
                    float t;
                    if (d0 < 0.0) d0 = -d0;
                    d1 = nvy;
                    if (d1 < 0.0) d1 = -d1;
                    t = (float)(1.0 - (d0 / d1));
                    p->position[0] -= p->velocity[0] * t;
                    p->position[2] -= p->velocity[2] * t;
                }
                p->position[1] = p->ground;
                {
                    double dj = p->scatter;
                    if (dj < 0.0) dj = -dj;
                    if (dj > 0.01) {
                        p->velocity[0] += op_random(p->scatter);
                        p->velocity[2] += op_random(p->scatter);
                        p->scatter *= 0.5f;
                    }
                }
                p->spin[0] = op_random(0.47123894f);
                p->spin[1] = op_random(0.47123894f);
                p->spin[2] = op_random(0.47123894f);
                p->velocity[1] = -nvy * p->bounce;
                {
                    double dv = p->velocity[1];
                    if (dv < 0.0) dv = -dv;
                    if (dv < (double)p->gravity) {
                        p->velocity[0] *= 0.5f;
                        p->velocity[2] *= 0.5f;
                        p->velocity[1] = 0.0f;
                        p->gravity = 0.0f;
                    }
                    p->fallSpeed = 0.0f;
                    p->state = SHELL_FADING;
                }
            }
        }

        sceVu0RotMatrixX(mat, base, p->rotation[0]);
        sceVu0RotMatrixY(mat, mat, p->rotation[1]);
        sceVu0RotMatrixZ(mat, mat, p->rotation[2]);
        OVL_COPY_VEC_A3_IN3(mat3, p->position, mat);
        gatling_gun_shell_draw(mat, alpha);
    }
}

void gatling_gun_hit_spawner_task(P8Task *task)
{
    HitSequence *hits = task->arg.work;
    s8 target;
    P8PObj *particle;

    if (hits->wait > 0) {
        hits->wait--;
        return;
    }
    if (hits->remaining == 0) {
        effect_task_free(task);
        return;
    }
    target = g_hit_target_indices[hits->next];
    {
        P8PObj *allocated = particle_obj_pool_alloc();
        if (allocated != 0) {
            particle = allocated;
            particle_mgr_start(&g_particle_mgr, particle, 1, 0.2f, 0, 0, particle_apply_damage);
            effect_target_get_pos(target, particle->trans.f, 1);
            particle->rot.v.y = effect_target_get_yaw(target);
            particle->param.chr = effect_target_get_chr_id(target);
        }
        allocated = particle_obj_pool_alloc();
        if (allocated != 0) {
            particle = allocated;
            particle_mgr_start(&g_particle_mgr, particle, 2, 0.15f, 2, 0, 0);
            effect_target_get_pos(target, particle->trans.f, 3);
            particle->rot.v.y = effect_target_get_yaw(target);
            particle->trans.v.y -= 1.0f;
        }
    }
    hits->next++;
    hits->wait = (rand() % 7) + 7;
    hits->remaining--;
}
