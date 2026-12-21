#include "paired_effect.h"
#include "externs.h"

typedef struct {
  u8 pad00[0x18];
  u32 state;
  int frame, timer;
  u8 pad24[12];
  P6PairActor lead, actors[2];
  P6Node30 origins[2];
  P6Node30 leadPosition, leadScale;
  P6Node30 positions[2], scales[2];
  P6RotNode30 leadRotation, rotations[2];
  P6Obj150 root, transforms[2];
  struct {
    u8 pad00[0x20];
    float rgba[4], secondary[4];
    u8 pad40[0x20];
  } color;
  P6Pair9693 sequences[2];
  SideEffect effects[2];
  P6FadeModel fade;
  u8 pad9E20[0x54];
  u8 attachment[0x10];
} OvlObjC098;
typedef struct
{
  void *task;
  OvlObjC098 *obj;
} OvlCtxC098;
extern u32 D_01B004D8;
extern u32 D_01B0059C;
extern u8 D_01B005A8;
extern u8 D_01B006C0[];
extern u8 D_01B181D0[];
extern u8 *MsGetBattleList(s32, s32 *);
extern int func_01B0B430(P6Pair9693 *, P6PairActor *, s32, P6Node30 *, P6Obj150 *);
extern void func_01B0CB98(void *);
extern void func_01B0CDF0(void *);
extern void func_01B0E6D0(void *);
extern void func_01B0EC10(void *);
extern void func_01B0EFC8(void *);
extern void func_01B0F068(void *);
extern void func_01B0F170(void *);
extern void func_01B15400(void *);
extern void func_01B15438(void *);
/* DEBT(ORDER): Form the argument pointer before the remaining message stores. */
#define PREPARE_MESSAGE(ptr) asm volatile("" : "+r"(ptr))
/* DEBT(ORDER): Finish the parent store before loading the next node. */
#define COMMIT_PARENT(msg) asm("" : : "m"((msg)[1]))
/* DEBT(ORDER): Keep four node addresses live until the cache stores. */
#define CACHE_ADDRESSES(a, b, c, d) asm("" : "+r"(a), "+r"(b), "+r"(c), "+r"(d))
/* DEBT(ORDER): Keep the node load after the parent pointer store. */
#define LOAD_AFTER_PARENT(node, msg) asm("" : "+r"(node) : "m"((msg)[1]))

