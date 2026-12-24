#ifndef OVL_09609_EXTERNS_H
#define OVL_09609_EXTERNS_H

/* Shared extern declarations for overlay container 09609. */
extern unsigned long g_GsEnvInitPacket[];
extern void *g_ppp_packet_buf;
extern void *g_shape_packet_buf;
extern int g_reels_draw_hook_id;
extern int g_limit_fade_timer;
extern int g_framebuffer_captured;
extern int g_limit_window_visible;
extern unsigned short g_pad_held[];
extern unsigned short g_pad_rept[];
extern unsigned short g_pad_trig[];
extern void reels_slot_draw_symbol(int, int, int, int, int, int, int);
extern void reels_slot_draw_frame_border(int, int, int, int, int, int, int);
extern void effect_caster_weapon_hide(void);
extern void effect_caster_weapon_show(void);
extern int effect_target_get_chr_id(int);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_se_3d_play(void *, int, void *, int);
extern void effect_vibrate_stream_play(void *, int, int);
extern void vec3_add_rotated_offset(void *, void *, void *);

#endif /* OVL_09609_EXTERNS_H */
