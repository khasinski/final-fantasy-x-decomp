#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int state;
    u8 pad1C[0x18];
    int w34;
} WorkC290;

extern u8 g_precam_task_tag[];
extern void aerospark_uw_camera_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

void aerospark_uw_camera_start(WorkC290 *w)
{
    u8 pad[0x70];
    void *m[3];
    void **mp = m;
    (void)pad;
    mp[1] = (void *)aerospark_uw_camera_task;
    m[0] = w;
    m[2] = w;
    EgoTask_init(mp);
    m[1] = w;
    m[0] = g_precam_task_tag;
    EgoTaskTag_push_back(mp);
    w->w34 = 0;
    w->state = 900;
}
