/* PAL 0x01B09828, container 09217. Breath effect dispatcher. */
#include "ffx/oef2.h"
#include "p6_character_group.h"
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    float f1C;
    float f20;
    float f24;
    u32 pad28;
    s32 timer;
} BreathSceneWork;

typedef struct {
    EgoVec base;
    u8 pad30[8];
    float f38;
    u8 pad3C[0x14];
} BonePos8190;

typedef struct {
    EgoVec base;
    u8 pad30[0xC];
    EgoChr *chr;
    u8 pad40[4];
    u8 mode;
    u8 pad45[0xB];
} ChrPos80A0;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x14];
} ThTgt7A30;

typedef struct {
    u8 pad00[0x34];
    u8 b34;
    u8 pad35[0x1F];
    u8 b54;
    u8 pad55[0xB];
} ThCst7910;

typedef struct {
    u8 pad00[3];
    u8 b03;
    u8 pad04[3];
    u8 b07;
    u8 pad08[0x1C];
    float f24;
} Data6A0;

extern struct Oef2Hdr *g_effect_oef2;
extern Data6A0 D_01B006A0;
extern u8 D_01B006F0[4];
extern u32 g_effect_id;
extern u32 g_caster_id;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 D_01B00B20[];
extern ThCst7910 g_breath_paths[8];
extern ThTgt7A30 D_01B07A30[8];
extern EgoTgts g_target_group;
extern EgoChrAng g_caster_ang;
extern ChrPos80A0 g_target_positions[8];
extern BonePos8190 g_breath_origin_pos;
extern EgoVec g_origin_part_scale;
extern EgoVec g_hit_part_scales[8];
extern EgoStdMat g_origin_part_mat;
extern EgoStdMat g_hit_part_mats[8];
extern EgoNdPart g_origin_part;
extern EgoNdPart D_01B08DB0[8];
extern EgoSe g_breath_ses[2];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern Chr *MsGetChrHandle(int arg);
extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_get_flag_800(void *);
extern void EgoThCst_init(void *);
extern void EgoTgts_init(void *);
extern void EgoChrPos2_init(void *);
extern void EgoBonePos_init(void *);

static __inline__ void call_tgts_init(EgoTgts *group, EgoNode *parent, u32 sourceId, u32 context, u8 flags)
{
    struct { EgoTgts *group; EgoNode *parent; u32 sourceId; u32 context; u8 flags; } m;
    m.group = group;
    m.parent = parent;
    m.sourceId = sourceId;
    m.context = context;
    m.flags = flags;
    EgoTgts_init(&m);
}

