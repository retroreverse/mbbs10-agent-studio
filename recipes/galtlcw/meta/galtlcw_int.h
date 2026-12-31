/* galtlcw_int.h - Internal structs, globals, and private prototypes for GALTLCW. */
#ifndef GALTLCW_INT_H
#define GALTLCW_INT_H

/* Map local class names to their Borland RTTI spellings. */
#define objMap CObjMap
#define smbWrap CSmb

#include <ctype.h>

#define GALTELE_DATA extern __declspec(dllimport)

#include "wgserver.h"
#include "galsmb.h"
#include "worlnk.h"
#include "galtele.h"
#include "wortlc.h"

#ifndef WLCHNAME
#define WLCHNAME 10
#endif

#ifdef __cplusplus
extern "C" {
#endif
GALTELE_DATA char *tlcexit;
GALTELE_DATA char *tlcenter;
GBOOL samein(const char *substr, const char *str);
int itemcnt(const char *str);
char *ul2as(unsigned long val);
const char *fmtsimpall(void *actWord, const char *fromUid);
const char *fmtcomplxall(void *actWord, const char *fromUid, const char *toUid, const char *rest);
const char *fmtcomplxto(void *actWord, const char *fromUid, const char *toUid);
#ifdef __cplusplus
}
#endif

struct flddef {
    unsigned long type;
    int nelem;
    int offset;
    struct flddef *substruct;
};

#define CVTFLD_END    0
#define CVTFLD_CHAR   1
#define CVTFLD_SHORT  2
#define CVTFLD_LONG   3

class smbWrap {
public:
    SMB *smb;           /* 00 */
    long countVal;      /* 04 */
    int curKey;         /* 08 */
    int savedKey;       /* 0C */
    void *savedNum;     /* 10 */

    smbWrap(unsigned int reclen, SMBKEY *keys, int nkeys);
    smbWrap();
    ~smbWrap();
    short open(unsigned int reclen, SMBKEY *keys, int nkeys);
    short attach(SMB *s);
    void close();
    static short lastError();
    SMB *getSMB();
    long count();
    void *insert(void *data);
    void del();
    void *getEqual(void *key, int keyno);
    void *getPrevious();
    void *getHigh(int keyno);
    void *getLow(int keyno);
    void *getNext();
    void *currentData();
    void *currentNumber();
    void *getBynum(void *num, int keyno);
    void *getGreater(void *key, int keyno);
    void *getLess(void *key, int keyno);
    void savePos();
    void *restorePos();
};

struct objMapNode {
    char *key;          /* 00 */
    void *obj;          /* 04 */
    objMapNode *prev;   /* 08 */
    objMapNode *next;   /* 0C */
};

class objMap {
public:
    int countVal;       /* 04 */
    objMapNode *head;   /* 08 */
    objMapNode *tail;   /* 0C */
    objMapNode *cur;    /* 10 */
    objMapNode *nextCur;/* 14 */
    objMapNode *prevCur;/* 18 */

    objMap();
    virtual ~objMap();
    void clear();
    virtual int addHead(const char *key, void *obj);
    virtual int addTail(const char *key, void *obj);
    int count();
    void setCur(objMapNode *node);
    virtual void *find(const char *key);
    virtual void *find(int idx);
    objMapNode *findNode(const char *key);
    objMapNode *findNode(int idx);
    short remove(const char *key);
    short remove(int idx);
    void removeHead();
    void removeTail();
    virtual void *getHead();
    virtual void *getTail();
    virtual void *getNext();
    virtual void *getPrev();
};

#pragma pack(push, 1)
struct worUserRec {
    short sub;              /* 00 */
    short node;             /* 02 */
    unsigned long userNum;  /* 04 */
    unsigned long teleId;   /* 08 */
    long pad;               /* 0C */
};

struct worChanCtx {
    short sub;              /* 00 */
    char nodeId[64];        /* 02 */
    short rating;           /* 42 */
};

struct worTransPkt {
    char toUid[95];         /* 000 */
    char pad5F;             /* 05F */
    short sub;              /* 060 */
    short msgType;          /* 062 */
    short extra;            /* 064 */
    short pad66;            /* 066 */
    unsigned long fromNum;  /* 068 */
    unsigned long toNum;    /* 06C */
    char arg1[95];          /* 070 */
    char arg2[95];          /* 0CF */
    char text[1];           /* 12E */
};

struct worActPkt {
    char word[300];         /* 000 */
    char rating[20];        /* 12C */
    char listName[16];      /* 140 */
    short hasRest;          /* 150 */
    short isComplx;         /* 152 */
    short sub;              /* 154 */
    short pad156;           /* 156 */
    unsigned long fromNum;  /* 158 */
    unsigned long toNum;    /* 15C */
    char rest[1];           /* 160 */
};

struct worChatPkt {
    unsigned long toNum;    /* 00 */
    unsigned long fromNum;  /* 04 */
    short code;             /* 08 */
    short pad0A;            /* 0A */
};

struct worChanPkt {
    short sub;              /* 00 */
    short rating;           /* 02 */
    char nodeId[64];        /* 04 */
    char chName[97];        /* 44 */
    char padA5[30];         /* A5 */
    char topic[41];         /* C3 */
};

struct wortusrRec {
    char userid[UIDSIZ];    /* 00 */
    short flags;            /* 1E */
};
#pragma pack(pop)

/* Shared globals defined in tlcwor.cpp */
extern HMCVFILE msgWortlc;
extern char *worAlst1;
extern char *worAlst2;
extern char *actRate1;
extern char *actRate2;
extern smbWrap *worUserSmb;
extern int worTransIdx;
extern tlcDynChanInfo worChanInfo;
extern SMBKEY worUserKeys[5];
extern struct flddef fdaChan[];
extern struct flddef fdaUserStatus[];
extern struct flddef fdaTransMsg[];
extern struct flddef fdaActMsg[];
extern struct flddef fdaChatMsg[];

/* tlcwor.cpp */
void worRemoveChanUsers(const char *chName);
void worDeleteChannel(const char *chName);

/* tlcworch.cpp */
short worChanAddUser(const char *chName, tlcUserInfo *u);
short worChanRemoveUser(const char *chName, tlcUserInfo *u, short reason);
void worChanBeforeExit(tlcUserInfo *u);
void worChanUserEnter(const char *chName, const char *alias);
void worChanUserLeave(const char *chName, const char *uid);
void worChanSendMsg(const char *chName, const char *fromUid, const char *toUid,
                    const char *text, short msgType, short extra,
                    const char *uidArg, const char *arg1, const char *arg2);
void worChanActionAll(worActPkt *pkt, const char *chName);
short worChanActionTo(worActPkt *pkt, const char *chName, const char *toUid, short quiet);
short worChanIsSysop(const char *chName, tlcUserInfo *u, int level);
void worChanPrependNeedBrd(char *text);

/* tlcwortr.cpp */
extern tlcDynTransInfo worTransInfo;

/* tlcsmbu.cpp */
int smbCompareUSHORT(unsigned short *a, unsigned short *b);
int smbCompareULONG(unsigned long *a, unsigned long *b);

#endif /* GALTLCW_INT_H */
