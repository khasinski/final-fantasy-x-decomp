#ifndef OVL_09418_EXTERNS_H
#define OVL_09418_EXTERNS_H

/* Shared extern declarations for overlay container 09418. */
extern unsigned short D_01B00050;
extern unsigned short D_01B00054;
extern unsigned char D_01B00056;
extern unsigned char D_01B00900[];
extern unsigned char D_01B00930[];
extern unsigned char D_01B00B40;
extern unsigned char D_01B0F4D0[];
extern float Sg_GetSuimen(void);
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xy(unsigned int, unsigned int, unsigned int, unsigned int, unsigned long);
extern void func_01B08AB8(void *);
extern void func_01B0A6B0(void *);
extern void func_01B0C048(void *);
extern void func_01B0C098(void *);
extern void EgoNdPart_free(void *);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

#endif /* OVL_09418_EXTERNS_H */
