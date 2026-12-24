#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/op_timed.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"
#include "externs.h"
#include "reels_slot.h"

extern s32 g_reel_stop_bounce_offsets[];
extern s32 g_effect_id;
extern ReelsSlot g_reels_slot;
extern u8 g_tex_se_oef2_data[];

extern void MsSetReelResult(s32, u8 *, float, float);
extern void TOBtlInitLimitTimer(void);
extern void TOBtlSetLimitTimerPos(short, short);
extern void TOBtlSetLimitTimerDuration(float);
extern void TOBtlStartLimitTimer(void);
extern void TOBtlStopLimitTimer(void);
extern void TOBtlStandbyLimitTimer(void);
extern void TOBtlClearLimitTimer(void);
extern float TOBtlGetLimitTimerNowTime(void);
extern void TOBtlStartWakkaSuccessAnm(void);
extern s32 TOBtlGetWakkaSuccessAnmStatus(void);
extern void reels_slot_group_init(ReelsSlot *);
extern void effect_se_play(void *, s32, s32, s32);
extern s32 effect_controller_get_trig_hist(s32);
extern float curve_blend_5pt(float, float, float, float, float, float);

void reels_slot_commit_result(void);

void reels_slot_group_spin_start(ReelGroup *grp) {
    Reel *r = grp->reels;
    s32 i;
    for (i = 0; i < 3; i++, r++) {
        r->speed = 0;
        r->timer = 20;
        r->state = 1;
    }
}

s32 reels_slot_group_spin_step(ReelGroup *grp) {
    Reel *r = grp->reels;
    s32 i;
    s32 done = 0;
    s32 stopped = 0;

    for (i = 0; i < 3; i++, r++) {
        switch (r->state) {
        case 0:
            done++;
            break;
        case 1:
            r->timer--;
            if (r->timer <= 0) {
                r->speed = grp->spin_speed;
                r->state = 2;
            } else {
                s32 d = 20;
                r->speed = (grp->spin_speed * (d - r->timer)) / d;
            }
            r->pos -= r->speed;
            break;
        case 2:
            {
                s32 trig = 0;
                if (grp->cur_reel == i) {
                    s32 pad = effect_controller_get_trig_hist(0);
                    float rem = TOBtlGetLimitTimerNowTime();
                    if ((pad & 0x20) || rem == 0.0f) {
                        effect_se_play(g_tex_se_oef2_data, 0, 0x40, 0x100);
                        trig = 1;
                        r->state = 3;
                    }
                }
                if (trig == 0) {
                    r->pos -= r->speed;
                    break;
                }
            }
            /* fallthrough */
        case 3:
            {
                s32 frac = r->pos & 0xFFFF;
                s32 base;
                if (r->speed < frac) {
                    r->pos -= r->speed;
                    break;
                }
                base = r->pos - frac;
                r->pos = base;
                r->target = base;
                r->timer = 8;
                r->state = 4;
                stopped = 1;
            }
            /* fallthrough */
        case 4:
            r->timer--;
            if (r->timer <= 0) {
                r->speed = 0;
                r->pos = r->target;
                r->state = 0;
            } else {
                r->pos = r->target + g_reel_stop_bounce_offsets[r->timer];
            }
            break;
        }
        if (r->pos < 0) {
            r->pos += r->strip->count << 16;
        }
    }

    if (stopped == 1) {
        grp->cur_reel++;
    }
    return done >= 3;
}

s32 reels_slot_get_symbol(Reel *r) {
    s32 idx = (r->pos >> 16) + 1;
    if (idx >= r->strip->count) {
        idx = 0;
    }
    return r->strip->symbols[idx];
}

s32 reels_slot_group_check_match(ReelGroup *grp) {
    Reel *r = grp->reels;
    s32 i;
    s32 sym;
    s32 match = 1;

    sym = reels_slot_get_symbol(r);
    for (i = 1; i < 3; i++) {
        r++;
        if (sym != reels_slot_get_symbol(r)) {
            match = 0;
            break;
        }
    }
    grp->is_match = match;
    return match;
}

