/* Draws the four trails of Bahamut's wings (09631, 09643). The includer defines BahamutScene. */
void bahamut_summon_wing_trails_task(P8Task *task)
{
    float basis[4][4];
    float pos[4];
    BahamutScene *scene = g_scene_work;
    ModelTrail *trail;
    int i;

    sceVu0UnitMatrix(basis);
    trail = scene->set.trails;
    basis[0][0] = basis[1][1] = basis[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        effect_target_get_bone_pos(-1, g_wing_trail_bone_ids[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        model_trail_draw(trail, basis, pos);
        trail++;
    }
}
