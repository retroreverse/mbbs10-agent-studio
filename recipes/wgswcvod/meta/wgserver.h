/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

char *stlcpy(char *dst, const char *src, int maxsiz);
void shocst(const char *brief, const char *detail, ...);
short sameas(const char *s1, const char *s2);
void *alcrsz(void *ptr, unsigned int oldsiz, unsigned int newsiz);

#ifdef __cplusplus
}
#endif

#endif
