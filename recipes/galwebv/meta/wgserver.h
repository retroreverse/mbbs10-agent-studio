/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

extern __declspec(dllimport) int othusn;
extern __declspec(dllimport) int nterms;
extern __declspec(dllimport) char *vdaptr;
extern __declspec(dllimport) int usrnum;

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
void shochl(const char *text, int source, int attr);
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

void *opnmsg(const char *fname);
void clsmsg(void *mbk);
void setmbk(void *mbk);
void rstmbk(void);
char *stgopt(int msgno);
short ynopt(int msgno);
int numopt(int msgno, int minval, int maxval);
int tokopt(int msgno, ...);
void galfree(void *ptr);

int onsysn(const char *userid, int unk);
int uidkey(const char *userid, const char *key);
short profan(const char *str);
unsigned short today(void);
unsigned short now(void);
char *ncdate(unsigned short dat);
char *nctime(unsigned short tim);
void getFileTm(const char *path, unsigned short *dat, unsigned short *tim);
short fnd1st(const char *spec, void *ffblk, int attrib);
short fndnxt(void *ffblk);
void itemidxd(int idx, char *buf, int maxsiz);

#ifdef __cplusplus
}
#endif

#endif
