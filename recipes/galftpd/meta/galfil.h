/*
 * galfil.h -- GALFIL.DLL imports and structures for GALFTPD.DLL
 *
 * All GALFIL.DLL functions appear in GALFTPD.DLL's THUNKS table and must
 * be declared WITHOUT __declspec(dllimport).  All [DATA] imports use
 * extern __declspec(dllimport).
 */
#ifndef GALFIL_H
#define GALFIL_H

#ifdef __cplusplus
extern "C" {
#endif

struct reserve {
    int nslots;                         /* 00 */
    int *curslot;                       /* 04 */
    int ncols;                          /* 08 */
    int siz1;                           /* 0C */
    int siz2;                           /* 10 */
    char *table;                        /* 14 */
    int (*chkrou)(char *p1, char *p2);  /* 18 */
};

#ifndef GALFIL_DATA
#define GALFIL_DATA extern __declspec(dllimport)
#endif

GALFIL_DATA struct reserve *reserve;

void initlibrsv(void);
void donewrit(int slot);

#ifdef __cplusplus
}
#endif

#endif /* GALFIL_H */
