/* Electrocute, effect 0x4029. */
#include "electrocute.h"
#include "../transform_copy.h"
#include "ovl_resident.h"

typedef struct {
    EgoTgts *obj;
    EgoNode *parent;
    s32 context;
    void *data;
    u8 flags;
} ElectrocuteTargets;

typedef struct {
    EgoChr *node;
    EgoNode *parent;
    s32 actor;
    u8 flags;
} ElectrocuteCharacter;

extern struct Oef2Hdr *g_effect_oef2;
extern s32 g_effect_id;
extern s32 D_01B00580;
extern s32 D_01B00580_b;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern ModelLight g_bg_light;
extern EgoSe g_scene_ses[2];
extern EgoTgts g_target_group;
extern EgoIVec g_caster_bone_rot;
extern EgoIVec D_01B01040;
extern EgoIVec g_caster_bone_offset_rot_1;
extern EgoChrAng g_caster_ang;
extern EgoChrPos2 g_target_pos;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_hit_part_scale;
extern EgoVec g_caster_bone_vecs[3];
extern EgoVec D_01B01290[3];
extern EgoStdMat g_hit_part_mat;
extern EgoStdMat D_01B01470;
extern EgoStdMat D_01B015C0;
extern EgoStdMat D_01B015C0_b;
extern EgoStdMat g_caster_bone_fixed_mat_0;
extern EgoStdMat g_caster_bone_fixed_mat_1;
extern EgoBoneMat g_caster_bone_mats[2];
extern EgoBoneMat D_01B01B10;
extern EgoBoneMat D_01B01B10_d;
extern EgoNdPart g_hit_part;
extern EgoNdPart g_caster_bone_parts[4];
extern EgoNdPart g_caster_bone_offset_parts[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern struct Chr *MsGetChrHandle(int arg);
extern s32 MsEffectCheckMotion(s32 a0);
extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
                      float offset, float scale, float z, float accel);

/* DEBT(FAKE): Some overlay addresses in cases 20-22 are split into 0x01B00000/0x01B10000
 * bases plus offsets to prevent ee-gcc CSE/GCSE from hoisting repeated addresses into
 * callee-saved registers across calls. */
