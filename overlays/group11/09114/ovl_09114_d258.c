#include "ffx/oef2.h"
#include "vu0.h"
#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../blur_node.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
struct Oef2Hdr;

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[4];
    float zStep;      /* 0x20 */
    float yStep;      /* 0x24 */
    u8 pad28[4];
    u32 totalFrames;        /* 0x2C */
    s32 stateFrames;        /* 0x30 */
} ObjD258;

typedef struct {
    void *node;
    ObjD258 *obj;
} ArgD258;

typedef struct {
    SceneCharacterTransform transform;
    u8 pad158[8];
} JointAttachment;

typedef struct {
    u8 pad00[0x10];
    ComponentTransformInit message;
} Msg_component70;
typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
    void *p18;
} Msg_p_09114_d258;
typedef struct {
    void *p0;
    void *p4;
    void *p8;
    s32 wC;
    void *p10;
    s32 w14;
} Msg_pwp;
typedef struct {
    void *p0;
    s32 w4;
    s32 w8;
} Msg_w;
typedef struct {
    void *p0;
    s32 w4;
    void *p8;
} Msg_wp;
typedef struct {
    void *p0;
    u8 b4;
    u8 b5;
} Msg_b;
typedef struct {
    u8 pad00[0x10];
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
} Msg_m70;
typedef struct {
    u8 pad00[0x10];
    ResourceNodeInit message;
} Msg_resource70;
typedef struct {
    u8 pad00[0x10];
    CharacterNodeInit characterInit;
} Msg_m70c;
typedef struct {
    u8 pad00[0x10];
    void *p0;
    s32 w4;
} Msg_m70w1;
typedef struct {
    u8 pad00[0x10];
    void *p0;
    u8 b4;
} Msg_m70b;

/* Component constructor arguments for the P6 transform hierarchy. */
typedef struct {
    ComponentTransformNode *object;
    EgoNode *parent;
    ComponentTransformNode *componentData;
    EgoVec *position;
    EgoIVec *rotation;
    EgoVec *scale;
} EgoTransformCommand;

/* DEBT(ORDER): Taking the address of a command member preserves the EE
 * store order when filling overlapping records in the same workspace. */
typedef union {
    TransformNodeInit joint;
    SceneTranslationInit translation;
    ComponentTransformInit component;
    EgoTransformCommand transform;
    Msg_component70 component70;
    P5Args character;
    CharacterNodeInit characterInit;
    Msg_p_09114_d258 p;
    AnimationNodeInit particle;
    ResourceNodeInit resource;
    ResourceCountdown countdown;
    Msg_pwp pwp;
    EgoAncBldDirectionalInit emitter;
    Msg_w w;
    Msg_wp wp;
    ColorTransitionMessage color;
    LightFadeWithThreshold lightThreshold;
    LightFadeSetup light;
    ModelLightInit lightInit;
    ColorAndScalarFade colorFade;
    BlurNodeInit blur;
    Msg_b b;
    Msg_m70 m70;
    Msg_resource70 resource70;
    Msg_m70c m70c;
    Msg_m70w1 m70w1;
    Msg_m70b m70b;
} Msg60;

