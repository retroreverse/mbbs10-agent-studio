/* galtele_int.h - Internal structs, globals, and private prototypes for GALTELE. */
#ifndef GALTELE_INT_H
#define GALTELE_INT_H
#define GALTELE_INTERNAL

#include "wgserver.h"
#include "galsmb.h"
#include "galgsbl.h"
#include "galme.h"
#include "galtele.h"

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

class tlcUser;
class tlcChan;
class tlcTrans;
class tlcApi;
struct tlcCmdArgs;

class tlcCmd {
public:
    char *help;         /* 04 */
    char *name;         /* 08 */
    short minAccess;    /* 0C */
    short needKey;      /* 0E */
    short suppressMsg;  /* 10 */

    tlcCmd(const char *nm, const char *hlp, short minAxs, short needK);
    tlcCmd(struct tlcDynCmdInfo *info);
    virtual ~tlcCmd();
    virtual short checkAccess(tlcCmdArgs *args);
    short checkAccess(tlcCmdArgs *args, short suppress);
};

class tlcCmdList {
public:
    class objMap *commands; /* 00 */

    tlcCmdList();
    ~tlcCmdList();
    short add(tlcCmd *cmd);
    tlcCmd *getFirst();
    tlcCmd *getNext();
};

#pragma pack(push, 1)
struct actListRec {
    char listName[16];  /* 000 */
    char info[0x3A6];   /* 010 */
};

struct actWordInfo {
    char data[0x40];    /* 000 */
};
#pragma pack(pop)

class actList {
public:
    char listName[16];      /* 000 */
    short deleted;          /* 010 */
    actListRec rec;         /* 012 */
    actWordInfo curWord;    /* 3C8 */
    long absPos;            /* 408 */

    actList();
    ~actList();
    const char *getName();
    void setName(const char *name);
    void *getFirst();
    void *getNext();
    void *getGT(const char *word);
    short exists(const char *word);
    void *getRec1();
    void *getRec2();
    void setCurWord(const void *w);
    void *getCurWord1();
    void *getCurWord2();
    void markDeleted();
    short isDeleted();
};

extern DFAFILE *dfaAct;
extern DFAFILE *dfaUser;
extern DFAFILE *dfaChan;
extern int tinpsz;
extern void (*actDelWordHook)(void *);
extern HMCVFILE msgTlc;
extern tlcTrans *tmTrans;
extern tlcChan *curChannel;
extern tlcApi *tlcApiInst;
extern short n2fgt;
extern short n2inv;
extern short n2ign;

struct tlcCmdArgs {
    tlcUser *user;
    char *rest;
};

short isInvisUser(tlcUser *u);

class tlcUser : public tlcUserInfo {
public:
    /* 2A4: vtable */
    tlcTrans *trans;                    /* 2A8 */
    char chatUser[95];                  /* 2AC */
    char rsv30B;                        /* 30B */
    long lastTime;                      /* 30C */
    unsigned short floodTick;           /* 310 */
    short repeatWarn;                   /* 312 */
    short floodCount;                   /* 314 */
    unsigned short repeatTick;          /* 316 */
    short repeatCount;                  /* 318 */
    short floodWarn;                    /* 31A */

    tlcUser();
    virtual ~tlcUser();
    virtual void chatBegin(short) {}
    virtual void vslot08() {}
    virtual void vslot0C() {}
    virtual long vslot10() { return 0; }
    virtual short checkAccessLevel(short level);

