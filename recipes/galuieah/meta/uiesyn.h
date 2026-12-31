/* uiesyn.h - Module header declarations for GALUIEAH (uiesyn.h). */
#ifndef UIESYN_H
#define UIESYN_H

#include "galacth.h"
#include "enctvb.h"
#include "uievar.h"
#ifndef UIE_AGENT_SOURCE
char *linkifyC(char *src, const char *fmt="\" TARGET = \"_top\">");
#endif

void __uieSyn();

class uieSyn : public acthSynthesis {
public:
    acthUserID *user;           /* 0010 */
    dnfHandler *dnf;            /* 0014 */
    uieVar *vars;               /* 0018 */
    char buf[0x4000];           /* 001C */
    galTimer timer;             /* 401C */
    int paramIdx;               /* 4028 */
    short state;                /* 402C */
    short pad402E;              /* 402E */
    int errCode;                /* 4030 */
    string errArg1;             /* 4034 */
    string errArg2;             /* 4038 */
    string curField;            /* 403C */
    unsigned char varsInited;   /* 4040 */
    unsigned char hasSuccessRedir; /* 4041 */
    unsigned char hasErrorRedir;   /* 4042 */
    unsigned char pad4043;      /* 4043 */
    char *successRedir;         /* 4044 */
    char *errorRedir;           /* 4048 */
    string errorTemplate;       /* 404C */
    usracc *uacc;               /* 4050 */
    usrgen gen;                 /* 4054 */
    usracc origUacc;            /* 409C */
    string fieldName;           /* 41CC */
    string listItem;            /* 41D0 */

    uieSyn(acthSession *sess);
    virtual ~uieSyn();
    virtual int proceed();

    unsigned char beginRequest();
    int checkAccess();
    int initVarsAndRedirects();
    void createDnfHandler(dnfMap *map);
    unsigned char hasKey(const char *key);
    void setError(int code, const char *arg1, const char *arg2);
    int getErrorMsg();
    void setErrorTvb();
    void initRedirects();
    unsigned char parseRedirect(const char *paramName, char **outUrl);
    int showError(dnfMap *map, const char *baseDir);
    int showConfirm(dnfMap *map, const char *baseDir);
    virtual int processDnf();
    void appendListItem(unsigned char selected, const char *name);
    void saveUser();

    unsigned char checkProfanity();
    unsigned char checkLength(short minLen, short maxLen);
    int checkKey(const char *key);

    unsigned char handleName();
    unsigned char handleCompany();
    unsigned char handleAddress1();
    unsigned char handleAddress2();
    unsigned char handleCountry();
    unsigned char handlePhone();
    unsigned char handleWidth();
    unsigned char handleLines();
    unsigned char handleComputer();
    unsigned char handleSex();
    unsigned char handleAnsi();
    unsigned char handleOutput();
    unsigned char handleEditor();
    unsigned char handleLanguage();
};

#endif /* UIESYN_H */
