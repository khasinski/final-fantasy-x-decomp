#include "p6_overlay.h"
#include "vu0.h"

extern P6NodeVt D_01B050F0;
extern void yiGetBackColor(void *);
extern void func_00173888(void *);
extern void func_00173720(void *);
extern void yiRenderEnable(int);

void func_01B0ABA0(P6AttachArg *arg) {
    int color[4];
    P6Node *obj = arg->node;
    /* DEBT(REG): Keep parent in $9 for the update obj->parent = parent. */
    register P6Node *parent __asm__("$9") = arg->parent;
    char *base = (char *)obj;
    obj->vt = &D_01B050F0;
    obj->mark = 0xff;
    obj->last = obj;
    obj->first = obj;
    obj->parent = parent;
    obj->b1B = 0;
    if (parent) {
        obj->next = parent;
        obj->prev = parent->last;
        if (parent->last == parent) {
            /* DEBT(ORDER): Keep parent live across this point. */
            __asm__("" : "+r"(parent));
            parent->first = obj;
        } else
            parent->last->next = obj;
        parent->last = obj;
        parent->count++;
    }
    yiGetBackColor(base + 0xc0);
    func_00173888(color);
    {
        /* DEBT(REG): Keep one50 in $8 for the VU0_SQC2 operands. */
        register char *one50 __asm__("$8") = base + 0x50;
        /* DEBT(REG): Keep back in $7 for the VU0_SQC2 operands. */
        register char *back __asm__("$7") = base + 0x80;
        /* DEBT(REG): Keep one60 in $6 for the VU0_SQC2 operands. */
        register char *one60 __asm__("$6") = base + 0x60;
        /* DEBT(REG): Keep zero70 in $5 for the VU0_SQC2 operands. */
        register char *zero70 __asm__("$5") = base + 0x70;
        /* DEBT(REG): Keep one20 in $4 for the VU0_SQC2 operands. */
        register char *one20 __asm__("$4") = base + 0x20;
        /* DEBT(ORDER): Require one20 at this point to constrain instruction scheduling. */
        __asm__ volatile("" : : "r"(one20));
        {
            /* DEBT(REG): Keep one30 in $3 for the VU0_SQC2 operands. */
            register char *one30 __asm__("$3") = base + 0x30;
            /* DEBT(REG): Keep zero40 in $2 for the VU0_SQC2 operands. */
            register char *zero40 __asm__("$2") = base + 0x40;
            /* DEBT(ORDER): Require one50, back, one60, zero70, one20, one30, zero40 at this point to constrain instruction scheduling. */
            __asm__ volatile("" : : "r"(one50),"r"(back),"r"(one60),"r"(zero70),"r"(one20),"r"(one30),"r"(zero40));
            VU0_LQC2(31, 0, color);
            VU0_OP("vitof0.xyzw $vf30, $vf31");
            VU0_SQC2(30, 0, back);
            VU0_OP("vsub.xyzw $vf31, $vf0, $vf0");
            VU0_SQC2(31, 0, zero70);
            VU0_SQC2(31, 0, zero40);
            VU0_OP("vaddw.xyz $vf31, $vf0, $vf0w");
            VU0_OP("vmove.w $vf31, $vf0");
            VU0_SQC2(31, 0, one50);
            VU0_SQC2(31, 0, one60);
            VU0_SQC2(31, 0, one20);
            VU0_SQC2(31, 0, one30);
            /* DEBT(ORDER): Keep one20 live across this point. The memory clobber also constrains loads and stores. */
            __asm__ volatile("" : "+r"(one20) : : "memory");
            func_00173720(one20);
        }
    }
    yiRenderEnable(4);
    {
        /* DEBT(REG): Keep one in $f1 for the value 1.0f. */
        register float one __asm__("$f1") = 1.0f;
        /* DEBT(REG): Keep step in $f0 for the value 0.005f. */
        register float step __asm__("$f0") = 0.005f;
        /* DEBT(ORDER): Keep one, step live across this point. */
        __asm__("" : "+f"(one), "+f"(step));
        *(volatile float *)(base + 0xd4) = one;
        *(volatile int *)(base + 0xe8) = 1;
        *(volatile float *)(base + 0xdc) = step;
        *(volatile float *)(base + 0xd8) = one;
        /* DEBT(ORDER): Prevent memory operations from moving across this point. */
        __asm__ volatile("" : : : "memory");
    }
}
