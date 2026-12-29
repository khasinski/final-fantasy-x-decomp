/* libgcc2: constructors, exit and 64-bit integer helpers */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_sound_ext.h"

void __do_global_dtors(void)
{
    while (*g_CrtFuncListCursor) {
        g_CrtFuncListCursor++;
        (*(g_CrtFuncListCursor - 1))();
    }
}

extern void (*g_CtorList[])(void); /* __CTOR_LIST__ */

/* __do_global_ctors */

/* __do_global_ctors */

/* __do_global_ctors (DO_GLOBAL_CTORS_BODY from gbl-ctors.h) */
void __do_global_ctors(void)
{
    do {
        unsigned long nptrs = (int)g_CtorList[0];
        unsigned i;

        if (nptrs == (unsigned long)-1) {
            for (nptrs = 0; g_CtorList[nptrs + 1] != 0; nptrs++) {
            }
        }
        for (i = nptrs; i >= 1; i--) {
            g_CtorList[i]();
        }
    } while (0);
}

void __main(void)
{
    if (g_GccMainInitialized == 0) {
        g_GccMainInitialized = 1;
        __do_global_ctors();
    }
}

typedef union {
    struct {
        s32 low;
        s32 high;
    } s;
    long long ll;
} DIunion;

#define UMUL_PPMM(w1, w0, u, v) \
    __asm__("multu %2,%3" : "=l"(w0), "=h"(w1) : "d"(u), "d"(v))

/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* longlong.h -- definitions for mixed size 32/64 bit arithmetic.
   Copyright (C) 1991, 92, 94, 95, 96, 1997, 1998 Free Software Foundation, Inc.

   This definition file is free software; you can redistribute it
   and/or modify it under the terms of the GNU General Public
   License as published by the Free Software Foundation; either
   version 2, or (at your option) any later version.

   This definition file is distributed in the hope that it will be
   useful, but WITHOUT ANY WARRANTY; without even the implied
   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
   See the GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */

#define SI_TYPE_SIZE (sizeof(u32) * 8)
#define __BITS4 (SI_TYPE_SIZE / 4)
#define __ll_B (1L << 16)
#define __ll_lowpart(t) ((u32)(t) % __ll_B)
#define __ll_highpart(t) ((u32)(t) / __ll_B)
#define __udiv_qrnnd_c(q, r, n1, n0, d) \
  do {									\
    u32 __d1, __d0, __q1, __q0;					\
    u32 __r1, __r0, __m;						\
    __d1 = __ll_highpart (d);						\
    __d0 = __ll_lowpart (d);						\
									\
    __r1 = (n1) % __d1;							\
    __q1 = (n1) / __d1;							\
    __m = (u32) __q1 * __d0;					\
    __r1 = __r1 * __ll_B | __ll_highpart (n0);				\
    if (__r1 < __m)							\
      {									\
	__q1--, __r1 += (d);						\
	if (__r1 >= (d)) /* i.e. we didn't get carry when adding to __r1 */\
	  if (__r1 < __m)						\
	    __q1--, __r1 += (d);					\
      }									\
    __r1 -= __m;							\
									\
    __r0 = __r1 % __d1;							\
    __q0 = __r1 / __d1;							\
    __m = (u32) __q0 * __d0;					\
    __r0 = __r0 * __ll_B | __ll_lowpart (n0);				\
    if (__r0 < __m)							\
      {									\
	__q0--, __r0 += (d);						\
	if (__r0 >= (d))						\
	  if (__r0 < __m)						\
	    __q0--, __r0 += (d);					\
      }									\
    __r0 -= __m;							\
									\
    (q) = (u32) __q1 * __ll_B | __q0;				\
    (r) = __r0;								\
  } while (0)
#define sub_ddmmss(sh, sl, ah, al, bh, bl) \
  do {									\
    u32 __x;							\
    __x = (al) - (bl);							\
    (sh) = (ah) - (bh) - (__x > (al));					\
    (sl) = __x;								\
  } while (0)

#define count_leading_zeros(count, x) \
  do {									\
    u32 __xr = (x);							\
    u32 __a;							\
									\
    if (SI_TYPE_SIZE <= 32)						\
      {									\
	__a = __xr < ((u32)1<<2*__BITS4)				\
	  ? (__xr < ((u32)1<<__BITS4) ? 0 : __BITS4)		\
	  : (__xr < ((u32)1<<3*__BITS4) ?  2*__BITS4 : 3*__BITS4);	\
      }									\
    else								\
      {									\
	for (__a = SI_TYPE_SIZE - 8; __a > 0; __a -= 8)			\
	  if (((__xr >> __a) & 0xff) != 0)				\
	    break;							\
      }									\
									\
    (count) = SI_TYPE_SIZE - (CLZ_TABLE[__xr >> __a] + __a);		\
  } while (0)
