/*
 * galme.h -- GALME.DLL structs and imports for galalias.dll.
 * Functions listed in THUNKS are declared without __declspec(dllimport).
 */
#ifndef GALME_H
#define GALME_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAXADR   256
#define TPCSIZ   51
#define HSTSIZ   57
#define GCMAXFNM 13

struct globid {
    long sysid;                  /* 0x00 */
    long msgid;                  /* 0x04 */
};

struct message {
    long msgid;                  /* 0x00 */
    long thrid;                  /* 0x04 */
    struct globid gmid;          /* 0x08 */
    unsigned short forum;        /* 0x10 */
    char from[MAXADR];           /* 0x12 */
    char to[MAXADR];             /* 0x112 */
    char topic[TPCSIZ];          /* 0x212 */
    char history[HSTSIZ];        /* 0x245 */
    char attname[GCMAXFNM];      /* 0x27E */
    unsigned short crdate;       /* 0x28C */
    unsigned short crtime;       /* 0x28E */
    struct globid rplto;         /* 0x290 */
    short nrpl;                  /* 0x298 */
    long flags;                  /* 0x29C */
};

struct usracc;

void init__galme(void);
int inigmeu(void);
int simpsnd(struct message *msg, const char *text, const char *filatt);
int hook_gme(int event, void (*rou)(struct usracc *));

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
