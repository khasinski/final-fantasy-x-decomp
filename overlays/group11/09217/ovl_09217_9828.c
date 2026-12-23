/* PAL 0x01B09828, container 09217. Antigravity effect dispatcher. */
struct Oef2Hdr;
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
} OvlObj9828;

typedef struct {
    u8 pad00[0x20];
    u8 items[8][0xA0];
    s32 count;
} List7B20;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
} Node7A30;

typedef struct {
    u8 pad00[3];
    u8 b03;
    u8 pad04[3];
    u8 b07;
    u8 pad08[0x1C];
    float f24;
} Data6A0;

extern struct Oef2Hdr *D_01B00690;
extern u32 D_01B006F4;
extern u32 D_01B006F8;
extern EgoIVec D_01B00880;
extern EgoStdMat D_01B008B0;
extern EgoNode D_01B00AD8;
extern EgoNode D_01B00AF8;
extern u8 D_01B07910[];
extern List7B20 D_01B07B20;
extern u8 D_01B08060[];
extern u8 D_01B080A0[];
extern u8 D_01B08190[];
extern EgoVec D_01B081E0;
extern u8 D_01B08240[];
extern EgoStdMat D_01B082D0;
extern u8 D_01B086C0[];
extern EgoNdPart D_01B08AB0;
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
extern void EgoChrAng_init(void *);

typedef union {
    void *p;
    u8 *b;
    u32 u;
    s32 s;
} Slot9828;

typedef struct {
    void *w0;
    void *w1;
    u32 w2;
    u32 w3;
    u8 b16;
} InitMsg9828;

static __inline__ void *call_stdmat_at(void *m_ptr, EgoStdMat *mat, EgoNode *parent, EgoStdMat *parentMat,
                                       EgoVec *position, EgoIVec *rotation, EgoVec *scale)
{
    EgoStdMatInit *m = (EgoStdMatInit *)m_ptr;
    m->obj = mat;
    m->ringParent = parent;
    m->parent = parentMat;
    m->n0 = position;
    m->n1 = rotation;
    m->n2 = scale;
    EgoStdMat_init(m);
    return m;
}

static __inline__ void *call_part_at(void *m_ptr, EgoNdPart *part, EgoNode *parent, EgoStdMat *transform,
                                     EgoPartRes *res, struct HeapMgr *heap, int index)
{
    EgoPartArg *m = (EgoPartArg *)m_ptr;
    m->obj = part;
    m->parent = parent;
    m->transform = transform;
    m->res = res;
    m->heap = heap;
    m->idx = index;
    EgoNdPart_init(m);
    return m;
}

static __inline__ void *call_vec_at(void *m_ptr, EgoVec *vec, EgoNode *parent)
{
    struct { EgoVec *vec; EgoNode *parent; } *m = m_ptr;
    m->vec = vec;
    m->parent = parent;
    EgoVec_init(m);
    return m;
}

static __inline__ void *call_se_at(void *m_ptr, EgoSe *se, EgoNode *parent, EgoStdMat *frame,
                                   EgoVec *position, struct Oef2Hdr *res, int index)
{
    struct { EgoSe *se; EgoNode *parent; EgoStdMat *frame; EgoVec *position; struct Oef2Hdr *res; int index; } *m = m_ptr;
    m->se = se;
    m->parent = parent;
    m->frame = frame;
    m->position = position;
    m->res = res;
    m->index = index;
    EgoSe_init(m);
    return m;
}

static __inline__ void *call_se_start_at(void *m_ptr, EgoSe *se, int delay)
{
    struct { EgoSe *se; int delay; } *m = m_ptr;
    m->se = se;
    m->delay = delay;
    EgoSe_start(m);
    return m;
}

