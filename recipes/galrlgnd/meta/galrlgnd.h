/* galrlgnd.h - Public exported API and structure declarations for GALRLGND. */
//  Message-number definitions derived from "galrlgnd.msg"  
#ifndef GALRLGND_H
#define GALRLGND_H

#define LGNDKEY     1   /* key required for rlogin access */
#define LGNDCHG     2   /* extra credits per minute for rlogin */
#define LGNDKCHG    3   /* charge per 1K bytes of rlogin traffic */
#define LGNONL      5   /* allow rlogin access? */
#define PORTNUM     6   /* TCP port to listen on (default 513) */
#define LGNREJ      7   /* send reject message if offline? */
#define MAXLGND     8   /* max simultaneous rlogin calls */
#define LGNDBT      9   /* audit session time and bytes? */
#define AYTREPL    11   /* "are you there" reply */
#define SVRFULL    12   /* no TCP/IP channels free */
#define SVRDENY    13   /* connection denied */
#define SVRSHUT    14   /* system not available */
#define LGNNOTON   15   /* rlogin disabled */
#define LGNDMANY   16   /* too many rlogin calls */
#define LGNCANT    17   /* user lacks LGNDKEY */

#define LGNNAME     "Rlogin"    /* server name                          */
#define LGNBACKLOG  5           /* listen() backlog                     */
#define NNULSR      4           /* NULs that complete the handshake     */
#define MAXB4N      512         /* max handshake bytes before giving up */
#define LGNCHN      0x01        /* lgndinf.flags: rlogin owns channel   */

/* Per-channel rlogin information */
struct lgndinf {
    int nnuls;                     /* NULs received during handshake       */
    int nbsofar;                   /* bytes received during handshake      */
    unsigned char flags;           /* LGNCHN                               */
    long bytlon;                   /* byte count at logon (for charging)   */
};

extern struct lgndinf *lgndinf;

void init__galrlgnd(void);
void initwc__galrlgnd(void);

#endif
