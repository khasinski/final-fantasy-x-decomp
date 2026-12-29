#include "shared/ego/node/node_visit.h"
#include "anchor_emitter.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
extern void *g_ego_packet_ptr;
extern float g_ego_camera_mtx[16];
extern float g_ego_screen_mtx[16];
extern float eff_sin_t[4096];

extern void EgoAncBld_reserve(EgoReservation *arg);
extern void EgoNode_detach(EgoAncBldAnchor **arg);

void EgoAncBld_visit(EgoIter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    EgoReservation spawn;
    SpriteDraw spr;
    EgoIter originIter;
    EgoIter transformIter;
    float dir[4];
    float sc[4];
    EgoAncBldAnchor *kill_arg;
    EgoAncBldAnchor *anchor;
    s32 k;
    s32 i;

    EgoVisitChildren(arg);

    if (!(arg->done & 1)) {
        return;
    }

    anchor = (EgoAncBldAnchor *)arg->cur;
    originIter.cur = &anchor->origin->node;
    originIter.mark = arg->mark;
    EgoVisitNode(&originIter);

    transformIter.cur = &anchor->transform->node;
    transformIter.mark = arg->mark;
    EgoVisitNode(&transformIter);

    if (anchor->age < 0.4f) {
        spawn.count = ((s32)MsRnd() >> 2 & 3) + 2;
        spawn.ring = &anchor->ring;
        EgoAncBld_reserve(&spawn);

        sceVu0ApplyMatrix(dir, anchor->transform->basis, anchor->direction);
        sceVu0SubVector(dir, dir, anchor->transform->translation);

        for (k = 0; k < 2; k++) {
            SpriteParticle *p = SpriteSegment(spawn.segments[k]);
            for (i = 0; i < (s32)spawn.lengths[k]; i++, p++) {
                float r;
                u32 rnd;
                p->anim.frame = 0;
                p->anim.timer = 0;
                r = frnd() - 0.99f;
                rnd = MsRnd();
                p->anim.timer = rnd;
                p->animationIndex = ((rnd & 3) == 0);
                if (p->animationIndex != 0) {
                    p->baseScale = (r * 0.1f + 0.05f) * 0.5f;
                    p->c.color = 0x80606060;
                    p->rot = 0;
                } else {
                    p->baseScale = 0.2f;
                    p->c.color = 0x80808000;
                    p->rot = p->anim.timer;
                }
                p->growth = 0.0f;
                r = r * 2.0f + 0.2f;
                p->vx = dir[0] * r * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vy = dir[1] * r * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vz = dir[2] * r * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                sceVu0CopyVector(p->pos, anchor->origin->position);
            }
        }
    } else if (anchor->live == 0) {
        kill_arg = anchor;
        EgoNode_detach(&kill_arg);
        return;
    }

    spr.field18 = 0;
    spr.flags = 0x80;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    spr.secondMatrix = mtx;
    spr.matrix = mtx;
    spr.packedParams = 0;
    {
        void *tmp = g_ego_packet_ptr;
        anchor->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = SpriteSegment(anchor->ring.segments[k]);
        for (i = 0; i < (s32)anchor->ring.lengths[k]; i++, p++) {
            if (p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                sceVu0ApplyMatrix(mat[3], g_ego_camera_mtx, p->pos);
                rot = p->rot;
                scale = p->baseScale * p->growth;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
                sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
                OVL_ROTATE_XY(mat, sc);
                sceVu0MulMatrix(mtx, g_ego_screen_mtx, mat);
                if (p->growth < 0.7f) {
                    p->growth += 0.07f;
                    if (p->growth > 1.0f) {
                        p->growth = 0.7f;
                    }
                }
                spr.color = p->c.color;
                step_sprite_animation(&p->anim, anchor->anims[p->animationIndex], &spr, 1);
                p->c.rgba.a -= 4;
                p->pos[0] += p->vx;
                p->pos[1] += p->vy;
                p->pos[2] += p->vz;
                p->vy += 0.03f;
                anchor->live++;
            }
        }
    }

    g_ego_packet_ptr = spr.packet;
    anchor->age += (1.0f / 30.0f);
}