    void setUid(const char *uid);
    const char *getUid();
    unsigned char getSex();
    void setSex(unsigned char s);
    short getMsgCount();
    void setMsgCount(short c);
    const char *getChannel();
    void setChannel(const char *ch);
    void setTrans(tlcTrans *t);
    tlcTrans *getTrans();
    tlcUserInfo *getInfo();
    void setInfo(tlcUserInfo *info);
    void setAuxUid(const char *uid);
    const char *getAuxUid();
    short checkAccess(const char *key);
    short isEchoOn();
    void toggleEcho();
    void sendText(const char *toUid, const char *fromUid, const char *text, short a, short b, long c, long d, long e);
    void sendMsg(short msg, short a, short b);
    short getDefaultChan();
    long getSlot();
    void setSlot(long s);
    const char *getEnterMsg(short idx);
    const char *getExitMsg(short idx);
    void setEnterMsg(const char *m, short idx);
    void setExitMsg(const char *m, short idx);
    short getFlags1();
    void setFlags1(short v);
    short getFlags2();
    short setFlags2(short v);
    const char *getTopic();
    void setTopic(const char *t);
    void loadProfile();
    void saveProfile();
    short isInvited(tlcUser *other);
    short invite(tlcUser *other);
    short toggleForget(tlcUser *other);
    short isForgetting(tlcUser *other);
    short toggleIgnore(tlcUser *other);
    short isIgnoring(tlcUser *other);
    short addFgtIgn(tlcUser *other, short type);
    long getFgtId();
    short getFgtSub();
    void setFgtId(long id);
    void setFgtSub(short sub);
    short remFgtIgn(tlcUser *other, short type);
    void *findFgtIgn(tlcUser *other, short type);
    void *getForgetBuf();
    void *getIgnoreBuf();
    short isInvitedMe();
    void *getInvitedBuf();
    void initExtraPtrs();
    void setBusy(short type);
    void setChatUser(const char *uid);
    void updateTime();
    long getLastTime();
    const char *getChatUser();
    short toggleFgtIgnSlot(const char *uid, short sub, short type);
    short hasFgtIgnSlot(const char *uid, short sub, short type);
    short addFgtIgnSlot(const char *uid, short sub, short type);
    void *findFgtIgnSlot(const char *uid, short sub, short type);
    short remFgtIgnSlot(const char *uid, short sub, short type);
    long getAcctContext();
    short getExtraShort();
    void setExtraShort(short v);
    short checkFlood();
    void incFlood();
    short checkRepeat();
    void incRepeat();
    void setRepeat(short v);
    short getRepeat();
    void setRedirect(short on);
    void clearRedirect();
};

class tlcChan : public tlcChanInfo {
public:
    /* 114: vtable */
    tlcApi *api;                        /* 118 */
    tlcCmdList *cmds;                   /* 11C */

    tlcChan(tlcApi *a);
    virtual ~tlcChan();
    virtual short vslot04();
    virtual void vslot08(tlcUser *u);
    virtual short addUser(tlcUser *u, short notify);
    virtual short removeUser(tlcUser *u, short notify);
    virtual short vslot14(tlcTrans *tr, tlcUser *from, tlcUser *to, short a, short b, const char *s, long c, long d, long e, long f);
    virtual short vslot18(tlcUser *u, short a, short b, const char *s, long c, long d, long e, long f);
    virtual short vslot1C(tlcUser *u, short a, short b, const char *s, long c, long d, long e, long f);
    virtual short vslot20(tlcUser *u, short a, short b, const char *s, long c, long d, long e, long f);
    virtual short sendTopic(const char *uid, short a, const char *t, short b, short c, long d, long e, long f, const char *u2, long g);
    virtual short vslot28(tlcUser *u);
    virtual short vslot2C(tlcUser *u);
    virtual short vslot30(tlcUser *u);
    virtual short processCmd(char *line, char *uid);
    virtual short vslot38(tlcUser *u, short mode);
    virtual void announceEnter(tlcUser *u, short notify);
    virtual void announceExit(tlcUser *u, short notify);
    virtual void onUserEntered(tlcUser *u);
    virtual short isSysop(tlcUser *u, short level);

