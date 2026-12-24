/* Effect 09115 (Aerospark): the task that directs the scene. It darkens the background, puts particles and a sound on
 * the caster and starts the first of four caster motions. 20 frames later a flash follows, the background brightens
 * again, and aerospark_orbit_streams_task (ovl_09115_01b05698.c) sends two mirrored groups of four particle streams
 * along a curve to the target and deals the damage there. The second motion comes with a burst of sprites. */
/* PAL 0x01B06060 (1880 B): effect script state machine. */
#include "ffx/oef2.h"
#include "ego_objects.h"
#include "script.h"
#include "sprite_emitter.h"

#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1c[0xc];
    s32 frames;
    s32 ticks;
} SceneWork_09115;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ModelLight g_bg_light;
extern EgoAncBld g_sprite_burst;
extern EgoChr g_ego_chrs[2];
extern SceneTranslation g_orbit_start_pos;
extern ColorTransition g_screen_flash;
extern EgoVec g_caster_bone_vecs[3];
extern EgoVec g_orbit_start_part_vecs[2];
extern EgoBoneMat g_caster_bone_mat;
extern EgoStdMat g_caster_part_mats[2];
extern EgoNdPart g_caster_bone_part;
extern EgoNdPart g_orbit_start_part;
extern EgoSe g_caster_bone_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern s32 MsEffectCheckMotion(s32);

static __inline__ void ego_anc_bld_init(EgoAncBld *node, EgoNode *parent, EgoFloat4 *direction)
{
    EgoAncBldInit m;
    m.node = node;
    m.parent = parent;
    m.direction = direction;
    m.storage = 0;
    m.capacity = 0;
    m.stride = 0;
    EgoAncBld_init(&m);
}

static __inline__ void ego_std_mat_init_late(EgoStdMat *mat, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                             EgoIVec *rotation, EgoVec *scale)
{
    struct {
        EgoStdMat *mat;
        EgoNode *parent;
        EgoStdMat *parentMat;
        EgoVec *position;
        EgoIVec *rotation;
        EgoVec *scale;
    } m;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    m.mat = mat;
    EgoStdMat_init(&m);
}