static inline long __negdi2(long u)
{
  DIunion w;
  DIunion uu;

  uu.ll = u;

  w.s.low = -uu.s.low;
  w.s.high = -uu.s.high - ((u32) w.s.low > 0);

  return w.ll;
}

extern const u8 g_LibgccClzTabDivdi3[];
#define DIVMOD divmod_signed_quotient
#define CLZ_TABLE g_LibgccClzTabDivdi3
#include "divmoddi.h"
#undef CLZ_TABLE
#undef DIVMOD
long __divdi3(long u, long v)
{
  long c = 0;
  DIunion uu, vv;
  long w;

  uu.ll = u;
  vv.ll = v;

  if (uu.s.high < 0)
    c = ~c,
    uu.ll = __negdi2 (uu.ll);
  if (vv.s.high < 0)
    c = ~c,
    vv.ll = __negdi2 (vv.ll);

  w = divmod_signed_quotient (uu.ll, vv.ll, (unsigned long *) 0);
  if (c)
    w = __negdi2 (w);

  return w;
}

void func_002EA328(int status)
{
    __do_global_dtors();
    _cleanup();
    func_001000B8(status);
}

unsigned long __fixunssfdi(float input)
{
    unsigned long high;
    double value = input;

    if (value < 0) {
        return 0;
    }
    high = (unsigned long)(unsigned int)(value * (1.0 / 4294967296.0)) << 32;
    value -= (double)high;
    if (value < 0) {
        high -= (unsigned int)-value;
    } else {
        high += (unsigned int)value;
    }
    return high;
}

double __floatdidf(s64 u)
{
    double d = litodp(u >> 32);
    s32 v;
    double f;

    d = dpmul(d, 65536.0);
    d = dpmul(d, 65536.0);
    v = u & 0xFFFFFFFFLL;
    f = litodp(v);
    if (v < 0) {
        f = dpadd(f, 4294967296.0);
    }
    return dpadd(d, f);
}

float __floatdisf(long value)
{
    double high;

    /* Preserve discarded low bits when the integer exceeds double precision. */
    if ((unsigned long)value + 0x1fffffffffffffUL > 0x3ffffffffffffeUL) {
        if ((int)value & 0x7ff) {
            value |= 0x800;
        }
    }
    high = (double)(int)(value >> 32);
    high *= 65536.0;
    high *= 65536.0;
    return (float)(high + (double)(unsigned int)(value & 0xffffffffUL));
}

extern const u8 g_LibgccClzTabModdi3[];
#define DIVMOD divmod_signed_remainder
#define CLZ_TABLE g_LibgccClzTabModdi3
#include "divmoddi.h"
#undef CLZ_TABLE
#undef DIVMOD
long __moddi3(long u, long v)
{
  long c = 0;
  DIunion uu, vv;
  long w;

  uu.ll = u;
  vv.ll = v;

  if (uu.s.high < 0)
    c = ~c,
    uu.ll = __negdi2 (uu.ll);
  if (vv.s.high < 0)
    vv.ll = __negdi2 (vv.ll);

  (void) divmod_signed_remainder (uu.ll, vv.ll, (unsigned long *)&w);
  if (c)
    w = __negdi2 (w);

  return w;
}

/* Module: libgcc soft-float (fp-bit.c: double + single precision), newlib libm helpers */

long long __muldi3(long long u, long long v)
{
    DIunion w;
    DIunion uu, vv;

    uu.ll = u;
    vv.ll = v;
    UMUL_PPMM(w.s.high, w.s.low, (u32)uu.s.low, (u32)vv.s.low);
    w.s.high += ((unsigned int)uu.s.low * (unsigned int)vv.s.high + (unsigned int)uu.s.high * (unsigned int)vv.s.low);
    return w.ll;
}

extern const u8 g_LibgccClzTabUdivdi3[];
#define DIVMOD divmod_unsigned_quotient
#define CLZ_TABLE g_LibgccClzTabUdivdi3
#include "divmoddi.h"
#undef CLZ_TABLE
#undef DIVMOD
unsigned long __udivdi3(unsigned long n, unsigned long d)
{
  return divmod_unsigned_quotient (n, d, (unsigned long *) 0);
}

extern const u8 g_LibgccClzTabUmoddi3[];
#define DIVMOD divmod_unsigned_remainder
#define CLZ_TABLE g_LibgccClzTabUmoddi3
#include "divmoddi.h"
#undef CLZ_TABLE
#undef DIVMOD
unsigned long __umoddi3(unsigned long u, unsigned long v)
{
  unsigned long w;

  (void) divmod_unsigned_remainder (u, v, &w);

  return w;
}

#ifndef FFX_PARTIAL_EE
/* __do_global_dtors advances the cursor before calling each destructor. */
extern void (*g_CrtDtorListFirst[])(void);
void (**g_CrtFuncListCursor)(void) PAL_DATA("crt_dtor_cursor") = g_CrtDtorListFirst;
#endif
