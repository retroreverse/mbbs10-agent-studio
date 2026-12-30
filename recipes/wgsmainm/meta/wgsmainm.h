/*
 * wgsmainm.h -- Public API, constants, data exports, and recovered structs
 *              for WGSMAINM.DLL (Worldgroup Main System Menu Client App).
 */
#ifndef WGSMAINM_H
#define WGSMAINM_H

#ifdef __cplusplus
extern "C" {
#endif

/*  Message-number definitions derived from "wgsmainm.msg"  */

#define MEDKEY      1
#define DOMMAX      2
#define OVERMM      3
#define ABOUTICO    5
#define ABOUTLIN    6
#define GOFIND      7
#define FASTGOLF    8
#define EGGIE       9
#define HPSPP      10
#define TBDEFT     11
#define TBALOW     12
#define CONFSES    13
#define CONFUSR    14
#define SPLASHF    15
#define TBBOPT     16
#define TMRVAL     17
#define BUTEXT     18
#define SPLASHS    19
#define ARTPRG     20
#define ICOLFORE   21
#define ICOLBACK   22
#define SPLOAD     23
#define ANNDAILY   24
#define PAGMSG     26
#define PAGNOT     27

/*--- Go/Find modes ------------------------------------------------------*/

#define GOFIND_NONE     (-1)
#define GOFIND_NORMAL   0
#define GOFIND_FAST     1

/*--- Public structs -----------------------------------------------------*/

struct pglnode {
    struct pglnode *next;   /* 0x00 */
    char text[4];           /* 0x04 (variable-length NUL-terminated) */
};

#pragma pack(push, 1)
struct mnuitem {            /* 0x7E (126) bytes */
    unsigned char pad00[2]; /* 0x00 (0x1C0 in mnurec) */
    char flag02;            /* 0x02 (0x1C2) */
    char extra03[9];        /* 0x03 (0x1C3) */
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
    char title[44];         /* 0x18E */
    short nitems;           /* 0x1BA */
    unsigned long f1bc;     /* 0x1BC */
    struct mnuitem items[25]; /* 0x1C0 */
    unsigned char pad[2];   /* 0xE0E .. 0xE10 */
};
#pragma pack(pop)

/*--- Exported data ------------------------------------------------------*/

#ifndef WGSMAINM_INTERNAL
#ifndef WGSMAINM_API
#define WGSMAINM_API
#endif
#ifndef WGSMAINM_DATA
#define WGSMAINM_DATA extern __declspec(dllimport)
#endif

WGSMAINM_DATA char *medkey;
#ifndef WGSMAINM_INTERNAL
WGSMAINM_DATA struct pglnode *aaftop;
WGSMAINM_DATA struct pglnode *csftop;
WGSMAINM_DATA struct pglnode *csfgop;
#endif
WGSMAINM_DATA short gofind;
#else
#define WGSMAINM_API
#endif

/*--- Exported API -------------------------------------------------------*/

WGSMAINM_API void pglset(struct pglnode **list);
WGSMAINM_API void pglclear(void);
WGSMAINM_API void pglopins(const char *str);
WGSMAINM_API int pglopdel(const char *key);
WGSMAINM_API struct pglnode *pglopgeq(const char *key);
WGSMAINM_API struct pglnode *pglopggt(const char *key);
WGSMAINM_API struct pglnode *pglopglt(const char *key);
WGSMAINM_API char *gofdesc(const unsigned char *rec);
WGSMAINM_API void init__wgsmainm(void);
WGSMAINM_API void initwc__wgsmainm(void);

#ifdef __cplusplus
}
#endif

#endif /* WGSMAINM_H */
