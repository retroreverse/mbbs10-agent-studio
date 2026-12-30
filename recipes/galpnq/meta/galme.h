/*
 * galme.h -- Minimal GALME.DLL declarations for GALPNQ.DLL.
 *
 * simpsnd() is called via link-time THUNK (no __declspec(dllimport)).
 */
#ifndef GALME_H
#define GALME_H

#include "wgserver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define FILIND 0x00000020L
#define FILATT 0x00000040L
#define FILAPV 0x00000080L

#define MAXADR 256
#define TPCSIZ 51
#define HSTSIZ 57
#ifndef GCMAXFNM
#define GCMAXFNM 16
#endif

#pragma pack(push, 2)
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
#pragma pack(pop)

int simpsnd(struct message *msg, const char *text, const char *filatt);

#ifdef __cplusplus
}
#endif

#endif /* GALME_H */