void func_01B0C098(OvlCtxC098 *ctx)
{
    register u32 scratch __asm__("$2");
    register u32 r_5_1 __asm__("$5");
    void *r_4_1;
    register u32 r_3_1 __asm__("$3");
  /* Addresses cached while the scene nodes are attached. */
  enum {
    SECOND_POSITION_V, FIRST_SCALE, SECOND_ROTATION_V, LEAD_POSITION,
    ROOT, FIRST_SCALE_V, SECOND_SCALE, LEAD_POSITION_V,
    SECOND_TRANSFORM, FIRST_SEQUENCE, SECOND_SCALE_V, LEAD_ROTATION,
    LEAD_SCALE_V, FIRST_POSITION, SECOND_SEQUENCE, LEAD_ROTATION_V,
    FIRST_ORIGIN, FIRST_ROTATION, FIRST_POSITION_V, FIRST_TRANSFORM,
    SECOND_POSITION, FIRST_ROTATION_V, SECOND_ORIGIN, SECOND_ROTATION,
    SLOT_COUNT
  };
  OvlObjC098 *obj = ctx->obj;
  u32 *messageHead;
  /* DEBT(PADDING): Reserve the quadword before the setup message. */
  u32 pad00[4];
  union
  {
    u32 w[12];
    float f[12];
    u8 b[48];
    struct
    {
      u32 pad10[4];
      u32 link[6];
    } s;
  } msg;
  struct
  {
    s32 count;
    void *m1;
    void *m2;
    void *m3;
    void *m4;
    void *m5;
    s32 target_id;
    void *slots[SLOT_COUNT];
  } st;
  again:
  switch (obj->state)
  {
    case 0:
    {
      u8 *p;
      s32 i;
      u32 *mp;
      u32 *mp2;
      P6Node30 *leadScale;
      {
        s32 r_10ad = func_001B4E18(D_01B0059C);
        /* DEBT(REG): Reserve a1 during actor selection. */
        if (r_10ad == 0x10AD)
        {
          u32 id = D_01B0059C;
          /* DEBT(REG): Carry the other actor ID in a1 through the lookup. */
          mp = msg.w;
          mp[1] = (u32) D_01B00978;
          /* DEBT(ORDER): Form the actor address before filling the next message field. */
          asm("" : : "r"(&obj->actors[0]));
          r_5_1 = 0x10AE;
          msg.w[2] = id;
          r_4_1 = mp;
          PREPARE_MESSAGE(r_4_1);
          msg.w[0] = (u32) &obj->actors[0];
          msg.b[12] = 0;
          /* DEBT(ORDER): Commit the mode byte before computing the other actor address. */
          asm("");
          /* DEBT(ORDER): Form the actor address before filling the next message field. */
          asm("" : : "r"(&obj->actors[1]));
          st.target_id = r_5_1;
          func_01B0EFC8(r_4_1);
        }
        else
        {
          u32 id = D_01B0059C;
          /* DEBT(REG): Carry the other actor ID in a1 through the lookup. */
          mp = msg.w;
          mp[1] = (u32) D_01B00978;
          /* DEBT(ORDER): Keep the parent store and a1 live through actor selection. */
          __asm__("" :  : "r"(r_5_1), "r"(&obj->actors[1]));
          r_5_1 = 0x10AD;
          msg.w[2] = id;
          r_4_1 = mp;
          PREPARE_MESSAGE(r_4_1);
          *((volatile u32 *) (&msg.w[0])) = (u32) &obj->actors[1];
          *((volatile s32 *) (&st.target_id)) = r_5_1;
          /* DEBT(ORDER): Store the target ID before computing the other actor address. */
          asm("");
          /* DEBT(ORDER): Form the actor address before filling the next message field. */
          asm("" : : "r"(&obj->actors[0]));
          msg.b[12] = 0;
          func_01B0EFC8(r_4_1);
        }
      }
      {
        u32 id;
        {
          /* DEBT(REG): Reserve a1 during actor selection. */
          /* DEBT(FAKE): Dummy a1 output delays the actor setup stores. */
          asm("" :  : "m"(D_01B005A8));
          r_3_1 = (u32) D_01B00978;
          /* DEBT(ORDER): Delay the parent address until the lead ID is read. */
          asm("" :  : "r"(r_5_1));
        }
        id = D_01B005A8;
        mp[1] = r_3_1;
        COMMIT_PARENT(mp);
        {
          void *a0p = mp;
          asm("" : "+r"(a0p) : "r"(&obj->lead));
          msg.w[2] = id;
          *((volatile u32 *) (&msg.w[0])) = (u32) &obj->lead;
          i = 0;
          msg.b[12] = 0;
          func_01B0EFC8(a0p);
        }
      }
      p = MsGetBattleList(0xB, &st.count);
      {
        void *r5;
        void *r3;
        void *r4;
        r5 = &obj->leadPosition;
        scratch = (u32)&obj->leadPosition.v;
        r3 = &obj->leadRotation;
        r4 = &obj->leadRotation.v;
        /* DEBT(ORDER): Keep all four node addresses live until the first cache stores. */
        asm("" : "+r"(scratch), "+r"(r3), "+r"(r4) : "r"(r5));
        st.slots[LEAD_POSITION] = r5;
        st.slots[LEAD_POSITION_V] = (void *)scratch;
        st.slots[LEAD_ROTATION] = r3;
        st.slots[LEAD_ROTATION_V] = r4;
        r5 = &obj->leadScale.v;
        scratch = (u32)&obj->root;
        r3 = &obj->positions[0];
        r4 = &obj->positions[0].v;
        CACHE_ADDRESSES(r5, scratch, r3, r4);
        st.slots[LEAD_SCALE_V] = r5;
        st.slots[ROOT] = (void *)scratch;
        st.slots[FIRST_POSITION] = r3;
        st.slots[FIRST_POSITION_V] = r4;
        r5 = &obj->rotations[0];
        scratch = (u32)&obj->rotations[0].v;
        r3 = &obj->scales[0];
        r4 = &obj->scales[0].v;
        CACHE_ADDRESSES(r5, scratch, r3, r4);
        st.slots[FIRST_ROTATION] = r5;
        st.slots[FIRST_ROTATION_V] = (void *)scratch;
        st.slots[FIRST_SCALE] = r3;
        st.slots[FIRST_SCALE_V] = r4;
        r5 = &obj->transforms[0];
        scratch = (u32)&obj->positions[1];
        r3 = &obj->positions[1].v;
        r4 = &obj->rotations[1];
        CACHE_ADDRESSES(r5, scratch, r3, r4);
        st.slots[FIRST_TRANSFORM] = r5;
        st.slots[SECOND_POSITION] = (void *)scratch;
        st.slots[SECOND_POSITION_V] = r3;
        st.slots[SECOND_ROTATION] = r4;
        r5 = &obj->rotations[1].v;
        scratch = (u32)&obj->scales[1];
        r3 = &obj->scales[1].v;
        r4 = &obj->transforms[1];
        CACHE_ADDRESSES(r5, scratch, r3, r4);
        st.slots[SECOND_ROTATION_V] = r5;
        st.slots[SECOND_SCALE] = (void *)scratch;
        st.slots[SECOND_SCALE_V] = r3;
        st.slots[SECOND_TRANSFORM] = r4;
        r5 = &obj->origins[0];
        scratch = (u32)&obj->origins[1];
        r3 = &obj->sequences[0];
        r4 = &obj->sequences[1];
        /* DEBT(ORDER): Keep the last sequence pointer live across cache setup. */
        asm("");
        leadScale = &obj->leadScale;
        mp2 = msg.s.link;
        /* DEBT(ORDER): Compute the scale and link message addresses together. */
        asm("" :  : "r"(mp2));
        st.slots[FIRST_ORIGIN] = r5;
        st.slots[SECOND_ORIGIN] = (void *)scratch;
        st.slots[FIRST_SEQUENCE] = r3;
        st.slots[SECOND_SEQUENCE] = r4;
      }
      for (; i < st.count; i++, p++)
      {
        {
          s32 r_res = func_001B4E18(*p);
          r_5_1 = st.target_id;
          if (r_res == r_5_1)
          {
            break;
          }
        }
      }

      if (st.target_id == 0x10AE)
      {
        u32 id;
        /* DEBT(FAKE): Dummy a1 output delays the actor setup stores. */
        asm volatile("" : "=r"(r_5_1));
        id = *p;
        mp[1] = (u32) D_01B00978;
        /* DEBT(ORDER): Keep the parent store and a1 live through actor selection. */
        asm("" :  : "r"(r_5_1));
        {
          void *a0p = mp;
          PREPARE_MESSAGE(a0p);
          msg.w[2] = id;
          msg.w[0] = (u32) &obj->actors[1];
          msg.b[12] = 0;
          func_01B0EFC8(a0p);
        }
      }
      else
      {
        u32 id = *p;
        u32 d978;
        void *a0p;
        d978 = (u32) D_01B00978;
        a0p = mp;
        mp[1] = d978;
        msg.w[2] = id;
        msg.w[0] = (u32) &obj->actors[0];
        msg.b[12] = 0;
        func_01B0EFC8(a0p);
      }
      {
        float f20;
        float f21;
        u32 t2;
        u32 t3;
        /* DEBT(REG): Keep the rotation pointer in a0 between setup calls. */
        register u32 t4 asm("$4");
        u32 t5;
        t3 = (u32) st.slots[LEAD_POSITION];
        /* DEBT(FAKE): Dummy output preserves the order of the two parent loads. */
        asm("");
        /* DEBT(ORDER): Load the parent address before initializing the lead nodes. */
        asm("" : : "r"(D_01B00978));
        msg.w[0] = t3;
        /* DEBT(ORDER): Load the parent address before initializing the lead nodes. */
        asm("" : : "r"(D_01B00750), "r"(t4));
        mp[1] = (u32) D_01B00978;
        f20 = 1.0f;
        func_01B11D68(mp);
        f21 = -5.0f;
        t2 = (u32) st.slots[LEAD_POSITION_V];
        msg.w[0] = (u32) &obj->lead;
        msg.w[1] = t2;
        func_01B0EC10(mp);
        *((volatile float *) (&obj->leadPosition.v.w)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t3 = (u32) st.slots[LEAD_ROTATION];
        LOAD_AFTER_PARENT(t3, mp);
        msg.w[0] = t3;
        func_01B12E90(mp);
        t4 = (u32) st.slots[LEAD_ROTATION_V];
        msg.w[0] = (u32) &obj->lead;
        msg.w[1] = t4;
        func_01B0EF58(mp);
        mp[1] = (u32) D_01B00978;
        msg.w[0] = (u32) leadScale;
        func_01B11D68(mp);
        t5 = (u32) st.slots[LEAD_SCALE_V];
        msg.w[0] = (u32) &obj->lead;
        msg.w[1] = t5;
        func_01B0E6D0(mp);
        t2 = (u32) st.slots[ROOT];
        t3 = (u32) st.slots[LEAD_POSITION];
        t5 = (u32) st.slots[LEAD_ROTATION];
        /* DEBT(ORDER): Keep the root and position live through the link message stores. */
        asm("" : "+r"(t2), "+r"(t3));
        *((volatile u32 *) (&msg.s.link[0])) = t2;
        *((volatile u32 *) (&msg.s.link[3])) = t3;
        msg.s.link[4] = t5;
        msg.s.link[5] = (u32) leadScale;
        mp2[2] = (u32) D_01B00750;
        mp2[1] = (u32) D_01B00978;
        func_01B13B48(mp2);
        mp[1] = (u32) D_01B00978;
        t2 = (u32) st.slots[FIRST_POSITION];
        LOAD_AFTER_PARENT(t2, mp);
        msg.w[0] = t2;
        func_01B11D68(mp);
        t3 = (u32) st.slots[FIRST_POSITION_V];
        msg.w[0] = (u32) &obj->actors[0];
        msg.w[1] = t3;
        messageHead = (u32 *) (&msg.w[0]);
        func_01B0EC10(mp);
        *((volatile float *) (&obj->positions[0].v.w)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t5 = (u32) st.slots[FIRST_ROTATION];
        LOAD_AFTER_PARENT(t5, mp);
        msg.w[0] = t5;
        func_01B12E90(mp);
        t2 = (u32) st.slots[FIRST_ROTATION_V];
        msg.w[0] = (u32) &obj->actors[0];
        msg.w[1] = t2;
        func_01B0EF58(mp);
        mp[1] = (u32) D_01B00978;
        t3 = (u32) st.slots[FIRST_SCALE];
        LOAD_AFTER_PARENT(t3, mp);
        msg.w[0] = t3;
        func_01B11D68(mp);
        t4 = (u32) st.slots[FIRST_SCALE_V];
        msg.w[0] = (u32) &obj->actors[0];
        msg.w[1] = t4;
        func_01B0E6D0(mp);
        t5 = (u32) st.slots[FIRST_TRANSFORM];
        {
          void *a0p = mp;
          PREPARE_MESSAGE(a0p);
          *messageHead = t5;
          mp[2] = (u32) D_01B00750;
          mp[1] = (u32) D_01B00978;
          COMMIT_PARENT(mp);
          t2 = (u32) st.slots[FIRST_POSITION];
          t3 = (u32) st.slots[FIRST_ROTATION];
          t5 = (u32) st.slots[FIRST_SCALE];
          msg.w[3] = t2;
          msg.w[4] = t3;
          msg.w[5] = t5;
          func_01B13B48(a0p);
        }
        mp[1] = (u32) D_01B00978;
        t2 = (u32) st.slots[SECOND_POSITION];
        LOAD_AFTER_PARENT(t2, mp);
        msg.w[0] = t2;
        func_01B11D68(mp);
        t3 = (u32) st.slots[SECOND_POSITION_V];
        msg.w[0] = (u32) &obj->actors[1];
        msg.w[1] = t3;
        func_01B0EC10(mp);
        *((volatile float *) (&obj->positions[1].v.w)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t5 = (u32) st.slots[SECOND_ROTATION];
        LOAD_AFTER_PARENT(t5, mp);
        msg.w[0] = t5;
        func_01B12E90(mp);
        t2 = (u32) st.slots[SECOND_ROTATION_V];
        msg.w[0] = (u32) &obj->actors[1];
        msg.w[1] = t2;
        func_01B0EF58(mp);
        mp[1] = (u32) D_01B00978;
        t3 = (u32) st.slots[SECOND_SCALE];
        LOAD_AFTER_PARENT(t3, mp);
        msg.w[0] = t3;
        func_01B11D68(mp);
        t4 = (u32) st.slots[SECOND_SCALE_V];
        msg.w[0] = (u32) &obj->actors[1];
        msg.w[1] = t4;
        func_01B0E6D0(mp);
        t5 = (u32) st.slots[SECOND_TRANSFORM];
        {
          void *a0p = mp;
          PREPARE_MESSAGE(a0p);
          *messageHead = t5;
          mp[2] = (u32) D_01B00750;
          mp[1] = (u32) D_01B00978;
          COMMIT_PARENT(mp);
          t2 = (u32) st.slots[SECOND_POSITION];
          t3 = (u32) st.slots[SECOND_ROTATION];
          t5 = (u32) st.slots[SECOND_SCALE];
          msg.w[3] = t2;
          msg.w[4] = t3;
          msg.w[5] = t5;
          func_01B13B48(a0p);
        }
        /* DEBT(FAKE): Repeated operands preserve the parent register allocation across origin setup. */
        mp[1] = (u32) D_01B00978;
        t2 = (u32) st.slots[FIRST_ORIGIN];
        LOAD_AFTER_PARENT(t2, mp);
        msg.w[0] = t2;
        func_01B11D68(mp);
        {
          float f12 = 12.0f;
          void *a0p;
          a0p = mp;
          PREPARE_MESSAGE(a0p);
          *((volatile float *) (&obj->origins[0].v.y)) = f21;
          *(volatile float *)&obj->origins[0].v.z = 0.0f;
          *((volatile float *) (&obj->origins[0].v.w)) = f20;
          *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
          *((volatile float *) (&obj->origins[0].v.x)) = f12;
          t3 = (u32) st.slots[SECOND_ORIGIN];
          /* DEBT(ORDER): Write the first origin before issuing the second origin request. */
          __asm__("" :  : "r"(leadScale) : "memory");
          msg.w[0] = t3;
          func_01B11D68(a0p);
        }
        {
          P6Pair9693 *sequence = st.slots[FIRST_SEQUENCE];
          P6PairActor *actor = &obj->actors[0];
          s32 side;
          P6Node30 *origin;
          P6Obj150 *transform;
          float fm12;
          /* DEBT(ORDER): Keep the first sequence and actor live while setting the second origin. */
          asm volatile("" : "+r"(sequence), "+r"(actor));
          obj->origins[1].v.y = f21;
          side = 0;
          /* DEBT(ORDER): Load the side index before storing the homogeneous coordinate. */
          obj->origins[1].v.w = f20;
          fm12 = -12.0f;
          origin = st.slots[FIRST_ORIGIN];
          *(float *)&obj->origins[1].v.z = 0.0f;
          transform = st.slots[FIRST_TRANSFORM];
          asm volatile("" : "+r"(side) : "r"(&obj->actors[0]), "r"(transform)); /* DEBT(FAKE): volatile asm barrier only steers scheduling and regalloc */
          obj->origins[1].v.x = fm12;
          func_01B0B430(sequence, actor, side, origin, transform);
        }
        {
          void *a0p;
          func_01B0B430(st.slots[SECOND_SEQUENCE], &obj->actors[1], 1, st.slots[SECOND_ORIGIN], st.slots[SECOND_TRANSFORM]);
          t3 = D_01B004D8;
          /* DEBT(FAKE): Dummy dependency models register pressure after B430 without reading a return value. */
          asm("" : "=r"(t4) : "r"(scratch));
          t2 = (u32) D_01B006C0;
          /* DEBT(ORDER): Hold both resource addresses until the attachment message is ready. */
          asm volatile("" : "+r"(t3), "+r"(t2) : "r"(t4));
          mp[1] = (u32) D_01B00978;
          {
            u32 attachmentAddress = offsetof(OvlObjC098, attachment);
            attachmentAddress = (u32) (((u8 *) obj) + attachmentAddress);
            a0p = mp;
            t5 = (u32) st.slots[ROOT];
            PREPARE_MESSAGE(a0p);
            msg.w[2] = t5;
            mp[3] = t2;
            msg.w[4] = t3;
            *messageHead = attachmentAddress;
            msg.w[5] = 0;
            func_01B15438(a0p);
            msg.w[0] = attachmentAddress;
          }
        }
      }
      msg.w[1] = 0;
      func_01B15400(mp);
      obj->timer = 0xF;
      obj->state++;
      break;
    }

    case 1:
    {
      u32 *mp;
      if (obj->timer > 0)
      {
        break;
      }
      mp = msg.w;
      mp[1] = (u32) D_01B00998;
      msg.w[0] = (u32) &obj->color;
      func_01B0CB98(mp);
      {
        float fz = 0.0f;
        void *a0p;
        float f255;
        /* DEBT(REG): Keep the alpha constant in f2 during color setup. */
        register float f64 asm("$f2");
        /* DEBT(REG): Keep the fade step in f3 until the second color request. */
        register float f05 asm("$f3");
        a0p = mp;
        f255 = 255.0f;
        f64 = 64.0f;
        /* DEBT(ORDER): Schedule the color message address and both constants together. */
        asm volatile("" : "+r"(a0p), "+f"(f64));
        obj->color.rgba[0] = f255;
        obj->color.rgba[3] = f64;
        /* DEBT(ORDER): Keep the color stores in the original channel order. */
        asm("");
        obj->color.secondary[3] = fz;
        obj->color.rgba[2] = f255;
        /* DEBT(ORDER): Keep the color stores in the original channel order. */
        asm("");
        obj->color.rgba[1] = f255;
        obj->color.secondary[1] = fz;
        obj->color.secondary[0] = fz;
        obj->color.secondary[2] = fz;
        f05 = 0.05f;
        msg.w[0] = (u32) &obj->color;
        mp[2] = 1;
        ((float *) mp)[1] = f05;
        func_01B0CDF0(a0p);
      }
      obj->state = 10;
      goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
    }

    case 10:
      obj->state = 11;
      obj->timer = 0x26;
      break;

    case 11:
      if (obj->timer > 0)
    {
      break;
    }
      func_01B0BAA8(&obj->effects[0], &obj->lead, &obj->actors[0], 0, &obj->origins[0], &obj->transforms[0]);
      func_01B0BAA8(&obj->effects[1], &obj->lead, &obj->actors[0], 1, &obj->origins[1], &obj->transforms[1]);
      obj->timer = 0x28;
      obj->state++;
      break;

    case 12:
      if (obj->timer > 0)
    {
      break;
    }
      func_01B0BF68(&obj->fade, &obj->lead, &obj->root, D_01B181D0, 0x60000);
      obj->timer = 0x3C;
      obj->state++;
      break;

    case 13:
      if (obj->timer > 0)
    {
      break;
    }
      obj->state = 10000;
      goto again; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */

    case 10000:
    {
      /* DEBT(REG): Use v1 for the outer terms of the completion mask. */
      /* DEBT(REG): Keep the completion mask in s1 through the cleanup branch. */
      register u32 flags asm("$17");
      u32 secondSequence;
      scratch = obj->effects[0].state;
      r_3_1 = obj->sequences[0].common.state;
      flags = r_3_1 & 0x4E20;
      scratch = flags & scratch;
      secondSequence = obj->sequences[1].common.state;
      scratch &= secondSequence;
      r_3_1 = obj->effects[1].state;
      flags = scratch & r_3_1;
      if (flags != 0)
      {
        st.m1 = &obj->actors[0];
        func_01B0F170(&st.m1);
        st.m2 = &obj->actors[0];
        func_01B0F068(&st.m2);
        st.m3 = &obj->actors[1];
        func_01B0F170(&st.m3);
        st.m4 = &obj->actors[1];
        func_01B0F068(&st.m4);
        st.m5 = ctx->task;
        func_01B16D00(&st.m5);
      }
      break;
    }

  }


  obj->timer--;
}