s32 reels_slot_group_step(ReelsSlot *slot) {
    ReelGroup *grp = &slot->groups[slot->cur_idx];
    s32 finished = 0;

    switch (grp->state) {
    case 0:
        grp->timer--;
        if (grp->timer <= 0) {
            TOBtlInitLimitTimer();
            TOBtlSetLimitTimerDuration(20.0f);
            TOBtlSetLimitTimerPos(0x138, 0x81);
            TOBtlStandbyLimitTimer();
            TOBtlStartLimitTimer();
            grp->reels_x = 0xA6;
            reels_slot_group_spin_start(grp);
            grp->state = 1;
        } else {
            float t = curve_blend_5pt(0.0f, -0.05f, -0.1f, 0.2f, 1.0f, (float)grp->timer / 15.0f);
            grp->reels_x = (s32)((1.0f - t) * 166.0f + t * 512.0f);
        }
        break;
    case 1:
        if (reels_slot_group_spin_step(grp) == 1) {
            TOBtlStopLimitTimer();
            grp->time_left = TOBtlGetLimitTimerNowTime();
            if (reels_slot_group_check_match(grp) == 1) {
                effect_se_play(g_tex_se_oef2_data, 1, 0x40, 0x100);
                TOBtlStartWakkaSuccessAnm();
                grp->timer = 1;
            } else {
                grp->timer = 5;
            }
            grp->state = 2;
        }
        break;
    case 2:
        if (grp->is_match == 1) {
            if (TOBtlGetWakkaSuccessAnmStatus() == 0) {
                break;
            }
        }
        grp->timer--;
        if (grp->timer <= 0) {
            TOBtlClearLimitTimer();
            grp->timer = 10;
            grp->state = 3;
        }
        break;
    case 3:
        grp->timer--;
        if (grp->timer <= 0) {
            grp->visible = 0;
            grp->strip_fade_timer = 8;
            grp->reels_x = 0xB5;
            grp->state = 4;
        } else {
            float t = curve_blend_5pt(0.0f, 0.6f, 0.9f, 0.999f, 1.0f, (float)grp->timer / 10.0f);
            grp->reels_x = (s32)((1.0f - t) * -231.0f + t * 166.0f);
        }
        break;
    case 4:
        finished = 1;
        break;
    }

    return finished;
}

s32 reels_slot_update(void) {
    ReelsSlot *slot = &g_reels_slot;

    switch (slot->state) {
    case 0:
        reels_slot_group_init(slot);
        slot->state = 1;
        break;
    case 1:
        if (reels_slot_group_step(slot) == 1) {
            slot->cur_idx++;
            if (slot->cur_idx < slot->count) {
                slot->state = 0;
            } else {
                slot->state = 2;
            }
        }
        break;
    case 2:
        reels_slot_commit_result();
        if (g_reels_draw_hook_id != -1) {
            op_func_after_ot3d_free(g_reels_draw_hook_id);
            g_reels_draw_hook_id = -1;
        }
        return 1;
    }
    return 0;
}

void reels_slot_commit_result(void) {
    u8 res[12];
    ReelsSlot *slot = &g_reels_slot;
    ReelGroup *g;
    u8 *p;
    s32 i, j;

    for (i = 0; i < 12; i++) {
        res[i] = 0xFF;
    }

    g = slot->groups;
    for (i = 0; i < slot->count; i++, g++) {
        Reel *r = g->reels;
        s32 idx = slot->reel_sets[i] * 3;
        for (j = 0; j < 3; j++, r++, idx++) {
            res[idx] = reels_slot_get_symbol(r);
        }
    }

    MsSetReelResult(g_effect_id, res, slot->groups[0].time_left, 20.0f);
}

void effect_gs_set_test_always(void) {
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0x0003000DULL;
    p->ul64[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}

void effect_gs_restore_test(void) {
    DmaChannel *ch;
    Qword *p;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[12];
    p->ul64[1] = 0x47ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