void aerospark_scene_task(EgoTaskCall *task)
{
    SceneWork_09115 *work = task->context;

again:
    switch (work->state) {
    case 0:
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
        ego_chr_init(&g_ego_chrs[0], &g_scene_root, g_caster_id, 0);
        ego_chr_init(&g_ego_chrs[1], &g_scene_root, g_target_ids, 0);
        ego_flash_init(&g_screen_flash, &g_effect_root);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        work->state = 10;
        /* fall through */
    case 10:
    {
        EgoBoneMat *bone = &g_caster_bone_mat;
        EgoChr *caster = &g_ego_chrs[0];
        EgoVec *o0;
        EgoVec *o1;
        EgoVec *o2;
        SceneTranslation *orbitStart;
        EgoStdMat *mat;
        EgoNdPart *part;

        g_bg_light.factors[3] = 0.5f;
        g_bg_light.factors[2] = 0.5f;
        g_bg_light.factors[1] = 0.5f;
        g_bg_light.factors[0] = 0.5f;
        g_bg_light.color[2] = 0.5f;
        g_bg_light.color[1] = 0.5f;
        g_bg_light.color[0] = 0.5f;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);

        o0 = &g_caster_bone_vecs[0];
        ego_vec_init(o0, &g_scene_root);
        o0->v.x = 500.0f;
        o0->v.y = 5000.0f;
        o0->v.z = 0.0f;
        o0->v.w = 1.0f;

        o1 = &g_caster_bone_vecs[1];
        ego_vec_init(o1, &g_scene_root);
        o1->v.w = 0.2f;
        o1->v.x = 1.0f;
        o1->v.y = 1.0f;
        o1->v.z = 1.0f;

        ego_bone_mat_init(bone, &g_scene_root, o0, &g_root_rot, o1);
        bone->chr = caster->chr;
        bone->bone = 0x72;

        ego_se_init(&g_caster_bone_se, &g_scene_root, (EgoStdMat *)bone, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_caster_bone_se, 0);

        orbitStart = &g_orbit_start_pos;
        mat = &g_caster_part_mats[0];
        part = &g_caster_bone_part;
        ego_rt_pos2_init(orbitStart, &g_scene_root, (EgoStdMat *)bone);
        orbitStart->translation[0] = 0.0f;
        orbitStart->translation[1] = 0.0f;
        orbitStart->translation[2] = 0.0f;
        orbitStart->translation[3] = 1.0f;

        o2 = &g_caster_bone_vecs[2];
        ego_vec_init(o2, &g_scene_root);
        o2->v.x = 1.0f;
        o2->v.y = 1.0f;
        o2->v.z = 1.0f;
        o2->v.w = 0.9f;

        ego_std_mat_init(mat, &g_scene_root, &g_root_mat, (EgoVec *)orbitStart, &g_root_rot, o2);
        mat->order = 1;
        ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 6);

        work->ticks = 0;
        work->state++;
        break;
    }
    case 11:
        if (work->ticks >= 40) {
            MsEffectSetMotion(g_caster_id, 0x58);
            work->state = 20;
            work->ticks = 0;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        if (work->ticks >= 20) {
            EgoFloat4 start;
            SceneTranslation *d = &g_orbit_start_pos;

            ({
                EgoChrQuery m;
                EgoChrQuery *q;
                m.chr = &g_ego_chrs[1];
                q = &m;
                /* DEBT(ORDER): keep q live during orbit creation so sp+16 is not CSE-merged across aerospark_orbit_streams_start. */
                __asm__ volatile("" : "+r"(q));
                m.out = &start;
                EgoChr_get_optpos17_thunk(q);
            });
            aerospark_orbit_streams_start(&g_orbit_streams_work, &d->node.v.x, &start.x);

            g_screen_flash.current.a = 64.0f;
            g_screen_flash.current.g = 96.0f;
            g_screen_flash.current.r = 96.0f;
            g_screen_flash.current.b = 200.0f;
            g_screen_flash.target.g = 96.0f;
            g_screen_flash.target.a = 0.0f;
            g_screen_flash.target.r = 96.0f;
            g_screen_flash.target.b = 200.0f;
            ego_flash_start_fade_and_detach(&g_screen_flash, 0.1f, 1);

            {
                EgoVec *e0 = &g_orbit_start_part_vecs[0];
                EgoVec *e1 = &g_orbit_start_part_vecs[1];
                EgoStdMat *mat = &g_caster_part_mats[1];
                EgoNdPart *part = &g_orbit_start_part;

                ego_vec_init(e0, &g_scene_root);
                sceVu0CopyVector(&e0->v.x, &d->node.v.x);
                e0->v.w = 1.0f;

                ego_vec_init(e1, &g_scene_root);
                e1->v.w = 0.1f;
                e1->v.x = 1.0f;
                e1->v.y = 1.0f;
                e1->v.z = 1.0f;

                ego_std_mat_init_late(mat, &g_scene_root, &g_root_mat, e0, &g_root_rot, e1);
                mat->order = 1;
                ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 0);
            }

            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.02f, 1.0f);

            work->state++;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 21:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            EgoFloat4 dir;
            EgoAncBld *burst;

            MsEffectSetMotion(g_caster_id, 0x59);
            burst = &g_sprite_burst;
            ego_chr_get_bone_pos(&g_ego_chrs[0], 0x122, &dir);
            ego_anc_bld_init(burst, &g_effect_root, &dir);
            burst->anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
            burst->anims[1] = op_oef2_a_get(g_effect_oef2, 9, 0);
            work->state = 60;
        }
        break;
    case 60:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0x5A);
            work->state++;
        }
        break;
    case 61:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectSetMotion(g_caster_id, 0x5B);
            work->state = 10000;
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            ego_chr_detach(&g_ego_chrs[0]);
            ego_chr_restore(&g_ego_chrs[0]);
            ego_task_unlink(task->task);
        }
        break;
    }
    work->ticks++;
    work->frames++;
}
