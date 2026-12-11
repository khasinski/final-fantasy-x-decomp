/*
 * libgcc2.c (gcc 2.8.1), part L__main: gcc calls __main at the start of main(), so a module
 * whose entry point is called main links this in. libgcc was built with -fexceptions; the
 * frame tables that come with it land in .data.
 */
typedef void (*func_ptr)(void);

extern func_ptr __CTOR_LIST__[];
extern func_ptr __DTOR_LIST__[];

void __do_global_dtors(void)
{
    static func_ptr *p = __DTOR_LIST__ + 1;

    while (*p) {
        p++;
        (*(p - 1))();
    }
}

/* gbl-ctors.h */
#define DO_GLOBAL_CTORS_BODY \
    do { \
        unsigned long nptrs = (unsigned long)__CTOR_LIST__[0]; \
        unsigned i; \
        if (nptrs == -1) \
            for (nptrs = 0; __CTOR_LIST__[nptrs + 1] != 0; nptrs++) \
                ; \
        for (i = nptrs; i >= 1; i--) \
            __CTOR_LIST__[i](); \
    } while (0)

void __do_global_ctors(void)
{
    DO_GLOBAL_CTORS_BODY;
}

void __main(void)
{
    /* Support recursive calls to `main': run initializers just once. */
    static int initialized;

    if (!initialized) {
        initialized = 1;
        __do_global_ctors();
    }
}