void electrocute_scene_task(EgoTaskCall *call)
{
    register u8 *r_16_1 __asm__("$16");   /* DEBT(REG): pin $s0 for D_01B01290 base in case 22 so addiu s0 schedules after swc1 $f0,100(v0) */
    register union { void *p; s32 i; } r_2_1 __asm__("$2"); /* DEBT(TYPE): unpinned int/ptr causes GCSE hoist (-8B) on pinned $v0 */
    register u8 *hs1 __asm__("$17");      /* DEBT(REG): pin $s1 across cases 20-22 to match callee-saved register assignment and prevent spilling */
    register u8 *hv1_1 __asm__("$3");     /* DEBT(REG): pin $v1 across cases 20/22 address setups to match ee-gcc register selection */
    register union { u8 *p; s32 i; } r_5_1 __asm__("$5"); /* DEBT(TYPE): unpinned int/ptr causes GCSE hoist (-8B) on pinned $a1 */
    union {
        struct { EgoChrPos2 *obj; EgoNode *parent; EgoChr *chr; } position;
        struct {
            EgoSe *obj;
            EgoNode *parent;
            EgoStdMat *frame;
            EgoVec *pos;
            struct Oef2Hdr *res;
            int index;
        } sound;
        struct { EgoSe *obj; int delay; } start;
        struct { EgoChrAng *obj; EgoNode *parent; } facing;
        struct { EgoIVec *obj; EgoNode *parent; } rotation;
        struct { EgoVec *obj; EgoNode *parent; } vector;
        ModelLightInit light;
        LightFadeSetup fade;
        LightFadeWithThreshold restore;
        EgoStdMatInit matrix;
        ElectrocuteTargets targets;
        ElectrocuteCharacter character;
        TransformCopy copy;
        EgoPartArg part;
        struct {
            EgoBoneMat *target;
            EgoNode *parent;
            EgoVec *position;
            EgoIVec *rotation;
            EgoVec *scale;
        } bind;
    } msg;       /* sp+0x00 */
    ElectrocuteTask *task = call->context;

retry:
    switch (task->state) {
    case 0: {
        EgoTgts *targets = &g_target_group;
        EgoNode *parent = &g_scene_root;
        EgoChrPos2 *position = &g_target_pos;
        s32 one = 1;

        msg.targets.obj = targets;
        msg.targets.parent = parent;
        msg.targets.context = g_effect_id;
        msg.targets.data = 0;
        msg.targets.flags = one;
        EgoTgts_init(&msg);

        msg.character.node = &g_caster_ego_chr;
        msg.character.parent = parent;
        msg.character.actor = D_01B00580;
        msg.character.flags = 0;
        EgoChr_init(&msg);

        msg.position.obj = position;
        msg.position.parent = parent;
        msg.position.chr = &targets->chrs[0];
        EgoChrPos2_init(&msg);

        msg.light.object = &g_bg_light;
        position->mode = 3;
        msg.light.parent = &g_effect_root;
        position->offY = 0;
        EgoBgVal_init(&msg);

        {
            EgoSe *sounds = g_scene_ses;
            EgoStdMat *frame = &g_root_mat;

            msg.sound.obj = &sounds[0];
            msg.sound.parent = parent;
            msg.sound.frame = frame;
            msg.sound.pos = &position->base;
            msg.sound.res = g_effect_oef2;
            msg.sound.index = 0;
            EgoSe_init(&msg);

            msg.sound.obj = &sounds[1];
            msg.sound.parent = parent;
            msg.sound.frame = frame;
            msg.sound.pos = &position->base;
            msg.sound.res = g_effect_oef2;
            msg.sound.index = one;
            EgoSe_init(&msg);

            msg.start.obj = &sounds[1];
            msg.start.delay = 0;
            EgoSe_start_thunk(&msg);
        }

        task->state = 10;
    } break;

    case 10: {
        EgoTgts *targets = &g_target_group;
        s32 frames = MsEffectSetMotion(D_01B00580, 0xB2);
        MsSetMove(D_01B00580, 2, targets->chrs[0].id, 0.0f, frames, 0, 0, 10.0f, 1.0f, 0.0f, 0.0f);
        task->state++;
    } break;

    case 11:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            task->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20: {
        u8 *hs2 = (u8 *)0x01B00000;
        EgoSe *sound = &g_scene_ses[0];
        EgoVec *scale;
        EgoIVec *rotation;
        EgoBoneMat *firstJoint;
        EgoVec *firstOffset;
        EgoVec *secondOffset;
        float oneF;
        float offsetX;
        __asm__ volatile("" : "+r"(hs2)); /* DEBT(ORDER): keep lui s2,0x1b0 at case 20 entry ahead of s0/s3 bases */
        scale = &g_caster_bone_vecs[0];
        rotation = &g_caster_bone_rot;
        firstJoint = (EgoBoneMat *)(hs2 + 0x19B0);
        __asm__("" :  : "r"(firstJoint), "r"(scale), "r"(rotation)); /* DEBT(ORDER): preserve s2/s4/s5 callee-saved coloring and addiu order before D9F0 */
        firstOffset = &scale[1];

        msg.start.obj = sound;
        msg.start.delay = 0;
        EgoSe_start_thunk(&msg);

        oneF = 1.0f;
        hs1 = (u8 *)&g_scene_root;
        msg.rotation.obj = rotation;
        msg.rotation.parent = (EgoNode *)hs1;
        secondOffset = &scale[2];
        EgoIVec_init(&msg);

        offsetX = -2000.0f;
        rotation->v.x = 0;
        rotation->v.y = -0x4000;
        rotation->v.z = 0;

        msg.vector.obj = scale;
        msg.vector.parent = (EgoNode *)hs1;
        EgoVec_init(&msg);

        scale->v.x = oneF;
        scale->v.y = 0.6f;
        scale->v.z = oneF;
        scale->v.w = 0.1f;

        msg.vector.obj = firstOffset;
        msg.vector.parent = (EgoNode *)hs1;
        EgoVec_init(&msg);

        {
            float firstZ = 1200.0f;
            void *a0p;
            a0p = &msg;
            msg.bind.position = firstOffset;
            firstOffset->v.z = firstZ;
            firstOffset->v.x = offsetX;
            firstOffset->v.y = 0.0f;
            firstOffset->v.w = oneF;
            msg.bind.target = firstJoint;
            msg.bind.parent = (EgoNode *)hs1;
            msg.bind.rotation = rotation;
            msg.bind.scale = scale;
            EgoBoneMat_init(a0p);
        }

        {
            s32 arg = D_01B00580_b;
            s32 one = 1;
            firstJoint->base.order = one;
            firstJoint->chr = MsGetChrHandle(arg);
        }
        firstJoint->bone = 0x16;

        msg.vector.obj = secondOffset;
        msg.vector.parent = (EgoNode *)hs1;
        EgoVec_init(&msg);

        {
            float secondZ = -1200.0f;
            void *a0p;
            secondOffset->v.x = offsetX;
            r_5_1.p = (u8 *)&D_01B01B10;
            secondOffset->v.z = secondZ;
            a0p = &msg;
            secondOffset->v.w = oneF;
            msg.bind.parent = (EgoNode *)hs1;
            msg.bind.position = secondOffset;
            __asm__ volatile("" : "+r"(a0p) : "r"(firstOffset)); /* DEBT(ORDER): extend s4 live range and keep move a0,sp ahead of bind.rotation/scale stores */
            msg.bind.rotation = rotation;
            msg.bind.scale = scale;
            secondOffset->v.y = 0.0f;
            msg.bind.target = (EgoBoneMat *)r_5_1.p;
            EgoBoneMat_init(a0p);
        }

        {
            s32 arg1 = D_01B00580;
            EgoBoneMat *secondJoint;
            struct Chr *chr;
            hv1_1 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1_1)); /* DEBT(ORDER): keep lui v1,0x1b0 for D_01B01B10 ahead of li a1,1 */
            r_5_1.i = 1;
            secondJoint = (EgoBoneMat *)(hv1_1 + 0x1B10);
            __asm__("" :  : "r"(secondJoint)); /* DEBT(ORDER): prevent CSE from merging D_01B01B10 across MsGetChrHandle */
            secondJoint->base.order = r_5_1.i;
            chr = MsGetChrHandle(arg1);
            {
                u8 *hv1 = (u8 *)0x01B00000;
                EgoBoneMat *p2;
                EgoBoneMat *p3;
                s32 arg2;
                s32 motion;
                r_5_1.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep separate lui a1,0x1b0 for D_01B01B10.bone after MsGetChrHandle */
                arg2 = *(s32 *)(hv1 + 0x0580);
                p2 = (EgoBoneMat *)(r_5_1.p + 0x1B10);
                p2->bone = 0x36;
                __asm__("" : : "m"(p2->bone)); /* DEBT(ORDER): emit D_01B01B10.bone store before D_01B01B10_d.chr store */
                p3 = &D_01B01B10_d;
                motion = 0xB3;
                __asm__("" :  : "r"(motion)); /* DEBT(ORDER): keep li a1,179 ahead of addiu v1,v1,6928 and jal MsEffectSetMotion */
                p3->chr = chr;
                MsEffectSetMotion(arg2, motion);
            }
        }
        task->state++;
        task->timer = 0;
    } break;

    case 21:
        if (task->timer >= 3) {
            EgoNdPart *part;
            void *resource;
            EgoNode *drawParent;
            struct HeapMgr *heap;
            EgoNdPart *firstCopyPart;
            EgoStdMat *firstCopy;
            EgoBoneMat *secondJoint;
            EgoNode *parent;

            {
                void *a0p;
                r_5_1.p = (u8 *)0x01B10000;
                __asm__(""); /* DEBT(ORDER): keep lui a1,0x1b1 ahead of lui s0,0x1b0 at case 21 entry */
                part = g_caster_bone_parts;
                __asm__ volatile("" : "+r"(part)); /* DEBT(ORDER): keep g_caster_bone_parts in s0 before loading g_particle_cfg */
                resource = *(void **)(r_5_1.p + 0x065C);
                __asm__(""); /* DEBT(ORDER): keep lw v0,1628(a1) ahead of s1/s4/s5 materializations */
                hs1 = (u8 *)&g_caster_bone_mats[0];
                drawParent = &g_effect_root;
                heap = &g_particle_heap_mgr;
                __asm__ volatile("" : "+r"(hs1)); /* DEBT(ORDER): preserve s1/s4/s5 addiu order ahead of s6/s2 setup */
                firstCopyPart = &part[2];
                msg.part.obj = part;
                firstCopy = &g_caster_bone_fixed_mat_0;
                part = &part[3];
                __asm__("" : "+r"(part)); /* DEBT(ORDER): keep addiu s2,s2,5904 ahead of sw v0,12(sp) */
                msg.part.res = resource;
                msg.part.parent = drawParent;
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of transform/heap/idx stores */
                msg.part.transform = &((EgoBoneMat *)hs1)->base;
                secondJoint = &((EgoBoneMat *)hs1)[1];
                msg.part.heap = heap;
                msg.part.idx = 0;
                EgoNdPart_init(a0p);
            }

            parent = &g_scene_root;

            msg.copy.target = firstCopy;
            msg.copy.parent = parent;
            msg.copy.source = &((EgoBoneMat *)hs1)->base;
            EgoFixMat_init(&msg.copy);

            {
                void *res = g_particle_cfg;
                void *a0p = &msg;
                r_5_1.i = 3;
                msg.part.obj = firstCopyPart;
                msg.part.transform = firstCopy;
                msg.part.res = res;
                msg.part.parent = drawParent;
                msg.part.heap = heap;
                msg.part.idx = r_5_1.i;
                EgoNdPart_init(a0p);
            }

            {
                void *v0;
                EgoNdPart *a1;
                void *a0p;
                r_5_1.p = (u8 *)0x01B00000;
                v0 = g_particle_cfg;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep lui a1,0x1b0 paired with g_particle_cfg load before addiu 0x1E70 */
                a1 = (EgoNdPart *)(r_5_1.p + 0x1E70);
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and sw a1,0(sp) ahead of sw v0,12(sp) */
                msg.part.obj = a1;
                msg.part.res = v0;
                msg.part.parent = drawParent;
                msg.part.transform = &secondJoint->base;
                msg.part.heap = heap;
                msg.part.idx = 0;
                EgoNdPart_init(a0p);
            }

            {
                EgoStdMat *secondCopy = &g_caster_bone_fixed_mat_1;
                TransformCopy *a0p = &msg.copy;
                msg.copy.parent = parent;
                __asm__("" : "+r"(a0p) : "m"(msg.copy.parent)); /* DEBT(ORDER): keep sw v0,0(sp) in jal EgoFixMat_init delay slot */
                msg.copy.source = &secondJoint->base;
                msg.copy.target = secondCopy;
                EgoFixMat_init(a0p);
            }

            {
                EgoStdMat *secondCopy;
                void *a0p;
                r_2_1.p = g_particle_cfg;
                r_5_1.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): prevent CSE from hoisting g_caster_bone_fixed_mat_1 across EgoFixMat_init */
                secondCopy = (EgoStdMat *)(r_5_1.p + 0x1860);
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of msg.part.obj store */
                msg.part.obj = part;
                __asm__(""); /* DEBT(ORDER): keep sw s0,0(sp) ahead of sw v0,12(sp) and li v0,3 */
                msg.part.res = r_2_1.p;
                r_2_1.i = 3;
                msg.part.parent = drawParent;
                msg.part.transform = secondCopy;
                msg.part.heap = heap;
                msg.part.idx = r_2_1.i;
                EgoNdPart_init(a0p);
            }

            task->state++;
        }
        break;

    case 22: {
        hv1_1 = (u8 *)0x01B00000;
        __asm__("" :  : "r"(hv1_1)); /* DEBT(ORDER): keep lui v1,0x1b0 for D_01B00580 before MsEffectCheckMotion */
        if (MsEffectCheckMotion(*(s32 *)(hv1_1 + 0x0580)) != 0) {
            EgoBoneMat *firstJoint;
            EgoIVec *rotation;
            EgoVec *position;
            EgoStdMat *transform;
            EgoVec *scale;
            EgoNode *parent;
            float rate;
            float oneF;

            {
                ModelLight *light = &g_bg_light;
                float f0 = 0.5f;
                register u8 *hs4 __asm__("$20"); /* DEBT(REG): pin $s4 for g_caster_bone_mats base so lui s4 precedes s1/s0/s5 while addiu s4 follows s5 */
                register u8 *hs5 __asm__("$21"); /* DEBT(REG): pin $s5 for D_01B01470 base so lui s5 follows s0 while addiu s5 precedes s4 */
                void *a0p;
                rate = 0.3f;
                light->color[0] = f0;
                hs4 = (u8 *)0x01B00000;
                msg.fade.object = light;
                hs1 = (u8 *)0x01B00000;
                light->factors[3] = f0;
                r_16_1 = (u8 *)0x01B00000;
                light->factors[2] = f0;
                hs5 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(hs4), "+r"(hs1), "+r"(r_16_1), "+r"(hs5)); /* DEBT(ORDER): pair lui s4/s1/s0/s5 with p9a0 float stores ahead of addiu offsets */
                light->factors[1] = f0;
                position = (EgoVec *)(r_16_1 + 0x1290);
                light->factors[0] = f0;
                rotation = (EgoIVec *)(hs1 + 0x1040);
                light->color[2] = f0;
                transform = (EgoStdMat *)(hs5 + 0x1470);
                __asm__ volatile("" : "+r"(position) : "r"(rotation), "r"(transform)); /* DEBT(ORDER): keep addiu s0/s1/s5 ahead of p9call->color[1] and addiu s4 */
                light->color[1] = f0;
                firstJoint = (EgoBoneMat *)(hs4 + 0x19B0);

                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp ahead of msg.fade.mode/msg.fade.rate stores */
                msg.fade.mode = 0;
                __asm__(""); /* DEBT(ORDER): keep sw zero,4(sp) ahead of swc1 $f21,8(sp) */
                msg.fade.rate = rate;
                EgoBgVal_start_fade(a0p);
            }

            scale = &position[2];
            oneF = 1.0f;
            parent = &g_scene_root;
            msg.vector.obj = scale;
            msg.vector.parent = parent;
            EgoVec_init(&msg);

            scale->v.w = rate;
            {
                void *a0p = &msg;
                scale->v.x = oneF;
                scale->v.y = oneF;
                scale->v.z = oneF;
                msg.rotation.obj = rotation;
                msg.rotation.parent = parent;
                EgoIVec_init(a0p);
            }

            rotation->v.x = 0;
            rotation->v.z = 0x8BB8;
            rotation->v.y = 0;

            msg.vector.obj = position;
            msg.vector.parent = parent;
            EgoVec_init(&msg);

            {
                float fm15 = -1.5f;
                void *a0p;
                a0p = &msg;
                msg.matrix.parent = &firstJoint->base;
                position->v.x = fm15;
                msg.matrix.n0 = position;
                msg.matrix.n1 = rotation;
                position->v.z = 0.0f;
                position->v.w = oneF;
                position->v.y = oneF;
                msg.matrix.obj = transform;
                msg.matrix.ringParent = parent;
                msg.matrix.n2 = scale;
                EgoStdMat_init(a0p);
            }

            {
                EgoNode *drawParent;
                struct HeapMgr *heap;
                {
                    u8 *hs0;
                    void *v0;
                    void *a0p;
                    r_5_1.p = (u8 *)0x01B10000;
                    hs0 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(hs0)); /* DEBT(ORDER): keep s0/s1 base setup ahead of g_particle_cfg load and prevent GCSE hoisting of constant 1 */
                    v0 = *(void **)(r_5_1.p + 0x065C);
                    drawParent = (EgoNode *)(hs0 + 0x0978);
                    heap = &g_particle_heap_mgr;
                    hv1_1 = (u8 *)g_caster_bone_offset_parts;
                    r_5_1.i = 1;
                    __asm__(""); /* DEBT(ORDER): keep li a1,1 ahead of msg.part.obj store */
                    msg.part.obj = (EgoNdPart *)hv1_1;
                    __asm__(""); /* DEBT(ORDER): keep sw v1,0(sp) ahead of sw s5,8(sp) */
                    msg.part.transform = transform;
                    a0p = &msg;
                    msg.part.res = v0;
                    msg.part.parent = drawParent;
                    msg.part.heap = heap;
                    msg.part.idx = r_5_1.i;
                    EgoNdPart_init(a0p);
                }

                {
                    u8 *hv0 = (u8 *)0x01B00000;
                    void *a0p = &msg;
                    EgoIVec *secondRotation;
                    __asm__ volatile("" : "+r"(hv0), "+r"(a0p)); /* DEBT(ORDER): prevent CSE from hoisting g_caster_bone_offset_rot_1 into s0 across EgoIVec_init */
                    secondRotation = (EgoIVec *)(hv0 + 0x1070);
                    msg.rotation.parent = parent;
                    msg.rotation.obj = secondRotation;
                    EgoIVec_init(a0p);
                }

                {
                    s32 v0_m3000;
                    void *a0p;
                    hv1_1 = (u8 *)&g_caster_bone_offset_rot_1;
                    v0_m3000 = -0xBB8;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__("" : "+r"(r_5_1.p) : "r"(hv1_1), "r"(v0_m3000)); /* DEBT(ORDER): keep lui a1,0x1b0 and li v0,-3000 ahead of g_caster_bone_offset_rot_1 stores */
                    ((EgoIVec *)hv1_1)->v.x = 0;
                    r_5_1.p += 0x12C0;
                    __asm__(""); /* DEBT(ORDER): keep addiu a1,a1,4800 between v.x and v.z stores */
                    ((EgoIVec *)hv1_1)->v.z = v0_m3000;
                    a0p = &msg;
                    ((EgoIVec *)hv1_1)->v.y = 0;
                    msg.vector.obj = (EgoVec *)r_5_1.p;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep sw s2,4(sp) in jal EgoVec_init delay slot */
                    msg.vector.parent = parent;
                    EgoVec_init(a0p);
                }

                {
                    float f1 = 1.5f;
                    u8 *hv0 = (u8 *)0x01B00000;
                    float f0 = -1.0f;
                    EgoVec *secondPosition;
                    u8 *hv1;
                    EgoBoneMat *secondJoint;
                    EgoIVec *secondRotation;
                    void *a0p;
                    __asm__ volatile("" : "+r"(hv0) : "f"(f0)); /* DEBT(ORDER): keep 1.5f/$f1, lui v0, -1.0f/$f0 ordered ahead of D_01B012C0 addiu */
                    secondPosition = (EgoVec *)(hv0 + 0x12C0);
                    hv1 = (u8 *)0x01B00000;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(hv1), "+r"(r_5_1.p)); /* DEBT(ORDER): prevent CSE from merging D_01B01B10/D_01B01070 bases with earlier uses */
                    secondPosition->v.x = f1;
                    secondJoint = (EgoBoneMat *)(hv1 + 0x1B10);
                    secondPosition->v.y = f0;
                    secondRotation = (EgoIVec *)(r_5_1.p + 0x1070);
                    secondPosition->v.w = oneF;
                    a0p = &msg;
                    msg.matrix.n0 = secondPosition;
                    msg.matrix.ringParent = parent;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and the position and ring parent stores ahead of the remaining matrix arguments */
                    msg.matrix.parent = &secondJoint->base;
                    msg.matrix.n1 = secondRotation;
                    msg.matrix.n2 = scale;
                    secondPosition->v.z = 0.0f;
                    __asm__(""); /* DEBT(ORDER): keep sw zero,40(v0) ahead of D_01B015C0 materialization in v0 */
                    r_2_1.p = &D_01B015C0;
                    msg.matrix.obj = r_2_1.p;
                    EgoStdMat_init(a0p);
                }

                {
                    u8 *hv1 = (u8 *)0x01B10000;
                    EgoNdPart *a1;
                    EgoStdMat *secondTransform;
                    s32 one;
                    void *a0p;
                    r_5_1.p = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(r_5_1.p)); /* DEBT(ORDER): keep lui a1,0x1b0 for D_01B02270 paired with g_particle_cfg load */
                    r_2_1.p = *(void **)(hv1 + 0x065C);
                    a1 = (EgoNdPart *)(r_5_1.p + 0x2270);
                    msg.part.obj = a1;
                    secondTransform = &D_01B015C0_b;
                    one = 1;
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): keep move a0,sp and li a1,1 ahead of msg.part.parent/transform/res stores */
                    msg.part.parent = drawParent;
                    msg.part.transform = secondTransform;
                    msg.part.res = r_2_1.p;
                    msg.part.heap = heap;
                    msg.part.idx = one;
                    EgoNdPart_init(a0p);
                }
            }

            MsEffectSetMotion(D_01B00580_b, 0xB4);
            task->state++;
            task->timer = 0;
        }
        break;
    }

    case 23:
        if (task->timer >= 4) {
            EgoChrAng *facing = &g_caster_ang;
            EgoNode *parent = &g_scene_root;
            EgoStdMat *transform = &g_hit_part_mat;
            EgoChrPos2 *position = &g_target_pos;
            EgoVec *scale = &g_hit_part_scale;
            EgoNdPart *part = &g_hit_part;

            msg.facing.obj = facing;
            msg.facing.parent = parent;
            EgoChrAng_init(&msg);

            {
                u8 actor = D_01B00580;
                msg.vector.obj = scale;
                facing->chrId = actor;
                msg.vector.parent = parent;
                EgoVec_init(&msg);
            }

            {
                float f0 = 1.0f;
                float f1 = 0.6f;
                EgoStdMat *frame = &g_root_mat;
                scale->v.x = f0;
                scale->v.y = f0;
                scale->v.z = f0;
                scale->v.w = f1;
                msg.matrix.ringParent = parent;
                msg.matrix.parent = frame;
                msg.matrix.n0 = &position->base;
                msg.matrix.n1 = &facing->base;
                msg.matrix.n2 = scale;
                msg.matrix.obj = transform;
                EgoStdMat_init(&msg);
            }

            {
                void *resource = g_particle_cfg;
                EgoNode *drawParent = &g_effect_root;
                struct HeapMgr *heap = &g_particle_heap_mgr;
                transform->order = 1;
                msg.part.obj = part;
                msg.part.parent = drawParent;
                msg.part.transform = transform;
                msg.part.res = resource;
                msg.part.heap = heap;
                msg.part.idx = 2;
                EgoNdPart_init(&msg);
            }

            MsSetDamage(D_01B00580, -5, 0);
            {
                u32 st = task->state;
                task->timer = 0;
                task->state = st + 1;
            }
        }
        break;

    case 24:
        if (task->timer >= 16) {
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;

            msg.restore.fade.object = &g_bg_light;
            msg.restore.fade.mode = 0;
            msg.restore.fade.rate = 0.05f;
            msg.restore.endThreshold = 1.0f;
            EgoBgVal_start_fade_with_threshold(&msg);

            MsEffectSetMotion(D_01B00580, 0xB5);
            task->state++;
        }
        break;

    case 25:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            task->state = 30;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30: {
        EgoTgts *targets = &g_target_group;
        s32 frames = MsEffectSetMotion(D_01B00580, 0xB6);
        MsSetMove(D_01B00580, 1, targets->chrs[0].id, 0.0f, frames, 0, 0, 0.0f, 1.0f, 0.0f, 0.0f);
        task->state++;
    } break;

    case 31:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            MsEffectSetMotion(D_01B00580, 0xB7);
            task->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            task->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        MsEffectEndMotion(D_01B00580, 0);
        ego_task_unlink(call->task);
        break;
    }

    task->timer++;
}
