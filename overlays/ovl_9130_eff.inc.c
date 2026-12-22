typedef unsigned char u8;
typedef unsigned short u16;

extern void fn_ovl_1788(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_3258(void *msg);
extern void fn_ovl_6cb0(void *msg);
extern void fn_ovl_2fb8(void *msg);
extern void fn_ovl_9420(void *msg);
extern void fn_ovl_b580(void *msg);
extern void fn_ovl_ad10(void *msg);
extern void fn_ovl_acd8(void *msg);
extern void fn_ovl_5ff8(void *msg);
extern void EgoBgVal_start_fade(void *msg);

extern u8 g_ovl_dat_9c0[];
extern u8 g_ovl_dat_cb0[];
extern u8 g_ovl_b_608;
extern u8 g_ovl_dat_9d8[];
extern u8 g_ovl_dat_7b0[];
extern u8 g_ovl_dat_a60[];
extern void *g_ovl_ptr_d94c;
extern u8 g_ovl_dat_9f8[];
extern u8 g_ovl_dat_d920[];
extern void *g_ovl_ptr_5f0;
extern u8 g_ovl_dat_c40[];
extern u8 g_ovl_dat_720[];
extern u8 g_ovl_dat_d50[];

typedef struct {
    void *a;
    void *b;
    int c;
    u8 d;
    u8 pad[3];
} Msg3258;

typedef struct {
    void *a;
    void *b;
    float c;
} Msg6128;

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];
    u8 b120[0x20];
    float f140;
    float f144;
    float f148;
    float f14C;
    u8 b150[0x20];
    u8 b170[0x10];
    u8 b180[0x150];
    int w2D0;
    u16 h2D4;
} Ovl9130Eff;

void OVL_9130_FUNC(Ovl9130Eff *eff) {
    void *m0[10];
    void **m16;
#ifdef OVL_9130_P384_FIRST
    u8 *p384 = eff->b180;
    u8 *p288 = eff->b120;
    u8 *p336 = eff->b150;
#elif defined(OVL_9130_P384_LAST)
    u8 *p288 = eff->b120;
    u8 *p336 = eff->b150;
    u8 *p384 = eff->b180;
#else
    u8 *p288 = eff->b120;
    u8 *p384 = eff->b180;
    u8 *p336 = eff->b150;
#endif
    u8 *pcb0;
    u8 *p9d8;
    u8 *p9f8;
    u8 *pc40;
#ifndef OVL_9130_SINGLE_AD10
    u8 *pc78;
    u8 *p720;
#endif
    u8 *pd50;

    m0[0] = eff;
    m0[1] = (void *)fn_ovl_1788;
    m0[2] = eff;
    EgoTask_init(m0);

    m0[0] = g_ovl_dat_9c0;
    m0[1] = eff;
    EgoTaskTag_push_back(m0);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    pcb0 = g_ovl_dat_cb0;
    p9d8 = g_ovl_dat_9d8;
    ((Msg3258 *)m0)->a = pcb0;
    ((Msg3258 *)m0)->b = p9d8;
    ((Msg3258 *)m0)->c = g_ovl_b_608;
    ((Msg3258 *)m0)->d = 0;
    fn_ovl_3258(m0);

#ifdef OVL_9130_2FB8_EARLY
    m0[0] = pcb0;
    m0[1] = eff->b170;
    m0[2] = 0;
    fn_ovl_2fb8(m0);
#endif

    m0[0] = p336;
    m0[1] = p9d8;
    fn_ovl_6cb0(m0);

#if !defined(OVL_9130_2FB8_AFTER) && !defined(OVL_9130_2FB8_EARLY)
    m0[0] = pcb0;
    m0[1] = eff->b170;
    m0[2] = 0;
    fn_ovl_2fb8(m0);
#endif

    m0[0] = p288;
    m0[1] = p9d8;
    fn_ovl_6cb0(m0);

    {
        /* DEBT(FAKE): pin f0/f1/v0/v1/a1 for 9420 message at 16(sp) */
        float f0 = 1.0f;
        void *p7b0 = g_ovl_dat_7b0;
        register float f1 __asm__("$f1") = OVL_9130_F1;
        register void **v0 __asm__("$2");
        __asm__("" : "+f"(f1));
        v0 = m0 + 4;
        *(void *volatile *)&m0[4] = p384;
        *(volatile float *)&eff->f148 = f0;
        {
            register void *pa60 __asm__("$5") = g_ovl_dat_a60;
            __asm__("" : "+r"(p7b0), "+f"(f1) : "r"(v0));
            *(volatile float *)&eff->f14C = f1;
            v0[2] = p7b0;
            *(void *volatile *)&m0[7] = p336;
            v0[4] = pa60;
        }
        m0[9] = p288;
        *(volatile float *)&eff->f140 = f0;
        *(volatile float *)&eff->f144 = f0;
        v0[1] = p9d8;
        m16 = v0;
    }
    fn_ovl_9420(m16);

#ifdef OVL_9130_2FB8_AFTER
    m0[0] = pcb0;
    m0[1] = eff->b170;
    m0[2] = 0;
    fn_ovl_2fb8(m0);
#endif

#ifdef OVL_9130_HAS_TAIL
    p9f8 = g_ovl_dat_9f8;
    m0[0] = eff->b20;
    m0[1] = p9f8;
#else
    m0[0] = eff->b20;
    m0[1] = g_ovl_dat_9f8;
#endif
    m0[2] = p384;
    m0[3] = g_ovl_ptr_d94c;
    m0[4] = g_ovl_dat_d920;
    m0[5] = 0;
    fn_ovl_b580(m0);

    pc40 = g_ovl_dat_c40;
#ifdef OVL_9130_SINGLE_AD10
    m0[0] = pc40;
    m0[1] = p9d8;
    m0[2] = p384;
    m0[3] = g_ovl_dat_720;
    m0[4] = g_ovl_ptr_5f0;
    m0[5] = 0;
    fn_ovl_ad10(m0);

    m0[0] = pc40;
    m0[1] = 0;
    fn_ovl_acd8(m0);
#else
    p720 = g_ovl_dat_720;
    pc78 = pc40 + 56;
    m0[0] = pc40;
    m0[1] = p9d8;
    m0[2] = p384;
    m0[3] = p720;
    m0[4] = g_ovl_ptr_5f0;
    m0[5] = 0;
    fn_ovl_ad10(m0);

    m0[0] = pc40;
    m0[1] = 0;
    fn_ovl_acd8(m0);

    m0[0] = pc78;
    m0[1] = p9d8;
    m0[2] = p384;
    m0[3] = p720;
    m0[4] = g_ovl_ptr_5f0;
    m0[5] = (void *)1;
    fn_ovl_ad10(m0);

    m0[0] = pc78;
    m0[1] = 0;
    fn_ovl_acd8(m0);
#endif

#ifdef OVL_9130_HAS_TAIL
    pd50 = g_ovl_dat_d50;
    m0[0] = pd50;
    m0[1] = p9f8;
    fn_ovl_5ff8(m0);

    *(float *)(pd50 + 108) = 0.5f;
    *(float *)(pd50 + 104) = 0.5f;
    *(float *)(pd50 + 100) = 0.5f;
    *(float *)(pd50 + 96) = 0.5f;
    *(float *)(pd50 + 56) = 0.5f;
    *(float *)(pd50 + 52) = 0.5f;
    *(float *)(pd50 + 48) = 0.5f;

    ((Msg6128 *)m0)->a = pd50;
    ((Msg6128 *)m0)->b = 0;
    ((Msg6128 *)m0)->c = 0.1f;
    EgoBgVal_start_fade(m0);
#endif
}
