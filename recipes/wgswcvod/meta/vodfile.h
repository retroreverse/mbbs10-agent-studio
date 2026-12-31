/* vodfile.h - Module header declarations for WGSWCVOD (vodfile.h). */
#ifndef VODFILE_H
#define VODFILE_H

#include "wgswcvod.h"

int vodOpenRead(const char *filename);
short vodCloseRead(int handle);
void *vodNextBlock(int handle, int *type, unsigned long *len);
void vodGetReadHeader(int handle, VODHEADER *hdr);

#endif
