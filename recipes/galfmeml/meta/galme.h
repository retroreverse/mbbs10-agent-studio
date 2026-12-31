/* galme.h - MajorBBS v10 Mail/Menu Engine (GALME.DLL) imported API declarations. */
#ifndef GALME_H
#define GALME_H

#ifdef __cplusplus
extern "C" {
#endif

#define MAXADR   256               /* max e-mail address length            */
#define TPCSIZ   51                /* max message topic length             */
#define HSTSIZ   57
#define GCMAXFNM 13

struct globid {
    long sysid;
    long msgid;
};

/* E-mail/forum message header (GME.H struct message) */
struct message {
    long msgid;
    long thrid;
    struct globid gmid;
    unsigned short forum;
    char from[MAXADR];
    char to[MAXADR];
    char topic[TPCSIZ];
    char history[HSTSIZ];
    char attname[GCMAXFNM];
    unsigned short crdate;
    unsigned short crtime;
    struct globid rplto;
    short nrpl;
    long flags;
};

unsigned int txtlen(void);          /* max message text length              */
short adrxst(const char *adr);      /* does address exist?                  */
short fixadr(const char *from, char *adr); /* normalize an address       */
/* Send a message; returns >= 0 on success, negative error code otherwise */
int simpsnd(struct message *msg, const char *text, const char *filatt);
short isexpa(const char *adr);      /* is address for an exporter?          */

#ifdef __cplusplus
}
#endif

#endif
