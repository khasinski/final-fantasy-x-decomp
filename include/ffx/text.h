#ifndef FFX_TEXT_H
#define FFX_TEXT_H

/* Shared legacy text-resource and drawing entry points. */
void *MsGetMenuChrInfo(int id, int kind);
int TOMkpBaseMesFontPlain(void *text, int x, int y); /* no return value */

#endif
