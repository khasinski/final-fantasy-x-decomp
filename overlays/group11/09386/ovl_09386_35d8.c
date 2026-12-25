/* Effect 09386 (Elemental Shift): the scene task, run once per frame. It starts one particle with a sound at bone 1
 * of the caster and lets the colour of the caster change every 15 frames: red, yellow, green, cyan, blue, magenta and
 * back to normal. Init and per-frame update of the effect are in ovl_09386_3b00.c and ovl_09386_3d08.c. */
#include "ego_init.h"
#include "ego_objects.h"

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0x10];
    int timer;
    u8 pad30[0x50];
    EgoVec scale;       /* 0x80 */
    EgoStdMat mat;      /* 0xB0 */
    EgoNdPart particle; /* 0x200 */
} ElementalShiftScene;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_caster_bone_pos;
extern EgoSe g_shift_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void EgoChr_set_shade_color_thunk(void *);

static __inline__ void init_bonepos(EgoVec *obj, EgoNode *parent, sptr chr, int bone) {
    struct { EgoVec *obj; EgoNode *parent; sptr chr; int bone; } m;
    m.obj = obj; m.parent = parent; m.chr = chr; m.bone = bone;
    EgoBonePos_init(&m);
}
static __inline__ void set_chr_color(EgoChr *obj, float r, float g, float b, int frames) {
    struct { EgoChr *obj; float r; float g; float b; int frames; } m;
    m.obj = obj; m.r = r; m.g = g; m.b = b; m.frames = frames;
    EgoChr_set_shade_color_thunk(&m);
}

void elemental_shift_scene_task(EgoTaskCall *call) {
    ElementalShiftScene *st = (ElementalShiftScene *)call->context;

again:
    switch (st->state) {
    case 0: {
        EgoVec *bonePos = &g_caster_bone_pos;
        ego_chr_init(&g_caster_ego_chr, &g_scene_root, g_caster_id, 0);
        init_bonepos(bonePos, &g_scene_root, g_caster_ego_chr.chr, 1);
        st->state = 10;
    }
        /* fallthrough */
    case 10:
        ego_vec_init(&st->scale, &g_scene_root);
        st->scale.v.x = 1.0f;
        st->scale.v.y = 1.0f;
        st->scale.v.z = 1.0f;
        st->scale.v.w = 0.2f;
        ego_std_mat_init(&st->mat, &g_scene_root, &g_root_mat, &g_caster_bone_pos, &g_root_rot, &st->scale);
        ego_part_init(&st->particle, &g_effect_root, &st->mat, g_particle_cfg, &g_particle_heap_mgr, 0);
        ego_se_init(&g_shift_se, &g_scene_root, &g_root_mat, &g_caster_bone_pos, g_effect_oef2, 0);
        ego_se_start(&g_shift_se, 0);
        st->state = 30;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 30:
        set_chr_color(&g_caster_ego_chr, 1.0f, 0.4f, 0.4f, 15);
        st->timer = 0;
        st->state++;
        break;
    case 31:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 1.0f, 1.0f, 0.4f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 32:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 0.4f, 1.0f, 0.4f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 33:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 0.4f, 1.0f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 34:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 0.4f, 0.4f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 35:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 1.0f, 0.4f, 1.0f, 15);
            st->timer = 0;
            st->state++;
        }
        break;
    case 36:
        if (st->timer >= 15) {
            set_chr_color(&g_caster_ego_chr, 1.0f, 1.0f, 1.0f, 15);
            st->state = 10000;
        }
        break;
    case 60:
        if (st->timer >= 0) {
            st->state = 61;
            st->timer = 0;
        }
        break;
    case 61:
        if (st->timer >= 200) {
            st->state = 10000;
        }
        break;
    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    st->timer++;
}
