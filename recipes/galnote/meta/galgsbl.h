/* galgsbl.h - Galacticomm Software Breakthrough Library (GALGSBL.DLL) imported channel I/O APIs. */
#ifndef GALGSBL_H
#define GALGSBL_H

int btutsw(int chan, int width);           /* set screen width (0 = no wrap)  */
int btuxnf(int chan, int xon, int xoff, ...); /* set XON/XOFF characters   */
int btuinj(int chan, int status);          /* inject a status code            */
int btuoba(int chan);                      /* output buffer bytes available   */
int btuclo(int chan);                      /* clear output buffer             */

#endif
