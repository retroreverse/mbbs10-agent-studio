/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

int btuech(int chan, int onoff);   /* echo on/off                          */
int btuinj(int chan, int status);
int btuoba(int chan);
unsigned long hrtval(void);        /* high-res timer; >>16 gives ~seconds  */

#endif