extern s32 g_start_state;
extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_arc_path_params[];
extern u8 g_debris_particle_callbacks[];
extern s32 g_caster_part_bones[];
extern s32 g_caster_id;
extern u8 g_root_pos[];
extern u8 g_root_pos_vec[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_rot[];
extern ComponentTransformNode g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoVec g_target_org_pos;
extern u8 g_arc_path_pool[];
extern BlurNode g_target_blur;
extern u8 g_caster_chr_draw[];
typedef struct {
    u8 pad00[0x30];
    float values[4];
    SceneTranslation *source;
    u8 pad44[0x0C];
} PositionLink;

typedef struct {
    u8 pad00[0x34];
    u8 flags34;
    u8 pad35[0x17];
    PositionLink *position;
    u8 pad50[4];
    u8 flags54;
    u8 pad55[0x0B];
} PositionLinkOwner;

extern PositionLinkOwner g_weapon_arc;
extern PositionLink g_arc_targets[2];
extern u8 g_weapon_optpos[];
typedef struct {
    u8 pad00[0x30];
    float position[4];
    u8 pad40[4];
    float progress;
    float step;
} PositionTransition;

extern PositionTransition g_moving_part_pos;
extern JointAttachment g_bone_mats[2];
extern ModelLight g_bg_light;
extern ColorTransition g_scene_flash;
extern EgoChr g_target_ego_chr;
extern EgoChr g_caster_ego_chr;
extern SceneTranslation g_arc_waypoint_pos;
extern SceneTranslation g_offset_positions[4];
extern EgoVec g_scene_vecs[18];
extern EgoIVec g_scene_rots[];
extern EgoIVec g_debris_part_rot;
extern EgoIVec g_target_reverse_rot;
extern EgoIVec g_caster_rot;
extern ComponentTransformNode g_scene_mats[12];
extern AnimationNode g_weapon_part;
extern AnimationNode g_target_offset_part;
extern ComponentTransformNode g_debris_part_mat;
extern ComponentTransformNode g_weapon_part_mat;
extern AnimationNode g_scene_parts[9];
extern EgoAncBldDirectional g_sprite_burst;
extern ResourceNode g_scene_ses[6];

extern SceneControllerState g_camera_task; /* Updated by ixion_summon_camera_task. */
extern AnimationPrograms *g_particle_cfg;
extern AnimationPrograms *D_01B1EB7C_c62b __asm__("g_particle_cfg");

extern void Ch_MotionSetHokan(struct Chr *, int);
extern struct Chr *MsGetWeaponHandle(int, int);
extern s32 MsEffectCheckMotion(s32);
extern void op_et_bindeff(struct Chr *);
extern int op_oef2_tex_clut_cue_check(s32);

extern void EgoChrDraw_init_simple(void *);
extern void EgoChrDraw_free(void *);
extern void EgoChrDraw_detach(void *);
extern void EgoAncBld_init_directional(EgoAncBldDirectionalInit *);
extern void EgoThCst_init(void *);
extern void EgoThCst_free(void *);
extern void EgoThCst_detach(void *);
extern void EgoThTgt_init(void *);
extern void EgoMoveVec_init(void *);
extern void EgoThTgt_clear_active(void *);
extern void EgdBlur2_init(BlurNodeInit *);
extern void EgdBlur2_free(void *);
extern void ego_color_scalar_fade_start(ColorAndScalarFade *);
extern void EgoFlash_start_fade(ColorTransitionMessage *);
extern void EgoFlash_start_fade_and_detach(ColorTransitionMessage *);
extern void EgoChr_get_scale_thunk(void *);
extern void EgoChr_set_draw_en_effect_thunk(void *);
extern void EgoChr_set_draw_situation_thunk(void *);
extern void EgoChr_set_hide_thunk(void *);
extern void EgoChr_get_bone_pos_thunk(void *);
extern void EgoChr_set_pos_thunk(P5Args *);
extern void EgoChr_play_motion_thunk(void *);
extern void EgoChr_get_pos_thunk(void *);
extern void EgoChr_get_center_pos_thunk(void *);
extern void EgoChr_get_btl_pos_thunk(P5Args *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoChr_init(CharacterNodeInit *);
extern void EgoChr_restore_thunk(void *);
extern void EgoChr_detach_thunk(void *);
extern void EgoBgVal_init(ModelLightInit *);
extern void EgoBgVal_start_fade(LightFadeSetup *);
extern void EgoBgVal_start_fade_with_threshold(LightFadeWithThreshold *);
extern void EgoOptpos_init(void *);
extern void EgoRtPos2_init(SceneTranslationInit *);
extern void EgoStdMat_init(ComponentTransformInit *);
extern void EgoBoneMat_init(TransformNodeInit *);
extern void EgoSe_start_thunk(ResourceCountdown *);
extern void EgoSe_init(ResourceNodeInit *);
extern void EgoNdPart_set_delay_thunk(void *);
extern void EgoNdPart_set_active_thunk(void *);
extern void EgoNdPart_init(AnimationNodeInit *);
extern void EgoNdPart_stop_thunk(void *);
extern void EgoNdPart_free(void *);

/* DEBT(ORDER): Alias g_scene_mats for state 62 transform 11 so GCC does not fold it from p5600 + 8. */
extern ComponentTransformNode D_01B05210_c62[] __asm__("g_scene_mats");
extern ComponentTransformNode D_01B05210_g05[] __asm__("g_scene_mats");
/* DEBT(FAKE): Separate aliases for g_scene_rots in case 52 so ee-gcc rematerializes all three loads. */
extern EgoIVec D_01B05120_c52y __asm__("g_scene_rots");
extern EgoIVec D_01B05120_c52z __asm__("g_scene_rots");

extern EgoIVec D_01B05150_c52 __asm__("g_debris_part_rot");
extern EgoVec D_01B04DC0_c52[] __asm__("g_scene_vecs");
extern EgoIVec D_01B05150_c52b __asm__("g_debris_part_rot");
extern u8 D_01B00CA0_c93[] __asm__("g_root_pos");

#define p5210 (&g_scene_mats[0])
void ixion_summon_scene_task(ArgD258 *update)
{
    register ResourceNode *r_17_1 __asm__("$17");
    register void *r_18_p __asm__("$18");
    register void *r_19_p __asm__("$19");
    register void *r_20_p __asm__("$20");
    register void *r_21_p __asm__("$21");
    /* DEBT(TYPE): unpinned int/ptr locals alter regalloc/order on pinned $2-$7 */
    typedef union { void *p; s32 i; } RegS;
    register RegS r_2 __asm__("$2");
    register RegS r_3 __asm__("$3");
    register void *r_4 __asm__("$4");
    register RegS r_5 __asm__("$5");
    register void *r_6 __asm__("$6");
    register RegS r_7 __asm__("$7");
    register float r_f0 __asm__("$f0");
    register float r_f1_1 __asm__("$f1");
    register float r_f20 __asm__("$f20");
    float f128;
    float mat00[16];
    float vec40[4];
    float vec50[4];
    Msg60 m60;
    void *m90;
    void *m94;
    void *m98;
    void *m9C;
    void *mA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
    void *mBC;
    void *mC0;
    void *mC4;
    void *mC8;
    void *mCC;
    void *mD0;
    void *mD4;
    void *mD8;
    void *mDC;
    void *mE0;
    void *mE4;
    void *mE8;
    void *mEC;
    void *mF0;
    EgoVec *p4f70;
    AnimationNode *p62d0;
    EgoVec *p5090;
    EgoVec *p50c0;
    EgoVec *p50f0;
    ColorTransition *p4a30;
    ComponentTransformNode *p5f30;
    AnimationNode *slot7;
    AnimationNode *slot3;
    ObjD258 *s8;
    ComponentTransformNode *p5600;
    u8 *p44f0;
    EgoChr *p4af0;
    EgoChr *p4b90;
    SceneTranslation *p4cd0;
    EgoIVec *p5120;
    EgoIVec *p51b0;
    ComponentTransformNode *p5360;
    u8 *p0ca0_93;

    if (g_start_state < 4) {
        return;
    }

    p4f70 = &g_scene_vecs[9];
    p5600 = &g_scene_mats[3];
    s8 = update->obj;
    p5090 = p4f70 + 6;
    p62d0 = &g_scene_parts[1];
    p50c0 = p4f70 + 7;
    p50f0 = p4f70 + 8;
    p5f30 = p5600 + 7;
    p4a30 = &g_scene_flash;
    p44f0 = g_caster_chr_draw;
    slot7 = &g_scene_parts[7];
    slot3 = &g_scene_parts[3];
    p4af0 = &g_target_ego_chr;
    p4b90 = &g_caster_ego_chr;
    p4cd0 = &g_offset_positions[1];
    p0ca0_93 = D_01B00CA0_c93;
    p5120 = &g_scene_rots[0];
    p51b0 = &g_caster_rot;
    p5360 = &g_scene_mats[1];

retry:
    switch (s8->state) {
    case 0: {
        Msg60 *m;
        SceneTranslation *t;
        ResourceNode *e;
        TkSetVibrateStream(7, 0, op_oef2_a_get(g_effect_oef2, 5, 0));
        m = &m60;
        m->translation.parent = &g_scene_root;
        m60.translation.source = p5600;
        m60.translation.object = t = &g_offset_positions[0];
        EgoRtPos2_init(&m->translation);
        {
            float y = -50.0f;
            t->translation[2] = 70.0f;
            t->translation[1] = y;
        }
        {
            ResourceNodeInit *r = &m60.resource70.message;
            (&m60.resource70)->message.object = e = &g_scene_ses[0];
            r->parent = &g_scene_root;
            r->source = &g_root_mat;
            r->target = g_root_pos;
            (&m60.resource70)->message.resource = g_effect_oef2;
            t->translation[0] = 0.0f;
            (&m60.resource70)->message.index = 0;
            EgoSe_init(r);
        }
        m60.countdown.object = e;
        m60.countdown.frames = 0;
        e->flags |= 6;
        EgoSe_start_thunk(&m->countdown);
        (&m60.lightInit)->object = &g_bg_light;
        (&m->lightInit)->parent = &g_effect_root;
        EgoBgVal_init(&m->lightInit);
        s8->state = 10;
    }
    case 10: {
        Msg60 *m = &m60;
        g_bg_light.factors[3] = 0.5f;
        g_bg_light.factors[2] = 0.5f;
        g_bg_light.factors[1] = 0.5f;
        g_bg_light.factors[0] = 0.5f;
        g_bg_light.color[2] = 0.5f;
        g_bg_light.color[1] = 0.5f;
        g_bg_light.color[0] = 0.5f;
        (&m60.light)->object = &g_bg_light;
        (&m->light)->rate = 0.02f;
        (&m60.light)->mode = 0;
        EgoBgVal_start_fade(&m->light);
        s8->state++;
        break;
    }

    case 11:
        s8->state = 12;
        break;

    case 12:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            EgoVec *pos = &g_scene_vecs[9];
            Msg60 *m;
            Msg60 *m2;
            EgoNode *f70;
            ComponentTransformNode *xf4;
            SceneTranslation *c80;
            EgoIVec *rot;
            EgoVec *t23;
            EgoVec *t20;
            EgoVec *t17;
            AnimationNode *particle;
            ComponentTransformNode *xf;
            MsEffectSetMotion(g_target_ids, 0xD9);
            f70 = &g_scene_root;
            m = (Msg60 *)(vec50 + 8);
            m60.m70.p0 = pos;
            xf4 = &g_scene_mats[4];
            c80 = &g_offset_positions[0];
            m->p.p4 = f70;
            EgoVec_init(m);
            {
                float cz;
                float f45;
                float cy;
                float cx;
                rot = &g_caster_rot;
                *(float *)&pos->v.w = 1.0f;
                cz = c80->translation[2]; f45 = 45.0f; cz += f45;
                cy = c80->translation[1] + 5.0f;
                cx = c80->translation[0];
                pos->v.z = cz;
                pos->v.y = cy;
                pos->v.x = cx;
                t23 = pos + 1;
                t20 = pos - 9;
                t17 = pos - 8;
            }
            *(EgoIVec**)&m60.m70.p0 = rot;
            (&m->p)->p4 = f70;
            EgoIVec_init(m);
            rot->v.y = 0;
            *(volatile s32 *)&rot->v.x = -0x1800;
            *(volatile s32 *)&rot->v.z = 0;
            ((volatile Msg_m70 *)&m60.m70)->p0 = t23; /* DEBT(FAKE): volatile cast steers store order */
            m->p.p4 = f70;
            EgoVec_init(m);
            {
                EgoVec *scale = t23;

                m60.component70.message.rotation = rot;
                m60.component70.message.scale = scale;
                m60.component70.message.object = xf4;
                m->component.parent = f70;
                m60.component70.message.position = pos;
                m60.component70.message.componentData = p5600;
            }
            EgoStdMat_init(&m->component);
            m->characterInit.parent = f70;
            m60.m70c.characterInit.object = p4b90;
            m60.m70c.characterInit.characterId = g_caster_id;
            m60.m70c.characterInit.flags = 0;
            EgoChr_init(&m->characterInit);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = xf4;
            EgoChr_set_org_mtx_thunk(m);
            m60.m70b.p0 = p4b90;
            m60.m70b.b4 = 0xFF;
            EgoChr_set_draw_situation_thunk(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = 0;
            EgoChr_set_draw_en_effect_thunk(m);
            m60.m70w1.p0 = p4b90;
            m->w.w4 = 0xB0;
            EgoChr_play_motion_thunk(m);
            m60.m70.p0 = p4b90;
            m60.m70.p4 = &pos[1].v;
            EgoChr_get_scale_thunk(m);
            m2 = &m60;
            m60.p.p0 = t20;
            particle = &g_scene_parts[0];
            (&m2->p)->p4 = f70;
            EgoVec_init(m2);
            m60.p.p4 = &t20->v;
            m60.p.p0 = p4af0;
            EgoChr_get_center_pos_thunk(m2);
            t20->v.w = 1.0f;
            vec40[0] = -0.5f;
            vec40[1] = 0.0f;
            t20->v.y -= 5.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            sceVu0CopyMatrix(mat00, p5600->matrix);
            sceVu0CopyVector(&mat00[12], g_root_pos_vec);
            sceVu0ApplyMatrix(vec40, mat00, vec40);
            m60.p.p0 = t17;
            (&m2->p)->p4 = f70;
            t20->v.x += vec40[0];
            t20->v.z += vec40[2];
            EgoVec_init(m2);
            xf = &g_scene_mats[0];
            ((EgoTransformCommand *)&m60.transform)->object = xf;
            ((EgoTransformCommand *)&m60.transform)->scale = t17;
            t17->v.x = 1.0f;
            t17->v.w = 0.175f;
            (&m2->transform)->parent = f70;
            (&m2->transform)->componentData = &g_root_mat;
            (&m60.transform)->position = t20;
            (&m60.transform)->rotation = p5120;
            t17->v.y = 1.0f;
            t17->v.z = 1.0f;
            EgoStdMat_init(&m2->component);
            (&m60.particle)->object = particle;
            xf->state = 1;
            (&m2->particle)->parent = &g_effect_root;
            (&m60.particle)->transform = xf;
            (&m60.particle)->resource = g_particle_cfg;
            (&m2->particle)->data = D_01B1EB50;
            (&m60.particle)->index = 0;
            EgoNdPart_init(&m2->particle);
            s8->stateFrames = 0;
            s8->state = 30;
        }
        break;

    case 30:
        if (s8->stateFrames >= 80) {
            Msg60 *m = &m60;
            EgoVec *pos = &g_scene_vecs[2];
            ComponentTransformNode *xf = &g_scene_mats[1];
            AnimationNode *particle = &g_scene_parts[1];
            EgoVec *scale;
            ResourceNode *effect;
            m60.p.p0 = pos;
            g_camera_task.state = 160;
            (&m->p)->p4 = &g_scene_root;
            EgoVec_init(m);
            m60.p.p4 = &pos->v;
            m60.p.p0 = p4af0;
            EgoChr_get_pos_thunk(m);
            scale = pos + 1;
            *(volatile float *)&pos->v.w = 1.0f;
            m60.p.p0 = scale;
            ((volatile Msg_p_09114_d258 *)&m->p)->p4 = &g_scene_root; /* DEBT(FAKE): volatile cast steers store order */
            pos->v.y -= 3.0f;
            EgoVec_init(m);
            {
                ComponentTransformNode *data = &g_root_mat;
                EgoIVec *angles = p5120;
                ((EgoTransformCommand *)&m60.transform)->object = xf;
                ((EgoTransformCommand *)&m60.transform)->scale = scale;
                scale->v.z = 1.0f;
                scale->v.w = 0.35f;
                (&m->transform)->componentData = data;
                (&m60.transform)->position = pos;
                (&m60.transform)->rotation = angles;
                scale->v.y = 1.0f;
                scale->v.x = 1.0f;
                (&m->transform)->parent = &g_scene_root;
            }
            EgoStdMat_init(&m->component);
            m60.particle.object = particle;
            xf->state = 1;
            (&m->particle)->parent = &g_effect_root;
            (&m60.particle)->resource = g_particle_cfg;
            (&m->particle)->data = D_01B1EB50;
            (&m60.particle)->transform = xf;
            (&m->particle)->index = 1;
            EgoNdPart_init(&m->particle);
            {
                struct Oef2Hdr *res30 = *(struct Oef2Hdr *volatile *)&g_effect_oef2; /* DEBT(FAKE): volatile read steers load order */
                ((volatile ResourceNodeInit *)&m->resource)->parent = &g_scene_root; /* DEBT(FAKE): volatile cast steers store order */
                m60.resource.source = xf;
                effect = &g_scene_ses[1];
                m->resource.target = g_root_pos;
                /* DEBT(ORDER): Finish setting the resource target before the remaining message fields. */
                __asm__("" : "+m"(m->resource.target));
                m60.resource.resource = res30;
                m->resource.index = 1;
                m60.resource.object = effect;
            }
            EgoSe_init(&m->resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            EgoSe_start_thunk(&m->countdown);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 31:
        if (s8->stateFrames >= 80) {
            MsEffectSetMotion(g_target_ids, 0xDA);
            s8->state++;
        }
        break;

    case 32:
        if (s8->stateFrames >= 90) {
            Msg60 *command = &m60;
            r_2.p = &g_effect_root;
            r_5.p = &g_root_mat;
            m60.blur.position = g_scene_vecs;
            command->blur.parent = r_2.p;
            command->blur.transform = r_5.p;
            /* DEBT(ORDER): Keep the fade pointer live while the object store fills the call delay slot. */
            __asm__("" : "+r"(command));
            m60.blur.object = &g_target_blur;
            EgdBlur2_init(&m60.blur);
            START_BLUR_FADE(m60, command, colorFade, &g_target_blur, ego_color_scalar_fade_start, 0.05f);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->stateFrames >= 117) {
            Msg60 *command = &m60;
            (&command->p)->p0 = p4a30;
            (&command->p)->p4 = &g_effect_root;
            EgoFlash_init(command);
            {
                float step;
                r_f0 = 0.0f;
                step = 0.125f;
                r_f1_1 = 255.0f;
                f128 = 128.0f;
                /* DEBT(ORDER): Load both color constants before the transition stores. */
                __asm__("" : "+f"(r_f1_1), "+f"(f128));
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.r = r_f1_1;
                *(volatile float *)&p4a30->target.a = f128;
                m60.color.transition = p4a30;
                ((volatile ColorTransitionMessage *)&command->color)->step = step; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ColorTransitionMessage *)&command->color)->repetitions = 1; /* DEBT(FAKE): volatile cast steers store order */
                *(volatile float *)&p4a30->current.b = r_f0;
                *(volatile float *)&p4a30->current.g = r_f0;
                *(volatile float *)&p4a30->current.a = f128;
                /* DEBT(ORDER): Finish the current alpha store before reusing the white channel. */
                __asm__("" : "+f"(r_f1_1) : "m"(p4a30->current.a));
                p4a30->target.g = r_f1_1;
                p4a30->target.b = r_f1_1;
            }
            EgoFlash_start_fade(&command->color);
            s8->stateFrames = 0;
            s8->state++;
        }
    case 61:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            MsEffectSetMotion(g_target_ids, 0xDB);
            s8->state++;
        }
        break;

    case 62:
        if (s8->stateFrames >= 8) {
            Msg60 *m = &m60;
            float black;
            {
                float rate = 1.0f / 18.0f;
                r_f0 = 255.0f;
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.a = 128.0f;
                m60.color.transition = p4a30;
                black = 0.0f;
                /* DEBT(ORDER): Keep black between the transition and step stores. */
                __asm__("" : "+f"(black));
                __asm__("" : "+f"(r_f0) : "f"(black));
                ((volatile ColorTransitionMessage *)&m->color)->step = rate;
                *(volatile s32 *)&g_camera_task.state = 180;
            }
            *(volatile float *)&p4a30->current.b = r_f0;
            *(volatile float *)&p4a30->current.g = r_f0;
            *(volatile float *)&p4a30->current.a = 128.0f;
            p4a30->target.g = black;
            p4a30->target.r = black;
            p4a30->target.b = black;
            m->color.repetitions = 1;
            EgoFlash_start_fade(&m->color);
            r_f20 = 1.0f;
            m90 = &g_target_blur;
            EgoThTgt_clear_active(&m90);
            r_21_p = &g_scene_root;
            m60.p.p0 = p50c0;
            m->p.p4 = r_21_p;
            EgoVec_init(m);
            *(volatile float *)&p50c0->v.z = -5.0f;
            *(volatile float *)&p50c0->v.x = black;
            *(volatile float *)&p50c0->v.w = r_f20;
            p50c0->v.y = black;
            *(void *volatile *)&m60.p.p0 = p50f0;
            m->p.p4 = r_21_p;
            EgoVec_init(m);
            {
                r_6 = &D_01B05210_g05[3];
                *(volatile float *)&p50f0->v.z = r_f20;
                *(volatile float *)&p50f0->v.w = 0.05f;
                ((volatile ComponentTransformInit *)&m60.component)->position = p50c0; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ComponentTransformInit *)&m60.component)->componentData = r_6; /* DEBT(FAKE): volatile cast steers store order */
            }
            {
                u8 *rot = g_root_rot;
                m->component.rotation = rot;
            }
            {
                Msg60 *arg62 = m;
                m60.component.scale = p50f0;
                /* DEBT(ORDER): Keep transform 11 address formation in v0 after the scale store. */
                __asm__ volatile("" : "+r"(arg62));
                {
                    ComponentTransformNode *obj = &D_01B05210_c62[11];
                    /* DEBT(ORDER): Write X before finishing the transform 11 address, then Y. */
                    *(volatile float *)&p50f0->v.x = r_f20;
                    /* DEBT(ORDER): Finish the transform address between the X and Y stores. */
                    __asm__("" : "+r"(obj));
                    *(volatile float *)&p50f0->v.y = r_f20;
                    m60.component.object = obj;
                }
                m->component.parent = r_21_p;
                EgoStdMat_init(&arg62->component);
            }
            {
                /* DEBT(ORDER): Reserve v0 without emitting a load during particle setup. */
                __asm__ volatile("" : "=r"(r_2));
                r_3.p = g_particle_cfg;
                r_5.p = &g_scene_mats[11];
                r_6 = &g_target_offset_part;
                ((ComponentTransformNode *)r_5.p)->state = 1;
                m60.particle.object = r_6;
                m60.particle.transform = r_5.p;
                m60.particle.resource = r_3.p;
            }
            m->particle.index = 10;
            {
                r_4 = m;
                /* DEBT(ORDER): Set the argument before the parent and data stores. */
                __asm__("" : "+r"(r_4));
                m->particle.parent = &g_effect_root;
                m->particle.data = D_01B1EB50;
                EgoNdPart_init(&((Msg60 *)r_4)->particle);
            }
            {
                AnimationNode *particle = &g_scene_parts[0];
                ComponentTransformNode *transform = p5210;
                EgoVec *target = (EgoVec *)g_weapon_optpos;
                EgoVec *scale = &g_scene_vecs[1];
                m60.pwp.p8 = MsGetWeaponHandle(g_target_ids, 0);
                m->pwp.p4 = r_21_p;
                m->pwp.wC = 14;
                m60.pwp.p0 = target;
                EgoOptpos_init(m);
                m94 = particle;
                EgoNdPart_free(&m94);
                m98 = particle;
                EgoNdPart_stop_thunk(&m98);
                {
                    float f025;
                    r_2.p = D_01B1EB7C_c62b;
                    f025 = 0.025f;
                    /* DEBT(ORDER): Load the scale and program table before setting the transform position. */
                    __asm__("" : "+f"(f025) : "r"(r_3.i), "r"(particle) : "memory");
                    *(void *volatile *)&transform->position = target;
                    r_3.i = 2;
                    *(volatile float *)&scale->v.w = f025;
                    m60.particle.object = particle;
                    ((volatile AnimationNodeInit *)&m->particle)->parent = &g_effect_root; /* DEBT(FAKE): volatile cast steers store order */
                    m60.particle.transform = transform;
                    m60.particle.resource = r_2.p;
                    m->particle.data = D_01B1EB50;
                    m->particle.index = r_3.i;
                }
                EgoNdPart_init(&m->particle);
            }
            s8->stateFrames = 0;
            s8->state = 50;
        }
        break;

    case 50:
        if (s8->stateFrames >= 20) {
            g_camera_task.state = 410;
            s8->state++;
        }
        break;

    case 51:
        if (s8->stateFrames >= 30) {
            op_oef2_tex_clut_cue_multi(g_effect_oef2, 10, 11, 2);
            MsEffectSetMotion(g_target_ids, 0xDC);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 52:
        if (s8->stateFrames >= 33) {
            Msg60 *m;
            u8 *pos4610 = g_weapon_optpos;
            EgoIVec *rot;
            AnimationNode *particle;
            EgoNode *f70;
            /* DEBT(REG): Retain the second scale in s7 through the first transform setup. */
            register EgoVec *scale2 __asm__("$23");
            ComponentTransformNode *d30;
            AnimationNode *trail;
            u8 *eb50;
            ComponentTransformNode *xf6;
            ComponentTransformNode *baseNode;
            EgoVec *position;
            EgoIVec *rot2;
            EgoVec *scale3;
            ComponentTransformNode *transform;
            float f1;
            float f06;
            r_18_p = &g_scene_vecs[0];
            r_20_p = &g_scene_mats[2];
            rot = &g_target_reverse_rot;
            particle = &g_scene_parts[2];
            baseNode = p5210;
            position = &g_scene_vecs[6];
            rot2 = &g_debris_part_rot;
            scale3 = &g_scene_vecs[7];
            transform = &g_debris_part_mat;
            sceVu0CopyVector(&((EgoVec *)r_18_p)->v, pos4610 + 0x20);
            r_19_p = (EgoVec *)r_18_p + 4;
            f1 = 1.0f;
            f70 = &g_scene_root;
            m = &m60;
            /* DEBT(ORDER): Prepare unit scale and the parent before the vector command. */
            __asm__("" : "+f"(f1), "+r"(f70));
            m60.p.p0 = r_19_p;
            f06 = 0.06f;
            {
                Msg60 *arg7a = m;
                /* DEBT(ORDER): Keep the parent live while forming the scale address. */
                __asm__("" : "+r"(r_19_p));
                /* DEBT(ORDER): Prepare the vector argument after the scale factor. */
                __asm__("" : "+r"(arg7a) : "f"(f06));
                m->p.p4 = f70;
                scale2 = (EgoVec *)r_18_p + 11;
                EgoVec_init(arg7a);
            }
            *(float *)&((EgoVec *)r_19_p)->v.x = f1;
            /* DEBT(ORDER): Form the second scale address after storing the first X component. */
            __asm__("" : "+r"(scale2));
            *(float *)&((EgoVec *)r_19_p)->v.y = f1;
            *(float *)&((EgoVec *)r_19_p)->v.z = f1;
            *(float *)&((EgoVec *)r_19_p)->v.w = f06;
            (&m60.p)->p0 = rot;
            m->p.p4 = f70;
            EgoIVec_init(m);
            {
                s32 y;
                s32 z;
                u32 halfTurn = 0x8000u;
                r_3.p = &D_01B05120_c52y;
                r_4 = &D_01B05120_c52z;
                /* DEBT(ORDER): Materialize the Y address before reading the rotation. */
                __asm__("" : "+r"(r_3.p));
                /* DEBT(ORDER): Form the Z address before the Y load. */
                __asm__("" : "+r"(r_4));
                y = *(volatile s32 *)&((EgoIVec *)r_3.p)->v.y;
                z = ((EgoIVec *)r_4)->v.z;
                r_4 = (void *)(sptr)*(volatile s32 *)&p5120->v.x;
                m60.component.object = r_20_p;
                *(volatile s32 *)&rot->v.x = (sptr)r_4;
                *(volatile s32 *)&rot->v.y = (s32)((u32)y + halfTurn);
                *(volatile s32 *)&rot->v.z = z;
            }
            d30 = &g_root_mat;
            /* DEBT(ORDER): Publish the scale pointer before setting componentData. */
            ((volatile ComponentTransformInit *)&m60.component)->scale = r_19_p;
            m->component.componentData = d30;
            trail = particle + 1;
            m->component.parent = f70;
            m60.component.position = r_18_p;
            m60.component.rotation = rot;
            xf6 = &g_weapon_part_mat;
            EgoStdMat_init(&m->component);
            {
                AnimationPrograms *programs = g_particle_cfg;
                r_2.i = 6;
                eb50 = D_01B1EB50;
                m60.particle.resource = programs;
                m->particle.index = r_2.i;
                ((ComponentTransformNode *)r_20_p)->state = 1;
                m60.particle.object = particle;
                m->particle.parent = &g_effect_root;
                m60.particle.transform = r_20_p;
                m->particle.data = eb50;
            }
            EgoNdPart_init(&m->particle);
            m60.p.p0 = scale2;
            m->p.p4 = f70;
            EgoVec_init(m);
            /* DEBT(ORDER): Set the object and uniform scale before the three axis stores. */
            m60.component.object = xf6;
            *(volatile float *)&scale2->v.w = f06;
            m->component.componentData = d30;
            m60.component.scale = scale2;
            scale2->v.y = f1;
            scale2->v.z = f1;
            scale2->v.x = f1;
            m->component.parent = f70;
            m60.component.position = pos4610;
            m->component.rotation = g_root_rot;
            EgoStdMat_init(&m->component);
            {
                AnimationPrograms *programs = g_particle_cfg;
                r_4 = &g_weapon_part;
                r_5.p = xf6;
                /* DEBT(ORDER): Prepare the transform address before finishing the slot address. */
                __asm__("" : "+r"(programs) : "r"(r_5.p));
                /* DEBT(ORDER): Write the object before the transform and program index. */
                ((volatile AnimationNodeInit *)&m60.particle)->object = r_4;
                m60.particle.resource = programs;
                ((volatile AnimationNodeInit *)&m60.particle)->transform = r_5.p;
                m->particle.index = 3;
                ((ComponentTransformNode *)r_5.p)->state = 1;
                m->particle.data = eb50;
                m->particle.parent = &g_effect_root;
            }
            EgoNdPart_init(&m->particle);
            m60.p.p8 = &g_offset_positions[0];
            r_21_p = &g_moving_part_pos;
            m60.p.p0 = r_21_p;
            m->p.p4 = f70;
            EgoMoveVec_init(m);
            sceVu0CopyVector(((PositionTransition *)r_21_p)->position, p5210->matrix[3]);
            {
                EgoNode *parent = &g_effect_root;

                baseNode->position = r_21_p;
                /* DEBT(ORDER): Store the transition step before setting the fade object. */
                *(volatile float *)&((PositionTransition *)r_21_p)->step = 0.35f;
                m60.w.p0 = p44f0;
                m->w.w8 = 0xFF;
                m->p.p4 = parent;
            }
            EgoChrDraw_init_simple(m);
            {
                EgoVec *trailPosition = position;
                m60.p.p0 = trailPosition;
            }
            m->p.p4 = f70;
            EgoVec_init(m);
            {
                float five = 5.0f;
                EgoIVec *angle;
                Msg60 *arg981;
                r_3.p = position;
                /* DEBT(ORDER): Keep the offset and position live while reserving v0 for rotation setup. */
                __asm__("" : "+r"(r_3.p) : "f"(five) : "$2");
                *(volatile float *)&((EgoVec *)r_3.p)->v.x = 0.0f;
                angle = &D_01B05150_c52;
                *(volatile float *)&((EgoVec *)r_3.p)->v.z = five;
                arg981 = m;
                *(volatile float *)&((EgoVec *)r_3.p)->v.y = 0.0f;
                *(volatile float *)&((EgoVec *)r_3.p)->v.w = f1;
                *(void**)&m60.p.p0 = angle;
                m->p.p4 = f70;
                EgoIVec_init(arg981);
            }
            {
                r_6 = &D_01B05150_c52b;
                r_2.i = 0x4000;
                r_4 = m;

                ((EgoIVec *)r_6)->v.x = r_2.i;
                /* DEBT(ORDER): Block v1 before the Y zero store so v0 forms the scale address in place. */
                __asm__("" : "+m"(((EgoIVec *)r_6)->v.y) : "r"(r_4) : "$3");
                *(volatile s32 *)&((EgoIVec *)r_6)->v.y = 0;
                ((EgoIVec *)r_6)->v.z = 0;
                r_2.p = &D_01B04DC0_c52[7];
                *(EgoVec *volatile *)&m60.p.p0 = r_2.p;
                m->p.p4 = f70;
                EgoVec_init(r_4);
            }
            {
                ComponentTransformNode *source;
                EgoVec *trailScale;

                source = p5360;
                trailScale = scale3;
                m60.component.componentData = source;
                *(volatile float *)&trailScale->v.w = 1.08f;
                m60.component.position = position;
                m60.component.rotation = rot2;
                m60.component.scale = trailScale;
                trailScale->v.y = f1;
                trailScale->v.z = f1;
                (&m60.component)->object = transform;
                *(volatile float *)&trailScale->v.x = f1;
                (&m->component)->parent = f70;
            }
            EgoStdMat_init(&m->component);
            {
                /* DEBT(ORDER): Keep the trail activation, resource, transform, data,
                 * index, object, and parent stores in exact retail order. */
                AnimationNodeInit *msg = &m60.particle;
                int idx7 = 7;
                *(volatile u8 *)&transform->state = 1;
                ((volatile AnimationNodeInit *)&m60.particle)->resource = g_particle_cfg; /* DEBT(FAKE): volatile cast steers store order */
                m60.particle.transform = transform;
                msg->data = eb50;
                m->particle.index = idx7;
                m60.particle.object = trail;
                m->particle.parent = &g_effect_root;
            }
            EgoNdPart_init(&m->particle);
            trail->pE0 = g_debris_particle_callbacks;
            (&m60.w)->p0 = trail;
            (&m->w)->w4 = 0x21;
            EgoNdPart_set_delay_thunk(m);
            __asm__("" : "+m"(m60.w.p0) : "X"(p0ca0_93) : "$17", "$18");
            {
                JointAttachment *joint = &g_bone_mats[0];
                PositionLink *link = g_arc_targets;
                PositionLinkOwner *owner = &g_weapon_arc;
                u8 *pool = g_arc_path_pool;
                u8 *p970 = g_arc_path_params;
                u8 *pos52 = g_root_pos;
                u8 *scl52 = g_ego_unit_scale;
                u8 *rot52 = g_root_rot;
                /* DEBT(ORDER): Prepare all three component addresses before writing the joint command. */
                __asm__("" : "+r"(pos52), "+r"(scl52), "+r"(rot52) : : "$4");
                m->joint.position = pos52;
                m->joint.rotation = rot52;
                (&m->joint)->scale = scl52;
                *(ComponentTransformNode**)&m60.joint.object = (ComponentTransformNode *)&joint->transform.node;
                (&m->joint)->parent = f70;
                EgoBoneMat_init(&m->joint);
                /* DEBT(ORDER): Store the weapon handle before clearing its joint index. */
                ((volatile JointAttachment *)joint)->transform.character = MsGetWeaponHandle(g_target_ids, 0);
                (&m->p)->p4 = f70;
                m60.p.p8 = r_21_p;
                ((volatile JointAttachment *)joint)->transform.joint = 0;
                m60.p.p0 = link;
                m60.p.pC = 0;
                EgoThTgt_init(m);
                link->values[0] = 30.0f;
                link->values[1] = f1;
                link->values[2] = 2.0f;
                KeThResHd_Init(pool, 2, 0x80);
                {
                    EgoNode *fb0_52 = &g_effect_root;
                    u8 *p4610_52 = pos4610;
                    /* DEBT(ORDER): Keep the parent and position ready while preparing the attachment. */
                    __asm__("" : "+r"(fb0_52), "+r"(p4610_52) : : "$3", "$4", "$5");
                    m->p.p4 = fb0_52;
                    m60.p.p8 = link;
                    m60.p.pC = p4610_52;
                }
                m60.p.p10 = pool;
                m60.p.p14 = p970;
                m60.p.p18 = joint;
                m60.p.p0 = owner;
                EgoThCst_init(m);
                g_camera_task.state = 400;
                owner->flags34 |= 0x18;
                owner->flags54 |= 1;
            }
            s8->state = 40;
        }
        break;

    case 40:
        if (op_oef2_tex_clut_cue_check(2) == 0 && g_moving_part_pos.progress >= 1.0f) {
            Msg60 *command;
            ComponentTransformNode *xf = p5360;
            AnimationNode *particle = &g_scene_parts[0];
            EgoNode *f70;
            SceneTranslation *c30;
            PositionLinkOwner *owner = &g_weapon_arc;

            m9C = particle;
            /* DEBT(ORDER): Materialize xf in s7 before the first release call and keep &m9C in its delay slot. */
            __asm__("" : "+r"(xf), "+m"(m9C) : : "$4");
            EgoNdPart_free(&m9C);
            /* DEBT(ORDER): Load 0.5f into f20 after the first release call without hoisting attachment or f70. */
            __asm__ volatile("" : "=f"(r_f20) : "0"(0.5f));
            mA0 = particle;
            EgoNdPart_stop_thunk(&mA0);
            particle++;
            r_18_p = &g_bone_mats[1];
            f70 = &g_scene_root;
            command = &m60;
            m60.joint.object = &((JointAttachment *)r_18_p)->transform.node;
            (&command->joint)->position = g_root_pos;
            (&command->joint)->rotation = g_root_rot;
            (&command->joint)->scale = g_ego_unit_scale;
            (&command->joint)->parent = f70;
            EgoBoneMat_init(&command->joint);
            ((JointAttachment *)r_18_p)->transform.joint = 0x72;
            ((JointAttachment *)r_18_p)->transform.character = p4b90->chr;
            m60.translation.object = p4cd0;
            (&command->translation)->parent = f70;
            m60.translation.source = &((JointAttachment *)r_18_p)->transform.node;
            EgoRtPos2_init(&command->translation);
            *(float *)&p4cd0->translation[1] = 5.0f;
            /* DEBT(ORDER): Keep the joint pointer in s2 until the first translation call. */
            __asm__("" : "+r"(r_18_p));
            r_18_p = (JointAttachment *)r_18_p - 1;
            ((SceneTranslationInit *)&m60.translation)->source = &((JointAttachment *)r_18_p)->transform.node;
            *(float *)&p4cd0->translation[0] = r_f20;
            c30 = &g_arc_waypoint_pos;
            *(float *)&p4cd0->translation[2] = 0.0f;
            r_20_p = g_arc_targets;
            (&m60.translation)->object = c30;
            {
                /* DEBT(REG): Stage the parent in a0 to leave the link calculation in the
                 * call delay slot. Retail still uses s5 directly for this store. */
                EgoNode *parent = f70;
                (&command->translation)->parent = parent;
            }
            r_19_p = &g_arc_targets[1];
            EgoRtPos2_init(&command->translation);
            c30->translation[1] = 0.0f;
            *(float *)&c30->translation[0] = 50.0f;
            *(s32 *)&c30->translation[2] = 0;
            (&command->p)->p4 = f70;
            m60.p.p8 = c30;
            m60.p.p0 = r_19_p;
            m60.p.pC = r_20_p;
            EgoThTgt_init(command);
            {
                EgoIVec *rotation = p5120;
                EgoVec *sc;
                int flag;
                ((PositionLink *)r_19_p)->values[0] = 120.0f;
                ((PositionLink *)r_19_p)->values[1] = r_f20;
                ((PositionLink *)r_19_p)->values[2] = 60.0f;
                sc = (EgoVec *)xf->scale;
                sc->v.w = 0.126f;
                owner->position = r_19_p;
                flag = D_01B00964;
                xf->position = c30 + 1;
                xf->rotation = rotation;
                ((PositionLink *)r_20_p)->source = p4cd0;
                m60.b.b5 = flag;
                m60.b.p0 = xf;
                EgoStdMat_visit_thunk(command);
            }
            m60.particle.object = particle;
            (&command->particle)->parent = &g_effect_root;
            (&m60.particle)->transform = xf;
            (&m60.particle)->resource = g_particle_cfg;
            (&command->particle)->data = D_01B1EB50;
            (&command->particle)->index = 4;
            EgoNdPart_init(&command->particle);
            s8->state++;
        }
        break;

    case 41:
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            MsEffectSetMotion(g_target_ids, 0xDD);
            s8->stateFrames = 0;
            s8->state = 70;
        }
        break;

    case 70:
        if (s8->stateFrames >= 40) {
            struct Oef2Hdr *header;
            g_camera_task.state = 700;
            op_et_bindeff(p4b90->chr);
            TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, 5, 0));
            header = g_effect_oef2;
            {
                ResourceNodeInit *message = &m60.resource;
                int index = 2;
                r_5.p = &g_offset_positions[0];
                r_17_1 = &g_scene_ses[2];
                message->parent = &g_scene_root;
                message->source = &g_root_mat;
                (&m60.resource)->target = r_5.p;
                (&m60.resource)->resource = header;
                message->index = index;
                message->object = r_17_1;
                EgoSe_init(message);
            }
            m60.countdown.object = r_17_1;
            m60.countdown.frames = 0;
            EgoSe_start_thunk(&m60.countdown);
            s8->state++;
        }
        break;

    case 71:
        if (s8->stateFrames >= 54) {
            Msg60 *initial = &m60;
            m60.p.p4 = 0;
            m60.p.p0 = p4b90;
            EgoChr_set_hide_thunk(initial);
            __asm__("" : "+r"(initial));
            {
                Msg60 *m = &m60;
                m60.w.p0 = p4b90;
                m->w.w4 = 1;
                EgoChr_set_draw_en_effect_thunk(m);
                m60.p.p0 = p5090;
                m->p.p4 = &g_scene_root;
                EgoVec_init(m);
                (&m->component)->parent = &g_scene_root;
                p5090->v.w = 0.060000002f;
                (&m->component)->componentData = &g_root_mat;
                m60.component.position = p4cd0;
                m60.component.rotation = p5120;
                p5090->v.x = 1.0f;
                p5090->v.y = 1.0f;
                p5090->v.z = 1.0f;
                m60.component.scale = p5090;
                m60.component.object = p5f30;
                EgoStdMat_init(&m->component);
                {
                    int index;
                    AnimationPrograms *programs;
                    AnimationNode *node = slot7;
                    /* DEBT(FAKE): Keep slot7 rematerialized in a0. */
                    __asm__("" : : "r"(p5f30));
                    programs = g_particle_cfg;
                    p5f30->state = 1;
                    m60.particle.object = node;
                    m->particle.parent = &g_effect_root;
                    m60.particle.transform = p5f30;
                    m60.particle.resource = programs;
                    index = 9;
                    m->particle.data = D_01B1EB50;
                    m->particle.index = index;
                }
                EgoNdPart_init(&m->particle);
            }
            s8->zStep = 1.0f;
            s8->yStep = 0.01f;
            s8->state++;
        }
        break;

    case 72:
        if (s8->stateFrames >= 112) {
            s8->state++;
        }
    case 73:
        s8->zStep *= 0.95f;
        {
            EgoVec *p73 = &g_scene_vecs[9];
            p73->v.z -= s8->zStep;
        }
        if (s8->stateFrames >= 116) {
            int next = 20;
            s8->stateFrames = 0;
            s8->state = next;
        }
        break;

    case 20: {
        Msg60 *m = &m60;
        m60.w.p0 = p4af0;
        m->w.w4 = 0xDE;
        EgoChr_play_motion_thunk(m);
    }
        g_camera_task.state = 170;
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 21:
        if (s8->stateFrames >= 2) {
            Msg60 *c1 = &m60;
            m60.p.p0 = p62d0;
            m60.p.p4 = 0;
            /* DEBT(ORDER): Keep &m60 in a0 after the p0 store instead of hoisting s0. */
            __asm__("" : "+r"(c1) : "m"(m60.p.p0));
            EgoNdPart_set_active_thunk(c1);
            {
                m60.p.p4 = 0;
                m60.p.p0 = slot3;
                EgoNdPart_set_active_thunk(&m60);
            }
            s8->state++;
        }
        break;

    case 22:
        if (s8->stateFrames >= 89) {
            g_camera_task.state = 1000;
            s8->state = 100;
        }
        break;

    case 100:
        s8->stateFrames = 0;
        s8->state = 101;
        break;

    case 101:
        if (s8->stateFrames > 0) {
            g_target_org_pos.v.x = 0.0f;
            g_target_org_pos.v.y = -50.0f;
            g_target_org_pos.v.z = -50.0f;
            MsEffectSetMotion(g_target_ids, 0xDF);
            {
                Msg60 *command = &m60;
                m60.w.p0 = p62d0;
                (&command->w)->w4 = 1;
                EgoNdPart_set_active_thunk(command);
                m60.w.p0 = slot3;
                (&command->w)->w4 = 1;
                EgoNdPart_set_active_thunk(command);
            }
            MsEffectSetMotion(g_caster_id, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->stateFrames >= 12) {
            SceneTranslation *c80 = &g_offset_positions[0];
            Msg60 *command = &m60;
            EgoAncBldDirectional *emitter;
            ResourceNode *effect;
            EgoNode *owner = &g_effect_root;
            command->emitter.parent = owner;
            r_5.p = p5600->matrix[2];
            r_3.p = &c80->node.v;
            emitter = &g_sprite_burst;
            m60.emitter.object = emitter;
            m60.emitter.origin = r_3.p;
            m60.emitter.velocity = r_5.p;
            m60.emitter.storage = 0;
            m60.emitter.capacity = 0;
            m60.emitter.stride = 0;
            EgoAncBld_init_directional(&command->emitter);
            emitter->anims[0] = op_oef2_a_get(g_effect_oef2, 9, 0);
            *(ShapeAnimation *volatile *)&emitter->anims[1] = op_oef2_a_get(g_effect_oef2, 9, 0);
            {
                float black;
                s32 one;
                r_f0 = 180.0f;
                black = 0.0f;
                one = 1;
                f128 = 128.0f;
                /* DEBT(ORDER): Load the three channel values before writing the transition. */
                __asm__("" : "+f"(r_f0), "+f"(black), "+f"(f128));
                *(volatile float *)&p4a30->current.r = r_f0;
                *(volatile float *)&p4a30->target.r = black;
                *(volatile float *)&p4a30->target.a = f128;
                m60.color.transition = p4a30;
                ((volatile ColorTransitionMessage *)&command->color)->step = 1.0f / 30.0f; /* DEBT(FAKE): volatile cast steers store order */
                ((volatile ColorTransitionMessage *)&command->color)->repetitions = one; /* DEBT(FAKE): volatile cast steers store order */
                *(volatile float *)&p4a30->current.b = r_f0;
                *(volatile float *)&p4a30->current.g = r_f0;
                *(volatile float *)&p4a30->current.a = f128;
                /* DEBT(ORDER): Finish the alpha store before reusing black. */
                __asm__("" : "+f"(black) : "m"(p4a30->current.a));
                p4a30->target.g = black;
                p4a30->target.b = black;
            }
            EgoFlash_start_fade_and_detach(&command->color);
            {
                r_5.i = 3;
                command->resource.parent = &g_scene_root;
                command->resource.source = &g_root_mat;
                m60.resource.target = c80;
                m60.resource.resource = g_effect_oef2;
                command->resource.index = r_5.i;
                effect = &g_scene_ses[3];
                m60.resource.object = effect;
            }
            EgoSe_init(&command->resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            EgoSe_start_thunk(&command->countdown);
            s8->state++;
        }
        break;

    case 103:
        if (s8->stateFrames >= 12) {
            s8->zStep = 2.0f;
            s8->yStep = -0.5f;
            s8->state = 104;
            s8->stateFrames = 0;
        }
        break;

    case 104: {
        int beforeTransition;
        EgoVec *position = &g_scene_vecs[9];
        float step = s8->yStep;
        int frames = s8->stateFrames;
        float z = position->v.z;
        float y = position->v.y;

        beforeTransition = frames < 30;
        position->v.y = y + step;
        position->v.z = z - s8->zStep;
        if (!beforeTransition) {
            s8->state = 90;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    }

    case 80: {
        m60.p.p4 = &p4f70->v;
        m60.p.p0 = p4af0;
        EgoChr_get_ground_pos_thunk(&m60);
        g_camera_task.state = 800;
        p51b0->v.x = 0;
        s8->stateFrames = 0;
        p4f70->v.y -= 60.0f;
        p4f70->v.z += 160.0f;
        s8->state++;
        break;
    }

    case 81:
        p4f70->v.z -= 6.0f;
        if (MsEffectCheckMotion(g_target_ids) != 0) {
            s8->state = 90;
        }
        break;

    case 90:
        g_camera_task.state = 900;
        TkSetVibrateStream(7, 2, op_oef2_a_get(g_effect_oef2, 5, 0));
        s8->state++;
        break;

    case 91:
        mA4 = p62d0;
        EgoNdPart_free(&mA4);
        mA8 = p62d0;
        /* DEBT(ORDER): Keep the particle pointer live across release argument setup. */
        __asm__("" : : "r"(p62d0));
        EgoNdPart_stop_thunk(&mA8);
        mAC = slot7;
        EgoNdPart_free(&mAC);
        mB0 = slot7;
        EgoNdPart_stop_thunk(&mB0);
        mB4 = &g_scene_parts[4];
        EgoNdPart_free(&mB4);
        mB8 = &g_scene_parts[4];
        EgoNdPart_stop_thunk(&mB8);
        mBC = &g_weapon_arc;
        EgoThCst_detach(&mBC);
        mC0 = &g_weapon_arc;
        EgoThCst_free(&mC0);
        g_target_org_pos.v.x = 0.0f;
        g_target_org_pos.v.y = 0.0f;
        g_target_org_pos.v.z = 30.0f;
        MsEffectSetMotion(g_target_ids, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        EgoChr_cloth_reset_thunk(&mC4);
        {
            EgoVec *position = &g_scene_vecs[9];
            position->v.x = -10.0f;
            position->v.z = -60.0f;
            p51b0->v.x = 0;
            position->v.y = 0.0f;
            position->v.w = 1.0f;
        }
        MsEffectSetMotion(g_caster_id, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 92:
        if (s8->stateFrames >= 32) {
            u8 *rotation;
            ComponentTransformNode *componentData;
            s32 i;
            s32 *jointIds;
            EgoVec *scale = &g_scene_vecs[8];
            Msg60 *initial = &m60;
            m60.p.p0 = scale;
            initial->p.p4 = &g_scene_root;
            EgoVec_init(initial);
            componentData = &g_root_mat;
            jointIds = g_caster_part_bones;
            rotation = g_root_rot;
            scale->v.z = 1.0f;
            scale->v.w = 0.05f;
            scale->v.y = 1.0f;
            scale->v.x = 1.0f;
            for (i = 0; i < 2; i++) {
                Msg60 *command = &m60;
                EgoVec *position = &g_scene_vecs[12 + i];
                ComponentTransformNode *transform = &g_scene_mats[8 + i];
                m60.p.p0 = position;
                command->p.p4 = &g_scene_root;
                EgoVec_init(command);
                m60.wp.p8 = &position->v;
                m60.wp.w4 = *jointIds;
                m60.wp.p0 = p4b90;
                EgoChr_get_bone_pos_thunk(command);
                position->v.w = 1.0f;
                m60.component.object = transform;
                m60.component.position = position;
                command->component.parent = &g_scene_root;
                command->component.componentData = componentData;
                command->component.rotation = rotation;
                m60.component.scale = scale;
                EgoStdMat_init(&command->component);
                {
                    void *owner = &g_effect_root;
                    u8 *data = D_01B1EB50;
                    {
                        r_2.i = 1;
                        *(u8 *)&transform->state = r_2.i;
                    }
                    *(AnimationNode**)&m60.particle.object = &g_scene_parts[5 + i];
                    *(ComponentTransformNode**)&m60.particle.transform = transform;
                    *(AnimationPrograms**)&m60.particle.resource = g_particle_cfg;
                    command->particle.parent = owner;
                    command->particle.data = data;
                    (&command->particle)->index = 5;
                }
                EgoNdPart_init(&command->particle);
                jointIds++;
            }
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 93:
        if (s8->stateFrames >= 53) {
            Msg60 *command = &m60;
            {
                ResourceNodeInit *message = &command->resource;
                void *parent;
                r_5.p = p5210;
                parent = &g_scene_root;
                r_6 = (void *)5;
                r_7.p = g_effect_oef2;

                /* DEBT(ORDER): Prepare the message base before consuming the table pointer. */
                __asm__("" : "+r"(r_7.p) : "r"(message));
                /* DEBT(ORDER): Prepare parent and source together after the resource load. */
                __asm__("" : "+r"(parent) : "r"(r_7.p), "r"(r_5.p));
                message->parent = parent;
                m60.resource.source = r_5.p;
                message->target = p0ca0_93;
                m60.resource.resource = r_7.p;
                r_17_1 = &g_scene_ses[5];
                message->object = r_17_1;
                message->index = (sptr)r_6;
                EgoSe_init(message);
            }
            (&command->countdown)->object = r_17_1;
            m60.countdown.frames = 0;
            EgoSe_start_thunk(&command->countdown);
            s8->state++;
        }
        break;

    case 94:
        if (s8->stateFrames >= 60) {
            float height = 2.5f;
            AnimationNodeInit *message = &m60.particle;
            /* DEBT(REG): Hold the animation table in t0 through the object and parent stores. */
            register AnimationPrograms *programs __asm__("$8") = g_particle_cfg;
            r_7.i = 8;
            r_18_p = p5210;
            r_5.p = D_01B1EB50;
            r_6 = &g_scene_parts[0];
            r_2.p = &g_scene_vecs[1];
            r_f1_1 = 0.122499995f;

            p4cd0->translation[1] = height;
            ((EgoVec *)r_2.p)->v.w = r_f1_1;
            ((EgoVec *)r_2.p)->v.z = 1.0f;
            m60.particle.object = r_6;
            message->parent = &g_effect_root;
            m60.particle.resource = programs;
            message->data = r_5.p;
            message->index = r_7.i;
            /* DEBT(ORDER): Commit the program index before attaching the translated position. */
            __asm__("" : "+m"(message->index));
            /* DEBT(ORDER): Store the position before the X size in the animation setup. */
            ((volatile ComponentTransformNode *)r_18_p)->position = p4cd0;
            ((EgoVec *)r_2.p)->v.y = 1.0f;
            *(volatile float *)&((EgoVec *)r_2.p)->v.x = 1.0f;
            m60.particle.transform = r_18_p;
            EgoNdPart_init(message);
            {
                ResourceNodeInit *message = &m60.resource;
                r_6 = *(struct Oef2Hdr *volatile *)&g_effect_oef2; /* DEBT(FAKE): volatile read steers load order */
                r_5.i = 4;
                r_17_1 = &g_scene_ses[4];
                *(void *volatile *)&message->parent = &g_scene_root;
                m60.resource.source = r_18_p;
                message->target = g_root_pos;
                m60.resource.resource = r_6;
                /* DEBT(ORDER): Finish the header store before preparing the resource call. */
                __asm__("" : "+m"(m60.resource.resource));
                message->index = r_5.i;
                m60.resource.object = r_17_1;
                EgoSe_init(message);
            }
            m60.countdown.object = r_17_1;
            m60.countdown.frames = 0;
            EgoSe_start_thunk(&m60.countdown);
            s8->state++;
        }
        break;

    case 95:
        if (s8->stateFrames >= 100) {
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.lightThreshold;
                (&m60.light)->mode = 0;
                fade->fade.object = &g_bg_light;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                EgoBgVal_start_fade_with_threshold(fade);
            }
            s8->state++;
        }
        break;

    case 96:
        if (s8->stateFrames >= 125) {
            s8->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        s8->stateFrames = 0;
        s8->state = 10001;
    case 10001:
        g_camera_task.state = 10000;
        s8->state++;
        break;

    case 10002: {
        /* The two character commands read the battle position and then restore it. */
        float *position;
        mC8 = &g_scene_parts[0];
        EgoNdPart_free(&mC8);
        mCC = &g_scene_parts[0];
        EgoNdPart_stop_thunk(&mCC);
        mD0 = p44f0;
        EgoChrDraw_detach(&mD0);
        mD4 = p44f0;
        EgoChrDraw_free(&mD4);
        mD8 = &g_target_blur;
        EgdBlur2_detach(&mD8);
        mDC = &g_target_blur;
        EgdBlur2_free(&mDC);
        position = vec40;
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            EgoChr_get_btl_pos_thunk(message);
        }
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            EgoChr_set_pos_thunk(message);
        }
        mE0 = p4af0;
        EgoChr_detach_thunk(&mE0);
        mE4 = p4af0;
        EgoChr_restore_thunk(&mE4);
        {
            P5Args *message = &m60.character;
            m60.character.c = p4b90;
            message->a[0].fp = position;
            EgoChr_get_btl_pos_thunk(&m60.character);
            message->a[0].fp = position;
            m60.character.c = p4b90;
            EgoChr_set_pos_thunk(&m60.character);
        }
        p4b90->i6C = 0;
        mE8 = p4b90;
        EgoChr_detach_thunk(&mE8);
        mEC = p4b90;
        EgoChr_restore_thunk(&mEC);
        mF0 = update->node;
        EgoListItm_unlink(&mF0);
        s8->state = 20000;
        break;
    }
    }

    s8->stateFrames = (s32)((u32)s8->stateFrames + 1U);
    s8->totalFrames++;
}
