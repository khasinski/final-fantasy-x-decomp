#ifndef OVL_09096_EXTERNS_H
#define OVL_09096_EXTERNS_H

/* Shared extern declarations for overlay container 09096. */
extern unsigned char g_target_base_pos[];
extern void *g_target_mdc;
extern int g_threaten_frame;
extern int g_target_delay_frames_left;
extern int g_voice_started;
extern int g_threaten_succeeded;
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_draw_en_effect(int, int);

#endif /* OVL_09096_EXTERNS_H */
