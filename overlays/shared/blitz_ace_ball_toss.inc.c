/* One function of the two Blitz Ace scenes, 09437 and 09494 (under water). The includer has included scene.h. */
void blitz_ace_ball_toss_update(void)
{
    BlitzAceWork *w = g_scene_work;
    float t;

    if (w->pathFrames > 0) {
        w->pathFrames--;
        t = (float)w->pathFrames / 45.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(&w->ballPosition, w->pathStart.f, w->pathEnd.f, t);
    wrap_angle(&w->ballRotation.f[0], 0.9424779f);
    effect_target_make_scale_rot_mtx(1, &w->ballMatrix, &w->ballRotation);
}
