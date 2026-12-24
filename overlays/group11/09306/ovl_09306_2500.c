/* PAL 0x01B02500, container 09306 (1,292 B). */
#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct Obj2500 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} Obj2500;

typedef struct Arg2500 {
    void *p00;
    Obj2500 *p04;
} Arg2500;

typedef struct Sub0F10 {
    u8 pad00[0x58];
    s32 w58; /* 0x58 */
} Sub0F10;

typedef struct Sub1080 {
    u8 pad00[0x150];
    s32 w150; /* 0x150 */
    s32 w154; /* 0x154 */
} Sub1080;

typedef struct Sub1310 {
    u8 pad00[0x20];
    s32 w20;   /* 0x20 */
    s32 w24;   /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub1310;

typedef struct Sub12B0 {
    u8 pad00[0x20];
    float f20; /* 0x20 */
    float f24; /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub12B0;

typedef struct Sub1040 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub1040;

typedef struct Sub0FB0 {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
} Sub0FB0;

typedef struct Sub13A0 {
    u8 pad00[0x14C];
    u8 b14C; /* 0x14C */
} Sub13A0;

typedef struct Sub1740 {
    u8 pad00[0x38];
} Sub1740;

extern void *D_01B005A0;
extern void *D_01B005A0_b;
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_rot[];
extern u8 D_01B00988_d[];
extern u8 D_01B00988_e[];
extern u8 g_effect_root[];
extern void *g_target_id;
extern Sub0F10 g_caster_ego_chr;
extern Sub0FB0 g_caster_ofs_ang;
extern Sub1040 g_caster_ang;
extern Sub1080 g_caster_bone_mat;
extern Sub12B0 g_start_part_scale;
extern Sub1310 g_caster_bone_offset;
extern Sub1740 g_scene_ses[2];
extern u8 g_pull_task[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

struct Chr;
extern struct Chr *MsGetChrHandle(int arg);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

extern void ego_swallow_pull_start(void *);
extern void EgoChr_start_return_lerp_thunk(void *);
extern void EgoChr_start_lerp_offset_thunk(void *);
extern void EgoChr_calc_arc_height_to_chr_thunk(void *);
extern void EgoChr_init(void *);
extern void EgoVec_init(void *);
extern void EgoBonePos_init(void *);
extern void EgoRtPos_init(void *);
extern void EgoChrAng_init(void *);
extern void EgoOfsIVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoBoneMat_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

typedef struct { void *a; void *b; s32 c; u8 d; } Msg48A8;
typedef struct { void *a; u8 *b; u8 *c; u8 *d; u8 *e; } MsgC330;
typedef struct { u8 *a; u8 *b; void *c; s32 d; } Msg7B18;
typedef struct { void *a; u8 *b; void *c; } Msg9B40;
typedef struct { void *p00; float f04; void *p08; s32 w0C; } Msg42C0;
typedef struct { void *a; u8 *b; float c; } Msg4250;
typedef struct { void *a; float b; } Msg41E0;
typedef struct { void *a; u8 *b; void *c; void *d; u8 *e; s32 f; } MsgDA50;

typedef union {
    struct {
        union {
            void *w[4];
            Msg48A8 m48a8;
            Msg7B18 m7b18;
            Msg9B40 m9b40;
            Msg42C0 m42c0;
        } m0; /* sp+0x00 */
        union {
            void *w[6];
            MsgC330 mc330;
            float f[4];
        } m1; /* sp+0x10 */
    } a;
    struct {
        u8 pad00[0x20];
        union {
            void *w[6];
            Msg4250 m4250;
            Msg41E0 m41e0;
            MsgDA50 mda50;
        } m2; /* sp+0x20 */
    } b;
    struct {
        u8 pad00[0x30];
        void *m3[6]; /* sp+0x30 */
    } c;
    struct {
        u8 pad00[0x50];
        void *m50; /* sp+0x50 */
    } d;
} StackBuf;

/* DEBT(TYPE): pinned $2/$6 carry both pointers and small ints; unpinned locals alter switch branch scheduling and g_caster_ego_chr reg allocation. */
typedef union {
    void *p;
    s32 i;
} Reg2500;

void ego_swallow_scene_task(Arg2500 *a0)
{
    register Reg2500 r6 __asm__("$6"); /* DEBT(REG): keeps arg/temp in a2 for EgoChr_calc_arc_height_to_chr_thunk delay-slot store and g_particle_cfg load */
    register void *r5 __asm__("$5"); /* DEBT(REG): keeps g_target_id/D_01B0FDF0 temps in a1 across case 10/11 */
    register Reg2500 r2 __asm__("$2"); /* DEBT(REG): keeps temp/const values in v0 across case 0/11 */
    StackBuf st;
    Obj2500 *fp = a0->p04;

    switch (fp->state) {
    case 0:
    {
        Sub0F10 *f10 = &g_caster_ego_chr;
        Sub1080 *s1080 = &g_caster_bone_mat;
        Sub1040 *s1040 = &g_caster_ang;
        Sub0FB0 *s0fb0 = &g_caster_ofs_ang;
        u8 *s1270 = g_caster_bone_offset_pos;
        Sub1310 *s1310 = &g_caster_bone_offset;

        {
            s32 w08 = g_caster_id;
            st.a.m0.m48a8.c = w08;
            st.a.m0.m48a8.a = f10;
            st.a.m0.m48a8.b = D_01B00988;
            st.a.m0.m48a8.d = 0;
            EgoChr_init(&st.a.m0.m48a8);
        }
        {
            MsgC330 *s7 = &st.a.m1.mc330;
            s7->b = D_01B00988;
            s7->c = g_root_pos;
            s7->d = g_root_rot;
            s7->e = g_ego_unit_scale;
            s7->a = s1080;
            EgoBoneMat_init(s7);
        }

        s1080->w154 = 0xC;
        s1080->w150 = f10->w58;
        st.a.m0.w[0] = s1310;
        st.a.m0.w[1] = D_01B00988;
        EgoVec_init(st.a.m0.w);

        s1310->f28 = 15.0f;
        s1310->f2C = 1.0f;
        s1310->w20 = 0;
        s1310->w24 = 0;
        st.a.m0.w[0] = s1270;
        st.a.m0.w[1] = D_01B00988;
        st.a.m0.w[2] = s1310;
        st.a.m0.w[3] = s1080;
        EgoRtPos_init(st.a.m0.w);

        {
            r2.p = MsGetChrHandle(g_caster_id);
            st.a.m0.m7b18.c = r2.p;
            st.a.m0.m7b18.a = g_caster_bone_pos;
            r2.i = 0xC;
            st.a.m0.m7b18.d = r2.i;
            st.a.m0.m7b18.b = D_01B00988;
            EgoBonePos_init(&st.a.m0.m7b18);
        }

        st.a.m0.w[0] = s1040;
        st.a.m0.w[1] = D_01B00988;
        EgoChrAng_init(st.a.m0.w);

        s1040->b34 = (u8)g_caster_id;
        st.a.m0.m9b40.b = D_01B00988;
        st.a.m0.m9b40.c = s1040;
        st.a.m0.m9b40.a = s0fb0;
        EgoOfsIVec_init(&st.a.m0.m9b40);

        s0fb0->w30 = 0x1555;
        s0fb0->w34 = 0;
        s0fb0->w38 = 0;
        ego_swallow_pull_start(g_pull_task);
        fp->state = 10;
    }
    /* fallthrough */

    case 10:
    {
        register float *vp __asm__("$23") = st.a.m1.f; /* DEBT(REG): keeps sp+16 vector base in s7 across case 10 */
        float z;
        MsEffectSetMotion(g_caster_id, 0xB2);
        {
            void *f10;
            void *a0m;
            r5 = g_target_id;
            f10 = &g_caster_ego_chr;
            r6.i = -0x71C;

            st.a.m0.m42c0.p00 = f10;
            a0m = st.a.m0.w;
            st.a.m0.m42c0.p08 = r5;
            st.a.m0.m42c0.w0C = r6.i;
            EgoChr_calc_arc_height_to_chr_thunk(a0m);
        }
        {
            float f04;
            void *p00;
            register float f02 __asm__("$f2"); /* DEBT(REG): keeps 0.02f constant in $f2 before delay-slot swc1 */
            Msg4250 *mp;
            void *a0m;
            z = 0.0f;
            mp = &st.b.m2.m4250;
            __asm__("" :  : "r"(mp)); /* DEBT(ORDER): keeps mtc1 zero,$f0 ordered before addiu v0,sp,32 */
            f04 = st.a.m0.m42c0.f04;
            a0m = mp;
            p00 = st.a.m0.m42c0.p00;
            f02 = 0.02f;
            __asm__("" : "+f"(f02), "+r"(a0m) :  : "memory"); /* DEBT(ORDER): keeps 0.02f load and a0=mp before st.a.m1.f stores */
            st.a.m1.f[0] = z;
            __asm__(""); /* DEBT(ORDER): orders swc1 $f0,16(sp) before swc1 $f1,20(sp) */
            st.a.m1.f[1] = f04;

            st.a.m1.f[3] = z;
            st.a.m1.f[2] = z;
            st.b.m2.m4250.a = p00;
            mp->b = (u8 *)vp;
            __asm__("" :  : "f"(z), "r"(p00)); /* DEBT(ORDER): keeps mp->c store in EgoChr_start_lerp_offset_thunk delay slot */
            mp->c = f02;
            EgoChr_start_lerp_offset_thunk(a0m);
        }
        fp->timer = 0;
        fp->state++;
    }
    /* fallthrough */

    case 11:
        if (fp->timer >= 0x19) {
            Sub12B0 *s12b0 = &g_start_part_scale;
            u8 *h4;
            register u8 *h5 __asm__("$21"); /* DEBT(REG): keeps 0x01B00000 hi base for D_01B01640 in s5 */
            Sub13A0 *s13a0;
            u8 *s11e0;
            register Sub0FB0 *s0fb0 __asm__("$19"); /* DEBT(REG): keeps &g_caster_ofs_ang in s3 (prevents s3/s4 swap with s13a0) */
            u8 *s1640;
            void **s1;
            u8 *hv0;
            void *v0;

            hv0 = (u8 *)0x01B00000;
            s1 = st.b.m2.w;
            st.b.m2.w[0] = s12b0;
            __asm__ volatile("" : "+r"(hv0) : "r"(s1)); /* DEBT(ORDER): keeps s1=sp+32 and st.b.m2.w[0] ordered around lui v0,0x1b0 */
            v0 = hv0 + 0x0988;
            h4 = (u8 *)0x01B00000;
            h5 = (u8 *)0x01B00000;
            __asm__("" : "+r"(h4), "+r"(h5) : "r"(v0)); /* DEBT(ORDER): keeps addiu v0,2440 before D_01B013A0/D_01B01640 hi/lo split */
            s13a0 = (Sub13A0 *)(h4 + 0x13A0);
            s11e0 = g_caster_bone_pos;
            s0fb0 = &g_caster_ofs_ang;
            s1640 = h5 + 0x1640;
            __asm__(""); /* DEBT(ORDER): keeps address setup before s1[1]=v0 and EgoVec_init */
            s1[1] = v0;
            EgoVec_init(s1);

            {
                u8 *hd760;
                void *d760;
                register float f0 __asm__("$f0"); /* DEBT(REG): keeps 1.0f in $f0 across s12b0->f28/f20/f24 stores */
                void **q;
                float f1;
                void **a0m;
                hd760 = (u8 *)0x01B00000;
                st.c.m3[0] = s13a0;
                f0 = 1.0f;
                q = st.c.m3;
                __asm__ volatile("" : "+r"(hd760) : "r"(s12b0), "r"(q)); /* DEBT(ORDER): keeps 1.0f load before addiu v1,sp,48 and D_01B00760 lo */
                d760 = hd760 + 0x0760;
                f1 = 0.15f;
                q[2] = d760;
                a0m = q;
                __asm__("" : "+r"(a0m), "+f"(f0) : "f"(f1), "m"(q[2])); /* DEBT(ORDER): keeps f1/q[2]/a0m setup before s12b0->f28 store */
                s12b0->f28 = f0;
                __asm__(""); /* DEBT(ORDER): orders swc1 $f0,40(s0) before D_01B00988 load and f2C store */
                {
                    u8 *d988 = D_01B00988;
                    s12b0->f2C = f1;
                    __asm__(""); /* DEBT(ORDER): orders swc1 $f1,44(s0) before st.c.m3[3..5] stores */
                    st.c.m3[3] = s11e0;
                    st.c.m3[4] = s0fb0;
                    st.c.m3[5] = s12b0;
                    s12b0->f20 = f0;
                    __asm__(""); /* DEBT(ORDER): orders swc1 $f0,32(s0) before swc1 $f0,36(s0) */
                    s12b0->f24 = f0;
                    q[1] = d988;
                    EgoStdMat_init(a0m);
                }
            }

            {
                void *d9a8;
                st.b.m2.w[0] = s1640;
                r6.p = g_particle_cfg;
                d9a8 = g_effect_root;
                r2.i = 1;
                s13a0->b14C = (u8)r2.i;
                r5 = g_particle_heap_mgr;
                s1[1] = d9a8;
                st.b.m2.w[3] = r6.p;
                s1[4] = r5;
                st.b.m2.w[2] = s13a0;
                st.b.m2.w[5] = 0;
                EgoNdPart_init(s1);
            }

            {
                Sub1740 *p0;
                u8 *d6d0;
                r2.p = D_01B005A0;
                p0 = &g_scene_ses[0];
                __asm__(""); /* DEBT(ORDER): orders D_01B005A0/p0 loads before st.b.m2.w[0] store */
                st.b.m2.w[0] = &p0[0];
                __asm__(""); /* DEBT(ORDER): orders st.b.m2.w[0] before g_root_pos load */
                d6d0 = g_root_pos;
                st.b.m2.w[4] = r2.p;
                __asm__(""); /* DEBT(ORDER): orders st.b.m2.w[4] before D_01B00988_d load */
                s1[1] = D_01B00988_d;
                st.b.m2.w[2] = s13a0;
                s1[3] = d6d0;
                st.b.m2.w[5] = 0;
                EgoSe_init(s1);

                st.b.m2.w[0] = &p0[0];
                st.b.m2.w[1] = 0;
                EgoSe_start_thunk(s1);

                {
                    register void *rb2 __asm__("$4"); /* DEBT(REG): keeps D_01B00988_e in a0 before move a0,s1 */
                    r2.p = D_01B005A0_b;
                    rb2 = D_01B00988_e;
                    s1[1] = rb2;
                    st.b.m2.w[2] = s13a0;
                    s1[3] = d6d0;
                    st.b.m2.w[4] = r2.p;
                    s1[5] = (void *)1;
                    st.b.m2.w[0] = &p0[1];
                    EgoSe_init(s1);
                }

                st.b.m2.w[0] = &p0[1];
                st.b.m2.w[1] = 0;
                EgoSe_start_thunk(s1);
            }

            fp->timer = 0;
            fp->state++;
        }
        break;

    case 12:
        if (fp->timer >= 5) {
            fp->timer = 0;
            fp->state = 60;
        }
        break;

    case 60:
        if (fp->timer >= 0x87) {
            Msg41E0 *m = &st.b.m2.m41e0;
            st.b.m2.m41e0.a = &g_caster_ego_chr;
            m->b = 0.01f;
            EgoChr_start_return_lerp_thunk(m);
            fp->state++;
        }
        break;

    case 61:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            fp->state = 10000;
        }
        break;

    case 10000:
        st.d.m50 = a0->p00;
        EgoListItm_unlink(&st.d.m50);
        break;
    }

    fp->timer++;
}