static __inline__ void call_bone_pos_init(BonePos8190 *pos, EgoNode *parent, Chr *chr, int bone)
{
    struct { BonePos8190 *pos; EgoNode *parent; Chr *chr; int bone; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    m.bone = bone;
    EgoBonePos_init(&m);
}

static __inline__ void call_chr_pos_init(ChrPos80A0 *pos, EgoNode *parent, EgoChr *chr)
{
    struct { ChrPos80A0 *pos; EgoNode *parent; EgoChr *chr; } m;
    m.pos = pos;
    m.parent = parent;
    m.chr = chr;
    EgoChrPos2_init(&m);
}

static __inline__ void call_th_tgt_init_mode3(ThTgt7A30 *tgt, EgoNode *parent, ChrPos80A0 *pos, int aux)
{
    struct { ThTgt7A30 *tgt; EgoNode *parent; ChrPos80A0 *pos; int aux; } m;
    m.tgt = tgt;
    pos->mode = 3;
    m.pos = pos;
    m.parent = parent;
    m.aux = aux;
    EgoThTgt_init_with_aux(&m);
}

static __inline__ void call_th_cst_init(ThCst7910 *cst, EgoNode *parent, ThTgt7A30 *tgt,
                                        BonePos8190 *src, void *resHd, Data6A0 *param, EgoChrAng *ang)
{
    struct {
        ThCst7910 *cst;
        EgoNode *parent;
        ThTgt7A30 *tgt;
        BonePos8190 *src;
        void *resHd;
        Data6A0 *param;
        EgoChrAng *ang;
    } m;
    m.cst = cst;
    m.parent = parent;
    m.tgt = tgt;
    m.src = src;
    m.resHd = resHd;
    m.param = param;
    m.ang = ang;
    EgoThCst_init(&m);
}

void ego_breath_scene_task(EgoTaskCall *ctx)
{
    BreathSceneWork *obj = ctx->context;
    register u32 k160 __asm__("$2"); /* DEBT(REG): keep stride 0xA0 in $v0 for mult $v1,$s1,$v0 in case 20 */
    register u8 *hv1_a __asm__("$3"); /* DEBT(REG): keep $v1 for split 0x01B00000 bases across case 20/21 */
    register union { u8 *b; s32 s; } ha0 __asm__("$4"); /* DEBT(REG): keep $a0 for split 0x01B10000 base and loop bound in case 20 */
    register u8 *ha1 __asm__("$5"); /* DEBT(REG): keep $a1 for split 0x01B00000/0x01B10000 bases across case 20/21 */

    switch (obj->state) {
    case 0:
        call_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        obj->state = 10;
        /* fall through */

    case 10:
        MsEffectSetMotion(g_caster_id, 0xC2);
        obj->timer = 0;
        obj->state++;
        /* fall through */

    case 11: {
        EgoStdMat *p82d0;
        EgoVec *p81e0;
        EgoNdPart *p8ab0;
        BonePos8190 *p8190;
        EgoChrAng *p8060;
        if (obj->timer < 5) {
            break;
        }
        p82d0 = &g_origin_part_mat;
        p81e0 = &g_origin_part_scale;
        p8ab0 = &g_origin_part;
        p8190 = &g_breath_origin_pos;
        p8060 = &g_caster_ang;
        call_bone_pos_init(p8190, &g_scene_root, MsGetChrHandle(g_caster_id), 0x16);

        p8190->f38 = -1.0f;
        ego_chr_ang_init(p8060, &g_scene_root);

        p8060->chrId = (u8)g_caster_id;
        ego_vec_init(p81e0, &g_scene_root);

        p81e0->v.x = 1.0f;
        p81e0->v.y = 1.0f;
        p81e0->v.z = 1.0f;
        p81e0->v.w = 0.3f;

        ego_std_mat_init(p82d0, &g_scene_root, &g_root_mat, &p8190->base, &p8060->base, p81e0);

        p82d0->order = 1;
        ego_part_init(p8ab0, &g_effect_root, p82d0, g_particle_cfg, &g_particle_heap_mgr, 0);

        ego_se_init(&g_breath_ses[0], &g_scene_root, &g_root_mat, &p8190->base, g_effect_oef2, 0);
        ego_se_start(&g_breath_ses[0], 0);

        obj->timer = 0;
        obj->state = 20;
        break;
    }

    case 20:
        if (obj->timer >= 20) {
            void *p0b20;
            ThCst7910 *cst;
            ThTgt7A30 *tgt;
            ChrPos80A0 *pos;
            EgoTgts *list;
            BonePos8190 *p8190 = &g_breath_origin_pos;
            Data6A0 *p6a0 = &D_01B006A0;
            EgoChrAng *p8060 = &g_caster_ang;
            register s32 i __asm__("$17"); /* DEBT(REG): keep loop counter in $s1 over tgt ($s2) / cst ($s3) */
            {
                u8 *hv0 = (u8 *)0x01B00000;
                register u8 *ha2 __asm__("$6") = (u8 *)0x01B00000; /* DEBT(REG): keep g_breath_paths high half in $a2 */
                ha1 = (u8 *)0x01B00000;
                ha0.b = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(hv0), "+r"(ha2), "+r"(ha1), "+r"(ha0.b)); /* DEBT(ORDER): keep 4 lui bases before addiu s6,v0,2848 */
                p0b20 = hv0 + 0x0B20;
                hv1_a = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(hv1_a)); /* DEBT(ORDER): keep lui v1 before addiu s3/s2/s4/s5 */
                cst = (ThCst7910 *)(ha2 + 0x7910);
                tgt = (ThTgt7A30 *)(ha1 + 0x7A30);
                pos = (ChrPos80A0 *)(ha0.b - 0x7F60);
                list = (EgoTgts *)(hv1_a + 0x7B20);
            }

            KeThResHd_Init(p0b20, 6, 0x60);
            i = 0;
            if (list->count > 0) {
                do {
                    {
                        u32 v1m;
                        EgoChr *chr;
                        k160 = sizeof(list->slots[0]);
                        v1m = k160 * i;
                        chr = &((EgoTgts *)((u8 *)list + v1m))->slots[0].character;
                        i++;
                        call_chr_pos_init(pos, &g_scene_root, chr);
                    }
                    call_th_tgt_init_mode3(tgt, &g_scene_root, pos, 0);
                    pos++;
                    tgt->f30 = 15.0f;
                    tgt->f34 = 1.0f;
                    tgt->f38 = 6.0f;
                    call_th_cst_init(cst, &g_scene_root, tgt, p8190, p0b20, p6a0, p8060);
                    tgt++;
                    ha0.s = list->count;
                    cst->b34 |= 0x10;
                    cst->b54 |= 0x01;
                    cst++;
                } while (i < ha0.s);
            }
            ego_se_init(&g_breath_ses[1], &g_scene_root, &g_root_mat, &p8190->base, g_effect_oef2, 1);
            ego_se_start(&g_breath_ses[1], 0);
            obj->timer = 0;
            obj->state++;
        }
        break;

    case 21: {
        s32 cnt;
        u8 *flag;
        s32 j;
        if (obj->timer >= 15) {
            obj->state = 30;
            break;
        }
        {
            u8 *hv0;
            EgoTgts *l0;
            hv1_a = (u8 *)0x01B00000;
            hv0 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1_a), "+r"(hv0)); /* DEBT(ORDER): keep lui v1/v0 before addiu 31520/1776 */
            l0 = (EgoTgts *)(hv1_a + 0x7B20);
            flag = hv0 + 0x06F0;
            cnt = l0->count;
        }
        j = 0;
        if (cnt > 0) {
            float f20;
            EgoNdPart *part;
            ha1 = (u8 *)0x01B10000;
            f20 = 1.0f;
            __asm__("" : "+r"(ha1)); /* DEBT(ORDER): keep lui a1,0x1b1 before 1.0f mtc1 */
            part = (EgoNdPart *)(ha1 - 0x7250);
            __asm__("" : : "r"(j)); /* DEBT(ORDER): keep move s4,zero in blez delay slot */
            do {
                if (*flag == 0) {
                    struct { ThCst7910 *cst; u32 out; } m0;
                    m0.cst = &g_breath_paths[j];
                    EgoThCst_get_flag_800(&m0);
                    if (m0.out != 0) {
                        EgoVec *s0 = &g_hit_part_scales[j];
                        EgoStdMat *s1 = &g_hit_part_mats[j];
                        ChrPos80A0 *s2 = &g_target_positions[j];
                        ego_vec_init(s0, &g_scene_root);
                        s0->v.x = f20;
                        s0->v.y = f20;
                        s0->v.z = f20;
                        s0->v.w = 1.3f;
                        ego_std_mat_init(s1, &g_scene_root, &g_root_mat, &s2->base, &g_root_rot, s0);
                        s1->order = 1;
                        ego_part_init(part, &g_effect_root, s1, g_particle_cfg, &g_particle_heap_mgr, 1);
                        MsSetDamage(g_effect_id, s2->chr->id, 0);
                        *flag = 1;
                        cnt = g_target_group.count;
                    } else {
                        cnt = g_target_group.count;
                    }
                }
                flag++;
                part++;
            } while (++j < cnt);
        }
        {
            u8 *hv0 = (u8 *)0x01B00000;
            Data6A0 *p6a0;
            __asm__("" : "+r"(hv0)); /* DEBT(ORDER): keep lui v0 before 0.8f mtc1 */
            p6a0 = (Data6A0 *)(hv0 + 0x06A0);
            if (p6a0->f24 < 0.8f) {
                float v = p6a0->f24 * 1.2f;
                p6a0->f24 = v;
                if (v > 0.8f) {
                    p6a0->f24 = 0.8f;
                }
            }
        }
        break;
    }

    case 30: {
        u8 *base = (u8 *)0x01B00000;
        float f1 = 1.0f;
        Data6A0 *p6a0;
        s32 st31;
        __asm__ volatile("" : "+r"(base) : "f"(f1)); /* DEBT(ORDER): keep lui a1,0x1b0 before 1.0f mtc1 so case 30/31 share section base */
        p6a0 = (Data6A0 *)(base + 0x06A0);
        st31 = 31;
        obj->f1C = (float)p6a0->b03;
        obj->f20 = (float)p6a0->b07;
        obj->f24 = f1;
        obj->state = st31;
        goto case31_body; /* DEBT(GOTO): share section base lui a1,0x1b0 across case 30/31 fallthrough */

    case 31:
        base = (u8 *)0x01B00000;
    case31_body: {
        Data6A0 *p6a0_31;
        __asm__("" : "+r"(base)); /* DEBT(ORDER): keep addiu v1,a1,1696 in bc1t delay slot */
        p6a0_31 = (Data6A0 *)(base + 0x06A0);
        if (obj->f24 != 0.0f) {
            obj->f24 -= 0.15f;
            if (obj->f24 < 0.0f) {
                obj->f24 = 0.0f;
            }
            p6a0_31->b03 = (s32)(obj->f1C * obj->f24);
            p6a0_31->b07 = (s32)(obj->f20 * obj->f24);
        } else {
            obj->state = 10000;
        }
        break;
    }
    }

    case 10000:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(ctx->task);
        }
        break;
    }

    obj->timer++;
}
