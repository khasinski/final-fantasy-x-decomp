# newlib

The C library and the maths library of the game. These are the files of the newlib source that came with Sony's
compiler (ee-gcc 2.9-991111), unchanged and in their original places. Their text is not ours: each file keeps its own notice,
and [COPYING.NEWLIB](COPYING.NEWLIB) covers the files without one.

Written for this project, under the licence of the repository:

- `compiler/`: small versions of the headers that belong to the compiler (`stdarg.h`, `stddef.h`, `limits.h`, `float.h`);
- `libc/stdlib/freer.c`, `callocr.c`, `reallocr.c`: newlib's makefile compiles `mallocr.c` four times with different defines.

The program uses the assembly in `libc/machine/r5900/`. The C files with the same names in `libc/string/` are newlib's portable
versions. They are not linked and serve other platforms.

`goto` in these files is the original source.
