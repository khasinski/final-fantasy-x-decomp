#ifndef OVL_RESIDENT_H
#define OVL_RESIDENT_H

/* Shared prototypes for the most frequently called resident ELF functions in overlays.
 * Uses only standard C89 types so this header can be included before or without common.h. */

/* VU0 / vector and matrix math */
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE80(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DD128(void *);
extern void func_002DD1C8(void *, void *, float);
extern void func_002DD270(void *, void *, float);
extern void func_002DD318(void *, void *, float);
extern void func_002DD998(void *, void *, float);

/* Scalar math, trig, and libc */
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern double func_002E9290(double);
extern float func_002EC440(double);
extern double func_002ED038(float);
extern void *func_002EF0D0(void *, int, int);
extern int func_002EFD78(void);

/* Battle, character, camera, and OEF runtime */
extern void func_00103208(void *);
extern void func_001072F8(void *, int, void *);
extern int func_00116068(void);
extern void func_00118098(int, int);
extern int func_0014AA50(int);
extern void func_0014D3F0(int, int, void *);
extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern int func_001AF358(void);
extern void *func_001B4E58(int);
extern int func_001B5810(int, int);
extern int func_001B6790(int, void *);
extern int func_001C5E90(int, int, int);
extern int func_001CE050(int, int);
extern int func_002944B0(void *, unsigned short, unsigned short, int);
extern int func_0029B830(int);
extern void func_002B22F8(int, int);
extern void func_002B4980(void *);
extern void *func_002B49A0(void *, int, int);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern int func_002DA610(int, int);

extern void MsEffectReady(int, int);
extern int MsEffectMotionLevel(int);
extern void MsEffectTerminate(int);
extern void op_oef2_set2(void *);
extern void *op_spr_alloc(int);
extern void op_spr_free(int);
extern int Sg_GetCurExecFrames(void);
extern void *Sg_PacketGetPtr(void);

/* Additional frequently referenced resident functions */
extern void func_002DD080(void *, void *, void *);
extern int func_002DD9B0(void *);
extern float func_002D56C0(float);
extern void func_00103788(int);
extern void func_00105050(int, int);
extern void *func_00107378(void *, void *);
extern void func_00108910(void *, int, void *);
extern void func_0010C790(void *, int);
extern void func_0010D4A0(void *, int);
extern void func_0010D720(void);
extern void func_0010DC38(void *, int);
extern int func_00110648(void *, int);
extern float func_001109B0(void *);
extern void func_00117E58(int);
extern void *func_0011A538(void *);
extern void func_0011ABA8(signed char);
extern int func_0011ABB8(void);
extern void func_00173A70(int);
extern void func_00173A90(int);
extern int func_00173B90(void *, int, void *, int, void *, void *, void *, int);
extern void func_0019FDF0(void *);
extern void func_0019FFD0(void *, void *, int, int);
extern void func_001A2F50(int, int, void *, void *);
extern void func_001A3000(int, int, void *);
extern void func_001A81E8(int, float);
extern void func_001B72F0(int, void *);
extern int func_001BB3F0(int, int, void *, void *, void *);
extern int func_001BB930(int, int, void *, void *, void *, void *, void *, void *);
extern void func_001C69C8(int, int, int);
extern int func_001CE048(int);
extern int func_001CE1A8(int);
extern void func_001E4C80(int, int);
extern void *func_001E4F58(int, void *);
extern void *func_001E53D0(int, void *);
extern void func_00282060(void *, unsigned char, unsigned char);
extern int func_00294468(void *, int, int);
extern int func_00294578(int);
extern void func_00294968(void *, void *, int);
extern int func_00297C28(void *, int, int, int, int, int, int);
extern void func_00297CE8(int);
extern int func_002A7120(void *, int, int);
extern void func_002B2730(int);
extern void func_002B2A80(void *, int, int, int);
extern void func_002B2C50(int);
extern void func_002B37A0(void);
extern void func_002B4630(void *, void *);
extern void func_002B5C18(void *, void *, int);


extern void func_00105018(int, int);
extern void func_001072C0(void *, void *, int);
extern int func_001134A8(int);
extern void func_001178E0(void *);
extern void func_001736F0(unsigned int);
extern unsigned int func_00173708(void);
extern void func_001A2698(int a, int b, int c, int d);
extern float func_001A2A08(int);
extern float func_001A2A28(void);
extern float func_001A2A58(int);
extern void func_001A2B78(int chr_id, int a1, int a2, int a3, int t0, int t1, float f12, float f13, float f14, float f15, float f16);
extern void func_001A3040(int, int, float *);
extern float func_001AA038(void);
extern int func_001BBCF8(int, int);
extern void func_001CDD38(int);
extern int func_001CE920(int);
extern void func_001CE9A8(int);
extern void func_001E4C30(int, float);
extern void func_002698C0(unsigned int);
extern void func_0029A878(void);
extern void func_002D0698(int);
extern void func_002D0750(int);
extern int func_00300280(void);
extern void func_003002C8(void);
#endif /* OVL_RESIDENT_H */
