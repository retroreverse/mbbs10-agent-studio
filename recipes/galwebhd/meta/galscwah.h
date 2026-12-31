/* galscwah.h - Module header declarations for GALWEBHD (galscwah.h). */
//  Message-number definitions derived from "galscwah.msg"  

#ifndef GALSCWAH_H
#define GALSCWAH_H

#define SECWEBKY    1
#define SWENABL     3
#define AUTHENT     4
#define PWINV       6
#define LINKNF      7
#define LINKNS      8
#define INVNUM      9
#define RECREM     10
#define CANTREM    11
#define NOBLANK    12
#define SPECKP     13
#define NONEFND    14
#define CANTADD    15
#define RECADD     16
#define RECUPD     17
#define SECSWEB    18

#ifdef __cplusplus
extern "C" {
#endif

struct scwrec {
    char dir[255];      /* 0x000 */
    char key[16];       /* 0x0FF */
    char pword[16];     /* 0x10F */
};                      /* 0x11F (287 bytes) */

#ifndef GALSCWAH_INTERNAL
#define GALSCWAH_DATA extern __declspec(dllimport)
#else
#define GALSCWAH_DATA extern
#endif

GALSCWAH_DATA void *scwbb;
extern struct scwrec sw;

short IsDirSecure(char *dir);

#ifdef __cplusplus
}
#endif

#endif /* GALSCWAH_H */
