#include "common.h"
typedef struct {
    u8 pad0[0x2C]; u16 state; u8 pad2E[2];
    u16 x,y; u8 pad34[4]; s16 w,h,cw,ch; s16 rect[6];
    int native[3]; u8 pad58[12]; int international[3];
    u8 pad70[16]; int active[3];
} SwapMessage;
typedef struct { u8 pad0[8]; s16 x,y,z; u8 padE[2]; void *widget; SwapMessage *message; } SwapWindow;
extern SwapWindow *g_TOMessageWindows[];
int MsGetSaveConfigEnglish(void);
int TOSwapRenewMessage(SwapMessage *);
void TOSetMessageWindowPosition(int,int,int,int);
void TOSnapWindowRect(void *);
void TOSetRectDirect(s16 *,int,int,int,int);
static inline void setActive(SwapMessage *m,int a,int b,int c)
{
    m->active[0]=a;
    m->active[1]=b;
    m->active[2]=c;
}
void TOSwapInternationalMessageWindow(void)
{
    int i;
    SwapWindow **window = g_TOMessageWindows;
    for (i=0; i<8; i++,window++) {
        SwapMessage *m=(*window)->message;
        if ((unsigned)(m->state-1)<3 && m->active[1]!=0) {
            if (MsGetSaveConfigEnglish()==0) {
                setActive((*window)->message,(*window)->message->native[0],(*window)->message->native[1],(*window)->message->native[2]);
            } else {
                setActive((*window)->message,(*window)->message->international[0],(*window)->message->international[1],(*window)->message->international[2]);
            }
            TOSwapRenewMessage((*window)->message);
            TOSetMessageWindowPosition(i,(*window)->z,(*window)->x,(*window)->y);
            TOSnapWindowRect((*window)->widget);
            {
                SwapMessage *layout=(*window)->message;
                TOSetRectDirect(layout->rect,(s16)(layout->x+(layout->w-layout->cw)/2),(s16)(layout->y+(layout->h-layout->ch)/2),layout->cw,layout->ch);
            }
        }
    }
}
