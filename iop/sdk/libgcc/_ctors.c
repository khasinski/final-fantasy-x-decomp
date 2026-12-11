/*
 * libgcc2.c (gcc 2.8.1), part L_ctors: the empty constructor and destructor lists.
 * libgcc was assembled with the default -G 8, so the two commons are "small" and the
 * link puts them in .sbss.
 */
typedef void (*func_ptr)(void);

func_ptr __CTOR_LIST__[2];
func_ptr __DTOR_LIST__[2];
