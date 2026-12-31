/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

typedef short GBOOL;

void *alcmem(unsigned int size);
GBOOL sameto(const char *shorts, const char *longs);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stlcat(char *dst, const char *src, unsigned int num);
char *unpad(char *cp);
char *stpcpy(char *dst, const char *src);
void *galmalloc(unsigned int size);
void galfree(void *block);
void *alcrsz(void *mptr, unsigned int oldsize, unsigned int newsize);
void shocst(const char *brief, const char *detail, ...);

#ifdef __cplusplus
}
#endif

#endif /* WGSERVER_H */
