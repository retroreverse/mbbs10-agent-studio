/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

extern __declspec(dllimport) long numbytp;
extern __declspec(dllimport) unsigned int mxmssz;
extern __declspec(dllimport) char *vdaptr;

void cntdir(const char *path);
void gmkdir(const char *dirnam);
void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
long lngopt(int msgnum, long floor, long ceiling);
char *stgopt(int msgnum);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *shorts, const char *longs);
short samend(const char *longs, const char *ends);
char *spr(const char *ctlstg, ...);
char *getasc(int msgnum);
char *stpans(char *str);
char *getMsgBlk(int msgnum);
char *xlttxv(char *buffer, int size);

#ifdef __cplusplus
}
#endif

#endif
