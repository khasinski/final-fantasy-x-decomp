#include "common.h"

#include "shared/target/target_set.h"

/* The part of the scene that binds the ball, see blitz_ace_scene.h. */
typedef struct {
    u8 pad00[0x1F18];
    int partner;
    int partnerModel;           /* -1 = no partner */
} BallScene;

/* Numbers of the ball and of the partner in the target set. */
enum { BALL_CHR = 32, PARTNER_CHR = 33 };

extern BallScene *g_scene_work;

extern void *effect_chr_alloc_with_mgrp(int);
extern int Ch_EnClip(void *, int);
extern void Ch_BindToElem(void *, void *, int);

void blitz_ace_bind_ball_props(void)
{
    BallScene *scene = g_scene_work;
    P7Targets *targets = &g_targets;
    void *partner = 0;
    void *chr;

    if (scene->partnerModel != -1) {
        chr = effect_chr_alloc_with_mgrp(scene->partnerModel);
        targets->ids[2] = PARTNER_CHR;
        targets->handles[PARTNER_CHR] = (sptr)chr;
        Ch_EnClip(chr, 0);
        partner = chr;
        targets->count++;
    }
    chr = effect_chr_alloc_with_mgrp(0x4029);
    targets->ids[1] = BALL_CHR;
    targets->handles[BALL_CHR] = (sptr)chr;
    Ch_EnClip(chr, 0);
    targets->count++;
    if (partner != 0) {
        Ch_BindToElem(chr, partner, (scene->partner == 6) ? 4 : BALL_HAND_BONE);
    }
}
