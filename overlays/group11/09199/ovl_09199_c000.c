struct Oef2Hdr;
#include "ego_init.h"
#include "p8_particle_setup.h"
#include "../../particle_tracker.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../blur_node.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_controller_state.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 w28;   /* 0x28 */
    s32 w2C;   /* 0x2C */
} ObjC000;

typedef struct {
    EgoVec node;
    float translation[4];
    EgoStdMat *source;
    u8 pad44[0x0C];
} SceneTrans;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850;
extern s32 D_01B00854;
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B00904;
extern EgoVec D_01B00A20;
extern EgoVec D_01B00A50;
extern EgoStdMat D_01B00AB0;
extern EgoNode D_01B00CF0;
extern EgoNode D_01B00D30;
struct Pool;
extern struct Pool D_01B00D70;
extern struct Pool D_01B01FD0;
extern ParticleNode D_01B05120;
extern ParticleNode D_01B05180;
extern LinkedEffectNode D_01B051E0[2];
extern ParticleTracker D_01B05280;
extern ParticleTracker D_01B052C0;
extern u8 D_01B05440[];
extern EgoBoneMat D_01B06BD0;
extern ModelLight D_01B06D30;
extern EgoVec D_01B06DF0;
extern BlurNode D_01B06E30;
extern ColorTransition D_01B06F30;
extern EgoChr D_01B06FF0;
extern EgoChr D_01B07090;
extern SceneTrans D_01B07130[2];
extern EgoVec D_01B07270[9];
extern EgoIVec D_01B07750;
extern EgoStdMat D_01B077B0[6];
extern EgoNdPart D_01B08CB0[6];
extern EgoSe D_01B09AB0[5];
extern SceneControllerState D_01B09BC8;
extern SceneControllerState D_01B09DC0;
extern SceneControllerState D_01B09DF8;
extern SceneControllerState D_01B09E40;
extern struct HeapMgr D_01B1C130;
extern EgoPartRes *D_01B1C15C;

extern s32 MsGetSummonerNum(s32);

