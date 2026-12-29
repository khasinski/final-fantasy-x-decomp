/* Attached particle update at 0x01B04380. Emission samples joint 50, rotates a
 * ten-unit offset by a random Z/Y rotation, and draws particles until both animation
 * batches finish. The emitter state is block-scoped, which numbers its pseudo so that
 * GCSE hoists the ring and spawn addresses in retail's spill-slot order.
 */
#include "shared/ego/node/node_visit.h"
#include "attachment.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/ego/math/mtx_mul.h"

extern void *g_ego_packet_ptr;
extern float g_ego_camera_mtx[16];
extern float g_ego_screen_mtx[16];
extern float eff_sin_t[4096];

extern void EgoRing_reserve(EgoReservation *arg);
extern void EgoNode_detach(EgoNode **arg);

/* 05AB8 forwards this record to 07D88, which requests the joint origin from character->chr. */
typedef struct {
    EgoChr *character;
    int joint;
    P5Vec *out;
} JointPosition;
extern void EgoChr_get_bone_pos_thunk(JointPosition *);

static inline void place(float *pos, float m[4][4], float *offset, P5Vec *origin)
{
    sceVu0ApplyMatrix(pos, m, offset);
    sceVu0AddVector(pos, origin, pos);
    pos[3] = 1.0f;
}

static inline void rotation_zyx(float m[4][4], u32 *angles)
{
    float a[4][4], b[4][4];
    float sn, cs;

    sn = eff_sin_t[(int)angles[2] >> 4];
    cs = eff_sin_t[(int)(angles[2] + 16384) >> 4];
    a[0][0] = cs;
    a[0][1] = sn;
    a[0][2] = 0;
    a[0][3] = 0;
    a[1][0] = -sn;
    a[1][1] = cs;
    a[1][2] = 0;
    a[1][3] = 0;
    a[2][0] = 0;
    a[2][1] = 0;
    a[2][2] = 1;
    a[2][3] = 0;
    a[3][0] = 0;
    a[3][1] = 0;
    a[3][2] = 0;
    a[3][3] = 1;
    sn = eff_sin_t[(angles[1] >> 4) & 4095];
    cs = eff_sin_t[((angles[1] + 16384) >> 4) & 4095];
    b[0][0] = cs;
    b[0][1] = 0;
    b[0][2] = -sn;
    b[0][3] = 0;
    b[1][0] = 0;
    b[1][1] = 1;
    b[1][2] = 0;
    b[1][3] = 0;
    b[2][0] = sn;
    b[2][1] = 0;
    b[2][2] = cs;
    b[2][3] = 0;
    b[3][0] = 0;
    b[3][1] = 0;
    b[3][2] = 0;
    b[3][3] = 1;
    ego_mtx_mul(b, b, a);
    sn = eff_sin_t[(angles[0] >> 4) & 4095];
    cs = eff_sin_t[((angles[0] + 16384) >> 4) & 4095];
    a[0][0] = 1;
    a[0][1] = 0;
    a[0][2] = 0;
    a[0][3] = 0;
    a[1][0] = 0;
    a[1][1] = cs;
    a[1][2] = sn;
    a[1][3] = 0;
    a[2][0] = 0;
    a[2][1] = -sn;
    a[2][2] = cs;
    a[2][3] = 0;
    ego_mtx_mul(m, a, b);
}

/* Screen matrix of a particle, then its growth from 0 to 0.7. */
static inline void project_and_grow(SpriteParticle *particle, float screen[4][4], float world[4][4])
{
    sceVu0MulMatrix(screen, g_ego_screen_mtx, world);
    if (particle->growth < 0.7f) {
        particle->growth += 0.07f;
        if (particle->growth > 1.0f) {
            particle->growth = 0.7f;
        }
    }
}

