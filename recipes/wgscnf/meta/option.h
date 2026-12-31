/* option.h - Module header declarations for WGSCNF (option.h). */
#ifndef OPTION_H
#define OPTION_H

#include <string>
#include "GCOMM.H"
#include "MSGRDR.H"

const CHAR CNF_ANYCHG = 0x01;
const CHAR CNF_ISHING = 0x02;
const CHAR CNF_ISHPAR = 0x04;
const CHAR CNF_FILOAD = 0x08;
const CHAR CNF_FILANG = 0x10;

#define MAINFL "wgsmajor.msg"

struct option;

struct msgfil {
    struct msgfil *next;
    CHAR name[12 + 1];
    FILE *fp;
    struct option *fstopt;
    INT numopt;
    LONG bofopt;
    LONG eofopt;
    LONG boflng;
    LONG eoflng;
    CHAR flags;
    INT lngcnt;
    INT *mslidx;
    std::string fullName;

    msgfil();
    ~msgfil();
    msgfil &operator=(const msgfil &oldfil);
    void clear();
    void ClearChanges();
    int modCount;
};

struct option {
    UINT index;
    struct option *next, *prev;
    struct msgfil *file;
    CHAR name[MOPTLEN + 1];
    std::string lineDesc;
    std::string curValue;
    altlng *values;

    CHAR flags;
    CHAR type;

    LONG floor, ceiling;
    std::string enList;
    LONG parptr;
    INT parlen;
    CHAR hngop;
    struct option *hngptr;
    std::string hngVal;

    int references;
    std::string origValue;
    std::string *origValues;

    option();
    option &operator=(const option &opt);
    void clear();
};

#endif
