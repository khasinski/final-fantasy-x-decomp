#include "ego_objects.h"
#include "ovl_resident.h"

/* Scene in which the fiend appears. */
typedef struct SpawnScene {
    EgoTask task;
    u32 phase;                  /* 0x18 */
    u8 pad1C[0x0C];
    int timer;                  /* 0x28 */
} SpawnScene;

typedef struct {
    u8 pad00[0x54];
    void *p54;
    void *p58;
    u8 pad5C[0x08];
    u32 w64;
} Obj930;

extern struct Oef2Hdr *g_500;
extern EgoIVec g_690;           /* default rotation */
extern EgoStdMat g_6c0;         /* world */
extern EgoNode g_8e8;           /* parent of the transforms */
extern EgoNode g_908;           /* parent of the drawn objects */
extern Obj930 g_930;
extern EgoChr g_29a0;
extern EgoVec g_2a40[2];        /* position and scale */
extern EgoStdMat g_2aa0;
extern EgoNdPart g_2bf0;
extern ModelLight g_2cf0;
extern struct HeapMgr g_e8d0;
extern EgoPartRes *g_e8fc;

extern void EgoChr_play_motion(void *);
extern void EgoAncBld_init_source(void *);
extern void EgoChr_check_motion(void *);

static __inline__ void ego_chr_play_motion(EgoChr *chr, int motion)
{
    struct { EgoChr *chr; int motion; } m;
    m.chr = chr;
    m.motion = motion;
    EgoChr_play_motion(&m);
}

static __inline__ int ego_chr_check_motion(EgoChr *chr)
{
    struct { EgoChr *chr; int result; } m;
    m.chr = chr;
    EgoChr_check_motion(&m);
    return m.result;
}

static __inline__ void anc_bld_init_source(Obj930 *anchor, EgoNode *parent, void *a2, u16 a3, u16 a4, EgoChr *chr)
{
    struct { Obj930 *anchor; EgoNode *parent; void *a2; u16 a3; u16 a4; EgoChr *chr; } m;
    m.anchor = anchor;
    m.parent = parent;
    m.a2 = a2;
    m.a3 = a3;
    m.a4 = a4;
    m.chr = chr;
    EgoAncBld_init_source(&m);
}

void spherimorph_spawn_scene_task(EgoTaskCall *call)
{
    SpawnScene *scene = call->context;

top:
    switch (scene->phase) {
    case 0:
        {
            EgoChr *chr = &g_29a0;
            ego_bg_val_init(&g_2cf0, &g_908);
            ego_chr_init(chr, &g_8e8, 20, 1);
        }
        scene->phase = 10;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        {
            EgoChr *chr = &g_29a0;
            g_2cf0.factors[0] = g_2cf0.factors[1] = g_2cf0.factors[2] = g_2cf0.factors[3] = 0.5f;
            g_2cf0.color[0] = g_2cf0.color[1] = g_2cf0.color[2] = 0.5f;
            ego_bg_val_start_fade(&g_2cf0, 0, 0.01f);
            ego_chr_play_motion(chr, 0x10791000);
        }
        scene->phase++;
        scene->timer = 0;
        break;

    case 11:
        if (scene->timer < 30) {
            break;
        }
        {
            EgoVec *position = &g_2a40[0];
            EgoVec *scale = &g_2a40[1];
            EgoStdMat *transform = &g_2aa0;
            EgoNdPart *part = &g_2bf0;
            ego_vec_init(position, &g_8e8);
            ego_chr_get_ground_pos(&g_29a0, &position->v);
            position->v.y -= 5.0f;
            position->v.w = 1.0f;

            ego_vec_init(scale, &g_8e8);
            scale->v.z = scale->v.y = scale->v.x = 1.0f;
            scale->v.w = 0.5f;
            ego_std_mat_init(transform, &g_8e8, &g_6c0, position, &g_690, scale);
            ego_part_init(part, &g_908, transform, g_e8fc, &g_e8d0, 0);
        }
        scene->phase = 20;
        scene->timer = 0;
        goto top; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        if (scene->timer < 150) {
            break;
        }
        {
            Obj930 *anchor = &g_930;
            EgoChr *chr = &g_29a0;
            anc_bld_init_source(anchor, &g_908, 0, 0, 0, chr);
            anchor->p54 = op_oef2_a_get(g_500, 9, 0);
            anchor->p58 = op_oef2_a_get(g_500, 9, 0);
        }
        scene->phase++;
        scene->timer = 0;
        break;

    case 21:
        if (scene->timer < 90) {
            break;
        }
        g_2cf0.factors[0] = g_2cf0.factors[1] = g_2cf0.factors[2] = g_2cf0.factors[3] = 1.0f;
        g_2cf0.color[0] = g_2cf0.color[1] = g_2cf0.color[2] = 1.0f;
        ego_bg_val_start_fade_with_threshold(&g_2cf0, 0, 0.01f, 1.0f);
        g_930.w64 = 1;
        scene->phase++;
        break;

    case 22:
        if (ego_chr_check_motion(&g_29a0) != 0) {
            scene->phase = 10000;
        }
        break;

    case 10000:
        ego_chr_restore(&g_29a0);
        ego_task_unlink(call->task);
        break;
    }

    scene->timer++;
}
