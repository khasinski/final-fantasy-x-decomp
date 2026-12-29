#ifndef OVL_09525_EXTERNS_H
#define OVL_09525_EXTERNS_H

/* Shared extern declarations for overlay container 09525. */
extern unsigned short g_debug_pad_held;
extern unsigned short g_debug_pad_trig;
extern unsigned char g_debug_move_mode;
extern int g_motion_ready;
extern int g_effect_id;
extern int g_effect_frame;
extern void *g_tidus_chr;
extern int g_flag0_frame;
extern int g_flag1_frame;
extern int g_flag2_ready;
extern int g_flag2_frame;
extern int g_flag3_frame;
extern int g_flag4_frame;
extern int g_flag5_frame;
extern int g_flag6_frame;
extern int g_flag7_frame;
extern int g_flag10_frame;
extern int g_flag11_frame;
extern int g_flag0_started;
extern int g_flag1_started;
extern int g_flag2_started;
extern int g_flag3_started;
extern int g_flag4_started;
extern int g_flag5_started;
extern int g_flag6_started;
extern int g_flag7_started;
extern int g_flag10_started;
extern int g_flag11_started;
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xy(unsigned int, unsigned int, unsigned int, unsigned int, unsigned long);

#endif /* OVL_09525_EXTERNS_H */
