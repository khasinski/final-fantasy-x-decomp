#include "common.h"
#include "externs.h"

extern u8 g_sym_1538[];
extern u8 energy_ray_camera_task[];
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
    void *msg[3];

    msg[0] = g_sym_1538;
    msg[1] = energy_ray_camera_task;
    msg[2] = 0;
    EgoTask_init(msg);

    msg[0] = g_sym_0a48;
    msg[1] = g_sym_1538;
    EgoTaskTag_push_back(msg);

    msg[0] = g_sym_1550;
    msg[1] = g_sym_0ab8;
    g_word_1574 = 0;
    EgdBlur_init(msg);

    g_sym_1550[0x1C] = 1;
    g_word_157c = 1;
    msg[0] = g_sym_1220;
    msg[1] = g_sym_0ab8;
    g_fn_0f690(msg);
}
