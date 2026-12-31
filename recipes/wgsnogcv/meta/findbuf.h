/* findbuf.h - Borland C++ 5.0 directory search buffer (ffblk) compatibility layout. */
#ifndef _FFBLK_DEF
#define _FFBLK_DEF
struct ffblk {
  long ff_reserved;
  long ff_fsize;
  unsigned long ff_attrib;
  unsigned short ff_ftime;
  unsigned short ff_fdate;
  char ff_name[256];
};
#endif
