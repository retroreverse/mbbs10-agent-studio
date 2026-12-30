/*
 * wgsmainm.h -- Public API, data exports, and structs from WGSMAINM.DLL
 *               used by WGSMED.DLL.
 */
#ifndef WGSMAINM_H
#define WGSMAINM_H

#ifdef __cplusplus
extern "C" {
#endif

struct pglnode {
    struct pglnode *next;   /* 0x00 */
    char text[4];           /* 0x04 */
};

#pragma pack(push, 1)
struct mnuitem {            /* 0x7E (126) bytes */
    unsigned char pad00[2]; /* 0x00 (0x1C0 in mnurec) */
    char flag02;            /* 0x02 (0x1C2) */
    char keyreq[9];         /* 0x03 (0x1C3) */
    char opt[16];           /* 0x0C (0x1CC) */
    unsigned char flag1c;   /* 0x1C (0x1DC) */
    char key[16];           /* 0x1D (0x1DD) */
    char desc[31];          /* 0x2D (0x1ED) */
    char extra4c[50];       /* 0x4C (0x20C) */
};

struct mnurec {             /* 0xE10 (3600) bytes */
    unsigned char type;     /* 0x000 ('A', 'C', etc.) */
    char name[16];          /* 0x001 */
    char parent[16];        /* 0x011 */
    char hps[261];          /* 0x021 */
    char appid[25];         /* 0x126 */
    char apppath[60];       /* 0x13F */
    char key[16];           /* 0x17B */
    unsigned char pad18b;   /* 0x18B */
    short flags;            /* 0x18C */
    char title[43];         /* 0x18E */
    unsigned char pad1b9;   /* 0x1B9 */
    short nitems;           /* 0x1BA */
    unsigned long f1bc;     /* 0x1BC */
    struct mnuitem items[25]; /* 0x1C0 */
    unsigned char pad[2];   /* 0xE0E .. 0xE10 */
};
#pragma pack(pop)

/*--- WGSMAINM.DLL [DATA] imports ----------------------------------------*/

#ifndef WGSMAINM_INTERNAL
extern __declspec(dllimport) char *medkey;
extern __declspec(dllimport) struct pglnode *aaftop;
extern __declspec(dllimport) struct pglnode *csftop;
extern __declspec(dllimport) struct pglnode *csfgop;
extern __declspec(dllimport) short gofind;
#else
extern char *medkey;
extern struct pglnode *aaftop;
extern struct pglnode *csftop;
extern struct pglnode *csfgop;
extern short gofind;
#endif

/*--- WGSMAINM.DLL thunked function imports ------------------------------*/

void pglset(struct pglnode **list);
void pglopins(const char *str);
int pglopdel(const char *key);
struct pglnode *pglopggt(const char *key);
char *gofdesc(const unsigned char *rec);

#ifdef __cplusplus
}
#endif

#endif /* WGSMAINM_H */
