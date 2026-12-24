#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct 
{
  u8 pad00[0x18];
  u32 state;
  u8 pad1C[0x10];
  s32 timer;
} State27D8;
typedef struct 
{
  void *w00;
  State27D8 *st;
} Ctx27D8;
typedef struct 
{
  u8 pad00[0x20];
  float v[4];
} VecNode27D8;
typedef struct 
{
  u8 pad00[0x20];
  s32 a0;
  s32 a1;
  s32 a2;
  s32 pad2C;
  s32 w30;
  s32 pad34;
  s32 w38;
  s32 w3C;
  u8 pad40[0x10];
} RotNode27D8;
typedef struct 
{
  u8 pad00[0x14C];
  u8 enabled;
  u8 pad14D[3];
  void *w150;
  s32 w154;
  u8 pad158[0x9C];
  s32 w1F4;
} Trans27D8;
typedef struct 
{
  u8 pad00[0x50];
  void *p50;
  u8 pad54[0x94];
  u32 flags;
  u8 padEC[0x14];
} Inst27D8;
typedef struct 
{
  u8 pad00[0x30];
  float v30[4];
  u8 pad40[4];
  u8 b44;
} Node1050;
typedef struct 
{
  u8 pad00[0x38];
  s32 w38;
  u8 pad3C[8];
  float f44;
  float f48;
  float f4C;
} Node1330;
typedef union 
{
  void *p;
  s32 i;
  float f;
  u8 b[4];
} Word27D8;
typedef struct 
{
  Word27D8 w[8];
} Pkt27D8;
extern s32 g_effect_oef2;
extern s32 g_effect_id;
extern s32 g_caster_id;
#define OVL_HI  ((u8 *) 0x01B00000)
#define OVL_HI1 ((u8 *) 0x01B10000)
extern u8 g_root_pos[];
extern u8 g_ego_unit_scale[];
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_effect_root_alias1[] __asm__("g_effect_root");
extern u8 g_particle_heap_mgr_alias1[] __asm__("g_particle_heap_mgr");
extern u8 g_fist_launch_se[];
extern u8 g_start_se[];
extern u8 g_fist_return_se[];
extern u8 g_target_group[];
extern VecNode27D8 g_fist_bone_vecs[2];
extern VecNode27D8 g_fist_return_vecs[2];
extern u8 g_fist_flight[];
extern u8 g_fist_flight_done;
extern RotNode27D8 g_fist_bone_rot;
extern RotNode27D8 g_fist_spins[2];
extern Trans27D8 g_fist_flight_part_mat;
extern Trans27D8 g_fist_bone_mat;
extern u8 g_fist_bone_mat_copy[];
extern u8 g_fist_bone_mat_copy_alias1[] __asm__("g_fist_bone_mat_copy");
extern u8 g_fist_bone_mat_copy_alias2[] __asm__("g_fist_bone_mat_copy");
extern Trans27D8 g_fist_override_mat;
extern Inst27D8 g_arm_parts[2];
extern Inst27D8 g_fist_flight_part;
extern Inst27D8 g_hit_part;
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern void Ch_CalcElement(void *);
extern void MsEffectEndMotion(s32, s32);
extern void EgoSpinVec_init(Pkt27D8 *);
extern void EgoFixMat_init(Pkt27D8 *);
extern void EgoFixMat_copy_from(Pkt27D8 *);
extern void EgoOvrMat_init(Pkt27D8 *);
extern void EgoOvrMat_cleanup(void **);
extern void EgoNode_detach(void **);
extern void EgoLookAng_init(Pkt27D8 *);
extern void EgoGoTgt_init(Pkt27D8 *);
extern void EgoTgts_init(Pkt27D8 *);
extern void EgoVec_init(Pkt27D8 *);
extern void EgoChrPos2_init(Pkt27D8 *);
extern void EgoBonePos_init(Pkt27D8 *);
extern void EgoIVec_init(Pkt27D8 *);
extern void EgoStdMat_init(Pkt27D8 *);
extern void EgoStdMat_free_thunk(void **);
extern void EgoStdMat_detach_thunk(void **);
extern void EgoBoneMat_init(Pkt27D8 *);
extern void EgoSe_start_thunk(Pkt27D8 *);
extern void EgoSe_init(Pkt27D8 *);
extern void EgoNdPart_init(Pkt27D8 *);
extern void EgoNdPart_stop_thunk(void **);
extern void EgoNdPart_free(void **);
extern void EgoListItm_unlink(void **);
void blast_punch_scene_task(Ctx27D8 *ctx)
{
    register void *r2_18_1 __asm__("$18");
    register u8 *p_1000 __asm__("$20");
    register sptr r_2_1 __asm__("$2");
    register u8 *v1_hi __asm__("$3");
    register uptr r_a0 __asm__("$4");
    register uptr r_a1 __asm__("$5");
    register uptr r_a2 __asm__("$6");
    register void *r_s1 __asm__("$17");
    register void *r_s5 __asm__("$21");
  Pkt27D8 p;
  void *d0;
  void *d1;
  void *d2;
  void *d3;
  void *d4;
  void *d5;
  void *d6;
  void *d7;
  void *d8;
  void *d9;
  State27D8 *st = ctx->st;
  again:
  switch (st->state)
  {
    case 0:
      p.w[0].p = g_target_group;
      p.w[1].p = g_scene_root;
      p.w[2].i = g_effect_id;
      p.w[3].i = 0;
      p.w[4].b[0] = 1;
      EgoTgts_init(&p);
      st->state = 10;

    case 10:
    {
      u8 *p_9d8 = g_scene_root;
      VecNode27D8 *p_10a0 = &g_fist_bone_vecs[0];
      VecNode27D8 *p_10d0 = p_10a0 + 1;
      Trans27D8 *p_1780 = &g_fist_bone_mat;
      RotNode27D8 *p_1230 = &g_fist_bone_rot;
      Inst27D8 *p_1c40 = &g_arm_parts[0];
      p.w[0].p = p_10d0;
      p.w[1].p = p_9d8;
      EgoVec_init(&p);
      p_10d0->v[2] = 0.0f;
      p_10d0->v[0] = 1500.0f;
      p_10d0->v[1] = 0.0f;
      p_10d0->v[3] = 1.0f;
      p.w[0].p = p_10a0;
      p.w[1].p = p_9d8;
      EgoVec_init(&p);
      p_10a0->v[0] = 1.0f;
      p_10a0->v[1] = 1.0f;
      p_10a0->v[2] = 1.0f;
      p_10a0->v[3] = 0.03f;
      p.w[0].p = p_1230;
      p.w[1].p = p_9d8;
      EgoIVec_init(&p);
      p_1230->a0 = 0;
      p_1230->a1 = -0x4000;
      p_1230->a2 = 0;
      p.w[0].p = p_1780;
      p.w[1].p = p_9d8;
      p.w[2].p = p_10d0;
      p.w[3].p = p_1230;
      p.w[4].p = p_10a0;
      EgoBoneMat_init(&p);
      p_1780->enabled = 1;
      p_1780->w150 = MsGetChrHandle(g_caster_id);
      p_1780->w154 = 0x63;
      p.w[0].p = p_1c40;
      p.w[1].p = g_effect_root;
      p.w[2].p = p_1780;
      p.w[3].p = g_particle_cfg;
      p.w[4].p = g_particle_heap_mgr;
      p.w[5].i = 0;
      EgoNdPart_init(&p);
      p.w[0].p = g_start_se;
      p.w[1].p = p_9d8;
      p.w[2].p = p_1780;
      p.w[3].p = g_root_pos;
      p.w[4].i = g_effect_oef2;
      p.w[5].i = 0;
      EgoSe_init(&p);
      p.w[0].p = g_start_se;
      p.w[1].i = 0;
      EgoSe_start_thunk(&p);
      st->timer = 0;
      st->state++;
      break;
    }

    case 11:
    {
      u8 *p_11c0;
      u8 *p_9d8;
      VecNode27D8 *p_1100;
      register Trans27D8 *p_1390 __asm__("$23");
      Inst27D8 *p_1d40;
      RotNode27D8 *p_1290;
      void *s2_720;
      u8 *s0_a18;
      if (st->timer < 24)
      {
        break;
      }
      {
        s32 id;
        v1_hi = OVL_HI;
        __asm__("" : "+r"(v1_hi));
        p_11c0 = g_fist_flight;
        r2_18_1 = &g_fist_bone_mat;
        id = *(s32 *) (v1_hi + 0x5F8);
        MsEffectSetMotion(id, 0xBA);
      }
      {
        u8 *v0_18e0;
        p_9d8 = g_scene_root;
        v0_18e0 = g_fist_bone_mat_copy_alias1;
        __asm__("");
        p_1d40 = &g_arm_parts[1];
        *((void * volatile *) (&p.w[2].p)) = r2_18_1;
        *((void * volatile *) (&p.w[0].p)) = v0_18e0;
        {
          Pkt27D8 *a0r = &p;
          __asm__ __volatile__("" : "+r"(a0r));
          p.w[1].p = p_9d8;
          EgoFixMat_init(a0r);
        }
        __asm__("");
        p_1000 = (u8 *) (p_1d40 - 1);
        __asm__ __volatile__("" : "+r"(p_1000));
        {
          Pkt27D8 *a0r = &p;
          v1_hi = g_particle_cfg;
          p.w[0].p = p_1d40;
          r_2_1 = 3;
          __asm__ volatile("" : "+r"(a0r));
          p.w[3].p = v1_hi;
          p.w[5].i = r_2_1;
          v1_hi = g_effect_root_alias1;
          p.w[1].p = v1_hi;
          r_2_1 = (sptr) g_fist_bone_mat_copy;
          p.w[2].p = (void *) r_2_1;
          v1_hi = g_particle_heap_mgr_alias1;
          p.w[4].p = v1_hi;
          EgoNdPart_init(a0r);
        }
      }
      {
        u8 *v0_ac0 = OVL_HI;
        float f0_10;
        register float f1_05 __asm__("$f1");
        v1_hi = OVL_HI;
        __asm__("" : "+r"(v0_ac0), "+r"(v1_hi));
        f0_10 = 10.0f;
        v0_ac0 = v0_ac0 + 0xAC0;
        do {
          f1_05 = 0.5f;
          v1_hi = v1_hi + 0x18E0;
          ((Inst27D8 *) p_1000)->p50 = v1_hi;
          __asm__ __volatile__("" : : "m"(((Inst27D8 *) p_1000)->p50));
          v0_ac0 = v0_ac0 + 0x20;
          p_1100 = (VecNode27D8 *) OVL_HI;
          r_s1 = OVL_HI;
          p_1390 = (Trans27D8 *) OVL_HI;
          r_s5 = OVL_HI;
          __asm__("" : "+r"(p_1100), "+r"(r_s1), "+r"(p_1390), "+r"(r_s5) : "r"(v0_ac0));
          p_1100 = (VecNode27D8 *) (((u8 *) p_1100) + 0x1100);
          r_s1 = ((u8 *) r_s1) + 0x12E0;
          r_s5 = ((u8 *) r_s5) + 0x1A30;
          p_1390 = (Trans27D8 *) (((u8 *) p_1390) + 0x1390);
        } while (0);
        __asm__("" : "+r"(r_s1), "+r"(r_s5) : "r"(p_1390));
        *((void * volatile *) (&p.w[2].p)) = v0_ac0;
        {
          Pkt27D8 *a0r = &p;
          *((volatile float *) (&p.w[3].f)) = f0_10;
          p_1290 = ((RotNode27D8 *) r_s1) - 1;
          *((volatile float *) (&p.w[4].f)) = f1_05;
          *((void * volatile *) (&p.w[0].p)) = p_11c0;
          p.w[1].p = p_9d8;
          EgoGoTgt_init(a0r);
        }
      }
      sceVu0CopyVector(p_11c0 + 0x30, ((u8 *) r2_18_1) + 0xD0);
      p.w[0].p = p_1290;
      p.w[1].p = p_9d8;
      EgoSpinVec_init(&p);
      {
        s32 id = g_caster_id;
        void *r;
        __asm__("");
        p_1290->w30 = 0x1555;
        r = MsGetChrHandle(id);
        p.w[0].p = r_s5;
        p.w[1].p = p_9d8;
        p.w[2].p = p_11c0;
        p.w[4].p = g_ego_unit_scale;
        *((void * volatile *) (&p.w[5].p)) = r;
        p.w[3].p = p_1290;
        p.w[6].i = 0x63;
        p.w[7].i = 0;
        EgoOvrMat_init(&p);
      }
      p.w[0].p = p_1100;
      ((Trans27D8 *) r_s5)->enabled = 1;
      p.w[1].p = p_9d8;
      EgoVec_init(&p);
      p_1100->v[0] = 1.0f;
      p_1100->v[1] = 1.0f;
      p_1100->v[2] = 1.0f;
      p_1100->v[3] = 0.05f;
      p.w[0].p = r_s1;
      p.w[1].p = p_9d8;
      EgoSpinVec_init(&p);
      {
        s32 v1_w30 = p_1290->w30;
        ((RotNode27D8 *) r_s1)->a1 = -0x4000;
        ((RotNode27D8 *) r_s1)->w38 = v1_w30;
        s2_720 = g_root_pos;
        p.w[5].p = p_1100;
        p.w[2].p = r_s5;
        p.w[4].p = r_s1;
        p.w[0].p = p_1390;
        p.w[1].p = p_9d8;
        p.w[3].p = s2_720;
        EgoStdMat_init(&p);
      }
      {
        r_a0 = (uptr) &p;
        r_2_1 = (sptr) g_particle_cfg;
        v1_hi = (u8 *) &g_fist_flight_part;
        p.w[2].p = p_1390;
        p.w[3].p = (void *) r_2_1;
        p.w[0].p = v1_hi;
        __asm__("");
        p.w[4].p = g_particle_heap_mgr;
        p.w[1].p = g_effect_root;
        __asm__("");
        v1_hi = (u8 *) 2;
        p.w[5].p = v1_hi;
        EgoNdPart_init((Pkt27D8 *) r_a0);
      }
      {
        u8 *s0_a18_loc = g_fist_launch_se;
        s32 v1_5f0 = g_effect_oef2;
        r_2_1 = (sptr) g_fist_bone_mat_copy_alias2;
        p.w[1].p = p_9d8;
        p.w[4].i = v1_5f0;
        {
          Pkt27D8 *a0r = &p;
          v1_hi = (u8 *) 2;
          __asm__ __volatile__("" : "+r"(a0r));
          p.w[2].p = (void *) r_2_1;
          p.w[3].p = s2_720;
          p.w[5].p = v1_hi;
          p.w[0].p = s0_a18_loc;
          EgoSe_init(a0r);
        }
        p.w[0].p = s0_a18_loc;
        p.w[1].i = 0;
        EgoSe_start_thunk(&p);
      }
      st->state = 20;
      break;
    }

    case 20:
    {
      u8 *p_ac0;
      Node1330 *p_1330;
      u8 *p_1260;
      Trans27D8 *p_14e0;
      Node1050 *p_1050;
      u8 *p_9d8;
      if (!g_fist_flight_done)
      {
        break;
      }
      {
        float f20_1;
        s32 id;
        void *r;
        v1_hi = OVL_HI;
        p_ac0 = OVL_HI;
        __asm__("" : "+r"(p_ac0) : "r"(v1_hi));
        p_1330 = (Node1330 *) OVL_HI;
        __asm__ __volatile__("" : "+r"(p_1330));
        p_1260 = OVL_HI;
        __asm__("" : "+r"(p_1260)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_14e0 = (Trans27D8 *) OVL_HI;
        r2_18_1 = OVL_HI;
        __asm__("" : "+r"(p_14e0), "+r"(r2_18_1) : "r"(p_1260));
        p_1050 = (Node1050 *) OVL_HI;
        p_1000 = OVL_HI;
        __asm__("" : "+r"(p_1050), "+r"(p_1000));
        id = *(s32 *) (v1_hi + 0x5F8);
        r2_18_1 = ((u8 *) r2_18_1) + 0x1130;
        p_1330 = (Node1330 *) (((u8 *) p_1330) + 0x1330);
        p_1050 = (Node1050 *) (((u8 *) p_1050) + 0x1050);
        p_1260 = p_1260 + 0x1260;
        p_14e0 = (Trans27D8 *) (((u8 *) p_14e0) + 0x14E0);
        p_1000 = p_1000 + 0x1000;
        __asm__ volatile("" : "+r"(p_14e0), "+r"(p_1000) : "r"(p_1260), "r"(p_1050), "r"(p_1330));
        p_ac0 = p_ac0 + 0xAC0;
        r = MsGetChrHandle(id);
        f20_1 = 1.0f;
        __asm__ volatile("" : "+r"(r2_18_1) : "r"(p_1330));
        {
          s32 v1_99;
          p_9d8 = g_scene_root;
          v1_99 = 0x63;
          __asm__("" :  : "r"(p_9d8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((void **) (&p.w[2].p)) = r;
          {
            Pkt27D8 *a0r = &p;
            *((s32 *) (&p.w[3].i)) = v1_99;
            *((void **) (&p.w[0].p)) = p_1000;
            p.w[1].p = p_9d8;
            EgoBonePos_init(a0r);
          }
        }
        p.w[0].p = p_1050;
        p.w[2].p = p_ac0 + 0x20;
        p.w[1].p = p_9d8;
        EgoChrPos2_init(&p);
        {
          u8 v0_3 = 3;
          Pkt27D8 *a0r;
          p.w[0].p = p_1260;
          p_1050->b44 = v0_3;
          a0r = &p;
          __asm__ volatile("" : "+r"(a0r) : "r"(p_9d8));
          p.w[1].p = p_9d8;
          EgoIVec_init(a0r);
        }
        p.w[0].p = p_1330;
        p.w[1].p = p_1260;
        p.w[2].p = p_1050;
        p.w[3].p = p_1000;
        EgoLookAng_init(&p);
        p_1330->w38 = -0x4000;
        p_1330->f48 = f20_1;
        p_1330->f4C = f20_1;
        p_1330->f44 = f20_1;
        p.w[0].p = r2_18_1;
        p.w[1].p = p_9d8;
        EgoVec_init(&p);
        ((VecNode27D8 *) r2_18_1)->v[2] = f20_1;
        ((VecNode27D8 *) r2_18_1)->v[3] = 0.05f;
        p.w[1].p = p_9d8;
        p.w[2].p = g_root_mat;
        p.w[3].p = p_1050;
        p.w[4].p = p_1260;
        p.w[5].p = r2_18_1;
        ((VecNode27D8 *) r2_18_1)->v[1] = f20_1;
        ((VecNode27D8 *) r2_18_1)->v[0] = f20_1;
        p.w[0].p = p_14e0;
        EgoStdMat_init(&p);
        {
          void *a3_cc = g_particle_cfg;
          void *v1_9f8 = OVL_HI;
          r_a1 = (uptr) OVL_HI1;
          {
            u8 v0_1 = 1;
            __asm__("" : "+r"(v1_9f8), "+r"(r_a1) : "r"(a3_cc));
            p_14e0->enabled = v0_1;
            v1_9f8 = ((u8 *) v1_9f8) + 0x9F8;
          }
          r_a1 = r_a1 + 0x6A0;
          __asm__("");
          {
            void *v0_1f40 = &g_hit_part;
            Pkt27D8 *a0r = &p;
            r_a2 = 1;
            __asm__("" : "+r"(a0r) : "r"(v0_1f40), "r"(r_a2) : "memory");
            p.w[0].p = v0_1f40;
            p.w[1].p = v1_9f8;
            p.w[2].p = p_14e0;
            p.w[3].p = a3_cc;
            p.w[4].p = (void *) r_a1;
            p.w[5].i = (s32) r_a2;
            EgoNdPart_init(a0r);
          }
        }
      }
      {
        s32 id;
        __asm__ __volatile__("" : "=r"(r_2_1));
        id = g_caster_id;
        {
          s32 a1_m5 = -5;
          MsSetDamage(id, a1_m5, 0);
        }
      }
      {
        u32 s = st->state;
        st->timer = 0;
        st->state = s + 1;
      }
      break;
    }

    case 21:
      if (MsEffectCheckMotion(g_caster_id))
    {
      st->state = 30;
      goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
      break;

    case 30:
    {
      Trans27D8 *p_1390 = &g_fist_flight_part_mat;
      Inst27D8 *p_1e40 = &g_fist_flight_part;
      Trans27D8 *p_1a30;
      d0 = p_1390;
      EgoStdMat_detach_thunk(&d0);
      d1 = p_1390;
      EgoStdMat_free_thunk(&d1);
      p_1a30 = &g_fist_override_mat;
      if (!(p_1e40->flags & 4))
      {
        d2 = p_1e40;
        EgoNdPart_free(&d2);
      }
      d3 = p_1e40;
      EgoNdPart_stop_thunk(&d3);
      d4 = p_1a30;
      EgoNode_detach(&d4);
      d5 = p_1a30;
      EgoOvrMat_cleanup(&d5);
      MsEffectEndMotion(g_caster_id, 0);
      st->timer = 0;
      st->state++;
    }

    case 31:
    {
      VecNode27D8 *p_1160 = &g_fist_return_vecs[0];
      u8 *p_9d8 = g_scene_root;
      RotNode27D8 *p_1290 = &g_fist_spins[0];
      Trans27D8 *p_1a30 = &g_fist_override_mat;
      p.w[0].p = p_1160;
      p.w[1].p = p_9d8;
      EgoVec_init(&p);
      p_1160->v[0] = 0.05f;
      p_1160->v[2] = 0.012f;
      p_1160->v[3] = 1.0f;
      p_1160->v[1] = 0.0f;
      Ch_CalcElement(MsGetChrHandle(g_caster_id));
      {
        void *r = MsGetChrHandle(g_caster_id);
        p.w[1].p = p_9d8;
        p.w[2].p = p_1160;
        p.w[4].p = g_ego_unit_scale;
        p.w[5].p = r;
        p.w[6].i = 0x63;
        p.w[0].p = p_1a30;
        p.w[3].p = p_1290;
        p.w[7].i = 0;
        EgoOvrMat_init(&p);
      }
      {
        s32 one = 1;
        r_2_1 = -0xB6;
        p_1a30->w1F4 = one;
        r_a2 = 1;
        r_a0 = 0xAAAB;
        p_1290->w3C = r_2_1;
        p_1a30->enabled = (u8) r_a2;
        r_a1 = 0xCCC;
        p_1290->w30 = (s32) r_a1;
        p_1290->a0 = (s32) r_a0;
        st->timer = 0;
        {
          s32 s = st->state;
          __asm__("" : "+r"(s) : "r"(r_a0), "r"(r_a1), "r"(r_a2));
          st->state = s + 1;
        }
      }
      break;
    }

    case 32:
    {
      VecNode27D8 *p_1160 = &g_fist_return_vecs[0];
      if (p_1160->v[0] <= 0.0f)
      {
        void *v0_1780 = &g_fist_bone_mat;
        register Trans27D8 *p_1a30 __asm__("$22");
        u8 *p_9d8;
        void *v0_780;
        r_s1 = g_fist_bone_mat_copy;
        p_1a30 = (Trans27D8 *) OVL_HI;
        r2_18_1 = (Inst27D8 *) OVL_HI;
        r_s5 = OVL_HI;
        __asm__ volatile("" : "+r"(p_1a30), "+r"(r2_18_1), "+r"(r_s5), "+r"(p_1160) : "r"(v0_1780));
        p_1160++;
        r_s5 = ((u8 *) r_s5) + 0x1630;
        p_1a30 = (Trans27D8 *) (((u8 *) p_1a30) + 0x1A30);
        r2_18_1 = (Inst27D8 *) (((u8 *) r2_18_1) + 0x1D40);
        __asm__("");
        p.w[1].p = v0_1780;
        p.w[0].p = r_s1;
        __asm__("");
        EgoFixMat_copy_from(&p);
        p.w[0].p = p_1160;
        p_9d8 = g_scene_root;
        p.w[1].p = p_9d8;
        EgoVec_init(&p);
        v0_780 = g_root_rot;
        p_1160->v[2] = 1.0f;
        p_1160->v[3] = 5.0f;
        p_1000 = g_root_pos;
        p.w[5].p = p_1160;
        p.w[2].p = r_s1;
        p.w[4].p = v0_780;
        p_1160->v[1] = 1.0f;
        p_1160->v[0] = 1.0f;
        p.w[0].p = r_s5;
        p.w[1].p = p_9d8;
        p.w[3].p = p_1000;
        EgoStdMat_init(&p);
        d6 = r2_18_1;
        EgoNdPart_stop_thunk(&d6);
        p.w[0].p = r2_18_1;
        p.w[1].p = g_effect_root;
        p.w[2].p = r_s5;
        p.w[3].p = g_particle_cfg;
        p.w[4].p = g_particle_heap_mgr;
        p.w[5].i = 4;
        EgoNdPart_init(&p);
        d7 = p_1a30;
        EgoNode_detach(&d7);
        d8 = p_1a30;
        EgoOvrMat_cleanup(&d8);
        p.w[0].p = g_fist_return_se;
        p.w[1].p = p_9d8;
        p.w[2].p = r_s5;
        p.w[3].p = p_1000;
        p.w[4].i = g_effect_oef2;
        p.w[5].i = 1;
        EgoSe_init(&p);
        p.w[0].p = g_fist_return_se;
        p.w[1].i = 0;
        EgoSe_start_thunk(&p);
        st->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
      }
      p_1160->v[0] -= 0.005f;
      break;
    }

    case 10000:
      if (st->timer < 60)
    {
      break;
    }
      d9 = ctx->w00;
      EgoListItm_unlink(&d9);
      break;

  }

  st->timer++;
}
