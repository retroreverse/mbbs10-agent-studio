/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

int binSearch(const void *key, const void *base, int count,
              int (*cmp)(const void *key, const void *base, int index));
int binFindNear(int *found, const void *key, const void *base, int count,
                int (*cmp)(const void *key, const void *base, int index));
char *makePath(char *dst, int flags, const char *path, int maxsiz);
int scanmem(const char *buf, const char *pat, int len, int patlen);
char *strrpl(char *s, int oldc, int newc);
char *stlcpy(char *dst, const char *src, int maxsiz);
char *stlcat(char *dst, const char *src, int maxsiz);
char *skpwht(const char *s);
char *skptwht(const char *s);
void shocst(const char *brief, const char *detail, ...);
short sameto(const char *prefix, const char *s);
short samend(const char *suffix, const char *s);
short sameas(const char *s1, const char *s2);
char *normspec(char *dst, const char *src);
char *unpad(char *s);
short istxvc(int c);
unsigned long getFileGMT(const char *path);
void fileparts(int flags, const char *path, char *dst, int maxsiz);
short alldgs(const char *s);
int hexval(int c);

#ifdef __cplusplus
}
#endif

#endif