extern void thors_hammer_arcs_start(void *, void *, void *, void *, void *, void *);
extern void EgoThLine_init(void *);
extern void func_01B0DCA0(void *);
extern void EgoThLine_detach(void *);
extern void EgoGrpPos_init(void *);
extern void EgoThCst_init(void *);
extern void func_01B0F8B8(void *);
extern void func_01B0FAA0(void *);
extern void EgoThTgt_init(void *);
extern void func_01B0FB78(void *);
extern void EgoThTgt_detach(void *);
extern void EgdBlur2_init(void *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void ego_color_scalar_fade_start(void *);
extern void EgoFlash_init(void *);
extern void EgoFlash_start_fade(void *);
extern void EgoFlash_start_fade_and_detach(void *);
extern void func_01B11618(void *);
extern void func_01B11BC0(void *);
extern void func_01B11CC8(void *);
extern void func_01B148C0(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B15A48(void *);
extern void func_01B16DE8(void *);
extern void func_01B16E90(void *);

static __inline__ void call_bgval_init(ModelLight *obj, EgoNode *parent)
{
    struct { ModelLight *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    func_01B148C0(&m);
}

static __inline__ void call_bgval_start_fade(ModelLight *obj, s32 mode, float rate)
{
    struct { ModelLight *obj; s32 mode; float rate; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    EgoBgVal_start_fade(&m);
}

static __inline__ void call_bgval_start_fade_thresh(ModelLight *obj, s32 mode, float rate, float thresh)
{
    struct { ModelLight *obj; s32 mode; float rate; float thresh; } m;
    m.obj = obj;
    m.mode = mode;
    m.rate = rate;
    m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void call_grp_pos_init(EgoVec *obj, EgoNode *parent, void *src)
{
    struct { EgoVec *obj; EgoNode *parent; void *src; } m;
    m.obj = obj;
    m.parent = parent;
    m.src = src;
    EgoGrpPos_init(&m);
}

static __inline__ void call_scene_trans_init(SceneTrans *obj, EgoNode *parent, EgoStdMat *source)
{
    struct { SceneTrans *obj; EgoNode *parent; EgoStdMat *source; } m;
    m.obj = obj;
    m.parent = parent;
    m.source = source;
    func_01B15A48(&m);
}

static __inline__ void call_thtgt_init(LinkedEffectNode *node, EgoNode *parent, void *source, LinkedEffectNode *link)
{
    struct { LinkedEffectNode *node; EgoNode *parent; void *source; LinkedEffectNode *link; } m;
    m.node = node;
    m.parent = parent;
    m.source = source;
    m.link = link;
    EgoThTgt_init(&m);
}

static __inline__ void call_thcst_init(ParticleNode *node, EgoNode *parent, LinkedEffectNode *p4C, SceneTrans *p44,
                                       struct Pool *pool, void *p40, EgoBoneMat *p48)
{
    struct {
        ParticleNode *node;
        EgoNode *parent;
        LinkedEffectNode *p4C;
        SceneTrans *p44;
        struct Pool *pool;
        void *p40;
        EgoBoneMat *p48;
    } m;
    m.node = node;
    m.parent = parent;
    m.p4C = p4C;
    m.p44 = p44;
    m.pool = pool;
    m.p40 = p40;
    m.p48 = p48;
    EgoThCst_init(&m);
}

static __inline__ void call_thline_init(ParticleTracker *node, EgoNode *parent, ParticleNode *particle)
{
    struct { ParticleTracker *node; EgoNode *parent; ParticleNode *particle; } m;
    m.node = node;
    m.parent = parent;
    m.particle = particle;
    EgoThLine_init(&m);
}

static __inline__ void call_bone_pos(EgoChr *obj, s32 bone, float *pos)
{
    struct { EgoChr *obj; s32 bone; float *pos; } m;
    m.obj = obj;
    m.bone = bone;
    m.pos = pos;
    func_01B11618(&m);
}

static __inline__ void call_flash_init(ColorTransition *obj, EgoNode *parent)
{
    struct { ColorTransition *obj; EgoNode *parent; } m;
    m.obj = obj;
    m.parent = parent;
    EgoFlash_init(&m);
}

static __inline__ void call_flash_start_fade(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade(&m);
}

static __inline__ void call_flash_start_fade_detach(ColorTransition *obj, float step, s32 reps)
{
    struct { ColorTransition *obj; float step; s32 reps; } m;
    m.obj = obj;
    m.step = step;
    m.reps = reps;
    EgoFlash_start_fade_and_detach(&m);
}

static __inline__ void call_blur_init(BlurNode *obj, EgoNode *parent, EgoVec *pos, EgoStdMat *transform)
{
    struct { BlurNode *obj; EgoNode *parent; EgoVec *pos; EgoStdMat *transform; } m;
    m.obj = obj;
    m.parent = parent;
    m.pos = pos;
    m.transform = transform;
    EgdBlur2_init(&m);
}

static __inline__ void call_blur_fade_start(BlurNode *obj, s32 mode, float colorRate, float scalarRate)
{
    struct { BlurNode *obj; s32 mode; float colorRate; float scalarRate; } m;
    m.obj = obj;
    m.mode = mode;
    m.colorRate = colorRate;
    m.scalarRate = scalarRate;
    ego_color_scalar_fade_start(&m);
}

static __inline__ void call_16e90(EgoStdMat *p) { EgoStdMat *m = p; func_01B16E90(&m); }
static __inline__ void call_16de8(EgoStdMat *p) { EgoStdMat *m = p; func_01B16DE8(&m); }
static __inline__ void call_103a8(BlurNode *p) { BlurNode *m = p; func_01B103A8(&m); }
static __inline__ void call_fdd8(BlurNode *p) { BlurNode *m = p; func_01B0FDD8(&m); }
static __inline__ void call_thline_detach(ParticleTracker *p) { ParticleTracker *m = p; EgoThLine_detach(&m); }
static __inline__ void call_dca0(ParticleTracker *p) { ParticleTracker *m = p; func_01B0DCA0(&m); }
static __inline__ void call_faa0(ParticleNode *p) { ParticleNode *m = p; func_01B0FAA0(&m); }
static __inline__ void call_f8b8(ParticleNode *p) { ParticleNode *m = p; func_01B0F8B8(&m); }
static __inline__ void call_thtgt_detach(LinkedEffectNode *p) { LinkedEffectNode *m = p; EgoThTgt_detach(&m); }
static __inline__ void call_fb78(LinkedEffectNode *p) { LinkedEffectNode *m = p; func_01B0FB78(&m); }
static __inline__ void call_11cc8(EgoChr *p) { EgoChr *m = p; func_01B11CC8(&m); }
static __inline__ void call_11bc0(EgoChr *p) { EgoChr *m = p; func_01B11BC0(&m); }

void ixion_thors_hammer_scene_task(EgoTaskCall *arg)
{
    u8 pad00[0x50];
    EgoVec *center = &D_01B07270[4];
    EgoVec *p73c0 = center + 3;
    ModelLight *p6d30 = &D_01B06D30;
    BlurNode *p6e30 = &D_01B06E30;
    ColorTransition *p6f30 = &D_01B06F30;
    EgoIVec *rotationBase = &D_01B07750;
    EgoBoneMat *p6bd0 = &D_01B06BD0;
    EgoChr *p7090 = &D_01B07090;
    SceneTrans *p7130 = &D_01B07130[0];
    SceneTrans *p7180 = &D_01B07130[1];
    ParticleTracker *p5280 = &D_01B05280;
    EgoVec *p7270 = center - 4;
    EgoVec *p72a0 = &D_01B07270[1];
    EgoVec *p72d0 = &D_01B07270[2];
    EgoVec *p7300 = &D_01B07270[3];
    EgoVec *p7360 = &D_01B07270[5];
    EgoVec *p7390 = &D_01B07270[6];
    EgoVec *p73f0 = &D_01B07270[8];
    EgoStdMat *p77b0 = &D_01B077B0[0];
    EgoStdMat *p7900 = &D_01B077B0[1];
    EgoNdPart *p8cb0 = &D_01B08CB0[0];
    EgoNdPart *p8db0 = &D_01B08CB0[1];
    EgoStdMat *p7ba0 = &D_01B077B0[3];
    EgoStdMat *p7cf0 = &D_01B077B0[4];
    ParticleNode *p5120 = &D_01B05120;
    ParticleNode *p5180 = &D_01B05180;
    LinkedEffectNode *p51e0 = &D_01B051E0[0];
    LinkedEffectNode *p5230 = &D_01B051E0[1];
    ParticleTracker *p52c0 = &D_01B052C0;
    EgoChr *p6ff0 = &D_01B06FF0;
    EgoStdMat *p7a50 = &D_01B077B0[2];
    EgoStdMat *p7e40 = &D_01B077B0[5];
    EgoNdPart *p8eb0 = &D_01B08CB0[2];
    EgoNdPart *p8fb0 = &D_01B08CB0[3];
    EgoNdPart *p90b0 = &D_01B08CB0[4];
    EgoNdPart *p91b0 = &D_01B08CB0[5];
    u8 *p5440 = D_01B05440;
    u8 *p860 = D_01B00860;
    u8 *p8b0 = D_01B008B0;
    struct Pool *pool70 = &D_01B00D70;
    struct Pool *pool1fd0 = &D_01B01FD0;
    EgoVec *p6df0 = &D_01B06DF0;
    ObjC000 *s7 = arg->context;

retry:
    switch (s7->state) {
    case 0:
        if (MsGetSummonerNum(D_01B00904) == 0xFF) {
            ego_chr_init(p6ff0, &D_01B00CF0, 1, 0);
        } else {
            ego_chr_init(p6ff0, &D_01B00CF0, MsGetSummonerNum(D_01B00904), 0);
        }
        call_bgval_init(p6d30, &D_01B00D30);
        p6d30->factors[3] = 0.3f;
        p6d30->factors[2] = 0.3f;
        p6d30->factors[1] = 0.3f;
        p6d30->factors[0] = 0.3f;
        p6d30->color[2] = 0.3f;
        p6d30->color[1] = 0.3f;
        p6d30->color[0] = 0.3f;
        call_bgval_start_fade(p6d30, 0, 0.02f);

        call_grp_pos_init(p6df0, &D_01B00CF0, p5440);
        ego_bone_mat_init(p6bd0, &D_01B00CF0, &D_01B00A20, rotationBase, &D_01B00A50);
        p6bd0->chr = p7090->chr;
        p6bd0->bone = 114;

        call_scene_trans_init(p7130, &D_01B00CF0, &p6bd0->base);
        p7130->translation[0] = -0.05f;
        p7130->translation[1] = 3.8f;
        p7130->translation[2] = -0.1f;

        call_scene_trans_init(p7180, &D_01B00CF0, &p6bd0->base);
        p7180->translation[0] = -0.55f;
        p7180->translation[1] = 15.0f;
        p7180->translation[2] = -0.1f;

        call_thtgt_init(p51e0, &D_01B00CF0, p6df0, 0);
        call_thtgt_init(p5230, &D_01B00CF0, p7180, p51e0);

        KeThResHd_Init(pool70, 1, 96);
        KeThResHd_Init(pool1fd0, 4, 64);

        call_thcst_init(p5120, &D_01B00D30, p5230, p7130, pool70, p860, p6bd0);
        call_thcst_init(p5180, &D_01B00D30, p5230, p7130, pool1fd0, p8b0, p6bd0);

        call_thline_init(p5280, &D_01B00D30, p5120);
        call_thline_init(p52c0, &D_01B00D30, p5120);

        thors_hammer_arcs_start(&D_01B09DF8, p5120, p5180, p51e0, p5230, p5280);

        ego_se_init(&D_01B09AB0[0], &D_01B00CF0, &D_01B00AB0, center, D_01B00848, 0);
        ego_se_start(&D_01B09AB0[0], 0);

        D_01B09DC0.state = 10;
        s7->state = 10;
        s7->w2C = 0;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10:
        if (s7->w2C >= 15) {
            TkSetVibrateStream(7, 0, op_oef2_a_get(D_01B00848, 5, 0));
            s7->state++;
        }
        break;

    case 11:
        if (s7->w2C >= 25) {
            ego_vec_init(p7270, &D_01B00CF0);
            p7270->v.x = 1.0f;
            p7270->v.y = 1.0f;
            p7270->v.z = 1.0f;
            p7270->v.w = 0.08000000566244125f;
            ego_std_mat_init(p77b0, &D_01B00CF0, &D_01B00AB0, &p7130->node, rotationBase, p7270);
            ego_part_init(p8cb0, &D_01B00D30, p77b0, D_01B1C15C, &D_01B1C130, 5);
            s7->state++;
        }
        break;

    case 12:
        if (s7->w2C >= 53) {
            ego_vec_init(p73c0, &D_01B00CF0);
            p73c0->v.x = 1.0f;
            p73c0->v.y = 1.0f;
            p73c0->v.z = 1.0f;
            p73c0->v.w = 0.05f;
            ego_vec_init(p7390, &D_01B00CF0);
            call_bone_pos(p7090, D_01B00854, &p7390->v.x);
            p7390->v.w = 1.0f;
            ego_std_mat_init(p7cf0, &D_01B00CF0, &D_01B00AB0, p7390, rotationBase, p73c0);
            ego_part_init(p90b0, &D_01B00D30, p7cf0, D_01B1C15C, &D_01B1C130, 8);
            s7->state++;
        }
        break;

    case 13:
        if (s7->w2C >= 54) {
            ego_vec_init(p7360, &D_01B00CF0);
            call_bone_pos(p7090, D_01B00850, &p7360->v.x);
            p7360->v.w = 1.0f;
            ego_std_mat_init(p7ba0, &D_01B00CF0, &D_01B00AB0, p7360, rotationBase, p73c0);
            ego_part_init(p8fb0, &D_01B00D30, p7ba0, D_01B1C15C, &D_01B1C130, 8);
            s7->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        s7->w2C = 0;
        s7->state = 21;
        /* fallthrough */
    case 21:
        if (s7->w2C >= 15) {
            D_01B09E40.state = 150;
            s7->state++;
        }
        break;

    case 22:
        if (s7->w2C >= 20) {
            ego_vec_init(p72a0, &D_01B00CF0);
            p72a0->v.x = 1.0f;
            p72a0->v.y = 1.0f;
            p72a0->v.z = 1.0f;
            p72a0->v.w = 0.03f;
            ego_std_mat_init(p7900, &D_01B00CF0, &D_01B00AB0, &p7130->node, rotationBase, p72a0);
            ego_part_init(p8db0, &D_01B00D30, p7900, D_01B1C15C, &D_01B1C130, 7);
            s7->w2C = 0;
            s7->state++;
        }
        break;

    case 23:
        if (s7->w2C >= 30) {
            s7->state++;
        }
        break;

    case 24:
        if (s7->w2C >= 73) {
            s7->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        s7->state = 31;
        s7->w2C = 0;
        /* fallthrough */
    case 31:
        if (s7->w2C >= 5) {
            D_01B09DC0.state = 30;
            s7->w2C = 0;
            s7->state++;
        }
        break;

    case 32:
        if (s7->w2C >= 9) {
            call_flash_init(p6f30, &D_01B00D30);
            p6f30->current.b = 255.0f;
            p6f30->current.a = 128.0f;
            p6f30->current.g = 255.0f;
            p6f30->current.r = 255.0f;
            p6f30->target.b = 255.0f;
            p6f30->target.g = 255.0f;
            p6f30->target.r = 255.0f;
            p6f30->target.a = 0.0f;
            call_flash_start_fade(p6f30, 1.0f / 24.0f, 1);

            ego_vec_init(p72d0, &D_01B00CF0);
            sceVu0CopyVector(&p72d0->v, &p7130->node.v);

            ego_vec_init(p7300, &D_01B00CF0);
            p7300->v.x = 1.0f;
            p7300->v.y = 1.0f;
            p7300->v.z = 1.0f;
            p7300->v.w = 0.048f;
            ego_std_mat_init(p7a50, &D_01B00CF0, &D_01B00AB0, &p7130->node, rotationBase, p7300);
            ego_part_init(p8eb0, &D_01B00D30, p7a50, D_01B1C15C, &D_01B1C130, 2);

            p73c0->v.x = 1.0f;
            p73c0->v.y = 1.0f;
            p73c0->v.z = 1.0f;
            p73c0->v.w = 0.4f;
            p7ba0->n0 = &p7130->node;
            ego_part_stop(p8fb0);
            ego_part_init(p8fb0, &D_01B00D30, p7ba0, D_01B1C15C, &D_01B1C130, 9);

            ego_se_init(&D_01B09AB0[1], &D_01B00CF0, &D_01B00AB0, &p7130->node, D_01B00848, 1);
            ego_se_start(&D_01B09AB0[1], 0);
            D_01B09DF8.state = 10;
            s7->w2C = 0;
            s7->state++;
        }
        break;

    case 33:
        if (s7->w2C >= 15) {
            s7->state = 40;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 40:
        ego_vec_init(p73f0, &D_01B00CF0);
        p73f0->v.x = 1.0f;
        p73f0->v.y = 1.0f;
        p73f0->v.z = 1.0f;
        p73f0->v.w = 0.12f;
        ego_std_mat_init(p7e40, &D_01B00CF0, &D_01B00AB0, p6df0, rotationBase, p73f0);
        ego_part_init(p91b0, &D_01B00D30, p7e40, D_01B1C15C, &D_01B1C130, 3);
        D_01B09BC8.state = 30;
        s7->w2C = 0;
        s7->state++;
        break;

    case 41:
        if (s7->w2C >= 30) {
            D_01B09E40.state = 200;
            D_01B09BC8.state = 10;
            s7->state++;
        }
        break;

    case 42:
        if (s7->w2C >= 50) {
            D_01B09DC0.state = 50;
            s7->state++;
        }
        break;

    case 43:
        if (s7->w2C >= 70) {
            D_01B09E40.state = 180;
            s7->w2C = 0;
            s7->state++;
        }
        break;

    case 44:
        if (s7->w2C >= 120) {
            s7->state = 50;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 50:
        s7->state = 51;
        /* fallthrough */
    case 51:
        TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00848, 5, 0));
        D_01B09E40.state = 410;
        p7270->v.x = 1.0f;
        p7270->v.y = 1.0f;
        p7270->v.z = 1.0f;
        p7270->v.w = 0.0385f;
        ego_part_stop(p8cb0);
        ego_part_init(p8cb0, &D_01B00D30, p77b0, D_01B1C15C, &D_01B1C130, 4);
        ego_se_init(&D_01B09AB0[2], &D_01B00CF0, &D_01B00AB0, &p7130->node, D_01B00848, 2);
        ego_se_start(&D_01B09AB0[2], 0);
        s7->w2C = 0;
        s7->state++;
        break;

    case 52:
        if (p7300->v.w > 0.03f) {
            p7300->v.w -= 0.001f;
        }
        if (s7->w2C >= 67) {
            D_01B09DC0.state = 60;
            D_01B09DF8.state = 30;
            D_01B09E40.state = 400;
            p73c0->v.x = 1.0f;
            p73c0->v.y = 1.0f;
            p73c0->v.z = 1.0f;
            p73c0->v.w = 0.044999998062849045f;
            p7cf0->n0 = (EgoVec *)p5280;
            ego_part_stop(p90b0);
            ego_part_init(p90b0, &D_01B00D30, p7cf0, D_01B1C15C, &D_01B1C130, 6);
            ego_se_init(&D_01B09AB0[4], &D_01B00CF0, &D_01B00AB0, (EgoVec *)p5280, D_01B00848, 5);
            ego_se_start(&D_01B09AB0[4], 0);
            s7->state++;
        }
        break;

    case 53:
        if (p5280->flags & 1) {
            ego_part_free(p90b0);
            ego_part_stop(p90b0);
            call_16e90(p7cf0);
            call_16de8(p7cf0);
            s7->state = 60;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 60:
        s7->state = 61;
        /* fallthrough */
    case 61:
        p73c0->v.x = 1.0f;
        p73c0->v.y = 1.0f;
        p73c0->v.z = 1.0f;
        p73c0->v.w = 0.28f;
        sceVu0CopyVector(&p7360->v, p5280->position);
        p7ba0->n0 = p7360;
        ego_part_stop(p8fb0);
        ego_part_init(p8fb0, &D_01B00D30, p7ba0, D_01B1C15C, &D_01B1C130, 0);
        ego_se_init(&D_01B09AB0[3], &D_01B00CF0, p7ba0, &D_01B00A20, D_01B00848, 3);
        ego_se_start(&D_01B09AB0[3], 0);
        s7->w2C = 0;
        s7->state++;
        break;

    case 62:
        if (s7->w2C >= 8) {
            call_blur_init(p6e30, &D_01B00D30, p7360, &D_01B00AB0);
            p6e30->fade.currentColor[2] = 64.0f;
            p6e30->fade.currentColor[1] = 64.0f;
            p6e30->fade.currentColor[0] = 64.0f;
            p6e30->fade.currentColor[3] = 0.0f;
            p6e30->fade.targetColor[2] = 128.0f;
            p6e30->fade.targetColor[1] = 128.0f;
            p6e30->fade.targetColor[0] = 128.0f;
            p6e30->fade.targetColor[3] = 64.0f;
            p6e30->fade.currentScalar = 1.0f;
            p6e30->fade.targetScalar = 0.9f;
            call_blur_fade_start(p6e30, 0, 1.0f / 29.0f, 1.0f / 29.0f);
            s7->w2C = 0;
            s7->state++;
        }
        /* fallthrough */
    case 63:
        if (s7->w2C >= 30) {
            p6f30->current.b = 255.0f;
            p6f30->target.a = 128.0f;
            p6f30->current.g = 255.0f;
            p6f30->current.r = 255.0f;
            p6f30->current.a = 0.0f;
            p6f30->target.b = 255.0f;
            p6f30->target.g = 255.0f;
            p6f30->target.r = 255.0f;
            call_flash_start_fade_detach(p6f30, 1.0f / 30.0f, 1);
            s7->state++;
        }
        break;

    case 64:
        if (s7->w2C >= 58) {
            s7->state = 70;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 70:
        D_01B09BC8.state = 20;
        D_01B09E40.state = 700;
        s7->w2C = 0;
        s7->state++;
        break;

    case 71:
        if (s7->w2C > 0) {
            call_103a8(p6e30);
            call_fdd8(p6e30);
            ego_part_free(p91b0);
            ego_part_stop(p91b0);
            ego_part_free(p8fb0);
            ego_part_stop(p8fb0);
            call_thline_detach(p5280);
            call_dca0(p5280);
            call_thline_detach(p52c0);
            call_dca0(p52c0);
            call_faa0(p5120);
            call_f8b8(p5120);
            call_faa0(p5180);
            call_f8b8(p5180);
            call_thtgt_detach(p51e0);
            call_fb78(p51e0);
            call_thtgt_detach(p5230);
            call_fb78(p5230);
            s7->state++;
        }
        break;

    case 72:
        if (s7->w2C >= 2) {
            p6f30->current.b = 255.0f;
            p6f30->current.a = 128.0f;
            p6f30->current.g = 255.0f;
            p6f30->current.r = 255.0f;
            p6f30->target.b = 255.0f;
            p6f30->target.g = 255.0f;
            p6f30->target.r = 255.0f;
            p6f30->target.a = 0.0f;
            call_flash_start_fade_detach(p6f30, 0.1f, 1);
            s7->state++;
        }
        break;

    case 73:
        if (s7->w2C >= 90) {
            s7->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        D_01B09DC0.state = 10000;
        D_01B09BC8.state = 10000;
        D_01B09DF8.state = 10000;
        D_01B09E40.state = 10000;
        p6d30->factors[3] = 1.0f;
        p6d30->factors[2] = 1.0f;
        p6d30->factors[1] = 1.0f;
        p6d30->factors[0] = 1.0f;
        p6d30->color[2] = 1.0f;
        p6d30->color[1] = 1.0f;
        p6d30->color[0] = 1.0f;
        call_bgval_start_fade_thresh(p6d30, 0, 0.1f, 1.0f);
        call_11cc8(p6ff0);
        call_11bc0(p6ff0);
        ego_task_unlink(arg->task);
        break;
    }

    s7->w2C++;
    s7->w28++;
}