    short initInfo(const char *nm, const char *tpc, short flg, short maxU,
                   const char *entK, const char *spkK, const char *tpcK,
                   const char *invK, const char *sysK,
                   const char *entM, const char *extM,
                   tlcCmdList *cList, void *ctx);
    tlcChanInfo *getInfo();
    void save();
    short load(const char *nm);
    short setInfo(tlcChanInfo *info);
    void setCmdList(tlcCmdList *cList);
    void copyFrom(tlcChan *other);
    long getNumUsers();
    tlcUser *findUser(const char *uid);
    tlcUser *getFirstUser();
    tlcUser *getNextUser();
    short addCmd(tlcCmd *cmd);
    tlcCmd *getFirstCmd();
    tlcCmd *getNextCmd();
    const char *getTopic();
    const char *getKey(int idx);
    short setTopic(const char *t);
    short sendPrivate(tlcUser *from, const char *toUid, const char *s, short b, long c, long d, long e);
    const char *getChanName();
    short getTypeFlags();
    short countVisibleUsers();
    short getFlags() { return flags; }
    short matchUserArg(const char *name, int *cnt, tlcUser **out);
    void broadcastDbl(const char *msg);
    void setDbl(tlcUser *u, int on);
};

class tlcPrivateChan : public tlcChan {
public:
    char owner[30];                     /* 120 */
    char rsv13E[0x42];                  /* 13E */
    void *invitedBuf;                   /* 180 */

    tlcPrivateChan(tlcApi *a);
    virtual ~tlcPrivateChan();
    virtual short vslot28(tlcUser *u);
    virtual short vslot38(tlcUser *u, short mode);
    virtual void onUserEntered(tlcUser *u);

    short isInvited(tlcUser *u);
    short invite(tlcUser *u);
    short toggleInviteSlot(const char *id, short sub);
    short isInvitedSlot(const char *id, short sub);
    short addInviteSlot(const char *id, short sub);
    void *findInviteSlot(const char *id, short sub);
    short remInviteSlot(const char *id, short sub);
    void initInvitedBuf();
    short hasInvited();
    void *getInvitedBuf();
    void setOwner(const char *uid);
    const char *getOwner();
};

class tlcDynChan : public tlcChan {
public:
    tlcDynChanInfo *info;               /* 120 */

    tlcDynChan(tlcApi *a);
    tlcDynChan(tlcApi *a, tlcDynChanInfo *inf);
    virtual ~tlcDynChan();
    virtual short addUser(tlcUser *u, short notify);
    virtual short removeUser(tlcUser *u, short notify);
    virtual void announceExit(tlcUser *u, short notify);
    virtual short isSysop(tlcUser *u, short level);

    void setDynInfo(tlcDynChanInfo *inf);
};

class tlcTrans {
public:
    smbWrap *users;                     /* 04 */
    char name[32];                      /* 08 */
    short flags;                        /* 28 */
    short pad2A;                        /* 2A */

    tlcTrans();
    virtual ~tlcTrans();
    virtual void addUser(tlcUser *u);                                   /* 04 */
    virtual void removeUser(tlcUser *u);                                /* 08 */
    virtual void cmdResult(tlcUser *u) = 0;                             /* 0C */
    virtual void output(const char *uid, tlcChan *ch) = 0;              /* 10 */
    virtual void sendAll(const char *fromUid, const char *text, short a, short b,
                         tlcChan *ch, short c, long d, long e, const char *excl); /* 14 */
    virtual void sendAllEx(const char *fromUid, const char *unused, const char *text,
                           short a, tlcChan *ch, short b, long c, long d, long e,
                           const char *excl);                           /* 18 */
    virtual void sendAllBut(const char *fromUid, const char *unused, const char *text,
                            short a, tlcChan *ch, short b, long c, long d, long e,
                            const char *excl1, const char *excl2);      /* 1C */
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);      /* 20 */
    virtual void vslot24();                                             /* 24 */
    virtual short vslot28(short msg);                                   /* 28 */
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e) = 0; /* 2C */

    const char *getName();
    void setName(const char *nm);
    tlcUser *getFirstUser(tlcChan *ch);
    tlcUser *getNextUser(tlcChan *ch);
    tlcUser *getGreaterUser(const char *uid, tlcChan *ch);
};

class tlcDynTrans : public tlcTrans {
public:
    tlcDynTransInfo *info;              /* 2C */

