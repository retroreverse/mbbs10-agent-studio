/* galsmb.h - MajorBBS v10 SMB/NetBIOS helper (GALSMB.DLL) imported API declarations. */
#ifndef GALSMB_H
#define GALSMB_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*SMBCMP)(void *a, void *b);

typedef struct {
    unsigned short offset;
    SMBCMP cmp;
} SMBKEY;

typedef struct {
    void *high;
    void *low;
    void *same;
    void *parent;
    signed char bal;
} SMBLINK;

typedef struct {
    void *num;
    SMBLINK *links;
    SMBLINK *link;
    void *data;
    int keyno;
} SMBPOS;

typedef struct {
    unsigned int reclen;
    unsigned short nkeys;
    SMBKEY *keys;
    void **roots;
    SMBPOS cur;
} SMB;

extern short smbInserting;

void smbInit(void);
SMB *smbOpen(unsigned int reclen, SMBKEY *keys, int nkeys);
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

#ifdef __cplusplus
}
#endif

#endif /* GALSMB_H */
