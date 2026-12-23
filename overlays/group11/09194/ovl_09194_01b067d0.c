#include "energy_ray.h"
#include "externs.h"

extern EgoTask g_sym_1538;
extern u8 g_sym_1550[];
extern u8 g_sym_1220[];
extern int g_word_1574;
extern int g_word_157c;

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgdBlur_init(void *);
extern void g_fn_0f690(void *);

void energy_ray_camera_start(void)
{
    union {
        EgoTaskInit init;
        EgoTaskArg queue;
        EgoAttachArg attach;
    } msg;

    msg.init.obj = &g_sym_1538;
    msg.init.func = energy_ray_camera_task;
    msg.init.context = 0;
    EgoTask_init(&msg.init);

    msg.queue.task = (EgoTaskTag *)g_sym_0a48;
    msg.queue.link = &g_sym_1538.link;
    EgoTaskTag_push_back(&msg.queue);

    msg.attach.node = (EgoNode *)g_sym_1550;
    msg.attach.parent = (EgoNode *)g_sym_0ab8;
    g_word_1574 = 0;
    EgdBlur_init(&msg.attach);

    g_sym_1550[0x1C] = 1;
    g_word_157c = 1;
    msg.attach.node = (EgoNode *)g_sym_1220;
    msg.attach.parent = (EgoNode *)g_sym_0ab8;
    g_fn_0f690(&msg.attach);
}
