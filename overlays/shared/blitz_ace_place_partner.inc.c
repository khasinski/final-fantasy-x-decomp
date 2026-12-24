/* One function of the two Blitz Ace scenes, 09437 and 09494 (under water). The includer has included scene.h. */
void blitz_ace_place_partner(void)
{
    BlitzAceWork *w = g_scene_work;
    float a;
    float b;
    struct Chr *h;

    effect_target_set_pos(2, &w->origin);
    a = w->yaw + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = effect_target_get_handle(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    Ch_SetDirF(h, b);
}
