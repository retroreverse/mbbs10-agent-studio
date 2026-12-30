/*
 * galme.h -- GALME.DLL imports used by galfax.dll.
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAXADR 256
#define TPCSIZ 51
#define HSTSIZ 57

#define RECREQ 0x00000010L

struct globid {
    long sysid;
    long msgid;
};

struct message {
    long           msgid;
    long           thrid;
    struct globid  gmid;
    unsigned short forum;
    char           from[MAXADR];
    char           to[MAXADR];
    char           topic[TPCSIZ];
    char           history[HSTSIZ];
    char           attname[GCMAXFNM];
    unsigned short crdate;
    unsigned short crtime;
    struct globid  rplto;
    short          nrpl;
    long           flags;
};

int simpsnd(struct message *msg, const char *text, const char *filatt);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
