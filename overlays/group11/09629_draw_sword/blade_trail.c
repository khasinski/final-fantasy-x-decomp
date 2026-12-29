/* Group 11 effect 09629 (Draws Sword): the trail that the tip of the blade leaves. The motion of joint 250 spawns
 * sprites; each has a frame of an animation, a fixed rotation and a velocity with a downward acceleration. */
#include "blade_work.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

extern void *g_ego_packet_ptr;        /* GS packet */
extern float g_ego_camera_mtx[4][4], g_ego_screen_mtx[4][4];    /* view, projection */
extern float eff_sin_t[4096];
extern void EgoChr_get_bone_mtx(void *);

static __inline__ void clear_frame(SpriteFrameCursor *cursor)
{
    cursor->frame = 0;
    cursor->timer = 0;
}

void draws_sword_blade_trail_task(EgoTaskCall *call)
{
    float mat[4][4];
    float screen[4][4];
    EgoFloat4 tip;
    EgoFloat4 offset;
    EgoFloat4 turn;             /* x = sine, y = cosine */
    SpriteDraw draw;
    TrailWork *work = call->context;
    int i, end, left;

    ego_chr_get_bone_mtx(work->caster, 250, (EgoFloat4 *)mat);
    offset.x = 0.0f;
    offset.y = 10.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    sceVu0ApplyMatrix(&tip, mat, &offset);

again:
    switch (work->state) {
    case 0:
        work->timer = 242;
        work->state = 1;
        /* fallthrough */
    case 1:
        if (work->timer <= 0) {
            work->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        left = (MsRnd() & 3) + 5;
        i = work->count;
        end = i + left;
        if (end <= TRAIL_SPRITES) {
            /* mat[0] is the way of the tip per sprite, mat[1] the place of this sprite on it. */
            sceVu0SubVector(mat[0], &work->previous, &tip);
            sceVu0ScaleVector(mat[0], mat[0], 1.0f / left);
            work->count += left;
            for (; i < end; i++, left--) {
                float spread;

                clear_frame(&work->frames[i]);
                spread = frnd() - 0.99f;
                work->frames[i].timer = MsRnd();
                work->velocity[i].x = offset.x * spread * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                work->velocity[i].y = offset.y * spread * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                work->velocity[i].z = offset.z * spread * ((frnd() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                work->velocity[i].w = (spread * 0.75f + 0.15f) * 1.6f * 0.5f;
                sceVu0ScaleVector(mat[1], mat[0], (float)left);
                sceVu0AddVector(&work->position[i], &tip, mat[1]);
                work->angle[i] = work->frames[i].timer;
                work->position[i].w = 1.0f;
            }
        }
        /* fallthrough */
    case 11:
        draw.field18 = 0;
        draw.flags = 0x80;
        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        draw.matrix = draw.secondMatrix = screen;
        draw.packedParams = 0;
        draw.packet = g_ego_packet_ptr;
        draw.color = 0x80808000;
        for (i = 0; i < work->count; i++) {
            sceVu0ApplyMatrix(mat[3], g_ego_camera_mtx, &work->position[i]);
            mat[0][0] = mat[1][1] = mat[2][2] = work->velocity[i].w;
            turn.x = eff_sin_t[work->angle[i] >> 4];
            turn.y = eff_sin_t[((work->angle[i] + 0x4000) >> 4) & 0xFFF];
            OVL_ROTATE_XY(mat, &turn);
            sceVu0MulMatrix(screen, g_ego_screen_mtx, mat);
            step_sprite_animation(&work->frames[i], work->animation, &draw, 0);
            work->position[i].x += work->velocity[i].x;
            work->position[i].y += work->velocity[i].y;
            work->position[i].z += work->velocity[i].z;
            work->velocity[i].y += 0.03f;
        }
        g_ego_packet_ptr = draw.packet;
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        work->state = 20000;
        break;
    }
    sceVu0CopyVector(&work->previous, &tip);
    work->timer--;
}
