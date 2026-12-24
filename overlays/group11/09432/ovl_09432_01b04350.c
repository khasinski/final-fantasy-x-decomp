#include "ego_spark.h"

enum { PARTICLE_DONE = 4 };     /* the name is guessed */

/* Frees a spark when its particle is over. */
void ego_spark_cleanup_task(EgoTaskCall *call)
{
    EgoSpark *spark = call->context;

    if (spark->state != 0) {
        return;
    }
    if (spark->part.flags & PARTICLE_DONE) {
        ego_vec_detach(&spark->position);
        ego_vec_free(&spark->position);
        ego_vec_detach(&spark->scale);
        ego_vec_free(&spark->scale);
        ego_std_mat_detach(&spark->transform);
        ego_std_mat_free(&spark->transform);
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        spark->state = 20000;
    }
}
