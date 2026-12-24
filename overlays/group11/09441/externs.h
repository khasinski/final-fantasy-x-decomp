#ifndef OVL_09441_EXTERNS_H
#define OVL_09441_EXTERNS_H

/* Shared extern declarations for overlay container 09441. */
extern int g_target_count;
extern unsigned char g_effect_oef2_data[];
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern int effect_target_can_jump(int);
extern void effect_target_set_shadow(int, int);
extern void effect_target_play_foot_se(int, int);
extern void effect_target_set_org_mtx(int, void *);

#endif /* OVL_09441_EXTERNS_H */
