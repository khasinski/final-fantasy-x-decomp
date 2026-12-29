struct Oef2Hdr;
#include "scene.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

extern int g_caster_id;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_chr_draw[];
extern EgoIVec g_slash_part_rots[8];
extern EgoChr g_monster1_ego_chr;
extern EgoVec g_targets_center_pos;
extern EgoVec g_slash_part_vecs[8];
extern EgoFloat4 g_monster1_ground_pos_vec;
extern EgoStdMat g_slash_part_mats[8];
extern EgoNdPart g_slash_parts[8];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

static __inline__ void call_chr_play_motion(EgoChr *chr, s32 motion)
{
    struct { EgoChr *chr; s32 motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion_thunk(&m);
}

typedef struct {
    EgoChr *chr;
    int done;
} EgoChrMotionCheck;

static __inline__ void call_chr_get_center_pos(EgoChr *chr, EgoFloat4 *out)
{
    EgoChrQuery m;
    m.chr = chr;
    m.out = out;
    EgoChr_get_center_pos_thunk(&m);
}

static __inline__ void call_chr_start_motion_move(EgoChr *chr, s32 motion, EgoFloat4 *pos, float speed)
{
    struct { EgoChr *chr; s32 motion; EgoFloat4 *pos; float speed; } m;
    m.chr = chr;
    m.motion = motion;
    m.pos = pos;
    m.speed = speed;
    EgoChr_start_motion_move_thunk(&m);
}

static __inline__ void call_chr_face_pos(EgoChr *chr, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.pos = pos;
    EgoChr_face_pos_thunk(&m);
}

static __inline__ void call_chr_get_yaw16_to_pos(EgoChr *chr, EgoInt4 *out, EgoFloat4 *pos)
{
    struct { EgoChr *chr; EgoInt4 *out; EgoFloat4 *pos; } m;
    m.chr = chr;
    m.out = out;
    m.pos = pos;
    EgoChr_get_yaw16_to_pos_thunk(&m);
}

static __inline__ void call_chr_draw_mark_done(void *p)
{
    void *m = p;
    EgoChrDraw_mark_done(&m);
}

void double_reaper_slash_task(EgoTaskCall *call)
{
    DoubleReaperSlashWork *state = call->context;

loop_1:
    switch (state->state) {
    case 0x0:
        ego_chr_init(&g_monster1_ego_chr, &g_scene_root, 0x14, 0);
        state->counter2C = 0;
        state->state = 0x3C;
        break;

    case 0x3C:
        if (state->counter2C >= 0x1E) {
            state->state = 0x3D;
        }
        break;

    case 0x3D: {
        EgoChr *reaper = &g_monster1_ego_chr;
        EgoVec *centerPos = &g_targets_center_pos;
        call_chr_play_motion(reaper, 0x68);
        call_chr_face_pos(reaper, &centerPos->v);
        state->state++;
        break;
    }

    case 0x3E: {
        EgoChrMotionCheck check;
        check.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            state->state = 0xA;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0xA: {
        EgoVec *centerPos = &g_targets_center_pos;
        call_chr_start_motion_move(&g_monster1_ego_chr, 0xB0, &centerPos->v, 50.0f);
        state->state++;
        break;
    }

    case 0xB: {
        EgoChrMotionCheck check;
        check.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            state->state = 0x14;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x14:
        call_chr_play_motion(&g_monster1_ego_chr, 0xB1);
        state->counter2C = 0;
        state->state++;
        break;

    case 0x15:
        if (state->counter2C >= 5) {
            EgoVec *pos = g_slash_part_vecs;
            EgoNdPart *part = g_slash_parts;
            EgoStdMat *mat = g_slash_part_mats;
            EgoIVec *rot = g_slash_part_rots;
            EgoChr *reaper = &g_monster1_ego_chr;
            EgoVec *scale;
            s32 idx;

            ego_vec_init(pos, &g_scene_root);
            scale = pos + 1;
            ego_chr_get_ground_pos(reaper, &pos->v);
            pos->v.w = 1.0f;
            pos->v.y -= 0.1f;

            ego_ivec_init(rot, &g_scene_root);
            ego_chr_get_yaw16(reaper, &rot->v);
            rot->v.y += 0x8000;

            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 2.0f;

            ego_std_mat_init(mat, &g_scene_root, &g_root_mat, pos, rot, scale);
            scale = pos + 5;
            pos += 2;
            rot++;

            mat->order = 1;
            ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 3);
            mat++;
            part++;

            for (idx = 0; idx < state->count; idx++) {
                ego_ivec_init(rot, &g_scene_root);
                call_chr_get_yaw16_to_pos(state->nodes[idx], &rot->v, &g_monster1_ground_pos_vec);

                ego_vec_init(pos, &g_scene_root);
                call_chr_get_center_pos(state->nodes[idx], &pos->v);
                pos->v.y += 10.0f;

                ego_vec_init(scale, &g_scene_root);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = 1.5f;

                ego_std_mat_init(mat, &g_scene_root, &g_root_mat, pos, rot, scale);
                pos++;
                rot++;
                scale++;

                mat->order = 1;
                ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 2);
                mat++;
                part++;
            }

            MsSetDamage(g_caster_id, -5, 2);
            for (idx = 0; idx < state->count; idx++) {
                EgoChr *node = state->nodes[idx];
                node->flags &= ~0x100;
                MsDamageSetMotion(node->id, 0xF, 1);
            }
            state->state++;
        }
        break;

    case 0x16: {
        EgoChrMotionCheck check;
        check.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            state->state = 0x1E;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x1E: {
        EgoChr *reaper = &g_monster1_ego_chr;
        EgoFloat4 vec;
        ego_chr_get_btl_pos(reaper, &vec);
        call_chr_start_motion_move(reaper, 0xB2, &vec, 0.0f);
        state->state++;
        break;
    }

    case 0x1F: {
        EgoChrMotionCheck check;
        check.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            call_chr_play_motion(&g_monster1_ego_chr, 0xB3);
            state->state++;
        }
        break;
    }

    case 0x20: {
        EgoChrMotionCheck check;
        check.chr = &g_monster1_ego_chr;
        EgoChr_check_motion_thunk(&check);
        if (check.done != 0) {
            state->state = 0x2710;
            goto loop_1; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 0x2710:
        call_chr_draw_mark_done(g_chr_draw);
        ego_chr_detach(&g_monster1_ego_chr);
        ego_chr_restore(&g_monster1_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    state->counter2C++;
}
