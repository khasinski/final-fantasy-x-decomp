#include "shared/battle/oef_overlay.h"
#include "debug_input.h"
#include "debris.h"
#include "ffx/types.h"

void sceVu0ApplyMatrix(void *dst, const void *matrix, const void *src);

/* Work of the draw loop in the scratchpad: the parameters of op_shape_draw, then what the loop needs. */
typedef struct {
    u16 field00;
    u16 flags;
    u32 color;
    u64 params;                 /* the four halves of ShapeParams, cleared at once */
    void *matrix;               /* 0x10 */
    void *packet;               /* 0x14 */
    u8 field18;
    u8 pad19[3];
    void *secondMatrix;         /* 0x1C */
    u8 pad20[0x10];
    float mtx[4][4];            /* 0x30 */
    float farMtx[4][4];         /* 0x70 the same, moved 100 along z */
    ShapeAnimation *animation;  /* 0xB0 */
    void *nextPacket;           /* 0xB4 */
    u8 padB8[8];
} DebrisDrawWork;

extern int D_01B062C8;
extern int D_01B062F4;
extern DISC_WORD(ShapeAnimation) *g_particle_shape_tbl;
extern u8 g_effect_oef2_data[];

extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern void *op_shape_draw(void *, void *);
extern void sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(void *);
extern void oef2_cue_tex_and_sound_100(void *);

void salvage_sin_debris_update_draw(void)
{
    SalvageDebris *p = g_debris_particles;
    DebrisDrawWork *w = (DebrisDrawWork *)op_spr_alloc(sizeof(DebrisDrawWork));
    int i;

    w->nextPacket = g_pppPacketPtr;
    w->animation = DISC_PTR(ShapeAnimation, g_particle_shape_tbl[1]);
    for (i = 127; i != -1; i--, p++) {
        if (p->life != 0) {
            float sc;
            ShapeAnimation *animation;
            OpShapePacket *packet;
            sceVu0UnitMatrix(w->mtx);
            sc = p->scale;
            w->mtx[2][2] = sc;
            w->mtx[1][1] = sc;
            w->mtx[0][0] = sc;
            sceVu0ApplyMatrix(w->mtx[3], g_pppCameraMatrix, p->pos);
            sceVu0CopyMatrix(w->farMtx, w->mtx);
            sceVu0MulMatrix(w->mtx, g_pppScreenMatrix, w->mtx);
            w->farMtx[3][2] -= 100.0f;
            sceVu0MulMatrix(w->farMtx, g_pppScreenMatrix, w->farMtx);
            w->field18 = 0;
            w->flags = 0x80;
            w->color = 0x70808080;
            w->params = 0;
            w->matrix = w->mtx;
            w->secondMatrix = w->farMtx;
            animation = w->animation;
            packet = shapePacketAt(animation, (p->shapeFrame + animation->frames)->offset);
            w->packet = w->nextPacket;
            w->nextPacket = op_shape_draw(packet, w);
            if (g_pppUpdatePaused == 0) {
                p->pos[0] += p->vel[0];
                p->pos[1] += p->vel[1];
                p->vel[1] += 1.0f;
                p->pos[2] += p->vel[2];
                p->life--;
            }
        }
    }
    g_pppPacketPtr = w->nextPacket;
    op_spr_free(sizeof(DebrisDrawWork));
}

int salvage_sin_init(int eff_id)
{
    g_effect_id = eff_id;
    pppEffectInitStub();
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    oef2_cue_tex_and_sound_100(g_effect_oef2_data);
    salvage_sin_debris_clear();
    g_effect_frame = g_flag0_frame = g_flag1_frame = g_flag2_frame = g_flag3_frame = g_flag4_frame = g_flag5_frame =
    g_flag6_frame = g_flag7_frame = D_01B062C8 = g_flag10_frame = g_flag11_frame = g_flag0_started = g_flag1_started =
    g_flag2_started = g_flag3_started = g_flag4_started = g_flag5_started = g_flag6_started = g_flag7_started = D_01B062F4 =
    g_flag10_started = g_flag11_started = g_flag2_ready = 0;
    return 0;
}
