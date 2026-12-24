/* Group 11 effect 09689 (death of a boss): the sprites that fly from a body part. */
#include "ego_init.h"
#include "sprite_animation.h"
#include "ovl_resident.h"

#define DEATH_SPRITES 96

typedef struct DeathSprites {
    EgoFloat4 previous;                     /* 0x000 not used here */
    EgoFloat4 position[DEATH_SPRITES];      /* 0x010 */
    EgoFloat4 velocity[DEATH_SPRITES];      /* 0x610 w = size of the sprite */
    s16 angle[DEATH_SPRITES];               /* 0xC10 stored, not used here */
    SpriteFrameCursor frames[DEATH_SPRITES]; /* 0xCD0 */
    ShapeAnimation *animation;              /* 0xE50 */
    EgoTask task;                           /* 0xE54 */
    u32 state;                              /* 0xE6C */
    s32 timer;                              /* 0xE70 */
    s32 count;                              /* 0xE74 spawned so far; the oldest sprites are replaced */
    s32 alpha;                              /* 0xE78 */
    s32 fading;                             /* 0xE7C */
    EgoChr *source;                         /* 0xE80 */
} DeathSprites;

extern void *g_ego_packet_ptr;        /* GS packet */
extern float g_ego_camera_mtx[4][4], g_ego_screen_mtx[4][4];    /* view, projection */

static __inline__ void clear_frame(SpriteFrameCursor *cursor)
{
    cursor->frame = 0;
    cursor->timer = 0;
}

void ego_death_sprite_batch_task(EgoTaskCall *call)
{
    float mat[4][4];
    float screen[4][4];
    float second[4][4];
    EgoFloat4 vector;           /* not used */
    EgoFloat4 offset;
    EgoFloat4 vector2;          /* not used */
    SpriteDraw draw;
    DeathSprites *work = call->context;
    int i, end;
    int slot;                   /* below also the number of sprites to draw */

    ego_chr_get_root_mtx(work->source, (EgoFloat4 *)screen);

loop:
    switch (work->state) {
    case 0:
        work->timer = 20;
        work->state = 1;
        /* fallthrough */
    case 1:
        if (work->timer <= 0) {
            work->alpha = 255;
            work->state = 10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        if (work->alpha <= 0) {
            work->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        i = work->count;
        end = i + 1;
        work->count = end;
        for (; i < end; i++) {
            float spread;

            slot = i % DEATH_SPRITES;
            clear_frame(&work->frames[slot]);
            spread = frnd() - 0.99f;
            work->frames[slot].timer = MsRnd();
            offset.x = (0.5f - (frnd() - 0.99f)) * 8.0f * 1000.0f;
            offset.y = (0.5f - (frnd() - 0.99f)) * 8.0f * 1000.0f;
            offset.z = 0.0f;
            offset.w = 1.0f;
            sceVu0ApplyMatrix(&work->position[slot], screen, &offset);
            work->velocity[slot].x = 0.5f - (frnd() - 0.99f);
            work->velocity[slot].y = 0.5f - (frnd() - 0.99f);
            work->velocity[slot].z = 0.5f - (frnd() - 0.99f);
            work->angle[slot] = work->frames[slot].timer;
            work->velocity[slot].w = (spread * 0.75f + 0.15f) * 1.6f * 0.5f;
        }
        /* fallthrough */
    case 11:
        draw.field18 = 0;
        draw.flags = 0x80;
        draw.matrix = screen;
        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        draw.secondMatrix = second;
        draw.packedParams = 0;
        draw.packet = g_ego_packet_ptr;
        draw.color = 0x00808080;
        ((u8 *)&draw.color)[3] = work->alpha;

        slot = DEATH_SPRITES;
        if (work->count < DEATH_SPRITES)
            slot = work->count;
        for (i = 0; i < slot; i++) {
            sceVu0ApplyMatrix(mat[3], g_ego_camera_mtx, &work->position[i]);
            mat[0][0] = mat[1][1] = mat[2][2] = work->velocity[i].w;
            sceVu0MulMatrix(screen, g_ego_screen_mtx, mat);
            sceVu0CopyMatrix(second, mat);
            second[3][2] -= 20.0f;
            sceVu0MulMatrix(second, g_ego_screen_mtx, second);
            step_sprite_animation(&work->frames[i], work->animation, &draw, 0);
            work->position[i].x += work->velocity[i].x;
            work->position[i].y += work->velocity[i].y;
            work->velocity[i].y -= 0.05f;
        }
        g_ego_packet_ptr = draw.packet;
        if (work->fading != 0) {
            work->alpha -= 4;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        work->state = 20000;
        break;
    }

    work->timer--;
}
