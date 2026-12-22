#ifndef OVL_09609_EXTERNS_H
#define OVL_09609_EXTERNS_H

/* Shared extern declarations for overlay container 09609. */
extern unsigned long g_GsEnvInitPacket[];
extern void *D_01B0DEF4;
extern void *D_01B0DF84;
extern int D_01B0E194;
extern int D_01B0E19C;
extern int D_01B0E1A4;
extern int D_01B0E1A8;
extern unsigned short D_01B12E90[];
extern unsigned short D_01B12E98[];
extern unsigned short D_01B12EA0[];
extern void reels_slot_draw_symbol(int, int, int, int, int, int, int);
extern void reels_slot_draw_frame_border(int, int, int, int, int, int, int);
extern void effect_caster_weapon_hide(void);
extern void effect_caster_weapon_show(void);
extern int effect_target_get_chr_id(int);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_se_3d_play(void *, int, void *, int);
extern void effect_vibrate_stream_play(void *, int, int);
extern void vec3_add_rotated_offset(void *, void *, void *);

#endif /* OVL_09609_EXTERNS_H */
