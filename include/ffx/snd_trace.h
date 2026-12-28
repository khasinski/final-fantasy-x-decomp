#ifndef FFX_SND_TRACE_H
#define FFX_SND_TRACE_H

/* The September preview logs driver requests before dispatching them. */
#ifdef FFX_TARGET_SEP28
#define SND_TRACE(args...) printf(args)
#else
#define SND_TRACE(args...) ((void)0)
#endif

#endif
