#include "effect_character.h"
#include "effect_resource_nodes.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x520];
    s32 count;              /* 0x520 */
} SubA340_P2C;

typedef struct {
    u8 pad00[0x18];
    u32 state;              /* 0x018 */
    s32 w1C;                /* 0x01C */
    s32 timer;              /* 0x020 */
    u32 pad24;
    EgoChr *p28;       /* 0x028 */
    SubA340_P2C *p2C;       /* 0x02C */
    u8 pad30[0x660];
    u8 sub690[0x30];        /* 0x690 */
    u8 sub6C0[0x20];        /* 0x6C0 */
    u8 sub6E0[0x10];        /* 0x6E0 */
    u8 sub6F0[0x20];        /* 0x6F0 */
    float v710[4];          /* 0x710 */
    u8 sub720[0x20];        /* 0x720 */
    float v740[4];          /* 0x740 */
    u8 sub750[0x30];        /* 0x750 */
    u8 sub780[0x150];       /* 0x780 */
    u8 sub8D0[0x238];       /* 0x8D0 */
    u32 wB08;               /* 0xB08 */
    u8 padB0C[0x14];
    u8 subB20[0xE8];        /* 0xB20 */
    u32 wC08;               /* 0xC08 */
    u8 padC0C[0x14];
    u8 subC20[0x10];        /* 0xC20 */
} ObjA340;

typedef struct {
    void *p00;              /* 0x00 */
    ObjA340 *obj;           /* 0x04 */
} ArgA340;

extern u8 g_sym_0650[];
extern u8 g_ptr_0738[];
extern u8 g_sym_0b28[];
extern s32 g_tbl_06a0[];

extern void EgoThCst_get_flag_800(void *m);
extern void func_01B261F0(void *m);
extern void KeVu0CopyVecXYZ(void *dst, void *src);
extern void func_01B28CC0(void *m);
extern void func_01B2BC98(void *m);
extern void func_01B26338(void *m);
extern void func_01B26240(void *m);
extern void func_01B28DB8(void *m);
extern void func_01B28D10(void *m);
extern void EgoNode_detach(void *m);
extern void func_01B20F88(void *m);
extern void func_01B27968(void *m);
extern void func_01B278C0(void *m);
extern void EgoListItm_unlink(void *m);
extern void func_01B2CCC8(void *m);

