/* wgserver.h - MajorBBS v10 core host (WGSERVER.EXE) imported API declarations. */
#ifndef WGSERVER_H
#define WGSERVER_H

#ifdef __cplusplus
extern "C" {
#endif

struct askent {
    int ask_com;
    int f04;
    int f08;
};

struct usrrec {
    int flags;          /* 0x00 */
    int f04;
    int f08;
    int baud;           /* 0x0C */
    int state;          /* 0x10 */
    char pad14[0x10];
    int f24;            /* 0x24 */
};

struct useracc {
    char userid[30];    /* 0x00 */
    char passwd[10];    /* 0x1E */
    char name[30];      /* 0x28 */
    char company[30];   /* 0x46 */
    char addr1[30];     /* 0x64 */
    char addr2[30];     /* 0x82 */
    char addr3[30];     /* 0xA0 */
    char phone[16];     /* 0xBE */
    unsigned char sys;  /* 0xCE */
    char padCF[0xD4 - 0xCF];
    unsigned char age;  /* 0xD4 */
    char sex;           /* 0xD5 */
    char padD6[0x124 - 0xD6];
    char bday[9];       /* 0x124 */
    char pad12D[3];
};

struct dpkfda_desc {
    short a;
    short b;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    char name[12];
    void (*req_fn)(int flag, char *name);
    void (*dat_fn)(char *name, unsigned short seq, char *data);
    void (*fn3)(void);
    void (*abo_fn)(void);
};

extern struct askent _import asktbl[];
extern int _import supmb;
extern int _import sgnusz;
extern int _import digalw;
extern int _import fulalw;
extern int _import namdft;
extern int _import clingo;
extern char _import msysid[];
extern int (* _import hdlsmp)(void);
extern char * _import usaptr;
extern struct usrrec * _import usrptr;
extern char _import rtextFDA[];
extern int haskey(const char *key);
extern short * _import mrqptr;
extern void (* _import setpfn)(const char *s);
extern int _import minuid;
extern int _import minpwd;
extern int _import safpsw;
extern int _import usrnum;
extern char _import doubleFDA[];
extern int _import pfnlvl;
extern int (* _import hdlbump)(int flag);
extern short (* _import vallon)(void);
extern int _import outbsz;
extern char * _import prfbuf;

void register_agent(const char *name);
void dclmrq(int n);
int opnmsg(const char *name);
void clsmsg(int mbk);
void register_dpkfda(const char *agent, const char *name, struct dpkfda_desc *desc);
void setmbk(int mbk);
void rstmbk(void);
char *getMsgBlk(int num);
void hook_shutdown(void (*fn)(void));
void galfree(void *p);
char *stgopt(int num);
void stp4cs(char *s);
char *alczer(int sz);
char *spr(const char *fmt, ...);
short sameas(const char *s1, const char *s2);
char *cnvs2d(char *s);
void rsp2read(int a, int b, void *buf, void *desc);
void rsp2write(int a, int b, void *buf, int c);
int baudat(int baud, int flag);
void shochl(const char *s, int ch, int attr);
void rejectreq(void);
void r2wprf(int flag);
void b2ccpy(char *dst, const char *src, int maxlen);
void savusr(void *ans);
void cycleme(void (*fn)(void));
void supdfts(void);
int valuid(const char *uid);
void prf(const char *fmt, ...);
void prfmsg(int msg, ...);
short valpsw(const char *psw);
short validDate(int y, int m, int d);
void cvtData(char *dst, void *out, int a, void *fda, int b, int c, int unum);
char *v2sdatl(double val);
char *stlcpy(char *dst, const char *src, int maxsiz);
int okbday(const char *s);
int calcage(const char *s);
int morsup(int state);
void endsup(void);
void usrflags(void);
void gcsplon(void);
void strins(char *buf, const char *ins, int maxsz);
void setbbye(void);
void abosup(int state);
void byenow(int flag);

#ifdef __cplusplus
}
#endif

#endif
