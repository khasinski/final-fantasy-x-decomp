/* One function shared by containers 09622, 09693: the includer defines SHARED_FN, SHARED_TASK (its task) and
 * SHARED_RES and SHARED_HEAP (particle resource and heap of the overlay). */
void SHARED_FN(EgoDecayEffect *w, EgoVec *target) {
    ego_task_init((EgoTask *)w, SHARED_TASK, w);
    ego_task_push_back(&D_01B00960, (EgoTask *)w);

    ego_th_line_init(&w->origin, &D_01B00998, target);
    w->remaining = 80.0f;
    ego_vec_init(&w->scale, &D_01B00998);
    w->scale.v.x = 1.0f;
    w->scale.v.y = 1.0f;
    w->scale.v.z = 1.0f;
    w->scale.v.w = 0.15f;
    ego_std_mat_init(&w->transform, &D_01B00998, &D_01B00750, &w->origin, &D_01B00720, &w->scale);
    w->transform.order = 1;
    ego_part_init(&w->effect, &D_01B00998, &w->transform, SHARED_RES, &SHARED_HEAP, 6);
    w->state = 0;
}