    tlcDynTrans();
    tlcDynTrans(tlcDynTransInfo *inf);
    virtual ~tlcDynTrans();
    void setDynInfo(tlcDynTransInfo *inf);
    virtual void addUser(tlcUser *u);
    virtual void removeUser(tlcUser *u);
    virtual void cmdResult(tlcUser *u);
    virtual void output(const char *uid, tlcChan *ch);
    virtual void sendAll(const char *fromUid, const char *text, short a, short b,
                         tlcChan *ch, short c, long d, long e, const char *excl);
    virtual void sendAllBut(const char *fromUid, const char *unused, const char *text,
                            short a, tlcChan *ch, short b, long c, long d, long e,
                            const char *excl1, const char *excl2);
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e);
    void formatAndSend(tlcUser *from, tlcUser *to, const char *text,
                       short a, short b, long c, long d, long e);
};

class tlcTmTrans : public tlcTrans {
public:
    tlcTmTrans();
    virtual ~tlcTmTrans();
    virtual void cmdResult(tlcUser *u);
    virtual void output(const char *uid, tlcChan *ch);
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);
    virtual void vslot24();
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e);
    void formatAndPrf(tlcUser *from, tlcUser *to, const char *text,
                      short a, short b, long c, long d, long e);
};

class tlcCsTrans : public tlcTrans {
public:
    tlcCsTrans();
    virtual ~tlcCsTrans();
    virtual void cmdResult(tlcUser *u);
    virtual void output(const char *uid, tlcChan *ch);
    virtual void sendMsg(tlcUser *u, short msg, short a, short b);
    virtual void sendText(tlcUser *to, tlcUser *from, const char *text,
                          short a, short b, long c, long d, long e);
    void formatAndSend(tlcUser *from, tlcUser *to, const char *text,
                       short a, short b, long c, long d, long e);
};

class tlcApi {
public:
    long extraUserSize;                 /* 00 */
    long extraChanSize;                 /* 04 */
    long chanRecordSize;                /* 08 */
    long userRecordSize;                /* 0C */
    char initialized;                   /* 10 */
    char pad11;                         /* 11 */
    short pad12;                        /* 12 */
    smbWrap *usersSmb;                  /* 14 */
    smbWrap *chansSmb;                  /* 18 */
    smbWrap *transSmb;                  /* 1C */
    smbWrap *actListsSmb;               /* 20 */
    objMap *objMapPtr;                  /* 24 */
    tlcCmdList *cmds;                   /* 28 */
    DFAFILE *dfaTelx;                   /* 2C */
    char rsv30[0x30];                   /* 30 */
    short pad60;                        /* 60 */
    short pad62;                        /* 62 */
    short pad64;                        /* 64 */
    short pad66;                        /* 66 */
    short pad68;                        /* 68 */
    short pad6A;                        /* 6A */
    long pad6C;                         /* 6C */
    long pad70;                         /* 70 */
    long floodThresh;                   /* 74 */
    long pad78;                         /* 78 */
    short floodDrop;                    /* 7C */
    short pad7E;                        /* 7E */
    short repeatThresh;                 /* 80 */
    short pad82;                        /* 82 */
    char *tlcEnterMsg;                  /* 84 */
    char *tlcExitMsg;                   /* 88 */
    void *userBuf;                      /* 8C */
    void *chanBuf;                      /* 90 */

