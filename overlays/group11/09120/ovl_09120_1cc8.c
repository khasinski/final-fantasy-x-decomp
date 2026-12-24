#include "externs.h"
#include "scene.h"
#include "character_node_init.h"

extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void EgoChr_init(void *msg);
extern void EgoChr_get_optpos17_grounded_thunk(void *msg);
extern void EgoSe_init(void *msg);
extern void EgoSe_start_thunk(void *msg);

extern u8 g_target_ids;
extern u8 g_target_ego_chr[];
extern u8 g_burst_ses[];

void fire_burst_start(FireBurstScene *eff) {
    union {
        void *words[10];
        EgoTaskInit task;
        CharacterNodeInit character;
    } message;
    EgoVec *basePos = &eff->basePos;
    u8 *p768;
    u8 *p820;
    u8 *p7a8;
    u8 *p7a8_2;
    u8 *p540;

    message.task.obj = &eff->task;
    message.task.func = fire_burst_task;
    message.task.context = eff;
    EgoTask_init(&message.task);

    message.words[0] = g_task_tag;
    message.words[1] = &eff->task;
    EgoTaskTag_push_back(message.words);

    p820 = g_target_ego_chr;
    p768 = g_scene_root;
    message.character.object = p820;
    message.character.parent = p768;
    message.character.characterId = g_target_ids;
    message.character.flags = 0;
    EgoChr_init(&message.character);

    message.words[0] = basePos;
    message.words[1] = p768;
    fn_ovl_6280(message.words);

    message.words[0] = p820;
    message.words[1] = &basePos->v;
    message.words[2] = 0;
    EgoChr_get_optpos17_grounded_thunk(message.words);

    {
        void *p370 = g_effect_oef2;
        void **v0;
        p7a8 = g_burst_ses;
        p540 = g_root_mat;
        v0 = message.words + 4;
        message.words[4] = p7a8;
        message.words[8] = p370;
        p7a8_2 = p7a8 + 56;
        v0[1] = p768;
        v0[2] = p540;
        message.words[7] = basePos;
        message.words[9] = 0;
        EgoSe_init(v0);
    }

    message.words[0] = p7a8;
    message.words[1] = 0;
    EgoSe_start_thunk(message.words);

    message.words[0] = p7a8_2;
    message.words[1] = p768;
    message.words[2] = p540;
    message.words[3] = basePos;
    message.words[4] = g_effect_oef2;
    message.words[5] = (void *)1;
    EgoSe_init(message.words);

    message.words[0] = p7a8_2;
    message.words[1] = 0;
    EgoSe_start_thunk(message.words);

    eff->elapsed = 0.0f;
    eff->nextBurst = 0;
}