void ego_breath_scene_task(EgoTaskCall *ctx)
{
    register Slot9828 ha0 __asm__("$4"); /* DEBT(REG): keep $a0 for split base/loop-bound/flag temps across case 20/21 */
    register Slot9828 ha1 __asm__("$5"); /* DEBT(REG): keep $a1 for split base/flag temps across case 20/21 */
    register Slot9828 hv1_a __asm__("$3"); /* DEBT(REG): keep $v1 for split 0x01B00000 bases across case 20/21 */
    register Slot9828 k160 __asm__("$2"); /* DEBT(REG): keep $v0 for stride 0xA0 and split bases in case 20/21 */
    OvlObj9828 *obj = ctx->context;
    union {
        Slot9828 w[16];
        InitMsg9828 init;
        struct {
            Slot9828 m0[4];
            Slot9828 m1[4];
            void *m2[6];
        } s;
    } msg;
    s32 i;

    switch (obj->state) {
    case 0:
        msg.init.w0 = &D_01B07B20;
        msg.init.w1 = &D_01B00AD8;
        msg.init.w2 = D_01B006F4;
        msg.init.w3 = 0;
        msg.init.b16 = 1;
        EgoTgts_init(&msg);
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
        u8 *p8190;
        u8 *p8060;
        if (obj->timer < 5) {
            break;
        }
        p82d0 = &D_01B082D0;
        p81e0 = &D_01B081E0;
        p8ab0 = &D_01B08AB0;
        p8190 = D_01B08190;
        p8060 = D_01B08060;
        msg.w[2].p = MsGetChrHandle(D_01B006F8);
        msg.w[3].u = 0x16;
        msg.w[0].p = p8190;
        msg.w[1].p = &D_01B00AD8;
        EgoBonePos_init(&msg);

        *(float *)(p8190 + 0x38) = -1.0f;
        msg.w[0].p = p8060;
        msg.w[1].p = &D_01B00AD8;
        EgoChrAng_init(&msg);

        p8060[0x34] = *(u8 *)&D_01B006F8;
        call_vec_at(&msg, p81e0, &D_01B00AD8);

        p81e0->v.x = 1.0f;
        p81e0->v.y = 1.0f;
        p81e0->v.z = 1.0f;
        p81e0->v.w = 0.3f;

        call_stdmat_at(&msg, p82d0, &D_01B00AD8, &D_01B008B0, (EgoVec *)p8190, (EgoIVec *)p8060, p81e0);

        p82d0->order = 1;
        call_part_at(&msg, p8ab0, &D_01B00AF8, p82d0, D_01B15BA4, &D_01B15B78, 0);

        call_se_at(&msg, &D_01B090B0[0], &D_01B00AD8, &D_01B008B0, (EgoVec *)p8190, D_01B00690, 0);
        call_se_start_at(&msg, &D_01B090B0[0], 0);

        obj->timer = 0;
        obj->state = 20;
        break;
    }

    case 20: {
        u8 *p0b20;
        u8 *p7910;
        u8 *p7a30;
        u8 *p80a0;
        List7B20 *list;
        register s32 j __asm__("$17"); /* DEBT(REG): keep loop counter in $s1 over p7a30 ($s2) / p7910 ($s3) */
        if (obj->timer < 20) {
            break;
        }
        {
            u8 *hv0 = (u8 *)0x01B00000;
            register u8 *ha2 __asm__("$6") = (u8 *)0x01B00000; /* DEBT(REG): keep D_01B07910 high half in $a2 */
            u8 *hv1;
            ha1.b = (u8 *)0x01B00000;
            ha0.b = (u8 *)0x01B10000;
            __asm__ volatile("" : "+r"(hv0), "+r"(ha2), "+r"(ha1.b), "+r"(ha0.b)); /* DEBT(ORDER): keep 4 lui bases before addiu s6,v0,2848 */
            p0b20 = hv0 + 0x0B20;
            hv1 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): keep lui v1 before addiu s3/s2/s4/s5 */
            p7910 = ha2 + 0x7910;
            p7a30 = ha1.b + 0x7A30;
            p80a0 = ha0.b - 0x7F60;
            list = (List7B20 *)(hv1 + 0x7B20);
        }
        KeThResHd_Init(p0b20, 6, 0x60);
        j = 0;
        {
            if (list->count > 0) {
                do {
                    {
                        u32 v1m;
                        u8 *v0m;
                        k160.u = 0xA0;
                        v1m = k160.u * j;
                        v0m = ((List7B20 *)((u8 *)list + v1m))->items[0];
                        j++;
                        msg.w[0].p = p80a0;
                        msg.w[1].p = &D_01B00AD8;
                        msg.w[2].p = v0m;
                        func_01B0F128(&msg);
                    }

                    msg.w[0].p = p7a30;
                    p80a0[0x44] = 3;
                    msg.w[2].p = p80a0;
                    msg.w[1].p = &D_01B00AD8;
                    p80a0 += 0x50;
                    msg.w[3].u = 0;
                    EgoThTgt_init_with_aux(&msg);

                    {
                        float f2 = 15.0f;
                        u32 hv0_a = 0x01B10000;
                        float f0 = 1.0f;
                        register float f1 __asm__("$f1"); /* DEBT(REG): keep 6.0f in $f1 (local-alloc assigns $f0 due to shorter live range than f0) */
                        u32 hv1;
                        u32 v1_6a0;
                        u32 v0_8060;
                        __asm__("" : "+r"(hv0_a) : "f"(f2)); /* DEBT(ORDER): keep lui v0,0x1b1 after 15.0f mtc1 */
                        k160.u = hv0_a - 0x7E70;
                        f1 = 6.0f;
                        hv1 = 0x01B00000;
                        __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): keep lui v1,0x1b0 before swc1 f2,48(s2) and addiu 1696 after */
                        ((Node7A30 *)p7a30)->f30 = f2;
                        v1_6a0 = hv1 + 0x06A0;
                        ((Node7A30 *)p7a30)->f34 = f0;
                        ha0.p = &msg;
                        ((Node7A30 *)p7a30)->f38 = f1;
                        msg.w[3].u = k160.u;
                        k160.u = 0x01B10000;
                        __asm__("" : "+r"(k160.u)); /* DEBT(ORDER): keep lui v0,0x1b1 before sw s3,0(sp) and addiu -32672 after */
                        v0_8060 = k160.u - 0x7FA0;
                        msg.w[0].p = p7910;
                        __asm__ volatile("" : "+f"(f0), "+f"(f1)); /* DEBT(ORDER): keep f0/f1 ref counts above f2 so f2 allocates $f2 */
                        msg.w[2].p = p7a30;
                        msg.w[1].p = &D_01B00AD8;
                        p7a30 += 0x50;
                        msg.w[4].p = p0b20;
                        __asm__(""); /* DEBT(ORDER): keep sw s6,16(sp) before sw v1,20(sp) and delay-slot sw v0,24(sp) */
                        msg.w[5].u = v1_6a0;
                        msg.w[6].u = v0_8060;
                        EgoThCst_init(ha0.p);
                    }

                    {
                        ha0.s = list->count;
                        p7910[0x34] |= 0x10;
                        p7910[0x54] |= 0x01;
                        p7910 += 0x60;
                        if (j >= ha0.s) {
                            break;
                        }
                    }
                } while (1);
                hv1_a.b = (u8 *)0x01B00000;
            } else {
                hv1_a.b = (u8 *)0x01B00000;
            }

            {
                void *d690;
                void *ad8;
                u8 *p90e8;
                ha0.b = (u8 *)0x01B10000;
                __asm__("" : "+r"(ha0.b)); /* DEBT(ORDER): keep lui a0,0x1b1 before lw a2,1680(v1) */
                d690 = *(void **)(hv1_a.b + 0x0690);
                ad8 = &D_01B00AD8;
                p90e8 = ha0.b - 0x6F18;
                msg.w[1].p = ad8;
                {
                    u32 hv0_2 = 0x01B10000;
                    u32 v0_8190;
                    void *a0p;
                    hv1_a.p = &D_01B008B0;
                    ha1.u = 1;
                    __asm__ volatile("" : "+r"(hv0_2)); /* DEBT(ORDER): keep lui v0,0x1b1 before addiu v1/li a1 and addiu v0,-32368 after */
                    v0_8190 = hv0_2 - 0x7E70;
                    msg.w[2].p = hv1_a.p;
                    a0p = &msg;
                    msg.w[3].u = v0_8190;
                    msg.w[4].p = d690;
                    __asm__("" : "+r"(ha1.u)); /* DEBT(ORDER): keep sw a1,20(sp) after sw a2,16(sp) */
                    msg.w[5].u = ha1.u;
                    msg.w[0].p = p90e8;
                    EgoSe_init(a0p);
                }

                msg.w[0].p = p90e8;
                msg.w[1].u = 0;
                EgoSe_start(&msg);
            }
        }

        obj->timer = 0;
        obj->state++;
        break;
    }

    case 21: {
        s32 cnt;
        u8 *p6f0;
        s32 j;
        if (obj->timer >= 15) {
            obj->state = 30;
            break;
        }
        {
            u8 *hv1 = (u8 *)0x01B00000;
            List7B20 *l0;
            k160.b = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(hv1), "+r"(k160.b)); /* DEBT(ORDER): keep lui v1/v0 before addiu 31520/1776 (prevent D_01B07B20+1312 folding) */
            l0 = (List7B20 *)(hv1 + 0x7B20);
            p6f0 = k160.b + 0x06F0;
            cnt = l0->count;
        }
        j = 0;
        if (cnt > 0) {
            float f20;
            u8 *p8db0;
            ha1.b = (u8 *)0x01B10000;
            f20 = 1.0f;
            __asm__("" : "+r"(ha1.b)); /* DEBT(ORDER): keep lui a1,0x1b1 before 1.0f mtc1 and addiu s8,-29264 after */
            p8db0 = ha1.b - 0x7250;
            __asm__("" :  : "r"(j)); /* DEBT(ORDER): keep move s4,zero in blez delay slot before p1/p2 setup */
            do {
                if (*p6f0 == 0) {
                    msg.w[0].p = D_01B07910 + j * 0x60;
                    EgoThCst_get_flag_800(&msg);
                    if (msg.w[1].u != 0) {
                        EgoVec *s0 = (EgoVec *)(D_01B08240 + j * 0x30);
                        EgoStdMat *s1 = (EgoStdMat *)(D_01B086C0 + j * 0x150);
                        u8 *s2 = D_01B080A0 + j * 0x50;
                        call_vec_at(&msg.s.m1, s0, &D_01B00AD8);

                        s0->v.x = f20;
                        s0->v.y = f20;
                        s0->v.z = f20;
                        s0->v.w = 1.3f;
                        call_stdmat_at(&msg.s.m2, s1, &D_01B00AD8, &D_01B008B0, (EgoVec *)s2, &D_01B00880, s0);

                        s1->order = 1;
                        call_part_at(&msg.s.m1, (EgoNdPart *)p8db0, &D_01B00AF8, s1, D_01B15BA4, &D_01B15B78, 1);

                        MsSetDamage(D_01B006F4, *(u32 *)(*(u8 **)(s2 + 0x3C) + 0x54), 0);
                        *p6f0 = 1;
                        cnt = D_01B07B20.count;
                    } else {
                        cnt = D_01B07B20.count;
                    }
                }
                p6f0++;
                p8db0 += 0x100;
            } while (++j < cnt);
        }
        {
            u8 *hv0 = (u8 *)0x01B00000;
            Data6A0 *p6a0;
            __asm__("" : "+r"(hv0)); /* DEBT(ORDER): keep lui v0 before 0.8f mtc1 and coalesce addiu v0,v0,1696 */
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
        u8 *ha1 = (u8 *)0x01B00000;
        float f1 = 1.0f;
        Data6A0 *p6a0;
        s32 st31;
        __asm__ volatile("" : "+r"(ha1) : "f"(f1)); /* DEBT(ORDER): keep lui a1,0x1b0 before 1.0f mtc1 so case 30/31 share section base */
        p6a0 = (Data6A0 *)(ha1 + 0x06A0);
        st31 = 31;
        obj->f1C = (float)p6a0->b03;
        obj->f20 = (float)p6a0->b07;
        obj->f24 = f1;
        obj->state = st31;
        goto case31_body; /* DEBT(GOTO): share section base lui a1,0x1b0 across case 30/31 fallthrough */

    case 31:
        ha1 = (u8 *)0x01B00000;
    case31_body: {
        Data6A0 *p6a0_31;
        __asm__("" : "+r"(ha1)); /* DEBT(ORDER): keep addiu v1,a1,1696 in bc1t delay slot */
        p6a0_31 = (Data6A0 *)(ha1 + 0x06A0);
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
