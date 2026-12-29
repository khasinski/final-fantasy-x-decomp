#include "ffx/oef2.h"
#include "shared/sound/sound_and_fade.h"
#include "shared/particle/effect_particle_api.h"

void yiRenderEnable(int a);
void yiRenderDisable(int a);
int yiGetDrawMask(void);
void yiSetDrawMask(int mask);
void yiGetFogParam(float *a, float *b, float *c);
void yiGetFogColor(void *a);
int op_oef2_stream_cue(void *se, int a, int b);
struct Oef2Hdr;
extern int op_oef2_sound_cue_multi(struct Oef2Hdr *, u16, u16, int);
int op_oef2_sound_cue_check(int a);
void op_oef2_sound_cue_trans(int a);
int op_oef2_se_on(void *se, int a, int b);
int op_oef2_se_3d_on(void *se, P8SoundSequence *a, int b);
int op_oef2_se_3d_move(void *se, P8SoundSequence *a, int b);

void effect_set_map_render(int on)
{
    if (on == 1) {
        yiRenderEnable(1);
    } else {
        yiRenderDisable(1);
    }
}

void effect_set_map_draw_group2(int on)
{
    if (on == 1) {
        yiSetDrawMask(yiGetDrawMask() | 4);
    } else {
        yiSetDrawMask(yiGetDrawMask() & 0xFFFFFFFB);
    }
}

void effect_get_fog_params(float *out, void *color)
{
    float t[3];

    yiGetFogParam(&t[0], &t[1], &t[2]);
    out[3] = 0.0f;
    out[2] = -t[0];
    out[1] = 255.0f - t[2];
    out[0] = -(255.0f / (t[1] - t[0]));
    yiGetFogColor(color);
}

void effect_sound_cue_range(void *res, int from, int to)
{
    op_oef2_sound_cue_multi(res, (u16)from, (u16)to, 1);
}

void effect_sound_stream_cue(void *res, int idx, int channel)
{
    op_oef2_stream_cue(op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx), channel, 1);
}

int effect_sound_cue_poll(void)
{
    int r = 1;

    if (op_oef2_sound_cue_check(1) != 0) {
        op_oef2_sound_cue_trans(1);
        r = 0;
    }
    return r;
}

void effect_se_play(void *res, int idx, int pan, int volumeScale)
{
    op_oef2_se_on(op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx), pan, volumeScale);
}

void effect_se_3d_play(void *res, int idx, P8SoundSequence *sequence, int volumeScale)
{
    op_oef2_se_3d_on(op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx), sequence, volumeScale);
}

int effect_se_3d_move(void *res, int idx, P8SoundSequence *sequence, int volumeScale)
{
    return op_oef2_se_3d_move(op_oef2_a_get(res, OEF2_TABLE_SOUNDS, idx), sequence, volumeScale) == 0;
}

void effect_sound_seq_init(P8SoundSequence *sequence, void *resource, P8SeqCmd *commands)
{
    effect_list_init(&sequence->list);
    sequence->resource = resource;
    sequence->commands = commands;
    sequence->pc = 0;
    sequence->wait = 0;
    sequence->flags = 0;
}
