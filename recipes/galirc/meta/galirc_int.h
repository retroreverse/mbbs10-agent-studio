/*
 * galirc_int.h -- Internal structs, globals, and cross-module prototypes for GALIRC.DLL.
 */
#ifndef GALIRC_INT_H
#define GALIRC_INT_H

#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define WINSOCK_API_LINKAGE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#include "galtcpip.h"
#include "galdns.h"
#include "galgsbl.h"
#include "galalias.h"
#include "wgserver.h"
#include "galirc.h"

#define IRC_BUFSIZ   2048
#define IRC_INBUFSIZ 4096
#define MAX_REPLIES  550
#define INIRC        (-3)
#define GOIRC        (-2)

#define NOINL __declspec(noinline)

struct ircinf {                     /* 0x1A4C bytes */
    int usrnum;                     /* 0x0000 */
    char nick[10];                  /* 0x0004 */
    char user[10];                  /* 0x000E */
    char serv[128];                 /* 0x0018 */
    char ircname[51];               /* 0x0098 */
    char chan[64];                  /* 0x00CB */
    char outbuf[IRC_BUFSIZ];        /* 0x010B */
    char inbuf[IRC_INBUFSIZ];       /* 0x090B */
    int rcvwin;                     /* 0x190C */
    unsigned int inlen;             /* 0x1910 */
    int outlen;                     /* 0x1914 */
    short port;                     /* 0x1918 */
    int substt;                     /* 0x191C */
    int socket;                     /* 0x1920 */
    long lastact;                   /* 0x1924 */
    unsigned char flags;            /* 0x1928 */
    struct dns dns;                 /* 0x192C */
    unsigned short tick;            /* 0x1A48 */
};

struct ircgen {                     /* 0x00F6 bytes */
    char userid[UIDSIZ];            /* 0x0000 */
    char modnam[MNMSIZ];            /* 0x001E */
    char nick[10];                  /* 0x0037 */
    char serv[128];                 /* 0x0041 */
    char ircname[51];               /* 0x00C1 */
    short port;                     /* 0x00F4 */
};

struct srvent {                     /* 0x0010 bytes */
    char cmd[10];                   /* 0x0000 */
    void (*handler)(char *src, char *cmd, char *rest); /* 0x000C */
};

struct srvnode {                    /* 0x0014 bytes */
    struct srvent ent;              /* 0x0000 */
    struct srvnode *next;           /* 0x0010 */
};

struct cmdent {                     /* 0x0054 bytes */
    char cmd[10];                   /* 0x0000 */
    char shlp[50];                  /* 0x000A */
    char key[16];                   /* 0x003C */
    void (*handler)(char *arg, struct cmdent *cp); /* 0x004C */
    void (*help)(void);             /* 0x0050 */
};

struct cmdnode {                    /* 0x0058 bytes */
    struct cmdent ent;              /* 0x0000 */
    struct cmdnode *next;           /* 0x0054 */
};

/* Shared globals (reverse order of orig <common> layout AF60..B8D8) */
extern struct module ircmod;
extern int ircmodno;
extern void (*replytbl[MAX_REPLIES])(char *src, char *cmd, char *rest);
extern void *ircmb;
extern char dftserv[128];
extern short dftport;
extern char *superusr;
extern char *irckey;
extern struct cmdnode *cmdhead;
extern struct srvnode *srvhead;
extern char **banned;
extern int nban;
extern int ircchg;
extern struct ircinf *ircptr;

/* galirc.c */
short ircstt(void);
void ircsts(void);
void irchup(void);
void ircfin(void);
void ircclr(void);
char *skpchrwht(char *s, unsigned char c);
int ircglobal(void);
void init__galirc(void);
void initwc__galirc(void);
struct ircinf *fndfre(void);
void ircdns(struct dns *dp);
void irccon(struct ircinf *ip);
short chkchg(struct ircinf *ip);
short fndirc(int unum);
void ircrcv(struct ircinf *ip);
void ircput(char *buf, short len);
void ircsnd(void);
void sndpong(char *srv);
void prsirc(char *line);
void regsrvcmd(struct srvent *ent, int num);
void regusrcmd(struct cmdent *ent);

/* galirccs.c */
NOINL void savcs(struct ircgen *gp);
void ircagtread(int dir, struct saunam *dpknam);
void ircagtwrite(struct saunam *dpknam, unsigned short len, void *val);
void ircagtxferdone(void);
void ircagtabort(void);
void csdns(struct dns *dp);
void cscon(struct ircinf *ip);
void csrcv(struct ircinf *ip);
void cssnd(void);
void cscyc(void);
void sndirc(void);
void prscs(char *line);
void okcs(void);
void inics(void);
void csdsc(void);
void sndevt(char *sfx, char *p1, char *p2, char *p3, char *p4);
void csmsg(int msgnum, char *sfx, char *p1, char *p2, char *p3, char *p4);
void csoraa(int msgnum, char *sfx, char *p1, char *p2, char *p3, char *p4);

/* irccmds.c */
void initcmds(void);

#endif /* GALIRC_INT_H */
