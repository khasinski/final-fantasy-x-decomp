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

extern struct Oef2Hdr *D_01B00690;
extern Data6A0 D_01B006A0;
extern u8 D_01B006F0[4];
extern u32 D_01B006F4;
extern u32 D_01B006F8;
extern EgoIVec D_01B00880;
extern EgoStdMat D_01B008B0;
extern EgoNode D_01B00AD8;
extern EgoNode D_01B00AF8;
extern u8 D_01B00B20[];
extern ThCst7910 D_01B07910[8];
extern ThTgt7A30 D_01B07A30[8];
extern EgoTgts D_01B07B20;
extern EgoChrAng D_01B08060;
extern ChrPos80A0 D_01B080A0[8];
extern BonePos8190 D_01B08190;
extern EgoVec D_01B081E0;
extern EgoVec D_01B08240[8];
extern EgoStdMat D_01B082D0;
extern EgoStdMat D_01B086C0[8];
extern EgoNdPart D_01B08AB0;
extern EgoNdPart D_01B08DB0[8];
extern EgoSe D_01B090B0[2];
extern struct HeapMgr D_01B15B78;
extern EgoPartRes *D_01B15BA4;

extern Chr *MsGetChrHandle(int arg);
extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_get_flag_800(void *);
extern void EgoThCst_init(void *);
extern void EgoTgts_init(void *);
extern void func_01B0F128(void *);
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
    func_01B0F128(&m);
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
        call_tgts_init(&D_01B07B20, &D_01B00AD8, D_01B006F4, 0, 1);
        obj->state = 10;
        /* fall through */

    case 10:
        MsEffectSetMotion(D_01B006F8, 0xC2);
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
        p82d0 = &D_01B082D0;
        p81e0 = &D_01B081E0;
        p8ab0 = &D_01B08AB0;
        p8190 = &D_01B08190;
        p8060 = &D_01B08060;
        call_bone_pos_init(p8190, &D_01B00AD8, MsGetChrHandle(D_01B006F8), 0x16);

        p8190->f38 = -1.0f;
        ego_chr_ang_init(p8060, &D_01B00AD8);

        p8060->chrId = (u8)D_01B006F8;
        ego_vec_init(p81e0, &D_01B00AD8);

        p81e0->v.x = 1.0f;
        p81e0->v.y = 1.0f;
        p81e0->v.z = 1.0f;
        p81e0->v.w = 0.3f;

        ego_std_mat_init(p82d0, &D_01B00AD8, &D_01B008B0, &p8190->base, &p8060->base, p81e0);

        p82d0->order = 1;
        ego_part_init(p8ab0, &D_01B00AF8, p82d0, D_01B15BA4, &D_01B15B78, 0);

        ego_se_init(&D_01B090B0[0], &D_01B00AD8, &D_01B008B0, &p8190->base, D_01B00690, 0);
        ego_se_start(&D_01B090B0[0], 0);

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
            BonePos8190 *p8190 = &D_01B08190;
            Data6A0 *p6a0 = &D_01B006A0;
            EgoChrAng *p8060 = &D_01B08060;
            register s32 i __asm__("$17"); /* DEBT(REG): keep loop counter in $s1 over tgt ($s2) / cst ($s3) */
            {
                u8 *hv0 = (u8 *)0x01B00000;
                register u8 *ha2 __asm__("$6") = (u8 *)0x01B00000; /* DEBT(REG): keep D_01B07910 high half in $a2 */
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
                        call_chr_pos_init(pos, &D_01B00AD8, chr);
                    }
                    call_th_tgt_init_mode3(tgt, &D_01B00AD8, pos, 0);
                    pos++;
                    tgt->f30 = 15.0f;
                    tgt->f34 = 1.0f;
                    tgt->f38 = 6.0f;
                    call_th_cst_init(cst, &D_01B00AD8, tgt, p8190, p0b20, p6a0, p8060);
                    tgt++;
                    ha0.s = list->count;
                    cst->b34 |= 0x10;
                    cst->b54 |= 0x01;
                    cst++;
                } while (i < ha0.s);
            }
            ego_se_init(&D_01B090B0[1], &D_01B00AD8, &D_01B008B0, &p8190->base, D_01B00690, 1);
            ego_se_start(&D_01B090B0[1], 0);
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
                    m0.cst = &D_01B07910[j];
                    EgoThCst_get_flag_800(&m0);
                    if (m0.out != 0) {
                        EgoVec *s0 = &D_01B08240[j];
                        EgoStdMat *s1 = &D_01B086C0[j];
                        ChrPos80A0 *s2 = &D_01B080A0[j];
                        ego_vec_init(s0, &D_01B00AD8);
                        s0->v.x = f20;
                        s0->v.y = f20;
                        s0->v.z = f20;
                        s0->v.w = 1.3f;
                        ego_std_mat_init(s1, &D_01B00AD8, &D_01B008B0, &s2->base, &D_01B00880, s0);
                        s1->order = 1;
                        ego_part_init(part, &D_01B00AF8, s1, D_01B15BA4, &D_01B15B78, 1);
                        MsSetDamage(D_01B006F4, s2->chr->id, 0);
                        *flag = 1;
                        cnt = D_01B07B20.count;
                    } else {
                        cnt = D_01B07B20.count;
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
        if (MsEffectCheckMotion(D_01B006F8) != 0) {
            MsEffectEndMotion(D_01B006F8, 0);
            ego_task_unlink(ctx->task);
        }
        break;
    }

    obj->timer++;
}