    long getExtraUserOffset() { return extraUserSize; }
    long getExtraChanOffset() { return extraChanSize; }
    void initSizes(long userSz, long chanSz);
    tlcApi();
    ~tlcApi();
    void onStartup();
    void closeDfa();
    void cleanupAll();
    long findUserId(const char *uid);
    long createUniqueId(const char *uid);
    const char *findUserNumById(long id, char **outUid);
    long addChan(tlcChan *ch);
    void remChanObj(tlcChan *ch, short delDfa);
    tlcUser *getFirstUserInChan(const char *chName);
    tlcUser *getNextUserInChan(const char *chName);
    tlcUser *getUserInChanGT(const char *chName, const char *uid);
    void *saveChanUserPos();
    void restoreChanUserPos(void *pos);
    tlcUser *findUserInChan(const char *chName, const char *uid);
    tlcUser *addUserToChan(const char *chName, const char *uid);
    void remUserFromChan(const char *chName, const char *uid);
    tlcChan *findChan(const char *name);
    tlcChan *findChanOrGT(const char *name);
    short remChan(const char *name, short delDfa);
    tlcChan *findChanPartial(const char *name, short exact);
    short findChanByUser(const char *uid, tlcChan **ch);
    tlcChan *getFirstChan();
    tlcChan *getNextChan();
    tlcChan *getChanGT(const char *name);
    void *saveChanPos();
    void restoreChanPos(void *pos);
    void moveAllUsers(const char *from, const char *to, short a, short b);
    short addCmd(tlcCmd *cmd);
    tlcCmd *getFirstCmd();
    tlcCmd *getNextCmd();
    tlcUser *getFirstUser();
    tlcUser *getNextUser();
    tlcUser *getUserGT(const char *uid);
    tlcUser *findUserBySlot(short slot, long id);
    tlcUser *addUser(tlcUser *u);
    void remUser(tlcUser *u);
    tlcUser *findUser(const char *uid);
    long saveCurUsr();
    void restoreCurUsr(long saved);
    short findUserPartial(const char *uid, tlcUser **out);
    const char *getEnterMsg();
    void setEnterMsg(const char *m);
    const char *getExitMsg();
    void setExitMsg(const char *m);
    const char *getMiscMsg();
    void setMiscMsg(const char *m);
    int addTrans(const char *name, tlcTrans *tr);
    tlcTrans *getFirstTrans();
    tlcTrans *getNextTrans();
    tlcTrans *findTrans(const char *name);
    void remTrans(const char *name);
    int countTrans();
    void outputFinished();
    short processCmd(char *line, const char *uid, tlcChan *ch);
    short addActList(actListRec *rec);
    actList *findActList(const char *name);
    actList *getFirstActList(short a);
    actList *getNextActList(short a);
    actList *getActListGT(const char *name);
    void *saveActPos();
    void restoreActPos(void *pos);
    short remActList(const char *name);
    int findUserByPartial(const char *uid, const char *chName, int *cnt, tlcUser **out);
    void updateUser(tlcUser *u, tlcUser *other);
    short isUserInChan(const char *uid, const char *ch);
};

#define DECL_TLC_CMD(cls) \
class cls : public tlcCmd { \
public: \
    cls(const char *nm, const char *hlp, short minAxs, short needK) \
        : tlcCmd(nm, hlp, minAxs, needK) {} \
    virtual short checkAccess(tlcCmdArgs *args); \
};

void *makeCmdUserInfo(tlcUser *u, tlcChan *ch);
void dpkAddChan(tlcChan *ch, int usr);
void dpkDelChan(tlcChan *ch, int usr);
void dpkUserStat(tlcUser *target, tlcUser *other);
void actPrfMsg(short idx, const char *a1, const char *a2);
void showUsersOn(void);

DECL_TLC_CMD(tlcCmdJoin)
DECL_TLC_CMD(tlcCmdListCmd)
DECL_TLC_CMD(tlcCmdHelp)
DECL_TLC_CMD(tlcCmdDir)
DECL_TLC_CMD(tlcCmdUnlist)
DECL_TLC_CMD(tlcCmdWhisper)
DECL_TLC_CMD(tlcCmdEdit)
DECL_TLC_CMD(tlcCmdTopic)
DECL_TLC_CMD(tlcCmdInvite)
DECL_TLC_CMD(tlcCmdUninvite)
DECL_TLC_CMD(tlcCmdForget)
DECL_TLC_CMD(tlcCmdRemember)
DECL_TLC_CMD(tlcCmdSquelch)
DECL_TLC_CMD(tlcCmdUnsquelch)
DECL_TLC_CMD(tlcCmdChat)
DECL_TLC_CMD(tlcCmdChannel)
DECL_TLC_CMD(tlcCmdAction)
DECL_TLC_CMD(tlcCmdMenu)
DECL_TLC_CMD(tlcCmdPost)
DECL_TLC_CMD(tlcCmdClose)
DECL_TLC_CMD(tlcCmdOpen)
DECL_TLC_CMD(tlcCmdEcho)
DECL_TLC_CMD(tlcCmdZappo)
DECL_TLC_CMD(tlcCmdIgnore)
DECL_TLC_CMD(tlcCmdNotice)
DECL_TLC_CMD(tlcCmdPage)
DECL_TLC_CMD(tlcCmdUsers)
DECL_TLC_CMD(tlcCmdMain)
DECL_TLC_CMD(tlcCmdMisc)

