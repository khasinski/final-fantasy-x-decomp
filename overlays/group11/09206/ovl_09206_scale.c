#include "p9_overlay.h"

/* 1024 / resident scale (family F9, TU rank 280, file09206). */

float MsCameraGetScrDpt(void);

float func_01B0A098(void)
{
    return 1024.0f / MsCameraGetScrDpt();
}
