/* One function shared by containers 09212, 09631: the includer defines SHARED_SCENE_TYPE and declares the types and externs. */
#ifndef SHARED_SCENE_TYPE
#define SHARED_SCENE_TYPE FadeScene      /* the scene type */
#endif

void bahamut_summon_fade_ascent_emitters_step(EffectScript *script)
{
    SHARED_SCENE_TYPE *scene = (SHARED_SCENE_TYPE *)g_scene_work;
    int cnt = script->reg[0].number;

    cnt--;
    if (cnt == 0) {
        particle_mgr_free(g_particle_mgr, &scene->actors[3]);
        particle_mgr_free(g_particle_mgr, &scene->actors[4]);
        script->state = EFFECT_SCRIPT_RUNNING;
    } else {
        int d = 10;
        int val;
        FadeActor *obj;

        script->reg[0].number = cnt;
        val = (cnt << 12) / d;
        obj = &scene->actors[3];
        obj->channels[2] = val;
        obj->channels[1] = val;
        obj->channels[0] = val;
        obj = &scene->actors[4];
        obj->channels[2] = val;
        obj->channels[1] = val;
        obj->channels[0] = val;
    }
}