class tlcDynCmd : public tlcCmd {
public:
    tlcDynCmdInfo *info;    /* 14 */

    tlcDynCmd(tlcDynCmdInfo *inf);
    virtual ~tlcDynCmd();
    virtual short checkAccess(tlcCmdArgs *args);
};

class tlcSysEdt {
public:
    char userid[30];        /* 000 */
    char enterMsg1[66];     /* 01E */
    char exitMsg1[66];      /* 060 */
    char enterMsg2[66];     /* 0A2 */
    char exitMsg2[66];      /* 0E4 */
    char rsv126[42];        /* 126 */
    short flags1;           /* 150 */
    short flags2;           /* 152 */
    short flags3;           /* 154 */
    char rsv156[6];         /* 156 */
    short loaded;           /* 15C */
    char lockUid[30];       /* 15E */

    tlcSysEdt(const char *uid);
    ~tlcSysEdt();
    short isLoaded();
    short load();
    short save();
    void *getRecord();
    void setEnterMsg(const char *msg, int idx);
    const char *getEnterMsg(int idx);
    void setExitMsg(const char *msg, int idx);
    const char *getExitMsg(int idx);
    void setFlags1(short v);
    short getFlags1();
    void setFlags2(short v);
    short getFlags2();
    short getFlags3();
    void setFlags3(short v);
    long getContext(const char *uid);
};

extern tlcUser *curUser;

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
    void *find(int idx);
    objMapNode *findNode(const char *key);
    objMapNode *findNode(int idx);
    virtual short remove(const char *key);
    short remove(int idx);
    void removeHead();
    void removeTail();
    virtual void *getHead();
    virtual void *getTail();
    virtual void *getNext();
    virtual void *getPrev();
};

#pragma pack(push, 1)
struct fsdActWordRec {
    char type[16];      /* 00 */
    char listName[16];  /* 10 */
    char simpKey[16];   /* 20 */
    char compKey[16];   /* 30 */
};

struct fsdActRec {
    char listName[16];  /* 000 */
    char wordName[16];  /* 010 */
    char simp[300];     /* 020 */
    char comp[300];     /* 14C */
    char resp[300];     /* 278 */
    char pad[2];        /* 3A4 */
    char akey[16];      /* 3A6 */
};
#pragma pack(pop)

extern tlcChanInfo fsdChanInfo;
extern char *defChanName;
extern int fsdChanIdx;
extern unsigned char fsdChanIsNew;
extern unsigned char fsdChanFlag;
extern int fsdActIdx;
extern fsdActWordRec fsdLstInfo;
extern fsdActRec fsdActInfo;

extern fsdActRec *curActRec;
extern fsdActWordRec *curActWord;

int isAlphaStr(const char *s);
short isUserMainChan(tlcUser *u);
tlcUser *findUserFromInfo(tlcUserInfo *info);
extern tlcCmdJoin *cmdJoin;
void actPrfMsg(short idx, const char *a1, const char *a2);
char *actPackLines(const char *src, short pad);
char *actStripLines(const char *src);
extern "C" {
int addact(fsdActRec *rec);
int delact(fsdActRec *rec);
int chgact(fsdActRec *rec);
}