void total_annihilation_bolt_task(ArgA340 *arg)
{
    ArgA340 *arg_r = arg;
    ObjA340 *o = arg_r->obj;
    void *m0[4];            /* sp+0x00 */
    union {
        void *raw[10];
        struct {
            u8 pad[0x10];
            ComponentTransformInit tr;
        } m2;
    } u1;                   /* sp+0x10..0x37 */
    void *c0[1];            /* sp+0x40 */
    void *c1[1];            /* sp+0x44 */
    void *c2[1];            /* sp+0x48 */
    void *c3[1];            /* sp+0x4C */
    void *c4[1];            /* sp+0x50 */
    void *c5[1];            /* sp+0x54 */
    void *c6[1];            /* sp+0x58 */
    void *c7[1];            /* sp+0x5C */
    void *c8[1];            /* sp+0x60 */
    void *c9[1];            /* sp+0x64 */
    void *c10[1];           /* sp+0x68 */
    void *c11[1];           /* sp+0x6C */
    void *c12[1];           /* sp+0x70 */
    void *c13[1];           /* sp+0x74 */
    void *c14[1];           /* sp+0x78 */
    void *c15[1];           /* sp+0x7C */
    void *c16[1];           /* sp+0x80 */
    void *c17[1];           /* sp+0x84 */
    s32 i;

retry:
    switch (o->state) {
    case 0:
        o->state = 0x10;
        goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x10:
        m0[0] = o->subC20;
        EgoThCst_get_flag_800(m0);
        if (m0[1] != 0) {
            u8 *m0_0 = (u8 *)m0[0];
            u8 *sub6f0 = o->sub6F0;
            u8 *s0b08 = g_ptr_0738 + 0x3D0;
            void **p1 = u1.raw;
            u8 *s2 = *(void **)(m0_0 + 0x30);
            u8 *sub720;
            u8 *sub8d0;

            u1.raw[0] = sub6f0;
            p1[1] = s0b08;
            func_01B261F0(p1);

            sub720 = o->sub720;
            sub8d0 = o->sub8D0;
            KeVu0CopyVecXYZ(o->v710, s2 + (*(u8 *)(s2 + 0x36) * 0x30 + 0x40));

            u1.raw[0] = sub720;
            o->v710[3] = 1.0f;
            p1[1] = s0b08;
            func_01B261F0(p1);

            sceVu0CopyVector(o->v740, o->sub6E0);
            {
                ComponentTransformInit *p2 = &u1.m2.tr;
                /* DEBT(REG): Keep componentData in $3 and rotation in $5 so p2 stays in $2. */
                register u8 *s8e0 __asm__("$3");
                register u8 *s8b0 __asm__("$5");
                float f = o->v740[3] * 0.65f;
                s8e0 = g_sym_0650 + 0x290;
                u1.m2.tr.object = (ComponentTransformNode *)sub8d0;
                p2->parent = s0b08;
                p2->componentData = (ComponentTransformNode *)s8e0;
                s8b0 = g_sym_08b0;
                o->v740[3] = f;
                u1.m2.tr.position = sub6f0;
                p2->rotation = s8b0;
                u1.m2.tr.scale = sub720;
                func_01B28CC0(p2);
            }

            {
                void *ptr = g_ptr_2e0d4;
                u8 *s0b28 = g_sym_0b28;
                u8 *subb20 = o->subB20;
                u8 *s2e0a8 = (u8 *)0x01B30000;
                /* DEBT(REG): Keep c3 in $6 to match the original register allocation. */
                register void *c3 __asm__("$6");
                /* DEBT(ORDER): Keep all four address loads before the first message store. */
                __asm__ volatile("" : "+r"(ptr), "+r"(s0b28), "+r"(subb20), "+r"(s2e0a8) : "m"(p1[1]));
                u1.raw[0] = subb20;
                s2e0a8 -= 0x1F58;
                p1[1] = s0b28;
                u1.raw[2] = sub8d0;
                c3 = (void *)3;
                u1.raw[3] = ptr;
                p1[4] = s2e0a8;
                p1[5] = c3;
                func_01B2BC98(p1);
            }

            if (o->w1C != 0) {
                for (i = 0; i < o->p2C->count; i++) {
                    u8 *e = (u8 *)o->p2C + i * 0xA0;
                    MsDamageSetMotion(*(s32 *)(e + 0x74), g_tbl_06a0[MsRnd() & 1], 1);
                    {
                        u8 *p = (u8 *)o->p2C + i * 0xA0;
                        MsSetDamage(g_ptr_0730, *(s32 *)(p + 0x74), 6);
                    }
                }
            } else {
                MsDamageSetMotion(o->p28->id, g_tbl_06a0[MsRnd() & 1], 1);
            }
            o->state = 0x1000;
        }
        break;
    case 0x1000:
        {
            i = o->wB08 & 4;
            i &= o->wC08;
            if (i) {
            c0[0] = o->sub6F0;
            func_01B26338(c0);
            c1[0] = o->sub6F0;
            func_01B26240(c1);
            c2[0] = o->sub720;
            func_01B26338(c2);
            c3[0] = o->sub720;
            func_01B26240(c3);
            c4[0] = o->sub8D0;
            func_01B28DB8(c4);
            c5[0] = o->sub8D0;
            func_01B28D10(c5);
            c6[0] = o->subC20;
            EgoNode_detach(c6);
            c7[0] = o->subC20;
            func_01B20F88(c7);
            c8[0] = o->sub690;
            func_01B26338(c8);
            c9[0] = o->sub690;
            func_01B26240(c9);
            c10[0] = o->sub6C0;
            func_01B26338(c10);
            c11[0] = o->sub6C0;
            func_01B26240(c11);
            c12[0] = o->sub750;
            func_01B27968(c12);
            c13[0] = o->sub750;
            func_01B278C0(c13);
            c14[0] = o->sub780;
            func_01B28DB8(c14);
            c15[0] = o->sub780;
            func_01B28D10(c15);
            c16[0] = arg_r->p00;
            EgoListItm_unlink(c16);
            c17[0] = arg_r->p00;
            func_01B2CCC8(c17);
            o->state = 0x2000;
        }
        }
        break;
    }

    o->timer--;
}
