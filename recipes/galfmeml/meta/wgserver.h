/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

extern __declspec(dllimport) char *prfbuf;   /* prfmsg() output buffer        */
extern __declspec(dllimport) char *vdaptr;
extern __declspec(dllimport) char *vdatmp;   /* per-channel scratch (dclvda)  */

void *opnmsg(const char *mcvfil);
void setmbk(void *mb);
short ynopt(int msgnum);
char *stgopt(int msgnum);
short sameas(const char *stg1, const char *stg2);
short sameto(const char *shorts, const char *longs);
short samend(const char *longs, const char *ends);
char *stlcpy(char *dst, const char *src, unsigned int num);
char *stlcat(char *dst, const char *src, unsigned int num);
char *stpans(char *str);
char *strstp(char *str, char ch);
char *strrpl(char *str, char och, char nch);
void prfmsg(int msgnum, ...);
void clrprf(void);
char *strmove(char *dst, const char *src);
void dclvda(int size);
char *getMsgBlk(int msgnum);

#ifdef __cplusplus
}
#endif

#endif
