/* galsmb.h - MajorBBS v10 SMB/NetBIOS helper (GALSMB.DLL) imported API declarations. */
#ifndef GALSMB_H
#define GALSMB_H

/* Key comparison function: 1 if a < b, 2 if a > b, 3 if equal */
typedef int (*SMBCMP)(void *a, void *b);

/* Key definition: offset of the key in the record, compare function
   (an array of these ends with cmp == NULL) */
typedef struct {
    unsigned short offset;
    SMBCMP cmp;
} SMBKEY;

/* Tree links of a record, one per key (at the start of the record block) */
typedef struct {
    void *high;              /* right child (greater keys)               */
    void *low;               /* left child (smaller keys)                */
    void *same;              /* next record with an equal key            */
    void *parent;            /* parent node                              */
    signed char bal;         /* 0 balanced, 1 right taller, 2 left taller*/
} SMBLINK;

/* A position: a record and the key it is reached by */
typedef struct {
    void *num;               /* record block ("record number")           */
    SMBLINK *links;          /* its links array                          */
    SMBLINK *link;           /* its links for key keyno                  */
    void *data;              /* its record data                          */
    unsigned int keyno;      /* key in use                               */
} SMBPOS;

/* A record store */
typedef struct {
    unsigned int reclen;     /* record size                              */
    unsigned short nkeys;    /* number of keys                           */
    SMBKEY *keys;            /* key definitions                          */
    void **roots;            /* tree root per key                        */
    SMBPOS cur;              /* current record                           */
} SMB;

extern short smbInserting;

void __stdcall smbInit(void);
SMB *smbOpen(unsigned int reclen, SMBKEY *keys);
void smbClose(SMB *smb);
void *smbInsert(SMB *smb, void *data);
void *smbGetEqual(SMB *smb, void *key, int keyno);
int smbCompareString(char *a, char *b);
int smbCompareLONG(long *a, long *b);
int smbCompareINT(int *a, int *b);
int smbCompareSHORT(short *a, short *b);
void *smbGetPrevious(SMB *smb);
void *smbGetHigh(SMB *smb, int keyno);
void *smbGetLow(SMB *smb, int keyno);
void *smbGetNext(SMB *smb);
void *smbCurrentData(SMB *smb);
void *smbCurrentNumber(SMB *smb);
void *smbGetBynum(SMB *smb, void *num, int keyno);
void *smbGetGreater(SMB *smb, void *key, int keyno);
void *smbGetLess(SMB *smb, void *key, int keyno);
void smbDelete(SMB *smb);
void __stdcall __smblock(void);
void __stdcall __smbapi(void);
void __stdcall initwc__galsmb(void);
void __stdcall init__galsmb(void);

#endif /* GALSMB_H */