void EgoAncBld_visit(EgoIter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    EgoReservation spawn;
    SpriteDraw sprite;
    EgoIter child;
    P5Vec origin;
    float offset[4];
    u32 angles[4];
    union {
        JointPosition query;
        float sc[4];
    } work;
    EgoNode *ring;
    s32 segment;
    s32 i;
    s32 random;                    /* last value of MsRnd() */

    EgoVisitChildren(arg);

    if (!(arg->done & 1)) {
        return;
    }

    {
        EgoAncBld *billboards = (EgoAncBld *)arg->cur;
        {
            EgoChr *source = billboards->source;
            child.mark = arg->mark;
            child.cur = (EgoNode *)source;
            source->klass->methods[EGO_NODE_VISIT].visit(&child);
        }

        if (!billboards->finished) {
            float center, amplitude;
            float sizeFactor;

            if (--billboards->cooldown == (u32)-1) {
                random = MsRnd();
                spawn.count = ((random >> 2) & 3) + 2;
                billboards->cooldown = (random & 3) + 1;
                spawn.ring = &billboards->ring;
                EgoRing_reserve(&spawn);
                center = 0.99f;
                amplitude = 0.05f;
                {
                    JointPosition *request = &work.query;
                    request->character = billboards->source;
                    request->joint = 50;
                    request->out = &origin;
                    EgoChr_get_bone_pos_thunk(request);
                }
                sizeFactor = 0.6f;
                sceVu0UnitMatrix(mat);
                offset[2] = 0;
                offset[1] = 0;
                offset[3] = 1;
                angles[0] = 0;
                for (segment = 0; segment < 2; segment++) {
                    SpriteParticle *particle = SpriteSegment(spawn.segments[segment]);

                    for (i = 0; i < (s32)spawn.lengths[segment]; i++, particle++) {
                        float deviation;

                        particle->anim.frame = 0;
                        particle->anim.timer = 0;
                        deviation = frnd() - center;
                        random = MsRnd();
                        particle->anim.timer = random;
                        particle->animationIndex = ((random & 3) == 0);
                        if (particle->animationIndex) {
                            float size = deviation * 0.1f + amplitude;
                            particle->baseScale = (size * amplitude + amplitude) * sizeFactor;
                            particle->c.color = 0x80808080;
                            particle->rot = 0;
                        } else {
                            float size = deviation * 0.75f + 0.15f;
                            particle->baseScale = (size * amplitude + amplitude) * sizeFactor;
                            particle->c.color = 0x80808080;
                            particle->rot = particle->anim.timer;
                        }
                        particle->growth = 0.0f;
                        particle->active = 1;
                        particle->vy = (frnd() - center) * 0.5f;
                        angles[1] = MsRnd();
                        angles[2] = MsRnd() & 0x7fff;

                        rotation_zyx(mat, angles);
                        offset[0] = 10.0f;
                        place(particle->pos, mat, offset, &origin);
                    }
                }
            }
        } else if (billboards->live == 0) {
            ring = &billboards->ring.node;
            EgoNode_detach(&ring);
            return;
        }

        sprite.flags = 0x80;
        sprite.field18 = 0;
        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        sprite.secondMatrix = mtx;
        sprite.matrix = mtx;
        sprite.packedParams = 0;
        sprite.packet = g_ego_packet_ptr;
        billboards->live = 0;

        for (segment = 0; segment < 2; segment++) {
            SpriteParticle *particle = SpriteSegment(billboards->ring.segments[segment]);
            for (i = 0; i < (s32)billboards->ring.lengths[segment]; i++, particle++) {
                if (particle->active) {
                    float scale;
                    u32 angle;

                    sceVu0ApplyMatrix(mat[3], g_ego_camera_mtx, particle->pos);
                    angle = particle->rot;
                    scale = particle->baseScale * particle->growth;
                    mat[2][2] = scale;
                    mat[1][1] = scale;
                    mat[0][0] = scale;
                    work.sc[0] = eff_sin_t[(angle >> 4) & 0xFFF];
                    work.sc[1] = eff_sin_t[((angle + 0x4000) >> 4) & 0xFFF];
                    OVL_ROTATE_XY_SPLIT(mat, work.sc);
                    project_and_grow(particle, mtx, mat);
                    sprite.color = particle->c.color;
                    particle->active = step_sprite_animation(&particle->anim, billboards->anims[particle->animationIndex], &sprite, 0);
                    particle->pos[1] += particle->vy;
                    particle->vy += 0.03f;
                    billboards->live++;
                }
            }
        }

        g_ego_packet_ptr = sprite.packet;
    }
}
