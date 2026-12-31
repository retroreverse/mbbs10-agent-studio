/* kwdsrch.h - Module header declarations for GALFILAH (kwdsrch.h). */
#ifndef KWDSRCH_H
#define KWDSRCH_H

#include "galfilah_int.h"

class kwdSearch {
public:
    string errMsg;              /* 000..003 */
    char *words[39];            /* 004..09F (0x9C bytes) */
    int numWords;               /* 0A0 */
    int status;                 /* 0A4 */
    bool isLong;                /* 0A8 */
    bool isFirst;               /* 0A9 */
    char expr[79];              /* 0AA..0F8 */
    char wordBuf[79];           /* 0F9..147 */
    char curKwd[9];             /* 148..150 */
    char curLib[9];             /* 151..159 */
    char curFname[13];          /* 15A..166 */
    char curWord[13];           /* 167..173 */
    int userFlags;              /* 174 */

    kwdSearch();
    ~kwdSearch();

    int init(const char *libname, const char *exprStr, const char *kwdStr, int uflags);
    int step(int mode, void *outRec);
    string getError();
    int stepShort(int mode, void *outRec);
    int stepLong(int mode, void *outRec);
    bool findFile(void *rec, int skipIdx);
    static int bsearchCmp(const void *target, const void *array, unsigned long index);
    bool inDargv(const char *w);
    bool eval(const char *e);
    int parse(const char *s);
    int checkParens(const char *s);
    bool replaceWord(char *buf, const char *word, int maxLen, const char *from, const char *to);
    void replaceAll(char *buf, int maxLen, const char *from, const char *to);
    char *findWord(char *buf, const char *word);
    bool replaceOp(char *buf, int maxLen, const char *from, const char *to);
    char *findOp(char *buf, const char *op);
    bool isDelim(char c);
    bool collapseChar(char *buf, char ch);
    char *skipParens(char *s);
    bool nextToken(char **p, char *dst, int maxLen);
    bool dfaGetShort(char *key, int op);
    bool dfaGetLong(void *rec, char *key, int op);
    bool dfaDo(char *key, int keynum, int op);
};

#endif /* KWDSRCH_H */
