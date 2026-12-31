/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

short isfile(const char *fname);
int dfaCreateSpec(const char *fname, int flags, int recsize, int pagesize,
                  int a5, int a6, int nkeys, const void *keys,
                  const char *altcol);

#endif /* WGSERVER_H */
