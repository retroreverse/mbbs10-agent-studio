/* uiemsg.h - Module header declarations for GALUIEAH (uiemsg.h). */
#ifndef UIEMSG_H
#define UIEMSG_H

#include "galuieah.h"

void __uieMsg();

class uieMsg {
public:
    static unsigned char initialized;

    static char *huiekey;
    static int timslc;
    static long minCrdTrans;
    static char *keyChgName;
    static char *keyChgComp;
    static char *keyChgAdr1;
    static char *keyChgAdr2;
    static char *keyChgCtry;
    static char *keyChgPho;
    static char *keyChgScw;
    static char *keyChgScl;
    static char *keyChgCput;
    static char *keyChgSex;
    static char *keyChgAnsi;
    static char *keyChgPwd;
    static char *ulmpcl;
    static char *ulcpday;
    static char *comp1;
    static char *comp2;
    static char *comp3;
    static char *comp4;
    static char *sexmale;
    static char *sexfem;
    static char *ansion;
    static char *ansioff;
    static char *ansiauto;
    static char *outpaus;
    static char *outcont;
    static char *lineedt;
    static char *fseedt;
    static char *credhtml;
    static char *autolang;
    static char *pswhtml;
    static void *uieMbk;

    uieMsg();
    ~uieMsg();
};

#endif /* UIEMSG_H */
