#include "../../trail_effect.h"
#include "ffx/model_draw.h"

#include "ovl_resident.h"
extern void *g_SgPacketPtr;
extern void *g_ego_packet_ptr;
extern u8 g_ego_camera_mtx[];
extern u8 g_ego_world_screen_mtx[];
extern TrailHeader g_lzr_trail_model;
extern u32 fptoui(float);
extern void EgoRing_get_spans(TrailQuery *);

static inline u32 stripColor(float *base, float *delta, float sample, float opacity)
{
  u32 ra = fptoui(base[0] + delta[0] * sample);
  u32 bg;
  ra |= fptoui(base[3] + (delta[3] * sample) * opacity) << 24;
  bg = fptoui(base[2] + delta[2] * sample) << 16;
  bg |= fptoui(base[1] + delta[1] * sample) << 8;
  return ra | bg;
}

void EgoLzr_draw_strip(void *node, void *unused)
{
    /* DEBT(TYPE): unpinned typed locals alter regalloc/order on pinned $3-$6/$9 and r_v0 */
    typedef union { void *p; u32 u; } RegU;
    register RegU r2_9_1 __asm__("$9");
    register RegU r2_5_1 __asm__("$5");
    register RegU r2_4_1 __asm__("$4");
    register RegU n_a2 __asm__("$6");
    RegU r_v0;
    register RegU r_v1 __asm__("$3");
  float c0[4];
  float dc0[4];
  float c1[4];
  float dc1[4];
  float v40[4];
  float tipPosition[4];
  float worldMatrix[16];
  float viewMatrix[16];
  TrailQuery query;
  TrailDraw draw;
  float alpha;
  float sample;
  float *vtx;
  float *vtx_base;
  TrailQuad *strip;
  u32 prev1;
  u32 prev0;
  /* DEBT(REG): Keep the span index across color conversions. */
  register s32 i __asm__("$20");
  s32 cnt;
  float (*src)[4];
  /* DEBT(REG): Retain the vertex index across point copies. */
  register s32 idx __asm__("$23");
  float *world;
  float *view;
  u16 *cnts;
  u8 **ptrs;
  TrailDraw *request;
  TrailHeader *header;
  s32 n;
  /* DEBT(REG): Keep the remaining segment count across calls. */
  register s32 n_s1 __asm__("$17");
  {
    TrailEffect *effect = node;
    alpha = effect->stripOpacity;
    if (alpha <= 0.0f)
    {
      op_func_after_ot3d_free(effect->stripCallbackId);
      return;
    }
    {
      TrailRing *ring = &effect->trail->ring;
      query.ring = ring;
      EgoRing_get_spans(&query);
      n_s1 = ring->count;
      if (n_s1 >= 16)
      {
        n_s1 = 16;
      }
      else if (n_s1 < 2)
      {
        return;
      }
      {
        TrailTransform *tip = effect->tip;
        float *a1_d0;
        /* DEBT(ORDER): Load the tip before converting the sample count. */
        __asm__("");
        sample = (float) n_s1;
        n_s1 = n_s1 - 1;
        r2_4_1.p = tipPosition;
        /* DEBT(ORDER): Form the destination before taking the translation address. */
        __asm__("" :  : "r"(r2_4_1.p));
        a1_d0 = tip->world[3];
        n = n_s1;
        /* DEBT(FAKE): Separate the two live ranges of the segment counter. */
        __asm__("" : : : "$17");
        i = 1;
        sceVu0CopyVector(r2_4_1.p, a1_d0);
      }
    }
    world = worldMatrix;
    sceVu0MulMatrix(world, g_ego_world_screen_mtx, trailWorldMatrix(effect));
    view = viewMatrix;
    sceVu0MulMatrix(view, g_ego_camera_mtx, trailWorldMatrix(effect));
  }
  header = &g_lzr_trail_model;
  {
    /* DEBT(REG): Keep the aligned vertex base in fp across calls. */
    register float *vtx_tmp __asm__("$30");
    TrailPrim *prim_v1;
    u32 vertexOffset;
    TrailHeader *pkt_a0;
    TrailHeader *pkt_v0;
    TrailHeader *pkt_t1;
    float f2_div;
    float f1_255;
    float f0_1;
    float *a0_vtx;

    pkt_a0 = header;
    vtx_tmp = (float *)((((uptr)pkt_a0) + sizeof(TrailHeader) + 15) & ~(uptr)15);
    pkt_t1 = header;
    /* DEBT(ORDER): Align the vertices before setting the blend state. */
    __asm__ volatile("" : "+r"(vtx_tmp), "+r"(pkt_t1));
    r2_5_1.u = 17;
    vtx_base = vtx_tmp;
    vtx = vtx_tmp;
    {
      u8 b16_v = 0x48;
      /* DEBT(ORDER): Materialize alpha before the vertex count. */
      __asm__("" :  : "r"(b16_v));
      ((TrailHeader *)pkt_t1)->blend.b.alpha = b16_v;
    }
    n_a2.p = vtx_tmp;
    pkt_v0 = header;
    vertexOffset = (u8 *)n_a2.p - (u8 *)pkt_a0;
    /* DEBT(ORDER): Compute the vertex offset before the color slope. */
    __asm__("" : "+r"(vertexOffset), "+r"(pkt_v0));
    f2_div = 64.0f;
    /* DEBT(ORDER): Keep the slope numerator separate from the division. */
    __asm__("");
    ((volatile TrailHeader *)pkt_v0)->vc = (u16)r2_5_1.u;
    r2_4_1.u = 1;
    ((volatile TrailHeader *)pkt_v0)->pc = (u16)r2_4_1.u;
    prim_v1 = (TrailPrim *)(((u8 *)n_a2.p) + 0x110);
    f2_div = f2_div / sample;
    a0_vtx = *((float * volatile *) (&vtx_base));
    /* DEBT(ORDER): Reload the vertex pointer before clearing the model flags. */
    __asm__("" : "+r"(prim_v1));
    ((volatile TrailHeader *)&g_lzr_trail_model)->flag = 0;
    {
      /* DEBT(REG): Reserve t0 during primitive offset calculation. */
      register u32 d8 __asm__("$8");
      /* DEBT(FAKE): Model the unused t0 definition during header setup. */
      __asm__ volatile("" : "=r"(d8));
      n_a2.u = (u8 *)prim_v1 - (u8 *)pkt_t1;
    }
    ((TrailHeader *)pkt_v0)->blend.b.alphafix = 0;
    r2_9_1.u = 4;
    ((TrailHeader *)pkt_v0)->nc = 0;
    r2_5_1.p = tipPosition;
    /* DEBT(ORDER): Form the tip argument before writing packet offsets. */
    __asm__("" :  : "r"(r2_5_1.p));
    pkt_v0->pa = n_a2.u;
    strip = (TrailQuad *)(prim_v1 + 1);
    pkt_v0->va = vertexOffset;
    pkt_v0->vna = 0;
    pkt_v0->na = 0;
    prim_v1->ptype = (u8)r2_9_1.u;
    prim_v1->flag = 0;
    prim_v1->tex0 = 0;
    f1_255 = 255.0f;
    f0_1 = 1.0f;
    /* DEBT(ORDER): Separate the unit scale load from the segment count reload. */
    __asm__ volatile("" : "+f"(f0_1) : "f"(f1_255) : "$17");
    n_a2.u = (u32)n;
    /* DEBT(ORDER): Load the primitive count before storing colors. */
    __asm__("");
    *((volatile float *) (&c1[2])) = f1_255;
    *((volatile float *) (&dc1[3])) = f2_div;
    *((volatile float *) (&v40[3])) = f0_1;
    ((volatile TrailPrim *)prim_v1)->pc = (s32)n_a2.u; /* DEBT(FAKE): volatile cast steers store order */
    *((volatile float *) (&c0[0])) = 0.0f;
    *((volatile float *) (&c0[1])) = 0.0f;
    *((volatile float *) (&c0[2])) = f1_255;
    c0[3] = 0.0f;
    dc0[0] = 0.0f;
    dc0[1] = 0.0f;
    dc0[2] = 0.0f;
    dc0[3] = 0.0f;
    c1[0] = 0.0f;
    c1[1] = 0.0f;
    c1[3] = 0.0f;
    dc1[0] = 0.0f;
    dc1[1] = 0.0f;
    dc1[2] = 0.0f;
    sceVu0CopyVector(a0_vtx, r2_5_1.p);
  }
  {
    s32 next_idx;
    u8 **ptr_p;
    /* DEBT(REG): Keep both span bases across color conversions. */
    register u8 **r_ptrs __asm__("$16");
    u16 *cnt_p;
    {
      r_v0.p = &draw;
      r2_9_1.p = query.count;
      cnts = r2_9_1.p;
      r_ptrs = query.points;
      request = r_v0.p;
    }
    ptr_p = &query.points[1];
    cnt_p = &query.count[1];
    for (; i >= 0; ptr_p--, i--, cnt_p--)
    {
      cnt = *cnt_p;
      if (cnt > 0)
      {
        ptrs = r_ptrs;
        prev0 = stripColor(c0, dc0, sample, alpha);
        prev1 = stripColor(c1, dc1, sample, alpha);
        src = (float (*)[4])*ptr_p + cnt - 1;
        i--;
        next_idx = 1;
        goto first_copy; /* DEBT(GOTO): preserve ee-gcc CFG */
      }
    }

    goto finish; /* DEBT(GOTO): preserve ee-gcc CFG */
    while (i >= 0)
    {
      {
        s32 c;
        r2_4_1.p = cnts;
        r_v0.p = &((u16 *)r2_4_1.p)[i];
        r2_5_1.p = ptrs;
        /* DEBT(ORDER): Keep the point table separate from its indexed address. */
        __asm__("" : "+r"(r2_5_1.p));
        r_v1.p = &((u8 **)r2_5_1.p)[i];
        /* DEBT(ORDER): Compute both addresses before loading the span. */
        __asm__("" : "+r"(r_v1.p));
        c = *(u16 *)r_v0.p;
        r2_4_1.p = *(u8 **)r_v1.p;
        {
          u32 off_v0 = (u32)c * sizeof(float[4]);
          cnt = c;
          r2_4_1.p = (u8 *)r2_4_1.p + off_v0;
          src = ((float (*)[4])r2_4_1.p) - 1;
        }
      }
      if (cnt > 0)
      {
        i--;
        if (n_s1 > 0)
        {
          do
          {
            n = --n_s1;
            ((TrailQuad *)strip)->colors[1] = prev1;
            strip->colors[0] = prev0;
            prev0 = stripColor(c0, dc0, sample, alpha);
            prev1 = stripColor(c1, dc1, sample, alpha);
            strip->colors[2] = prev0;
            strip->colors[3] = prev1;
            strip->indices[2] = 0;
            strip->indices[0] = 0;
            strip->indices[1] = idx;
            next_idx = idx + 1;
            strip->indices[3] = next_idx;
            strip++;
            first_copy:
            vtx += 4;

            idx = next_idx;
            sceVu0CopyVector(vtx, src);
            src--;
            vtx[3] = 1.0f;
            sample -= 1.0f;
            n_s1 = n;
            /* DEBT(ORDER): Update the saved segment count before testing the span boundary. */
            __asm__("" : "+r"(n_s1));
            if ((--cnt) <= 0)
            {
              break;
            }
            n_a2.u = (u32)n;
            /* DEBT(ORDER): Test the remaining count separately from the span length. */
            __asm__("" :  : "r"(n_a2.u));
          }
          while ((s32)n_a2.u > 0);
        }
      }
      else
      {
        i--;
      }
    }

  }
  finish:
  {
    u32 v1_c = 0x80808080U;
    void *t0_3550;
    void *packet;
    u32 a3_48;
    ((TrailPrim *)strip)->ptype = -1;
    n_a2.u = 0x2404;
    t0_3550 = g_SgPacketPtr;
    {
      /* DEBT(REG): Reserve a3 before the packet cursor load. */
      register u32 d7 __asm__("$7");
      /* DEBT(FAKE): Occupy argument registers during packet cursor setup. */
      __asm__ volatile("" : "=r"(r2_4_1), "=r"(r2_5_1));
      packet = g_ego_packet_ptr;
      /* DEBT(FAKE): Tie the cursor load to the temporary argument registers. */
      __asm__ volatile("" : "+r"(packet) : "r"(r2_4_1), "r"(r2_5_1), "r"(d7));
    }
    a3_48 = 0x48;
    ((TrailDraw *)&draw)->flags = n_a2.u;
    {
      void *a0_pkt = header;
      /* DEBT(ORDER): Set the model argument before storing the draw color. */
      __asm__ volatile("" : "+r"(a0_pkt));
      ((TrailDraw *)&draw)->color = v1_c;
      {
        void *v1_m60 = world;
        /* DEBT(ORDER): Load the projection matrix before the remaining draw pointers. */
        __asm__("" : : "r"(v1_m60));
        n_a2.p = vtx_base;
        r2_9_1.p = view;
        r2_5_1.p = request;
        /* DEBT(ORDER): Set the lighting matrix and request argument before writing material and vertices. */
        __asm__("" :  : "r"(r2_9_1.p), "r"(r2_5_1.p));
        draw.material = a3_48;
        draw.vertices = n_a2.p;
        draw.context = t0_3550;
        draw.light = r2_9_1.p;
        draw.zero1C = 0;
        draw.normals = 0;
        draw.zeroC = 0;
        draw.offset = 0;
        draw.zero40 = 0;
        draw.projection[0] = v1_m60;
        draw.override = v1_m60;
        draw.projection[1] = v1_m60;
        draw.projection[2] = v1_m60;
        draw.projection[3] = v1_m60;
        draw.packet = packet;
        g_ego_packet_ptr = op1_md_draw(a0_pkt, r2_5_1.p);
      }
    }
  }
}