void fsdInit(void);
int fsdGetBkg(void);
void fsdPrepChan(int msgno, int ansi);
void fsdEditChan(int isNew);
void fsdPrepActList(int msgno, int ansi);
void fsdEditActList(int isNew);
void fsdPrepAct(int msgno, int ansi);
void fsdEditAct(int isNew);
void palClear(short unum);
void palUserLogon(int unum);
void palStatus(const char *uid);
void palNotify(const char *uid, short logoff);
int chatKeyHandler(int usr, int ch);
void tmReturnToChanMenu(void);
void tmReturnToActMenu(void);
void tmReenterChan(tlcUser *u, tlcChan *ch);
void sendOfflinePage(const char *toUid, const char *fromUid);
void logCreditCharge(const char *uid, long credits);
short chargeTeleCredits(void);
extern char tmChanOldName[99];
extern int tmModemUsr;
extern void (*actAddHook)(fsdActRec *);
extern void (*actDelHook)(fsdActRec *);
extern void (*actChgHook)(fsdActRec *, void *);
extern void (*lstAddHook)(fsdActWordRec *);
extern void (*lstDelHook)(fsdActWordRec *);
extern void (*lstChgHook)(fsdActWordRec *, void *);
extern void (*chanSaveHook)(tlcChan *);
void RemoveInviteUID(tlcUser *u);
void RemoveIgnoreUID(tlcUser *u);
extern char *csOutBuf;
extern tlcCsTrans *csTrans;
extern char csWebDir[261];
extern char csBanrSubdir[261];
extern int csReqLen;
extern long csRspFlags;
extern short csRspLen;
extern char *csCmdStr;
extern char *csDataPtr;
extern tlcUser *csUser;
extern tlcChan *csChannel;

#pragma pack(push, 1)
struct palRec {
    char userid[UIDSIZ];    /* 00 */
    char palid[95];         /* 1E */
    unsigned short time;    /* 7D */
    unsigned short date;    /* 7F */
    short days;             /* 81 */
    short flags;            /* 83 */
    char rsv85;             /* 85 */
};
#pragma pack(pop)

extern "C" {
extern DFAFILE *dfaPal;
extern int pmax;
extern char *aachat;
extern char *tlcwrk;
extern short *tlcChanMsgCnt;
}
tlcChan *csStartUser(void);
void csWriteDpkMsg(int ok, const char *msg);
short csIsCsUser(int unum);
void csDpInit(void);
void csCmdChanList(char *data, char *cmd, char *buf);
void csCmdChanUsers(void);
void csCmdTicker(void);
void csCmdGetPals(void);
void csCmdGetProf(void);
void csCmdAccess(void);
void csCmdAlists(void);
void csCmdAwords(void);
void csCmdGetSquelch(void);
void csCmdGetInvite(void);
void csCmdGetForget(void);
void csCmdGetIgnore(void);
void csCmdAllu(char *data, char *cmd, char *buf);
void csCmdSysEditReq(void);
void csCmdSysChan(void);
void csCmdGetChan(void);
void csCmdSysAlist(void);
void csCmdGetAlist(void);
void csCmdGetAword(void);
void csCmdSysAword(int flag);
void csCmdEnter(void);
void csCmdExit(void);
void csCmdTalk(void);
void csCmdJoin(void);
void csCmdAddPal(void);
void csCmdRemPal(void);
void csCmdSetProf(void);
void csCmdStartDb(void);
void csCmdStopDb(void);
void csCmdSndDbl(void);
void csCmdSquelch(void);
void csCmdUnsquelch(void);
void csCmdInvite(void);
void csCmdUninvite(void);
void csCmdForget(void);
void csCmdIgnore(void);
void csCmdRemember(void);
void csCmdNotice(void);
void csCmdReqChat(void);
void csCmdChat(void);
void csCmdSysEditRsp(void);
void csCmdSetChan(void);
void csCmdDelChan(void);
void csCmdDelAlist(void);
void csCmdSetAlist(void);
void csCmdSetAword(void);
void csCmdDelAword(void);
extern tlcUserInfo tmUserInfo;
extern unsigned long *teleInUseBits;
extern unsigned long *teleEchoBits;
extern unsigned char tmAllowInvis;
extern unsigned char tmEditingSelf;
void tmShowSetup(tlcUser *u);
void tmBeginChat(tlcUser *u);
void tmEndChat(tlcUser *u);
GBOOL tmLon(void);
void fchnInit(void);

#endif /* GALTELE_INT_H */
